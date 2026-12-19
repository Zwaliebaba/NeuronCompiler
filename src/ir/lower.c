/* lower.c */
#include "lower.h"

#include <string.h>

typedef struct Lowerer
{
  NirFunc* func;
  Arena* arena;    /* the function arena */
  u32* slotValues; /* the current NIR value of each variable, by slot; NIR_NONE before assignment */
  bool returned;   /* a return was lowered: the rest of the straight-line body is unreachable */
} Lowerer;

static NirType LowerType(const Type* _type)
{
  NirType type = NirTypeVoid;
  if (_type->kind != (u8)TypeKindVoid)
  {
    NC_ASSERT(TypeIsInteger(_type));
    type = TypeBitWidth(_type) == 64u ? NirTypeI64 : NirTypeI32;
  }
  return type;
}

static u32 LowerConst(Lowerer* _lowerer, NirType _type, u64 _value)
{
  return NirAdd(_lowerer->func, NirOpConst, _type, NIR_NONE, NIR_NONE, NIR_NONE, _value);
}

/* ---- Constant folding, with the target's semantics where C leaves the result undefined, so that
 * a folded expression and the instruction it replaces agree (Design/05 §2) ---- */

static bool LowerConstOf(const Lowerer* _lowerer, u32 _value, u64* _constant)
{
  const NirValue* value = NirGet(_lowerer->func, _value);
  if (value->op != (u8)NirOpConst)
  {
    return false;
  }
  *_constant = value->imm;
  return true;
}

static u64 LowerMask(NirType _type)
{
  return _type == NirTypeI64 ? ~(u64)0 : (u64)0xFFFFFFFF;
}

/* Sign-extends the low `_bitWidth` bits of `_value` to 64 bits. */
static i64 LowerSignExtend(u64 _value, u32 _bitWidth)
{
  u64 sign = (u64)1 << (_bitWidth - 1u);
  u64 low = _bitWidth == 64u ? _value : _value & ((sign << 1) - 1u);
  return (i64)((low ^ sign) - sign);
}

static u32 LowerUnaryOp(Lowerer* _lowerer, NirOp _op, NirType _type, u32 _operand, u64 _imm)
{
  u64 a = 0;
  if (LowerConstOf(_lowerer, _operand, &a))
  {
    u64 folded = 0;
    bool foldable = true;
    switch (_op)
    {
    case NirOpNeg:
      folded = (u64)0 - a;
      break;
    case NirOpNot:
      folded = ~a;
      break;
    case NirOpSExt:
      folded = (u64)LowerSignExtend(a, (u32)_imm);
      break;
    case NirOpZExt:
      folded = _imm == 64u ? a : a & (((u64)1 << _imm) - 1u);
      break;
    case NirOpTrunc:
      folded = a;
      break;
    default:
      foldable = false;
      break;
    }
    if (foldable)
    {
      return LowerConst(_lowerer, _type, folded & LowerMask(_type));
    }
  }
  return NirAdd(_lowerer->func, _op, _type, _operand, NIR_NONE, NIR_NONE, _imm);
}

/* Folds a binary operation on two constants as AArch64 computes it: division by zero is zero, the
 * most negative value divided by -1 is itself, and shift counts are taken modulo the width. */
static bool LowerFoldBinary(NirOp _op, NirType _type, u64 _a, u64 _b, u64* _result)
{
  u32 bitWidth = NirTypeBitWidth(_type);
  u64 mask = LowerMask(_type);
  i64 sa = LowerSignExtend(_a, bitWidth);
  i64 sb = LowerSignExtend(_b, bitWidth);
  u64 ua = _a & mask;
  u64 ub = _b & mask;
  u32 shift = (u32)(ub & (bitWidth - 1u));
  i64 minimum = bitWidth == 64u ? INT64_MIN : (i64)INT32_MIN;
  bool overflowingDivision = sb == -1 && sa == minimum;
  u64 result = 0;
  bool folded = true;
  switch (_op)
  {
  case NirOpAdd:
    result = ua + ub;
    break;
  case NirOpSub:
    result = ua - ub;
    break;
  case NirOpMul:
    result = ua * ub;
    break;
  case NirOpUDiv:
    result = ub == 0 ? 0 : ua / ub;
    break;
  case NirOpURem:
    result = ub == 0 ? ua : ua % ub;
    break;
  case NirOpSDiv:
    result = sb == 0 ? 0 : (overflowingDivision ? (u64)sa : (u64)(sa / sb));
    break;
  case NirOpSRem:
    result = sb == 0 ? (u64)sa : (overflowingDivision ? 0 : (u64)(sa % sb));
    break;
  case NirOpAnd:
    result = ua & ub;
    break;
  case NirOpOr:
    result = ua | ub;
    break;
  case NirOpXor:
    result = ua ^ ub;
    break;
  case NirOpShl:
    result = ua << shift;
    break;
  case NirOpLShr:
    result = ua >> shift;
    break;
  case NirOpAShr:
    /* An arithmetic shift written without shifting a negative value (C23 §6.5.8). */
    result = sa < 0 ? ~(~(u64)sa >> shift) : ua >> shift;
    break;
  default:
    folded = false;
    break;
  }
  *_result = result & mask;
  return folded;
}

static u32 LowerBinaryOp(Lowerer* _lowerer, NirOp _op, NirType _type, u32 _a, u32 _b)
{
  u64 a = 0;
  u64 b = 0;
  u64 folded = 0;
  if (LowerConstOf(_lowerer, _a, &a) && LowerConstOf(_lowerer, _b, &b) && LowerFoldBinary(_op, _type, a, b, &folded))
  {
    return LowerConst(_lowerer, _type, folded);
  }
  return NirAdd(_lowerer->func, _op, _type, _a, _b, NIR_NONE, 0);
}

static u32 LowerCmp(Lowerer* _lowerer, NirCond _cond, u32 _a, u32 _b)
{
  u64 a = 0;
  u64 b = 0;
  if (LowerConstOf(_lowerer, _a, &a) && LowerConstOf(_lowerer, _b, &b))
  {
    u32 bitWidth = NirTypeBitWidth((NirType)NirGet(_lowerer->func, _a)->type);
    i64 sa = LowerSignExtend(a, bitWidth);
    i64 sb = LowerSignExtend(b, bitWidth);
    bool result = false;
    switch (_cond)
    {
    case NirCondEq:
      result = a == b;
      break;
    case NirCondNe:
      result = a != b;
      break;
    case NirCondSlt:
      result = sa < sb;
      break;
    case NirCondSle:
      result = sa <= sb;
      break;
    case NirCondSgt:
      result = sa > sb;
      break;
    case NirCondSge:
      result = sa >= sb;
      break;
    case NirCondUlt:
      result = a < b;
      break;
    case NirCondUle:
      result = a <= b;
      break;
    case NirCondUgt:
      result = a > b;
      break;
    default:
      result = a >= b; /* NirCondUge */
      break;
    }
    return LowerConst(_lowerer, NirTypeI32, result ? 1u : 0u);
  }
  u32 value = NirAdd(_lowerer->func, NirOpCmp, NirTypeI32, _a, _b, NIR_NONE, 0);
  _lowerer->func->values.items[value].cond = (u8)_cond;
  return value;
}

static u32 LowerSelect(Lowerer* _lowerer, NirType _type, u32 _condition, u32 _whenTrue, u32 _whenFalse)
{
  u64 condition = 0;
  if (LowerConstOf(_lowerer, _condition, &condition))
  {
    return condition != 0 ? _whenTrue : _whenFalse;
  }
  return NirAdd(_lowerer->func, NirOpSelect, _type, _condition, _whenTrue, _whenFalse, 0);
}

/* 1 if the value is nonzero, else 0, as an I32. A canonical value is zero exactly when the C value is. */
static u32 LowerTruth(Lowerer* _lowerer, u32 _value, const Type* _type)
{
  if (_type->kind == (u8)TypeKindBool)
  {
    return _value;
  }
  NirType type = LowerType(_type);
  return LowerCmp(_lowerer, NirCondNe, _value, LowerConst(_lowerer, type, 0));
}

/* Re-establishes the canonical form of a value of width `_bitWidth` held in an I32 (Design/05 §1). */
static u32 LowerExtend(Lowerer* _lowerer, u32 _value, u32 _bitWidth, bool _isSigned)
{
  return LowerUnaryOp(_lowerer, _isSigned ? NirOpSExt : NirOpZExt, NirTypeI32, _value, _bitWidth);
}

/* Converts a canonical value of type `_from` to type `_to` (C23 §6.3.1). */
static u32 LowerConvert(Lowerer* _lowerer, u32 _value, const Type* _from, const Type* _to)
{
  if (_to->kind == (u8)TypeKindVoid)
  {
    return NIR_NONE;
  }
  if (_from->kind == _to->kind)
  {
    return _value;
  }
  if (_to->kind == (u8)TypeKindBool)
  {
    return LowerTruth(_lowerer, _value, _from);
  }
  u32 fromBits = TypeBitWidth(_from);
  u32 toBits = TypeBitWidth(_to);
  bool fromSigned = TypeIsSigned(_from);
  bool toSigned = TypeIsSigned(_to);
  if (fromBits == 64u && toBits == 64u)
  {
    return _value;
  }
  if (fromBits == 64u)
  {
    u32 truncated = LowerUnaryOp(_lowerer, NirOpTrunc, NirTypeI32, _value, 0);
    return toBits < 32u ? LowerExtend(_lowerer, truncated, toBits, toSigned) : truncated;
  }
  if (toBits == 64u)
  {
    /* The I32 is canonical for the source type, so extending it by the source's signedness is exact. */
    return LowerUnaryOp(_lowerer, fromSigned ? NirOpSExt : NirOpZExt, NirTypeI64, _value, 32);
  }
  if (toBits == 32u)
  {
    return _value;
  }
  bool alreadyCanonical = (fromBits < toBits && (!fromSigned || toSigned)) || (fromBits == toBits && fromSigned == toSigned);
  return alreadyCanonical ? _value : LowerExtend(_lowerer, _value, toBits, toSigned);
}

static u32 LowerExpr(Lowerer* _lowerer, const AstExpr* _expr);

static u32 LowerTo(Lowerer* _lowerer, const AstExpr* _expr, const Type* _type)
{
  return LowerConvert(_lowerer, LowerExpr(_lowerer, _expr), _expr->type, _type);
}

/* Converts a shift count to the NIR type of the shifted value; only its low bits matter on ARM64. */
static u32 LowerShiftCount(Lowerer* _lowerer, u32 _count, const Type* _countType, NirType _type)
{
  NirType countType = LowerType(_countType);
  if (countType == _type)
  {
    return _count;
  }
  if (countType == NirTypeI64)
  {
    return LowerUnaryOp(_lowerer, NirOpTrunc, NirTypeI32, _count, 0);
  }
  return LowerUnaryOp(_lowerer, NirOpZExt, NirTypeI64, _count, 32);
}

/* The arithmetic, bitwise and shift operators, with both operands already converted. */
static u32 LowerArithmetic(Lowerer* _lowerer, AstOp _op, const Type* _opType, u32 _a, u32 _b)
{
  NirType type = LowerType(_opType);
  bool isSigned = TypeIsSigned(_opType);
  NirOp op = NirOpAdd;
  switch (_op)
  {
  case AstOpAdd:
    op = NirOpAdd;
    break;
  case AstOpSub:
    op = NirOpSub;
    break;
  case AstOpMul:
    op = NirOpMul;
    break;
  case AstOpDiv:
    op = isSigned ? NirOpSDiv : NirOpUDiv;
    break;
  case AstOpMod:
    op = isSigned ? NirOpSRem : NirOpURem;
    break;
  case AstOpShl:
    op = NirOpShl;
    break;
  case AstOpShr:
    op = isSigned ? NirOpAShr : NirOpLShr;
    break;
  case AstOpBitAnd:
    op = NirOpAnd;
    break;
  case AstOpBitXor:
    op = NirOpXor;
    break;
  case AstOpBitOr:
    op = NirOpOr;
    break;
  default:
    NC_ASSERT(false);
    break;
  }
  return LowerBinaryOp(_lowerer, op, type, _a, _b);
}

static NirCond LowerCond(AstOp _op, bool _isSigned)
{
  NirCond cond = NirCondEq;
  switch (_op)
  {
  case AstOpEq:
    cond = NirCondEq;
    break;
  case AstOpNe:
    cond = NirCondNe;
    break;
  case AstOpLt:
    cond = _isSigned ? NirCondSlt : NirCondUlt;
    break;
  case AstOpLe:
    cond = _isSigned ? NirCondSle : NirCondUle;
    break;
  case AstOpGt:
    cond = _isSigned ? NirCondSgt : NirCondUgt;
    break;
  case AstOpGe:
    cond = _isSigned ? NirCondSge : NirCondUge;
    break;
  default:
    NC_ASSERT(false);
    break;
  }
  return cond;
}

static bool LowerIsShift(AstOp _op)
{
  return _op == AstOpShl || _op == AstOpShr;
}

static u32 LowerBinary(Lowerer* _lowerer, const AstExpr* _expr)
{
  AstOp op = (AstOp)_expr->op;
  if (op == AstOpLogAnd || op == AstOpLogOr)
  {
    /* Branchless: sema has checked that the right operand has no side effects (Design/05 §2). */
    u32 left = LowerTruth(_lowerer, LowerExpr(_lowerer, _expr->lhs), _expr->lhs->type);
    u32 right = LowerTruth(_lowerer, LowerExpr(_lowerer, _expr->rhs), _expr->rhs->type);
    return LowerBinaryOp(_lowerer, op == AstOpLogAnd ? NirOpAnd : NirOpOr, NirTypeI32, left, right);
  }
  if (op >= AstOpLt && op <= AstOpNe)
  {
    u32 left = LowerTo(_lowerer, _expr->lhs, _expr->opType);
    u32 right = LowerTo(_lowerer, _expr->rhs, _expr->opType);
    return LowerCmp(_lowerer, LowerCond(op, TypeIsSigned(_expr->opType)), left, right);
  }
  u32 left = LowerTo(_lowerer, _expr->lhs, _expr->opType);
  u32 right = 0;
  if (LowerIsShift(op))
  {
    const Type* countType = TypePromote(_expr->rhs->type);
    u32 count = LowerTo(_lowerer, _expr->rhs, countType);
    right = LowerShiftCount(_lowerer, count, countType, LowerType(_expr->opType));
  }
  else
  {
    right = LowerTo(_lowerer, _expr->rhs, _expr->opType);
  }
  return LowerArithmetic(_lowerer, op, _expr->opType, left, right);
}

static u32 LowerRead(Lowerer* _lowerer, const AstExpr* _name)
{
  NC_ASSERT(_name->kind == (u8)AstExprKindName && _name->decl != nullptr);
  u32 value = _lowerer->slotValues[_name->decl->slot];
  if (value == NIR_NONE)
  {
    /* Reading an uninitialized variable is undefined; zero keeps the output deterministic. */
    value = LowerConst(_lowerer, LowerType(_name->type), 0);
  }
  return value;
}

static void LowerWrite(Lowerer* _lowerer, const AstExpr* _name, u32 _value)
{
  NC_ASSERT(_name->kind == (u8)AstExprKindName && _name->decl != nullptr);
  _lowerer->slotValues[_name->decl->slot] = _value;
}

static u32 LowerAssign(Lowerer* _lowerer, const AstExpr* _expr)
{
  const AstExpr* target = _expr->lhs;
  AstOp op = (AstOp)_expr->op;
  u32 result = 0;
  if (op == AstOpNone)
  {
    result = LowerTo(_lowerer, _expr->rhs, target->type);
  }
  else
  {
    u32 right = 0;
    if (LowerIsShift(op))
    {
      const Type* countType = TypePromote(_expr->rhs->type);
      u32 count = LowerTo(_lowerer, _expr->rhs, countType);
      right = LowerShiftCount(_lowerer, count, countType, LowerType(_expr->opType));
    }
    else
    {
      right = LowerTo(_lowerer, _expr->rhs, _expr->opType);
    }
    u32 left = LowerConvert(_lowerer, LowerRead(_lowerer, target), target->type, _expr->opType);
    u32 combined = LowerArithmetic(_lowerer, op, _expr->opType, left, right);
    result = LowerConvert(_lowerer, combined, _expr->opType, target->type);
  }
  LowerWrite(_lowerer, target, result);
  return result;
}

static u32 LowerIncDec(Lowerer* _lowerer, const AstExpr* _expr)
{
  const AstExpr* target = _expr->lhs;
  AstOp op = (AstOp)_expr->op;
  bool isIncrement = op == AstOpPreInc || op == AstOpPostInc;
  u32 old = LowerRead(_lowerer, target);
  u32 left = LowerConvert(_lowerer, old, target->type, _expr->opType);
  u32 one = LowerConst(_lowerer, LowerType(_expr->opType), 1);
  u32 combined = LowerArithmetic(_lowerer, isIncrement ? AstOpAdd : AstOpSub, _expr->opType, left, one);
  u32 updated = LowerConvert(_lowerer, combined, _expr->opType, target->type);
  LowerWrite(_lowerer, target, updated);
  return op == AstOpPreInc || op == AstOpPreDec ? updated : old;
}

/* Arguments are evaluated left to right and converted as if by assignment to the parameter types. The
 * ABI leaves the bits above a narrow result unspecified, so it is re-extended here, as a narrow
 * parameter is on entry (Design/06 §3). */
static u32 LowerCall(Lowerer* _lowerer, const AstExpr* _expr)
{
  const Type* funcType = _expr->decl->type;
  NC_ASSERT(funcType->paramCount == _expr->argCount);
  u32* args = ARENA_NEW_ARRAY(_lowerer->arena, u32, _expr->argCount + 1u);
  for (u32 i = 0; i < _expr->argCount; i++)
  {
    args[i] = LowerTo(_lowerer, _expr->args[i], funcType->paramTypes[i]);
  }
  const Type* returnType = funcType->returnType;
  u32 result = NirAddCall(_lowerer->func, LowerType(returnType), _expr->decl->name, args, _expr->argCount);
  if (returnType->kind == (u8)TypeKindVoid)
  {
    return NIR_NONE;
  }
  u32 bitWidth = TypeBitWidth(returnType);
  return bitWidth < 32u ? LowerExtend(_lowerer, result, bitWidth, TypeIsSigned(returnType)) : result;
}

static u32 LowerExpr(Lowerer* _lowerer, const AstExpr* _expr)
{
  u32 result = NIR_NONE;
  switch ((AstExprKind)_expr->kind)
  {
  case AstExprKindConst:
    result = LowerConst(_lowerer, LowerType(_expr->type), _expr->value);
    break;
  case AstExprKindName:
    result = LowerRead(_lowerer, _expr);
    break;
  case AstExprKindUnary:
  {
    AstOp op = (AstOp)_expr->op;
    if (op == AstOpLogNot)
    {
      u32 operand = LowerExpr(_lowerer, _expr->lhs);
      result = LowerCmp(_lowerer, NirCondEq, operand, LowerConst(_lowerer, LowerType(_expr->lhs->type), 0));
    }
    else
    {
      u32 operand = LowerTo(_lowerer, _expr->lhs, _expr->opType);
      NirType type = LowerType(_expr->opType);
      if (op == AstOpNeg)
      {
        result = LowerUnaryOp(_lowerer, NirOpNeg, type, operand, 0);
      }
      else if (op == AstOpBitNot)
      {
        result = LowerUnaryOp(_lowerer, NirOpNot, type, operand, 0);
      }
      else
      {
        result = operand; /* unary + is the promotion alone */
      }
    }
    break;
  }
  case AstExprKindBinary:
    result = LowerBinary(_lowerer, _expr);
    break;
  case AstExprKindAssign:
    result = LowerAssign(_lowerer, _expr);
    break;
  case AstExprKindIncDec:
    result = LowerIncDec(_lowerer, _expr);
    break;
  case AstExprKindCond:
  {
    /* Branchless: sema has checked that neither arm has side effects (Design/05 §2). */
    u32 condition = LowerExpr(_lowerer, _expr->lhs);
    if (_expr->type->kind == (u8)TypeKindVoid)
    {
      break;
    }
    u32 whenTrue = LowerTo(_lowerer, _expr->rhs, _expr->type);
    u32 whenFalse = LowerTo(_lowerer, _expr->third, _expr->type);
    result = LowerSelect(_lowerer, LowerType(_expr->type), condition, whenTrue, whenFalse);
    break;
  }
  case AstExprKindCast:
    result = LowerTo(_lowerer, _expr->lhs, _expr->toType);
    break;
  case AstExprKindComma:
    (void)LowerExpr(_lowerer, _expr->lhs);
    result = LowerExpr(_lowerer, _expr->rhs);
    break;
  case AstExprKindCall:
    result = LowerCall(_lowerer, _expr);
    break;
  default:
    NC_ASSERT(false);
    break;
  }
  return result;
}

static void LowerStmt(Lowerer* _lowerer, const AstStmt* _stmt, const Type* _returnType)
{
  if (_lowerer->returned)
  {
    return;
  }
  switch ((AstStmtKind)_stmt->kind)
  {
  case AstStmtKindCompound:
    for (const AstStmt* child = _stmt->body; child != nullptr; child = child->next)
    {
      LowerStmt(_lowerer, child, _returnType);
    }
    break;
  case AstStmtKindExpr:
    (void)LowerExpr(_lowerer, _stmt->expr);
    break;
  case AstStmtKindReturn:
  {
    u32 value = _stmt->expr == nullptr ? NIR_NONE : LowerTo(_lowerer, _stmt->expr, _returnType);
    (void)NirAdd(_lowerer->func, NirOpRet, NirTypeVoid, value, NIR_NONE, NIR_NONE, 0);
    _lowerer->returned = true;
    break;
  }
  case AstStmtKindDecl:
    for (const AstDecl* decl = _stmt->decl; decl != nullptr; decl = decl->next)
    {
      _lowerer->slotValues[decl->slot] = decl->init == nullptr ? NIR_NONE : LowerTo(_lowerer, decl->init, decl->type);
    }
    break;
  case AstStmtKindEmpty:
    break;
  default:
    NC_ASSERT(false);
    break;
  }
}

void LowerFunction(const AstDecl* _decl, Arena* _arena, NirFunc* _func)
{
  const Type* funcType = _decl->type;
  u32 paramCount = funcType->paramCount;
  u8* paramTypes = ARENA_NEW_ARRAY(_arena, u8, paramCount + 1u);
  for (u32 i = 0; i < paramCount; i++)
  {
    paramTypes[i] = (u8)LowerType(funcType->paramTypes[i]);
  }
  const Type* returnType = funcType->returnType;
  NirInit(_func, _decl->name, _decl->isStatic != 0, LowerType(returnType), paramTypes, paramCount);

  Lowerer lowerer;
  memset(&lowerer, 0, sizeof lowerer);
  lowerer.func = _func;
  lowerer.arena = _arena;
  lowerer.slotValues = ARENA_NEW_ARRAY(_arena, u32, _decl->slotCount + 1u);

  /* The ABI leaves the bits above a narrow argument unspecified, so re-extend it on entry (Design/06 §3). */
  u32 index = 0;
  for (const AstDecl* param = _decl->params; param != nullptr; param = param->next, index++)
  {
    const Type* type = funcType->paramTypes[index];
    u32 value = NirAdd(_func, NirOpParam, LowerType(type), NIR_NONE, NIR_NONE, NIR_NONE, index);
    u32 bitWidth = TypeBitWidth(type);
    if (bitWidth < 32u)
    {
      value = LowerExtend(&lowerer, value, bitWidth, TypeIsSigned(type));
    }
    lowerer.slotValues[param->slot] = value;
  }

  LowerStmt(&lowerer, _decl->body, returnType);
  if (!lowerer.returned)
  {
    /* Falling off the end: `main` returns 0 (C23 §5.1.2.3.4); any other function's value is unspecified. */
    u32 value = returnType->kind == (u8)TypeKindVoid ? NIR_NONE : LowerConst(&lowerer, LowerType(returnType), 0);
    (void)NirAdd(_func, NirOpRet, NirTypeVoid, value, NIR_NONE, NIR_NONE, 0);
  }
}
