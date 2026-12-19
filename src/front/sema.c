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
/* A statement in a vector: a struct, because a vector of pointers would convert T** through void*. */
typedef struct SemaStmtRef
{
  AstStmt* stmt;
} SemaStmtRef;

typedef VEC(SemaStmtRef) SemaStmtVec;

typedef struct Sema
{
  const Source* source;
  Diag* diag;
  SemaSymbolVec globals;
  SemaSymbolVec locals; /* every open block scope, innermost last */
  u32 scopeStart;       /* index in `locals` where the innermost scope begins */
  AstDecl* func;        /* the function being checked */
  u32 slotCount;
  AstStmt* breakTarget;    /* the innermost loop or switch, or nullptr */
  AstStmt* continueTarget; /* the innermost loop, or nullptr */
  AstStmt* currentSwitch;  /* the innermost switch, or nullptr */
  AstStmt* lastCase;       /* the last case or default of `currentSwitch` so far */
  SemaStmtVec labels;      /* the function's labels, in order of definition */
  SemaStmtVec gotos;       /* the function's gotos, resolved at its end */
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

/* ---- Integer constant expressions (C23 §6.6), for case labels ----
 *
 * A value is held in 64 bits, truncated to its type's width and then sign- or zero-extended by the
 * type's signedness. Unlike constant folding in NIR, an operation whose result C leaves undefined, such
 * as division by zero or a shift by the width, makes the expression not constant. */

static u64 SemaCanonical(u64 _value, const Type* _type)
{
  if (_type->kind == (u8)TypeKindBool)
  {
    return _value != 0 ? 1u : 0u;
  }
  u32 bitWidth = TypeBitWidth(_type);
  if (bitWidth >= 64u)
  {
    return _value;
  }
  u64 low = _value & (((u64)1 << bitWidth) - 1u);
  u64 sign = (u64)1 << (bitWidth - 1u);
  return TypeIsSigned(_type) && (low & sign) != 0 ? low | ~(((u64)1 << bitWidth) - 1u) : low;
}

static bool SemaEvaluate(const AstExpr* _expr, u64* _value);

/* Evaluates `_expr` and converts its value to `_type`. */
static bool SemaEvaluateAs(const AstExpr* _expr, const Type* _type, u64* _value)
{
  u64 value = 0;
  if (!SemaEvaluate(_expr, &value))
  {
    return false;
  }
  *_value = SemaCanonical(value, _type);
  return true;
}

static bool SemaEvaluateBinary(const AstExpr* _expr, u64* _value)
{
  AstOp op = (AstOp)_expr->op;
  u64 a = 0;
  u64 b = 0;
  if (op == AstOpLogAnd || op == AstOpLogOr)
  {
    if (!SemaEvaluate(_expr->lhs, &a))
    {
      return false;
    }
    if ((op == AstOpLogAnd) != (a != 0))
    {
      *_value = op == AstOpLogOr ? 1u : 0u; /* the right operand is not evaluated */
      return true;
    }
    if (!SemaEvaluate(_expr->rhs, &b))
    {
      return false;
    }
    *_value = b != 0 ? 1u : 0u;
    return true;
  }
  const Type* type = _expr->opType;
  bool isShift = SemaIsShift(op);
  if (!SemaEvaluateAs(_expr->lhs, type, &a) || !SemaEvaluateAs(_expr->rhs, isShift ? TypePromote(_expr->rhs->type) : type, &b))
  {
    return false;
  }
  bool isSigned = TypeIsSigned(type);
  u32 bitWidth = TypeBitWidth(type);
  i64 sa = (i64)a;
  i64 sb = (i64)b;
  u64 result = 0;
  switch (op)
  {
  case AstOpAdd:
    result = a + b;
    break;
  case AstOpSub:
    result = a - b;
    break;
  case AstOpMul:
    result = a * b;
    break;
  case AstOpDiv:
  case AstOpMod:
  {
    i64 minimum = bitWidth >= 64u ? INT64_MIN : -((i64)1 << (bitWidth - 1u));
    if (b == 0 || (isSigned && sb == -1 && sa == minimum))
    {
      return false;
    }
    if (op == AstOpDiv)
    {
      result = isSigned ? (u64)(sa / sb) : a / b;
    }
    else
    {
      result = isSigned ? (u64)(sa % sb) : a % b;
    }
    break;
  }
  case AstOpShl:
  case AstOpShr:
  {
    bool countIsSigned = TypeIsSigned(TypePromote(_expr->rhs->type));
    if ((countIsSigned && sb < 0) || b >= bitWidth)
    {
      return false;
    }
    if (op == AstOpShl)
    {
      result = a << b;
    }
    else
    {
      result = isSigned && sa < 0 ? ~(~a >> b) : a >> b;
    }
    break;
  }
  case AstOpBitAnd:
    result = a & b;
    break;
  case AstOpBitXor:
    result = a ^ b;
    break;
  case AstOpBitOr:
    result = a | b;
    break;
  case AstOpLt:
    result = isSigned ? sa < sb : a < b;
    break;
  case AstOpGt:
    result = isSigned ? sa > sb : a > b;
    break;
  case AstOpLe:
    result = isSigned ? sa <= sb : a <= b;
    break;
  case AstOpGe:
    result = isSigned ? sa >= sb : a >= b;
    break;
  case AstOpEq:
    result = a == b;
    break;
  case AstOpNe:
    result = a != b;
    break;
  default:
    return false;
  }
  *_value = SemaCanonical(result, _expr->type);
  return true;
}

/* True, with the value, if `_expr` is an integer constant expression; `_expr` has been checked. */
static bool SemaEvaluate(const AstExpr* _expr, u64* _value)
{
  switch ((AstExprKind)_expr->kind)
  {
  case AstExprKindConst:
    *_value = SemaCanonical(_expr->value, _expr->type);
    return true;
  case AstExprKindUnary:
  {
    u64 operand = 0;
    AstOp op = (AstOp)_expr->op;
    if (op == AstOpLogNot)
    {
      if (!SemaEvaluate(_expr->lhs, &operand))
      {
        return false;
      }
      *_value = operand == 0 ? 1u : 0u;
      return true;
    }
    if (!SemaEvaluateAs(_expr->lhs, _expr->opType, &operand))
    {
      return false;
    }
    u64 result = operand;
    if (op == AstOpNeg)
    {
      result = (u64)0 - operand;
    }
    else if (op == AstOpBitNot)
    {
      result = ~operand;
    }
    *_value = SemaCanonical(result, _expr->type);
    return true;
  }
  case AstExprKindBinary:
    return SemaEvaluateBinary(_expr, _value);
  case AstExprKindCond:
  {
    u64 condition = 0;
    if (_expr->type->kind == (u8)TypeKindVoid || !SemaEvaluate(_expr->lhs, &condition))
    {
      return false;
    }
    return SemaEvaluateAs(condition != 0 ? _expr->rhs : _expr->third, _expr->type, _value);
  }
  case AstExprKindCast:
    return _expr->toType->kind != (u8)TypeKindVoid && SemaEvaluateAs(_expr->lhs, _expr->toType, _value);
  default:
    return false; /* names, assignments, calls and the comma operator are never constant */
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

/* A statement in its own block scope: a compound statement, or the body of a selection or iteration
 * statement (C23 §6.8.5.1), and the whole of a for statement. */
static void SemaScoped(Sema* _sema, AstStmt* _stmt)
{
  u32 savedStart = _sema->scopeStart;
  u32 savedCount = _sema->locals.count;
  _sema->scopeStart = savedCount;
  SemaStmt(_sema, _stmt);
  _sema->locals.count = savedCount;
  _sema->scopeStart = savedStart;
}

static void SemaCondition(Sema* _sema, AstExpr* _expr, const char* _keyword)
{
  SemaExpr(_sema, _expr);
  SemaRequireInteger(_sema, _expr, _keyword);
}

/* The body of a loop: break and continue refer to `_loop`. */
static void SemaLoopBody(Sema* _sema, AstStmt* _loop, AstStmt* _body)
{
  AstStmt* savedBreak = _sema->breakTarget;
  AstStmt* savedContinue = _sema->continueTarget;
  _sema->breakTarget = _loop;
  _sema->continueTarget = _loop;
  SemaScoped(_sema, _body);
  _sema->breakTarget = savedBreak;
  _sema->continueTarget = savedContinue;
}

static void SemaSwitch(Sema* _sema, AstStmt* _stmt)
{
  SemaCondition(_sema, _stmt->expr, "switch");
  AstStmt* savedBreak = _sema->breakTarget;
  AstStmt* savedSwitch = _sema->currentSwitch;
  AstStmt* savedLast = _sema->lastCase;
  _sema->breakTarget = _stmt;
  _sema->currentSwitch = _stmt;
  _sema->lastCase = nullptr;
  SemaScoped(_sema, _stmt->body);
  _sema->breakTarget = savedBreak;
  _sema->currentSwitch = savedSwitch;
  _sema->lastCase = savedLast;
}

/* Adds a case or default to the innermost switch. */
static void SemaCaseLabel(Sema* _sema, AstStmt* _stmt)
{
  bool isCase = _stmt->kind == (u8)AstStmtKindCase;
  AstStmt* owner = _sema->currentSwitch;
  if (isCase)
  {
    SemaExpr(_sema, _stmt->expr);
    SemaRequireInteger(_sema, _stmt->expr, "case");
  }
  if (owner == nullptr)
  {
    SemaReport(_sema, _stmt->offset, DiagIdCaseOutsideSwitch, isCase ? "case" : "default");
    return;
  }
  if (isCase)
  {
    /* The value is converted to the promoted type of the controlling expression (C23 §6.8.5.3). */
    if (!SemaEvaluateAs(_stmt->expr, TypePromote(owner->expr->type), &_stmt->caseValue))
    {
      SemaReport(_sema, _stmt->expr->offset, DiagIdNotConstant, "case");
      return;
    }
    for (const AstStmt* other = owner->firstCase; other != nullptr; other = other->nextCase)
    {
      if (other->kind == (u8)AstStmtKindCase && other->caseValue == _stmt->caseValue)
      {
        SemaReport(_sema, _stmt->offset, DiagIdDuplicateCase);
        return;
      }
    }
  }
  else if (owner->hasDefault)
  {
    SemaReport(_sema, _stmt->offset, DiagIdDuplicateDefault);
    return;
  }
  owner->hasDefault = owner->hasDefault || !isCase;
  _stmt->target = owner;
  _stmt->index = owner->caseCount++;
  if (_sema->lastCase == nullptr)
  {
    owner->firstCase = _stmt;
  }
  else
  {
    _sema->lastCase->nextCase = _stmt;
  }
  _sema->lastCase = _stmt;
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
  case AstStmtKindIf:
    SemaCondition(_sema, _stmt->expr, "if");
    SemaScoped(_sema, _stmt->body);
    if (_stmt->elseStmt != nullptr)
    {
      SemaScoped(_sema, _stmt->elseStmt);
    }
    break;
  case AstStmtKindWhile:
    SemaCondition(_sema, _stmt->expr, "while");
    SemaLoopBody(_sema, _stmt, _stmt->body);
    break;
  case AstStmtKindDo:
    SemaLoopBody(_sema, _stmt, _stmt->body);
    SemaCondition(_sema, _stmt->expr, "while");
    break;
  case AstStmtKindFor:
  {
    u32 savedStart = _sema->scopeStart;
    u32 savedCount = _sema->locals.count;
    _sema->scopeStart = savedCount;
    if (_stmt->init != nullptr)
    {
      SemaStmt(_sema, _stmt->init);
    }
    if (_stmt->expr != nullptr)
    {
      SemaCondition(_sema, _stmt->expr, "for");
    }
    if (_stmt->step != nullptr)
    {
      SemaExpr(_sema, _stmt->step);
    }
    SemaLoopBody(_sema, _stmt, _stmt->body);
    _sema->locals.count = savedCount;
    _sema->scopeStart = savedStart;
    break;
  }
  case AstStmtKindBreak:
    _stmt->target = _sema->breakTarget;
    if (_stmt->target == nullptr)
    {
      SemaReport(_sema, _stmt->offset, DiagIdBreakOutsideLoop);
    }
    else
    {
      _stmt->target->hasBreak = true;
    }
    break;
  case AstStmtKindContinue:
    _stmt->target = _sema->continueTarget;
    if (_stmt->target == nullptr)
    {
      SemaReport(_sema, _stmt->offset, DiagIdContinueOutsideLoop);
    }
    break;
  case AstStmtKindSwitch:
    SemaSwitch(_sema, _stmt);
    break;
  case AstStmtKindCase:
  case AstStmtKindDefault:
    SemaCaseLabel(_sema, _stmt);
    SemaStmt(_sema, _stmt->body);
    break;
  case AstStmtKindGoto:
  {
    SemaStmtRef ref = {_stmt};
    VEC_PUSH(&_sema->gotos, ref);
    break;
  }
  case AstStmtKindLabel:
  {
    bool duplicate = false;
    for (u32 i = 0; i < _sema->labels.count && !duplicate; i++)
    {
      duplicate = strcmp(_sema->labels.items[i].stmt->label, _stmt->label) == 0;
    }
    if (duplicate)
    {
      SemaReport(_sema, _stmt->offset, DiagIdDuplicateLabel, _stmt->label);
    }
    else
    {
      _stmt->index = _sema->labels.count;
      SemaStmtRef ref = {_stmt};
      VEC_PUSH(&_sema->labels, ref);
    }
    SemaStmt(_sema, _stmt->body);
    break;
  }
  default:
    NC_ASSERT(false);
    break;
  }
}

/* Labels have function scope: a goto may name one anywhere in the function (C23 §6.2.1). */
static void SemaResolveGotos(Sema* _sema)
{
  for (u32 g = 0; g < _sema->gotos.count; g++)
  {
    AstStmt* jump = _sema->gotos.items[g].stmt;
    if (jump->label == nullptr)
    {
      continue; /* a syntax error, already reported */
    }
    for (u32 i = 0; i < _sema->labels.count && jump->target == nullptr; i++)
    {
      if (strcmp(_sema->labels.items[i].stmt->label, jump->label) == 0)
      {
        jump->target = _sema->labels.items[i].stmt;
      }
    }
    if (jump->target == nullptr)
    {
      SemaReport(_sema, jump->offset, DiagIdUndefinedLabel, jump->label);
    }
  }
}

/* ---- Whether control can reach the end of a statement (for NC4001) ----
 *
 * A conservative structural answer: it may say yes where control cannot in fact arrive, which only
 * costs a spurious warning, but never no where it can. A condition counts as always true only if it is
 * an integer constant expression. */

static bool SemaAlwaysTrue(const AstExpr* _condition)
{
  u64 value = 0;
  return _condition == nullptr || (SemaEvaluate(_condition, &value) && value != 0);
}

static bool SemaFallsThrough(const AstStmt* _stmt);

static bool SemaSequenceFallsThrough(const AstStmt* _first)
{
  bool reachable = true;
  for (const AstStmt* stmt = _first; stmt != nullptr; stmt = stmt->next)
  {
    AstStmtKind kind = (AstStmtKind)stmt->kind;
    bool isLabeled = kind == AstStmtKindLabel || kind == AstStmtKindCase || kind == AstStmtKindDefault;
    if (reachable || isLabeled)
    {
      reachable = SemaFallsThrough(stmt);
    }
  }
  return reachable;
}

static bool SemaFallsThrough(const AstStmt* _stmt)
{
  switch ((AstStmtKind)_stmt->kind)
  {
  case AstStmtKindCompound:
    return SemaSequenceFallsThrough(_stmt->body);
  case AstStmtKindReturn:
  case AstStmtKindGoto:
  case AstStmtKindBreak:
  case AstStmtKindContinue:
    return false;
  case AstStmtKindIf:
    return _stmt->elseStmt == nullptr || SemaFallsThrough(_stmt->body) || SemaFallsThrough(_stmt->elseStmt);
  case AstStmtKindWhile:
  case AstStmtKindFor:
  case AstStmtKindDo:
    return _stmt->hasBreak || !SemaAlwaysTrue(_stmt->expr);
  case AstStmtKindSwitch:
    return _stmt->hasBreak || !_stmt->hasDefault || SemaFallsThrough(_stmt->body);
  case AstStmtKindCase:
  case AstStmtKindDefault:
  case AstStmtKindLabel:
    return SemaFallsThrough(_stmt->body);
  default:
    return true;
  }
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
  _sema->labels.count = 0;
  _sema->gotos.count = 0;
  SemaBlock(_sema, _func->body->body);
  SemaResolveGotos(_sema);
  _func->slotCount = _sema->slotCount;
  _func->labelCount = _sema->labels.count;
  bool isMain = strcmp(_func->name, "main") == 0;
  if (_func->type->returnType->kind != (u8)TypeKindVoid && !isMain && SemaSequenceFallsThrough(_func->body->body))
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
  VEC_FREE(&sema.labels);
  VEC_FREE(&sema.gotos);
}
