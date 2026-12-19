/* sema.c */
#include "sema.h"

#include "../core/vec.h"

#include <stdarg.h>
#include <string.h>

typedef struct SemaSymbol
{
  const char* name;
  AstDecl* decl;
} SemaSymbol;

typedef VEC(SemaSymbol) SemaSymbolVec;

typedef struct Sema
{
  const Source* source;
  Diag* diag;
  SemaSymbolVec globals;
  SemaSymbolVec locals; /* every open block scope, innermost last */
  u32 scopeStart;       /* index in `locals` where the innermost scope begins */
  AstDecl* func;        /* the function being checked */
  u32 slotCount;
} Sema;

// clang-format off
static const char* const AST_OP_SPELLINGS[] = {
  "",   "+",  "-",  "*",  "/",  "%",  "<<", ">>", "<",  ">",  "<=", ">=", "==", "!=",
  "&",  "^",  "|",  "&&", "||", "+",  "-",  "~",  "!",  "++", "--", "++", "--",
};
// clang-format on

static_assert(sizeof AST_OP_SPELLINGS / sizeof AST_OP_SPELLINGS[0] == (size_t)AstOpPostDec + 1u, "one spelling per operator");

static void SemaReport(Sema* _sema, u32 _offset, DiagId _id, ...)
{
  u32 line = 0;
  u32 column = 0;
  SourceLocate(_sema->source, _offset, &line, &column);
  va_list args;
  va_start(args, _id);
  DiagReportV(_sema->diag, _sema->source->fileName, line, column, _id, args);
  va_end(args);
}

static AstDecl* SemaFind(const SemaSymbolVec* _symbols, u32 _start, const char* _name)
{
  for (u32 i = _symbols->count; i > _start; i--)
  {
    if (strcmp(_symbols->items[i - 1u].name, _name) == 0)
    {
      return _symbols->items[i - 1u].decl;
    }
  }
  return nullptr;
}

static AstDecl* SemaLookup(const Sema* _sema, const char* _name)
{
  AstDecl* decl = SemaFind(&_sema->locals, 0, _name);
  if (decl == nullptr)
  {
    decl = SemaFind(&_sema->globals, 0, _name);
  }
  return decl;
}

static void SemaExpr(Sema* _sema, AstExpr* _expr);

/* Checks that `_expr` has an integer type; reports and retypes it as int otherwise, so that one
 * mistake is reported once. */
static void SemaRequireInteger(Sema* _sema, AstExpr* _expr, const char* _operator)
{
  if (_expr->type->kind == (u8)TypeKindVoid)
  {
    SemaReport(_sema, _expr->offset, DiagIdVoidValueUsed);
    _expr->type = TypeBasic(TypeKindInt);
  }
  else if (!TypeIsInteger(_expr->type))
  {
    SemaReport(_sema, _expr->offset, DiagIdInvalidOperands, _operator);
    _expr->type = TypeBasic(TypeKindInt);
  }
}

/* Checks that `_expr` designates a modifiable variable. */
static void SemaRequireAssignable(Sema* _sema, const AstExpr* _expr, u32 _offset, const char* _operator)
{
  bool assignable =
    _expr->kind == (u8)AstExprKindName && _expr->decl != nullptr && _expr->decl->kind != (u8)AstDeclKindFunc && !_expr->decl->isConst;
  bool undeclared = _expr->kind == (u8)AstExprKindName && _expr->decl == nullptr;
  if (!assignable && !undeclared)
  {
    SemaReport(_sema, _offset, DiagIdNotAssignable, _operator);
  }
}

static bool SemaIsShift(AstOp _op)
{
  return _op == AstOpShl || _op == AstOpShr;
}

static bool SemaIsComparison(AstOp _op)
{
  return _op >= AstOpLt && _op <= AstOpNe;
}

static void SemaBinary(Sema* _sema, AstExpr* _expr)
{
  AstOp op = (AstOp)_expr->op;
  const char* spelling = AST_OP_SPELLINGS[op];
  SemaExpr(_sema, _expr->lhs);
  SemaExpr(_sema, _expr->rhs);
  SemaRequireInteger(_sema, _expr->lhs, spelling);
  SemaRequireInteger(_sema, _expr->rhs, spelling);
  _expr->hasSideEffects = (u8)(_expr->lhs->hasSideEffects | _expr->rhs->hasSideEffects);
  if (op == AstOpLogAnd || op == AstOpLogOr)
  {
    if (_expr->rhs->hasSideEffects)
    {
      SemaReport(_sema, _expr->offset, DiagIdSideEffectInConditional, spelling);
    }
    _expr->type = TypeBasic(TypeKindInt);
    _expr->opType = _expr->type;
  }
  else if (SemaIsShift(op))
  {
    _expr->type = TypePromote(_expr->lhs->type);
    _expr->opType = _expr->type;
  }
  else if (SemaIsComparison(op))
  {
    _expr->opType = TypeCommon(_expr->lhs->type, _expr->rhs->type);
    _expr->type = TypeBasic(TypeKindInt);
  }
  else
  {
    _expr->type = TypeCommon(_expr->lhs->type, _expr->rhs->type);
    _expr->opType = _expr->type;
  }
}

static void SemaAssign(Sema* _sema, AstExpr* _expr)
{
  AstOp op = (AstOp)_expr->op;
  const char* spelling = op == AstOpNone ? "=" : AST_OP_SPELLINGS[op];
  SemaExpr(_sema, _expr->lhs);
  SemaExpr(_sema, _expr->rhs);
  SemaRequireAssignable(_sema, _expr->lhs, _expr->offset, spelling);
  SemaRequireInteger(_sema, _expr->lhs, spelling);
  SemaRequireInteger(_sema, _expr->rhs, spelling);
  _expr->type = _expr->lhs->type;
  if (op == AstOpNone)
  {
    _expr->opType = _expr->type;
  }
  else if (SemaIsShift(op))
  {
    _expr->opType = TypePromote(_expr->lhs->type);
  }
  else
  {
    _expr->opType = TypeCommon(_expr->lhs->type, _expr->rhs->type);
  }
  _expr->hasSideEffects = 1;
}

/* A call names a declared function and passes one integer argument per parameter, each converted as
 * if by assignment to the parameter's type (C23 §6.5.2.2). The callee is always a function designator:
 * there are no function pointers yet. */
static void SemaCall(Sema* _sema, AstExpr* _expr)
{
  _expr->type = TypeBasic(TypeKindInt);
  _expr->hasSideEffects = 1;
  const AstExpr* callee = _expr->lhs;
  AstDecl* decl = nullptr;
  if (callee->kind != (u8)AstExprKindName)
  {
    SemaReport(_sema, callee->offset, DiagIdNotAFunction);
  }
  else
  {
    decl = SemaLookup(_sema, callee->name);
    if (decl == nullptr)
    {
      SemaReport(_sema, callee->offset, DiagIdUndeclared, callee->name);
    }
    else if (decl->kind != (u8)AstDeclKindFunc)
    {
      SemaReport(_sema, callee->offset, DiagIdNotAFunction);
      decl = nullptr;
    }
  }
  for (u32 i = 0; i < _expr->argCount; i++)
  {
    SemaExpr(_sema, _expr->args[i]);
    SemaRequireInteger(_sema, _expr->args[i], "()");
  }
  if (decl != nullptr)
  {
    const Type* funcType = decl->type;
    if (funcType->paramCount != _expr->argCount)
    {
      SemaReport(_sema, _expr->offset, DiagIdArgumentCount, decl->name, (unsigned)funcType->paramCount, (unsigned)_expr->argCount);
    }
    decl->isUsed = 1;
    _expr->decl = decl;
    _expr->type = funcType->returnType;
  }
  _expr->opType = _expr->type;
}

static void SemaExpr(Sema* _sema, AstExpr* _expr)
{
  switch ((AstExprKind)_expr->kind)
  {
  case AstExprKindConst:
    break;
  case AstExprKindName:
  {
    AstDecl* decl = SemaLookup(_sema, _expr->name);
    _expr->type = TypeBasic(TypeKindInt);
    if (decl == nullptr)
    {
      SemaReport(_sema, _expr->offset, DiagIdUndeclared, _expr->name);
    }
    else if (decl->kind == (u8)AstDeclKindFunc)
    {
      SemaReport(_sema, _expr->offset, DiagIdNotAVariable, _expr->name);
    }
    else
    {
      _expr->decl = decl;
      _expr->type = decl->type;
      _expr->isConstOperand = decl->isConst;
    }
    break;
  }
  case AstExprKindUnary:
  {
    AstOp op = (AstOp)_expr->op;
    SemaExpr(_sema, _expr->lhs);
    SemaRequireInteger(_sema, _expr->lhs, AST_OP_SPELLINGS[op]);
    _expr->hasSideEffects = _expr->lhs->hasSideEffects;
    _expr->opType = TypePromote(_expr->lhs->type);
    _expr->type = op == AstOpLogNot ? TypeBasic(TypeKindInt) : _expr->opType;
    break;
  }
  case AstExprKindBinary:
    SemaBinary(_sema, _expr);
    break;
  case AstExprKindAssign:
    SemaAssign(_sema, _expr);
    break;
  case AstExprKindIncDec:
  {
    const char* spelling = AST_OP_SPELLINGS[_expr->op];
    SemaExpr(_sema, _expr->lhs);
    SemaRequireAssignable(_sema, _expr->lhs, _expr->offset, spelling);
    SemaRequireInteger(_sema, _expr->lhs, spelling);
    _expr->type = _expr->lhs->type;
    _expr->opType = TypeCommon(_expr->lhs->type, TypeBasic(TypeKindInt));
    _expr->hasSideEffects = 1;
    break;
  }
  case AstExprKindCond:
  {
    SemaExpr(_sema, _expr->lhs);
    SemaExpr(_sema, _expr->rhs);
    SemaExpr(_sema, _expr->third);
    SemaRequireInteger(_sema, _expr->lhs, "?:");
    bool bothVoid = _expr->rhs->type->kind == (u8)TypeKindVoid && _expr->third->type->kind == (u8)TypeKindVoid;
    if (bothVoid)
    {
      _expr->type = TypeBasic(TypeKindVoid);
    }
    else
    {
      SemaRequireInteger(_sema, _expr->rhs, "?:");
      SemaRequireInteger(_sema, _expr->third, "?:");
      _expr->type = TypeCommon(_expr->rhs->type, _expr->third->type);
    }
    _expr->opType = _expr->type;
    if (_expr->rhs->hasSideEffects || _expr->third->hasSideEffects)
    {
      SemaReport(_sema, _expr->offset, DiagIdSideEffectInConditional, "?:");
    }
    _expr->hasSideEffects = (u8)(_expr->lhs->hasSideEffects | _expr->rhs->hasSideEffects | _expr->third->hasSideEffects);
    break;
  }
  case AstExprKindCast:
    SemaExpr(_sema, _expr->lhs);
    if (_expr->toType->kind != (u8)TypeKindVoid)
    {
      SemaRequireInteger(_sema, _expr->lhs, "cast");
    }
    _expr->type = _expr->toType;
    _expr->opType = _expr->toType;
    _expr->hasSideEffects = _expr->lhs->hasSideEffects;
    break;
  case AstExprKindComma:
    SemaExpr(_sema, _expr->lhs);
    SemaExpr(_sema, _expr->rhs);
    _expr->type = _expr->rhs->type;
    _expr->opType = _expr->type;
    _expr->hasSideEffects = (u8)(_expr->lhs->hasSideEffects | _expr->rhs->hasSideEffects);
    break;
  case AstExprKindCall:
    SemaCall(_sema, _expr);
    break;
  default:
    NC_ASSERT(false);
    break;
  }
}

static void SemaDeclareLocal(Sema* _sema, AstDecl* _decl)
{
  if (_decl->name == nullptr)
  {
    return;
  }
  if (SemaFind(&_sema->locals, _sema->scopeStart, _decl->name) != nullptr)
  {
    SemaReport(_sema, _decl->offset, _decl->kind == (u8)AstDeclKindParam ? DiagIdDuplicateParameter : DiagIdRedefinition, _decl->name);
    return;
  }
  SemaSymbol symbol = {_decl->name, _decl};
  VEC_PUSH(&_sema->locals, symbol);
}

static void SemaStmt(Sema* _sema, AstStmt* _stmt);

static void SemaBlock(Sema* _sema, AstStmt* _first)
{
  for (AstStmt* stmt = _first; stmt != nullptr; stmt = stmt->next)
  {
    SemaStmt(_sema, stmt);
  }
}

static void SemaStmt(Sema* _sema, AstStmt* _stmt)
{
  switch ((AstStmtKind)_stmt->kind)
  {
  case AstStmtKindCompound:
  {
    u32 savedStart = _sema->scopeStart;
    u32 savedCount = _sema->locals.count;
    _sema->scopeStart = savedCount;
    SemaBlock(_sema, _stmt->body);
    _sema->locals.count = savedCount;
    _sema->scopeStart = savedStart;
    break;
  }
  case AstStmtKindExpr:
    SemaExpr(_sema, _stmt->expr);
    break;
  case AstStmtKindReturn:
  {
    const Type* returnType = _sema->func->type->returnType;
    if (_stmt->expr != nullptr)
    {
      SemaExpr(_sema, _stmt->expr);
      if (returnType->kind == (u8)TypeKindVoid)
      {
        SemaReport(_sema, _stmt->offset, DiagIdReturnValueInVoid, _sema->func->name);
      }
      else
      {
        SemaRequireInteger(_sema, _stmt->expr, "return");
      }
    }
    else if (returnType->kind != (u8)TypeKindVoid)
    {
      SemaReport(_sema, _stmt->offset, DiagIdReturnWithoutValue, _sema->func->name);
    }
    break;
  }
  case AstStmtKindDecl:
    for (AstDecl* decl = _stmt->decl; decl != nullptr; decl = decl->next)
    {
      if (decl->type->kind == (u8)TypeKindVoid)
      {
        SemaReport(_sema, decl->offset, DiagIdVoidVariable, decl->name);
        decl->type = TypeBasic(TypeKindInt);
      }
      decl->slot = _sema->slotCount++;
      SemaDeclareLocal(_sema, decl); /* the scope of a declarator begins before its initializer */
      if (decl->init != nullptr)
      {
        SemaExpr(_sema, decl->init);
        SemaRequireInteger(_sema, decl->init, "=");
      }
    }
    break;
  case AstStmtKindEmpty:
    break;
  default:
    NC_ASSERT(false);
    break;
  }
}

static bool SemaContainsReturn(const AstStmt* _stmt)
{
  for (const AstStmt* stmt = _stmt; stmt != nullptr; stmt = stmt->next)
  {
    if (stmt->kind == (u8)AstStmtKindReturn || (stmt->kind == (u8)AstStmtKindCompound && SemaContainsReturn(stmt->body)))
    {
      return true;
    }
  }
  return false;
}

static void SemaFunctionBody(Sema* _sema, AstDecl* _func)
{
  _sema->func = _func;
  _sema->locals.count = 0;
  _sema->scopeStart = 0;
  _sema->slotCount = _func->type->paramCount;
  for (AstDecl* param = _func->params; param != nullptr; param = param->next)
  {
    SemaDeclareLocal(_sema, param);
  }
  /* The parameters and the outermost block of the body share one scope (C23 §6.2.1). */
  SemaBlock(_sema, _func->body->body);
  _func->slotCount = _sema->slotCount;
  bool isMain = strcmp(_func->name, "main") == 0;
  if (_func->type->returnType->kind != (u8)TypeKindVoid && !isMain && !SemaContainsReturn(_func->body->body))
  {
    SemaReport(_sema, _func->offset, DiagIdMissingReturn, _func->name);
  }
  _sema->func = nullptr;
}

static void SemaDeclareGlobal(Sema* _sema, AstDecl* _decl)
{
  AstDecl* previous = SemaFind(&_sema->globals, 0, _decl->name);
  if (previous == nullptr)
  {
    SemaSymbol symbol = {_decl->name, _decl};
    VEC_PUSH(&_sema->globals, symbol);
    return;
  }
  _decl->previous = previous;
  if (!TypeSame(previous->type, _decl->type))
  {
    SemaReport(_sema, _decl->offset, DiagIdConflictingTypes, _decl->name);
  }
  if (previous->isDefinition && _decl->isDefinition)
  {
    SemaReport(_sema, _decl->offset, DiagIdRedefinition, _decl->name);
  }
  if (_decl->isStatic && !previous->isStatic)
  {
    SemaReport(_sema, _decl->offset, DiagIdStaticFollowsNonStatic, _decl->name);
  }
  /* A later declaration without `static` keeps the linkage of the first (C23 §6.2.2). */
  _decl->isStatic = previous->isStatic;
  if (_decl->isDefinition)
  {
    for (u32 i = 0; i < _sema->globals.count; i++)
    {
      if (_sema->globals.items[i].decl == previous)
      {
        _sema->globals.items[i].decl = _decl;
      }
    }
  }
}

void SemaUnit(const Source* _source, Diag* _diag, AstUnit* _unit)
{
  Sema sema;
  memset(&sema, 0, sizeof sema);
  sema.source = _source;
  sema.diag = _diag;
  for (AstDecl* decl = _unit->decls; decl != nullptr; decl = decl->next)
  {
    SemaDeclareGlobal(&sema, decl);
    if (decl->isDefinition)
    {
      SemaFunctionBody(&sema, decl);
    }
  }
  /* A function with internal linkage that is used needs a definition in this unit (C23 §6.9). */
  for (u32 i = 0; i < sema.globals.count; i++)
  {
    const AstDecl* decl = sema.globals.items[i].decl;
    if (decl->isStatic && !decl->isDefinition && decl->isUsed)
    {
      SemaReport(&sema, decl->offset, DiagIdStaticNotDefined, decl->name);
    }
  }
  VEC_FREE(&sema.globals);
  VEC_FREE(&sema.locals);
}
