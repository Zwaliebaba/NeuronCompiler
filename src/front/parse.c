/* parse.c */
#include "parse.h"

#include <stdarg.h>
#include <string.h>

typedef struct Parser
{
  Lexer lexer;
  const Source* source;
  Arena* arena;
  Diag* diag;
  LexToken tok;
  LexToken peek;
  bool hasPeek;
  bool syntaxError; /* set by a syntax error; cleared when the parser resynchronizes */
} Parser;

typedef struct DeclSpec
{
  const Type* type;
  u32 offset;
  bool isStatic;
  bool isExtern;
  bool isConst;
} DeclSpec;

static AstExpr* ParseExpression(Parser* _parser);
static AstExpr* ParseAssignment(Parser* _parser);
static AstExpr* ParseCast(Parser* _parser);
static AstExpr* ParseUnary(Parser* _parser);
static AstStmt* ParseStatement(Parser* _parser);

static void ParseReport(Parser* _parser, u32 _offset, DiagId _id, ...)
{
  u32 line = 0;
  u32 column = 0;
  SourceLocate(_parser->source, _offset, &line, &column);
  va_list args;
  va_start(args, _id);
  DiagReportV(_parser->diag, _parser->source->fileName, line, column, _id, args);
  va_end(args);
}

static void ParseAdvance(Parser* _parser)
{
  if (_parser->hasPeek)
  {
    _parser->tok = _parser->peek;
    _parser->hasPeek = false;
  }
  else
  {
    _parser->tok = LexNext(&_parser->lexer);
  }
}

static const LexToken* ParsePeek(Parser* _parser)
{
  if (!_parser->hasPeek)
  {
    _parser->peek = LexNext(&_parser->lexer);
    _parser->hasPeek = true;
  }
  return &_parser->peek;
}

static bool ParseIs(const Parser* _parser, LexKind _kind)
{
  return _parser->tok.kind == (u16)_kind;
}

static bool ParseAccept(Parser* _parser, LexKind _kind)
{
  if (!ParseIs(_parser, _kind))
  {
    return false;
  }
  ParseAdvance(_parser);
  return true;
}

static const char* ParseTokenText(const LexToken* _token)
{
  if (_token->kind == (u16)LexKindIdent)
  {
    return _token->text;
  }
  return LexKindSpelling((LexKind)_token->kind);
}

/* Reports a syntax error once per statement: later ones are usually consequences of the first. */
static void ParseSyntaxError(Parser* _parser, DiagId _id, const char* _expected)
{
  if (!_parser->syntaxError)
  {
    if (_expected != nullptr)
    {
      ParseReport(_parser, _parser->tok.offset, _id, _expected, ParseTokenText(&_parser->tok));
    }
    else
    {
      ParseReport(_parser, _parser->tok.offset, _id, ParseTokenText(&_parser->tok));
    }
  }
  _parser->syntaxError = true;
}

static bool ParseExpect(Parser* _parser, LexKind _kind)
{
  if (ParseAccept(_parser, _kind))
  {
    return true;
  }
  ParseSyntaxError(_parser, DiagIdExpectedToken, LexKindSpelling(_kind));
  return false;
}

/* Skips to the end of the current statement or declaration: past a `;` or a balanced `{...}` at the
 * starting depth, or up to a `}` that closes an enclosing block. */
static void ParseSync(Parser* _parser)
{
  u32 depth = 0;
  while (!ParseIs(_parser, LexKindEof))
  {
    if (ParseIs(_parser, LexKindPunctLBrace) || ParseIs(_parser, LexKindPunctLParen) || ParseIs(_parser, LexKindPunctLBracket))
    {
      depth++;
    }
    else if (ParseIs(_parser, LexKindPunctRParen) || ParseIs(_parser, LexKindPunctRBracket))
    {
      depth = depth > 0 ? depth - 1u : 0u;
    }
    else if (ParseIs(_parser, LexKindPunctRBrace))
    {
      if (depth == 0)
      {
        break; /* closes an enclosing block: leave it for the caller */
      }
      depth--;
      if (depth == 0)
      {
        ParseAdvance(_parser);
        break;
      }
    }
    else if (ParseIs(_parser, LexKindPunctSemi) && depth == 0)
    {
      ParseAdvance(_parser);
      break;
    }
    ParseAdvance(_parser);
  }
  _parser->syntaxError = false;
}

static AstExpr* ParseNewExpr(Parser* _parser, AstExprKind _kind, u32 _offset)
{
  AstExpr* expr = ARENA_NEW(_parser->arena, AstExpr);
  expr->kind = (u8)_kind;
  expr->offset = _offset;
  return expr;
}

static AstExpr* ParseNewConst(Parser* _parser, u32 _offset, u64 _value, TypeKind _kind)
{
  AstExpr* expr = ParseNewExpr(_parser, AstExprKindConst, _offset);
  expr->value = _value;
  expr->type = TypeBasic(_kind);
  return expr;
}

/* ---- Declaration specifiers and declarators ---- */

static bool ParseIsDeclSpec(LexKind _kind)
{
  switch (_kind)
  {
  case LexKindKwVoid:
  case LexKindKwBool:
  case LexKindKwUBool:
  case LexKindKwChar:
  case LexKindKwShort:
  case LexKindKwInt:
  case LexKindKwLong:
  case LexKindKwSigned:
  case LexKindKwUnsigned:
  case LexKindKwStatic:
  case LexKindKwExtern:
  case LexKindKwConst:
  case LexKindKwVolatile:
  case LexKindKwRestrict:
  case LexKindKwFloat:
  case LexKindKwDouble:
  case LexKindKwStruct:
  case LexKindKwUnion:
  case LexKindKwEnum:
  case LexKindKwTypedef:
  case LexKindKwAuto:
  case LexKindKwRegister:
  case LexKindKwInline:
  case LexKindKwConstexpr:
  case LexKindKwThreadLocal:
  case LexKindKwTypeof:
  case LexKindKwTypeofUnqual:
  case LexKindKwAlignas:
  case LexKindKwUAlignas:
  case LexKindKwUAtomic:
  case LexKindKwUBitInt:
  case LexKindKwUComplex:
  case LexKindKwUImaginary:
  case LexKindKwUNoreturn:
  case LexKindKwUThreadLocal:
    return true;
  default:
    return false;
  }
}

typedef struct SpecCounts
{
  u32 voidCount;
  u32 boolCount;
  u32 charCount;
  u32 shortCount;
  u32 intCount;
  u32 longCount;
  u32 signedCount;
  u32 unsignedCount;
} SpecCounts;

static TypeKind ParseResolveSpecs(Parser* _parser, const SpecCounts* _counts, u32 _offset)
{
  const SpecCounts* c = _counts;
  u32 total = c->voidCount + c->boolCount + c->charCount + c->shortCount + c->intCount + c->longCount + c->signedCount + c->unsignedCount;
  if (total == 0)
  {
    ParseReport(_parser, _offset, DiagIdMissingTypeSpecifier);
    return TypeKindInt;
  }
  bool valid =
    c->signedCount + c->unsignedCount <= 1u && c->charCount <= 1u && c->shortCount <= 1u && c->intCount <= 1u && c->longCount <= 2u;
  TypeKind kind = TypeKindInt;
  bool isUnsigned = c->unsignedCount != 0;
  if (c->voidCount != 0 || c->boolCount != 0)
  {
    valid = valid && total == 1u;
    kind = c->voidCount != 0 ? TypeKindVoid : TypeKindBool;
  }
  else if (c->charCount != 0)
  {
    valid = valid && c->shortCount == 0 && c->intCount == 0 && c->longCount == 0;
    kind = isUnsigned ? TypeKindUChar : (c->signedCount != 0 ? TypeKindSChar : TypeKindChar);
  }
  else if (c->shortCount != 0)
  {
    valid = valid && c->longCount == 0;
    kind = isUnsigned ? TypeKindUShort : TypeKindShort;
  }
  else if (c->longCount == 2u)
  {
    kind = isUnsigned ? TypeKindULongLong : TypeKindLongLong;
  }
  else if (c->longCount == 1u)
  {
    kind = isUnsigned ? TypeKindULong : TypeKindLong;
  }
  else
  {
    kind = isUnsigned ? TypeKindUInt : TypeKindInt;
  }
  if (!valid)
  {
    ParseReport(_parser, _offset, DiagIdInvalidTypeSpecifiers);
    kind = TypeKindInt;
  }
  return kind;
}

static DeclSpec ParseDeclSpecs(Parser* _parser)
{
  DeclSpec spec;
  memset(&spec, 0, sizeof spec);
  spec.offset = _parser->tok.offset;
  SpecCounts counts;
  memset(&counts, 0, sizeof counts);
  while (ParseIsDeclSpec((LexKind)_parser->tok.kind))
  {
    switch ((LexKind)_parser->tok.kind)
    {
    case LexKindKwVoid:
      counts.voidCount++;
      break;
    case LexKindKwBool:
    case LexKindKwUBool:
      counts.boolCount++;
      break;
    case LexKindKwChar:
      counts.charCount++;
      break;
    case LexKindKwShort:
      counts.shortCount++;
      break;
    case LexKindKwInt:
      counts.intCount++;
      break;
    case LexKindKwLong:
      counts.longCount++;
      break;
    case LexKindKwSigned:
      counts.signedCount++;
      break;
    case LexKindKwUnsigned:
      counts.unsignedCount++;
      break;
    case LexKindKwStatic:
      spec.isStatic = true;
      break;
    case LexKindKwExtern:
      spec.isExtern = true;
      break;
    case LexKindKwConst:
      spec.isConst = true;
      break;
    default:
      ParseReport(_parser, _parser->tok.offset, DiagIdKeywordNotSupported, LexKindSpelling((LexKind)_parser->tok.kind));
      break;
    }
    ParseAdvance(_parser);
  }
  if (spec.isStatic && spec.isExtern)
  {
    ParseReport(_parser, spec.offset, DiagIdInvalidTypeSpecifiers);
    spec.isExtern = false;
  }
  spec.type = TypeBasic(ParseResolveSpecs(_parser, &counts, spec.offset));
  return spec;
}

static AstDecl* ParseNewDecl(Parser* _parser, AstDeclKind _kind, u32 _offset)
{
  AstDecl* decl = ARENA_NEW(_parser->arena, AstDecl);
  decl->kind = (u8)_kind;
  decl->offset = _offset;
  return decl;
}

/* Rejects the declarator forms the first slice does not have; returns false after reporting one. */
static bool ParseRejectDeclaratorForms(Parser* _parser)
{
  if (ParseIs(_parser, LexKindPunctStar))
  {
    ParseReport(_parser, _parser->tok.offset, DiagIdNotSupported, "pointers");
    _parser->syntaxError = true;
    return false;
  }
  if (ParseIs(_parser, LexKindPunctLBracket))
  {
    ParseReport(_parser, _parser->tok.offset, DiagIdNotSupported, "arrays");
    _parser->syntaxError = true;
    return false;
  }
  return true;
}

static AstDecl* ParseParameters(Parser* _parser, u32* _count);

/* Parses a declarator for `_spec`. `_allowAbstract` permits a missing name (parameters and type names).
 * Returns a Var declaration, or a Func declaration whose parameters are attached. */
static AstDecl* ParseDeclarator(Parser* _parser, const DeclSpec* _spec, bool _allowAbstract)
{
  AstDecl* decl = ParseNewDecl(_parser, AstDeclKindVar, _parser->tok.offset);
  decl->type = _spec->type;
  decl->isStatic = (u8)_spec->isStatic;
  decl->isConst = (u8)_spec->isConst;
  if (!ParseRejectDeclaratorForms(_parser))
  {
    return decl;
  }
  if (ParseIs(_parser, LexKindIdent))
  {
    decl->name = _parser->tok.text;
    decl->offset = _parser->tok.offset;
    ParseAdvance(_parser);
  }
  else if (ParseIs(_parser, LexKindPunctLParen) && !_allowAbstract)
  {
    ParseReport(_parser, _parser->tok.offset, DiagIdNotSupported, "parenthesized declarators");
    _parser->syntaxError = true;
    return decl;
  }
  else if (!_allowAbstract)
  {
    ParseSyntaxError(_parser, DiagIdExpectedIdentifier, nullptr);
    return decl;
  }

  if (ParseIs(_parser, LexKindPunctLParen) && (decl->name != nullptr || !_allowAbstract))
  {
    ParseAdvance(_parser);
    u32 paramCount = 0;
    AstDecl* params = ParseParameters(_parser, &paramCount);
    const Type** paramTypes = ARENA_NEW_ARRAY(_parser->arena, const Type*, paramCount + 1u);
    u32 i = 0;
    for (AstDecl* param = params; param != nullptr; param = param->next)
    {
      paramTypes[i++] = param->type;
    }
    decl->kind = (u8)AstDeclKindFunc;
    decl->params = params;
    decl->type = TypeNewFunc(_parser->arena, _spec->type, paramTypes, paramCount);
    if (ParseIs(_parser, LexKindPunctLParen))
    {
      ParseReport(_parser, _parser->tok.offset, DiagIdNotSupported, "functions returning functions");
      _parser->syntaxError = true;
    }
  }
  if (!_parser->syntaxError)
  {
    (void)ParseRejectDeclaratorForms(_parser);
  }
  return decl;
}

static AstDecl* ParseParameters(Parser* _parser, u32* _count)
{
  *_count = 0;
  if (ParseAccept(_parser, LexKindPunctRParen))
  {
    return nullptr; /* C23: `()` declares no parameters */
  }
  if (ParseIs(_parser, LexKindKwVoid) && ParsePeek(_parser)->kind == (u16)LexKindPunctRParen)
  {
    ParseAdvance(_parser);
    ParseAdvance(_parser);
    return nullptr;
  }
  AstDecl* first = nullptr;
  AstDecl* last = nullptr;
  for (;;)
  {
    if (ParseIs(_parser, LexKindPunctEllipsis))
    {
      ParseReport(_parser, _parser->tok.offset, DiagIdNotSupported, "variadic functions");
      ParseAdvance(_parser);
      break;
    }
    if (!ParseIsDeclSpec((LexKind)_parser->tok.kind))
    {
      ParseSyntaxError(_parser, DiagIdExpectedDeclaration, nullptr);
      break;
    }
    DeclSpec spec = ParseDeclSpecs(_parser);
    if (spec.isStatic || spec.isExtern)
    {
      ParseReport(_parser, spec.offset, DiagIdInvalidTypeSpecifiers);
    }
    AstDecl* param = ParseDeclarator(_parser, &spec, true);
    if (param->kind == (u8)AstDeclKindFunc)
    {
      ParseReport(_parser, param->offset, DiagIdNotSupported, "function parameters");
    }
    param->kind = (u8)AstDeclKindParam;
    param->type = spec.type;
    param->slot = *_count;
    if (param->type->kind == (u8)TypeKindVoid)
    {
      ParseReport(_parser, param->offset, DiagIdVoidParameter);
    }
    if (last == nullptr)
    {
      first = param;
    }
    else
    {
      last->next = param;
    }
    last = param;
    (*_count)++;
    if (_parser->syntaxError || !ParseAccept(_parser, LexKindPunctComma))
    {
      break;
    }
  }
  (void)ParseExpect(_parser, LexKindPunctRParen);
  return first;
}

/* ---- Expressions ---- */

static AstExpr* ParsePrimary(Parser* _parser)
{
  LexToken token = _parser->tok;
  switch ((LexKind)token.kind)
  {
  case LexKindNumber:
  {
    static const TypeKind INT_TYPE_KINDS[] = {TypeKindInt, TypeKindUInt, TypeKindLong, TypeKindULong, TypeKindLongLong, TypeKindULongLong};
    ParseAdvance(_parser);
    return ParseNewConst(_parser, token.offset, token.value, INT_TYPE_KINDS[token.intType]);
  }
  case LexKindKwTrue:
  case LexKindKwFalse:
    ParseAdvance(_parser);
    return ParseNewConst(_parser, token.offset, token.kind == (u16)LexKindKwTrue ? 1u : 0u, TypeKindBool);
  case LexKindIdent:
  {
    ParseAdvance(_parser);
    AstExpr* expr = ParseNewExpr(_parser, AstExprKindName, token.offset);
    expr->name = token.text;
    return expr;
  }
  case LexKindPunctLParen:
  {
    ParseAdvance(_parser);
    AstExpr* expr = ParseExpression(_parser);
    (void)ParseExpect(_parser, LexKindPunctRParen);
    return expr;
  }
  case LexKindKwNullptr:
  case LexKindKwUGeneric:
  case LexKindKwSizeof:
  case LexKindKwAlignof:
  case LexKindKwUAlignof:
  case LexKindKwUCountof:
    ParseReport(_parser, token.offset, DiagIdKeywordNotSupported, LexKindSpelling((LexKind)token.kind));
    _parser->syntaxError = true;
    return ParseNewConst(_parser, token.offset, 0, TypeKindInt);
  default:
    ParseSyntaxError(_parser, DiagIdExpectedExpression, nullptr);
    return ParseNewConst(_parser, token.offset, 0, TypeKindInt);
  }
}

static AstExpr* ParsePostfix(Parser* _parser)
{
  AstExpr* expr = ParsePrimary(_parser);
  while (!_parser->syntaxError)
  {
    u32 offset = _parser->tok.offset;
    if (ParseIs(_parser, LexKindPunctInc) || ParseIs(_parser, LexKindPunctDec))
    {
      AstExpr* incDec = ParseNewExpr(_parser, AstExprKindIncDec, offset);
      incDec->op = (u8)(ParseIs(_parser, LexKindPunctInc) ? AstOpPostInc : AstOpPostDec);
      incDec->lhs = expr;
      ParseAdvance(_parser);
      expr = incDec;
    }
    else if (ParseAccept(_parser, LexKindPunctLParen))
    {
      AstExpr* call = ParseNewExpr(_parser, AstExprKindCall, offset);
      call->lhs = expr;
      u32 capacity = 0;
      while (!ParseIs(_parser, LexKindPunctRParen) && !_parser->syntaxError)
      {
        AstExpr* arg = ParseAssignment(_parser);
        if (call->argCount == capacity)
        {
          capacity = capacity == 0 ? 4u : capacity * 2u;
          AstExpr** grown = ARENA_NEW_ARRAY(_parser->arena, AstExpr*, capacity);
          if (call->argCount != 0)
          {
            memcpy((void*)grown, (const void*)call->args, sizeof(AstExpr*) * (size_t)call->argCount);
          }
          call->args = grown;
        }
        call->args[call->argCount++] = arg;
        if (!ParseAccept(_parser, LexKindPunctComma))
        {
          break;
        }
      }
      (void)ParseExpect(_parser, LexKindPunctRParen);
      expr = call;
    }
    else if (ParseIs(_parser, LexKindPunctLBracket) || ParseIs(_parser, LexKindPunctDot) || ParseIs(_parser, LexKindPunctArrow))
    {
      ParseReport(_parser, offset, DiagIdNotSupported, ParseIs(_parser, LexKindPunctLBracket) ? "array subscripts" : "member access");
      _parser->syntaxError = true;
    }
    else
    {
      break;
    }
  }
  return expr;
}

static AstExpr* ParseUnary(Parser* _parser)
{
  u32 offset = _parser->tok.offset;
  AstOp op = AstOpNone;
  switch ((LexKind)_parser->tok.kind)
  {
  case LexKindPunctPlus:
    op = AstOpPlus;
    break;
  case LexKindPunctMinus:
    op = AstOpNeg;
    break;
  case LexKindPunctTilde:
    op = AstOpBitNot;
    break;
  case LexKindPunctBang:
    op = AstOpLogNot;
    break;
  case LexKindPunctInc:
  case LexKindPunctDec:
  {
    AstExpr* incDec = ParseNewExpr(_parser, AstExprKindIncDec, offset);
    incDec->op = (u8)(ParseIs(_parser, LexKindPunctInc) ? AstOpPreInc : AstOpPreDec);
    ParseAdvance(_parser);
    incDec->lhs = ParseUnary(_parser);
    return incDec;
  }
  case LexKindPunctAmp:
  case LexKindPunctStar:
    ParseReport(_parser, offset, DiagIdNotSupported, "pointers");
    _parser->syntaxError = true;
    return ParseNewConst(_parser, offset, 0, TypeKindInt);
  default:
    return ParsePostfix(_parser);
  }
  ParseAdvance(_parser);
  AstExpr* expr = ParseNewExpr(_parser, AstExprKindUnary, offset);
  expr->op = (u8)op;
  expr->lhs = ParseCast(_parser);
  return expr;
}

static AstExpr* ParseCast(Parser* _parser)
{
  if (ParseIs(_parser, LexKindPunctLParen) && ParseIsDeclSpec((LexKind)ParsePeek(_parser)->kind))
  {
    u32 offset = _parser->tok.offset;
    ParseAdvance(_parser);
    DeclSpec spec = ParseDeclSpecs(_parser);
    if (spec.isStatic || spec.isExtern)
    {
      ParseReport(_parser, spec.offset, DiagIdInvalidTypeSpecifiers);
    }
    (void)ParseRejectDeclaratorForms(_parser);
    (void)ParseExpect(_parser, LexKindPunctRParen);
    if (ParseIs(_parser, LexKindPunctLBrace) && !_parser->syntaxError)
    {
      ParseReport(_parser, _parser->tok.offset, DiagIdNotSupported, "compound literals");
      _parser->syntaxError = true;
    }
    AstExpr* cast = ParseNewExpr(_parser, AstExprKindCast, offset);
    cast->toType = spec.type;
    cast->lhs = _parser->syntaxError ? ParseNewConst(_parser, offset, 0, TypeKindInt) : ParseCast(_parser);
    return cast;
  }
  return ParseUnary(_parser);
}

static int ParseBinaryPrecedence(LexKind _kind, AstOp* _op)
{
  int precedence = 0;
  AstOp op = AstOpNone;
  switch (_kind)
  {
  case LexKindPunctStar:
    op = AstOpMul;
    precedence = 10;
    break;
  case LexKindPunctSlash:
    op = AstOpDiv;
    precedence = 10;
    break;
  case LexKindPunctPercent:
    op = AstOpMod;
    precedence = 10;
    break;
  case LexKindPunctPlus:
    op = AstOpAdd;
    precedence = 9;
    break;
  case LexKindPunctMinus:
    op = AstOpSub;
    precedence = 9;
    break;
  case LexKindPunctShl:
    op = AstOpShl;
    precedence = 8;
    break;
  case LexKindPunctShr:
    op = AstOpShr;
    precedence = 8;
    break;
  case LexKindPunctLt:
    op = AstOpLt;
    precedence = 7;
    break;
  case LexKindPunctGt:
    op = AstOpGt;
    precedence = 7;
    break;
  case LexKindPunctLe:
    op = AstOpLe;
    precedence = 7;
    break;
  case LexKindPunctGe:
    op = AstOpGe;
    precedence = 7;
    break;
  case LexKindPunctEqEq:
    op = AstOpEq;
    precedence = 6;
    break;
  case LexKindPunctNe:
    op = AstOpNe;
    precedence = 6;
    break;
  case LexKindPunctAmp:
    op = AstOpBitAnd;
    precedence = 5;
    break;
  case LexKindPunctCaret:
    op = AstOpBitXor;
    precedence = 4;
    break;
  case LexKindPunctPipe:
    op = AstOpBitOr;
    precedence = 3;
    break;
  case LexKindPunctAndAnd:
    op = AstOpLogAnd;
    precedence = 2;
    break;
  case LexKindPunctOrOr:
    op = AstOpLogOr;
    precedence = 1;
    break;
  default:
    break;
  }
  *_op = op;
  return precedence;
}

static AstExpr* ParseBinary(Parser* _parser, int _minPrecedence)
{
  AstExpr* left = ParseCast(_parser);
  while (!_parser->syntaxError)
  {
    AstOp op = AstOpNone;
    int precedence = ParseBinaryPrecedence((LexKind)_parser->tok.kind, &op);
    if (precedence == 0 || precedence < _minPrecedence)
    {
      break;
    }
    AstExpr* binary = ParseNewExpr(_parser, AstExprKindBinary, _parser->tok.offset);
    ParseAdvance(_parser);
    binary->op = (u8)op;
    binary->lhs = left;
    binary->rhs = ParseBinary(_parser, precedence + 1);
    left = binary;
  }
  return left;
}

static AstExpr* ParseConditional(Parser* _parser)
{
  AstExpr* condition = ParseBinary(_parser, 1);
  if (_parser->syntaxError || !ParseIs(_parser, LexKindPunctQuestion))
  {
    return condition;
  }
  AstExpr* expr = ParseNewExpr(_parser, AstExprKindCond, _parser->tok.offset);
  ParseAdvance(_parser);
  expr->lhs = condition;
  expr->rhs = ParseExpression(_parser);
  (void)ParseExpect(_parser, LexKindPunctColon);
  expr->third = _parser->syntaxError ? ParseNewConst(_parser, expr->offset, 0, TypeKindInt) : ParseConditional(_parser);
  return expr;
}

static AstOp ParseAssignmentOp(LexKind _kind, bool* _isAssignment)
{
  AstOp op = AstOpNone;
  bool isAssignment = true;
  switch (_kind)
  {
  case LexKindPunctAssign:
    break;
  case LexKindPunctMulAssign:
    op = AstOpMul;
    break;
  case LexKindPunctDivAssign:
    op = AstOpDiv;
    break;
  case LexKindPunctModAssign:
    op = AstOpMod;
    break;
  case LexKindPunctAddAssign:
    op = AstOpAdd;
    break;
  case LexKindPunctSubAssign:
    op = AstOpSub;
    break;
  case LexKindPunctShlAssign:
    op = AstOpShl;
    break;
  case LexKindPunctShrAssign:
    op = AstOpShr;
    break;
  case LexKindPunctAndAssign:
    op = AstOpBitAnd;
    break;
  case LexKindPunctXorAssign:
    op = AstOpBitXor;
    break;
  case LexKindPunctOrAssign:
    op = AstOpBitOr;
    break;
  default:
    isAssignment = false;
    break;
  }
  *_isAssignment = isAssignment;
  return op;
}

static AstExpr* ParseAssignment(Parser* _parser)
{
  AstExpr* left = ParseConditional(_parser);
  bool isAssignment = false;
  AstOp op = ParseAssignmentOp((LexKind)_parser->tok.kind, &isAssignment);
  if (_parser->syntaxError || !isAssignment)
  {
    return left;
  }
  AstExpr* expr = ParseNewExpr(_parser, AstExprKindAssign, _parser->tok.offset);
  ParseAdvance(_parser);
  expr->op = (u8)op;
  expr->lhs = left;
  expr->rhs = ParseAssignment(_parser);
  return expr;
}

static AstExpr* ParseExpression(Parser* _parser)
{
  AstExpr* left = ParseAssignment(_parser);
  while (!_parser->syntaxError && ParseIs(_parser, LexKindPunctComma))
  {
    AstExpr* comma = ParseNewExpr(_parser, AstExprKindComma, _parser->tok.offset);
    ParseAdvance(_parser);
    comma->lhs = left;
    comma->rhs = ParseAssignment(_parser);
    left = comma;
  }
  return left;
}

/* ---- Statements ---- */

static AstStmt* ParseNewStmt(Parser* _parser, AstStmtKind _kind, u32 _offset)
{
  AstStmt* stmt = ARENA_NEW(_parser->arena, AstStmt);
  stmt->kind = (u8)_kind;
  stmt->offset = _offset;
  return stmt;
}

static AstStmt* ParseLocalDeclaration(Parser* _parser)
{
  AstStmt* stmt = ParseNewStmt(_parser, AstStmtKindDecl, _parser->tok.offset);
  DeclSpec spec = ParseDeclSpecs(_parser);
  if (spec.isStatic)
  {
    ParseReport(_parser, spec.offset, DiagIdNotSupported, "static local variables");
  }
  if (spec.isExtern)
  {
    ParseReport(_parser, spec.offset, DiagIdNotSupported, "block-scope extern declarations");
  }
  if (ParseAccept(_parser, LexKindPunctSemi))
  {
    stmt->kind = (u8)AstStmtKindEmpty; /* `int;` declares nothing */
    return stmt;
  }
  AstDecl* last = nullptr;
  while (!_parser->syntaxError)
  {
    AstDecl* decl = ParseDeclarator(_parser, &spec, false);
    if (_parser->syntaxError)
    {
      break;
    }
    if (decl->kind == (u8)AstDeclKindFunc)
    {
      ParseReport(_parser, decl->offset, DiagIdNotSupported, "block-scope function declarations");
      _parser->syntaxError = true;
      break;
    }
    if (ParseAccept(_parser, LexKindPunctAssign))
    {
      if (ParseAccept(_parser, LexKindPunctLBrace))
      {
        /* A scalar's braced initializer: `{}` is zero, `{e}` and `{e,}` are e. */
        decl->init =
          ParseIs(_parser, LexKindPunctRBrace) ? ParseNewConst(_parser, _parser->tok.offset, 0, TypeKindInt) : ParseAssignment(_parser);
        (void)ParseAccept(_parser, LexKindPunctComma);
        (void)ParseExpect(_parser, LexKindPunctRBrace);
      }
      else
      {
        decl->init = ParseAssignment(_parser);
      }
    }
    if (last == nullptr)
    {
      stmt->decl = decl;
    }
    else
    {
      last->next = decl;
    }
    last = decl;
    if (!ParseAccept(_parser, LexKindPunctComma))
    {
      break;
    }
  }
  (void)ParseExpect(_parser, LexKindPunctSemi);
  return stmt;
}

static AstStmt* ParseCompound(Parser* _parser)
{
  AstStmt* stmt = ParseNewStmt(_parser, AstStmtKindCompound, _parser->tok.offset);
  (void)ParseExpect(_parser, LexKindPunctLBrace);
  AstStmt* last = nullptr;
  while (!ParseIs(_parser, LexKindPunctRBrace) && !ParseIs(_parser, LexKindEof))
  {
    AstStmt* child = ParseStatement(_parser);
    if (_parser->syntaxError)
    {
      ParseSync(_parser);
    }
    if (last == nullptr)
    {
      stmt->body = child;
    }
    else
    {
      last->next = child;
    }
    last = child;
  }
  (void)ParseExpect(_parser, LexKindPunctRBrace);
  return stmt;
}

/* `( expression )`, the condition of if, while, do and switch. */
static AstExpr* ParseParenthesized(Parser* _parser)
{
  (void)ParseExpect(_parser, LexKindPunctLParen);
  AstExpr* expr = ParseExpression(_parser);
  (void)ParseExpect(_parser, LexKindPunctRParen);
  return expr;
}

/* The statement after a label. C23 also allows a declaration there, and a label at the end of a block
 * (§6.8.2), which labels nothing. */
static AstStmt* ParseLabeled(Parser* _parser)
{
  if (ParseIs(_parser, LexKindPunctRBrace))
  {
    return ParseNewStmt(_parser, AstStmtKindEmpty, _parser->tok.offset);
  }
  return ParseStatement(_parser);
}

static AstStmt* ParseFor(Parser* _parser, u32 _offset)
{
  AstStmt* stmt = ParseNewStmt(_parser, AstStmtKindFor, _offset);
  ParseAdvance(_parser);
  (void)ParseExpect(_parser, LexKindPunctLParen);
  if (ParseIsDeclSpec((LexKind)_parser->tok.kind))
  {
    stmt->init = ParseLocalDeclaration(_parser); /* consumes the first ';' */
  }
  else if (!ParseAccept(_parser, LexKindPunctSemi))
  {
    stmt->init = ParseNewStmt(_parser, AstStmtKindExpr, _parser->tok.offset);
    stmt->init->expr = ParseExpression(_parser);
    (void)ParseExpect(_parser, LexKindPunctSemi);
  }
  if (!ParseIs(_parser, LexKindPunctSemi))
  {
    stmt->expr = ParseExpression(_parser);
  }
  (void)ParseExpect(_parser, LexKindPunctSemi);
  if (!ParseIs(_parser, LexKindPunctRParen))
  {
    stmt->step = ParseExpression(_parser);
  }
  (void)ParseExpect(_parser, LexKindPunctRParen);
  stmt->body = ParseStatement(_parser);
  return stmt;
}

/* if, while, do, switch, case, default, goto, break and continue (Design/03 §3). */
static AstStmt* ParseControl(Parser* _parser, LexKind _kind, u32 _offset)
{
  AstStmt* stmt = nullptr;
  switch (_kind)
  {
  case LexKindKwIf:
    stmt = ParseNewStmt(_parser, AstStmtKindIf, _offset);
    ParseAdvance(_parser);
    stmt->expr = ParseParenthesized(_parser);
    stmt->body = ParseStatement(_parser);
    if (ParseAccept(_parser, LexKindKwElse))
    {
      stmt->elseStmt = ParseStatement(_parser);
    }
    break;
  case LexKindKwWhile:
    stmt = ParseNewStmt(_parser, AstStmtKindWhile, _offset);
    ParseAdvance(_parser);
    stmt->expr = ParseParenthesized(_parser);
    stmt->body = ParseStatement(_parser);
    break;
  case LexKindKwDo:
    stmt = ParseNewStmt(_parser, AstStmtKindDo, _offset);
    ParseAdvance(_parser);
    stmt->body = ParseStatement(_parser);
    (void)ParseExpect(_parser, LexKindKwWhile);
    stmt->expr = ParseParenthesized(_parser);
    (void)ParseExpect(_parser, LexKindPunctSemi);
    break;
  case LexKindKwFor:
    stmt = ParseFor(_parser, _offset);
    break;
  case LexKindKwSwitch:
    stmt = ParseNewStmt(_parser, AstStmtKindSwitch, _offset);
    ParseAdvance(_parser);
    stmt->expr = ParseParenthesized(_parser);
    stmt->body = ParseStatement(_parser);
    break;
  case LexKindKwCase:
    stmt = ParseNewStmt(_parser, AstStmtKindCase, _offset);
    ParseAdvance(_parser);
    stmt->expr = ParseConditional(_parser);
    (void)ParseExpect(_parser, LexKindPunctColon);
    stmt->body = ParseLabeled(_parser);
    break;
  case LexKindKwDefault:
    stmt = ParseNewStmt(_parser, AstStmtKindDefault, _offset);
    ParseAdvance(_parser);
    (void)ParseExpect(_parser, LexKindPunctColon);
    stmt->body = ParseLabeled(_parser);
    break;
  case LexKindKwGoto:
    stmt = ParseNewStmt(_parser, AstStmtKindGoto, _offset);
    ParseAdvance(_parser);
    if (ParseIs(_parser, LexKindIdent))
    {
      stmt->label = _parser->tok.text;
      ParseAdvance(_parser);
    }
    else
    {
      ParseSyntaxError(_parser, DiagIdExpectedIdentifier, nullptr);
    }
    (void)ParseExpect(_parser, LexKindPunctSemi);
    break;
  default:
    stmt = ParseNewStmt(_parser, _kind == LexKindKwBreak ? AstStmtKindBreak : AstStmtKindContinue, _offset);
    ParseAdvance(_parser);
    (void)ParseExpect(_parser, LexKindPunctSemi);
    break;
  }
  return stmt;
}

static AstStmt* ParseStatement(Parser* _parser)
{
  u32 offset = _parser->tok.offset;
  LexKind kind = (LexKind)_parser->tok.kind;
  switch (kind)
  {
  case LexKindPunctLBrace:
    return ParseCompound(_parser);
  case LexKindPunctSemi:
    ParseAdvance(_parser);
    return ParseNewStmt(_parser, AstStmtKindEmpty, offset);
  case LexKindKwReturn:
  {
    AstStmt* stmt = ParseNewStmt(_parser, AstStmtKindReturn, offset);
    ParseAdvance(_parser);
    if (!ParseIs(_parser, LexKindPunctSemi))
    {
      stmt->expr = ParseExpression(_parser);
    }
    (void)ParseExpect(_parser, LexKindPunctSemi);
    return stmt;
  }
  case LexKindKwIf:
  case LexKindKwWhile:
  case LexKindKwFor:
  case LexKindKwDo:
  case LexKindKwSwitch:
  case LexKindKwCase:
  case LexKindKwDefault:
  case LexKindKwGoto:
  case LexKindKwBreak:
  case LexKindKwContinue:
    return ParseControl(_parser, kind, offset);
  case LexKindKwElse:
    ParseSyntaxError(_parser, DiagIdExpectedExpression, nullptr);
    return ParseNewStmt(_parser, AstStmtKindEmpty, offset);
  case LexKindKwStaticAssert:
  case LexKindKwUStaticAssert:
    ParseReport(_parser, offset, DiagIdKeywordNotSupported, LexKindSpelling(kind));
    _parser->syntaxError = true;
    return ParseNewStmt(_parser, AstStmtKindEmpty, offset);
  default:
    break;
  }
  if (kind == LexKindIdent && ParsePeek(_parser)->kind == (u16)LexKindPunctColon)
  {
    AstStmt* stmt = ParseNewStmt(_parser, AstStmtKindLabel, offset);
    stmt->label = _parser->tok.text;
    ParseAdvance(_parser);
    ParseAdvance(_parser);
    stmt->body = ParseLabeled(_parser);
    return stmt;
  }
  if (ParseIsDeclSpec(kind))
  {
    return ParseLocalDeclaration(_parser);
  }
  AstStmt* stmt = ParseNewStmt(_parser, AstStmtKindExpr, offset);
  stmt->expr = ParseExpression(_parser);
  (void)ParseExpect(_parser, LexKindPunctSemi);
  return stmt;
}

/* ---- External declarations ---- */

/* Parses one external declaration and appends its declarators to the list ending at `*_last`. */
static void ParseExternal(Parser* _parser, AstUnit* _unit, AstDecl** _last)
{
  if (ParseIs(_parser, LexKindKwStaticAssert) || ParseIs(_parser, LexKindKwUStaticAssert))
  {
    ParseReport(_parser, _parser->tok.offset, DiagIdKeywordNotSupported, LexKindSpelling((LexKind)_parser->tok.kind));
    _parser->syntaxError = true;
    return;
  }
  if (!ParseIsDeclSpec((LexKind)_parser->tok.kind))
  {
    ParseSyntaxError(_parser, DiagIdExpectedDeclaration, nullptr);
    if (ParseIs(_parser, LexKindPunctRBrace))
    {
      ParseAdvance(_parser); /* a stray `}` would stop the resynchronization without progress */
    }
    return;
  }
  DeclSpec spec = ParseDeclSpecs(_parser);
  if (ParseAccept(_parser, LexKindPunctSemi))
  {
    return;
  }
  bool first = true;
  while (!_parser->syntaxError)
  {
    AstDecl* decl = ParseDeclarator(_parser, &spec, false);
    if (_parser->syntaxError)
    {
      return;
    }
    if (decl->kind == (u8)AstDeclKindFunc && first && ParseIs(_parser, LexKindPunctLBrace))
    {
      decl->isDefinition = 1;
      decl->body = ParseCompound(_parser);
    }
    else if (decl->kind != (u8)AstDeclKindFunc)
    {
      ParseReport(_parser, decl->offset, DiagIdNotSupported, "variables at file scope");
      if (ParseAccept(_parser, LexKindPunctAssign))
      {
        (void)ParseAssignment(_parser);
      }
      decl = nullptr;
    }
    if (decl != nullptr)
    {
      if (*_last == nullptr)
      {
        _unit->decls = decl;
      }
      else
      {
        (*_last)->next = decl;
      }
      *_last = decl;
      if (decl->isDefinition)
      {
        return;
      }
    }
    first = false;
    if (!ParseAccept(_parser, LexKindPunctComma))
    {
      break;
    }
  }
  (void)ParseExpect(_parser, LexKindPunctSemi);
}

void ParseUnit(const Source* _source, Arena* _arena, Diag* _diag, LexLanguage _language, AstUnit* _unit)
{
  Parser parser;
  memset(&parser, 0, sizeof parser);
  parser.source = _source;
  parser.arena = _arena;
  parser.diag = _diag;
  LexInit(&parser.lexer, _source, _arena, _diag, _language);
  ParseAdvance(&parser);
  memset(_unit, 0, sizeof *_unit);
  AstDecl* last = nullptr;
  while (!ParseIs(&parser, LexKindEof))
  {
    ParseExternal(&parser, _unit, &last);
    if (parser.syntaxError)
    {
      ParseSync(&parser);
    }
  }
}
