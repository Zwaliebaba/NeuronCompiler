/* lower.c */
#include "lower.h"

#include <string.h>

/* SSA is built as the AST is walked, by Braun, Buchwald, Hack, Leissa, Mallon and Zwinkau, "Simple and
 * Efficient Construction of Static Single Assignment Form" (CC 2013): each block records the current value
 * of every variable it assigns, a read looks backwards through the predecessors, and a block whose
 * predecessors are not all known yet ("unsealed") gets a placeholder phi that is completed when it is
 * sealed (Design/05 §4). The return value is one more variable, read in the exit block. */
typedef struct LowerBlock
{
  u32* defs; /* the current value of each variable at the end of the block so far; NIR_NONE if unassigned */
  bool sealed;
} LowerBlock;

/* A placeholder phi, waiting for its block to be sealed. `block` is UINT32_MAX once it is complete. */
typedef struct LowerPending
{
  u32 block;
  u32 phi;
  u32 slot;
} LowerPending;

/* An enclosing loop or switch: where `break` and `continue` go, and a switch's case blocks. */
typedef struct LowerTarget
{
  const AstStmt* stmt;
  u32 breakBlock;
  u32 continueBlock; /* NIR_NONE for a switch */
  u32* caseBlocks;   /* Switch: the block of each case and default, by AstStmt.index */
} LowerTarget;

typedef VEC(LowerBlock) LowerBlockVec;
typedef VEC(LowerPending) LowerPendingVec;
typedef VEC(LowerTarget) LowerTargetVec;

typedef struct Lowerer
{
  NirFunc* func;
  Arena* arena;   /* the function arena */
  u32 slotCount;  /* the variables, then the return value */
  u32 returnSlot; /* slotCount - 1 */
  const Type* returnType;
  u32 exitBlock;
  u32* labelBlocks; /* by AstStmt.index */
  LowerBlockVec blocks;
  LowerPendingVec pending;
  LowerTargetVec targets;
  NirHandleVec aliases; /* the value that replaces each removed phi; NIR_NONE for the rest */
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

/* A constant placed in `_block`, wherever the lowering is. */
static u32 LowerConstIn(Lowerer* _lowerer, u32 _block, NirType _type, u64 _value)
{
  u32 saved = _lowerer->func->currentBlock;
  _lowerer->func->currentBlock = _block;
  u32 value = LowerConst(_lowerer, _type, _value);
  _lowerer->func->currentBlock = saved;
  return value;
}

/* ---- Blocks and SSA construction ---- */

static u32 LowerNewBlock(Lowerer* _lowerer)
{
  u32 block = NirAddBlock(_lowerer->func);
  NC_ASSERT(block == _lowerer->blocks.count);
  LowerBlock info;
  info.defs = ARENA_NEW_ARRAY(_lowerer->arena, u32, _lowerer->slotCount);
  info.sealed = false;
  VEC_PUSH(&_lowerer->blocks, info);
  return block;
}

static void LowerWriteSlot(Lowerer* _lowerer, u32 _slot, u32 _block, u32 _value)
{
  NC_ASSERT(_slot < _lowerer->slotCount && _value != NIR_NONE);
  _lowerer->blocks.items[_block].defs[_slot] = _value;
}

static u32 LowerReadSlot(Lowerer* _lowerer, u32 _slot, NirType _type, u32 _block);

/* Completes a phi with the variable's value at the end of each predecessor. */
static void LowerAddPhiArgs(Lowerer* _lowerer, u32 _slot, u32 _phi)
{
  NirFunc* func = _lowerer->func;
  u32 block = NirGet(func, _phi)->block;
  NirType type = (NirType)NirGet(func, _phi)->type;
  u32 predCount = func->blocks.items[block].preds.count;
  u32* args = ARENA_NEW_ARRAY(_lowerer->arena, u32, predCount + 1u);
  for (u32 i = 0; i < predCount; i++)
  {
    args[i] = LowerReadSlot(_lowerer, _slot, type, func->blocks.items[block].preds.items[i]);
  }
  NirSetPhiArgs(func, _phi, args, predCount);
}

static u32 LowerReadSlot(Lowerer* _lowerer, u32 _slot, NirType _type, u32 _block)
{
  u32 value = _lowerer->blocks.items[_block].defs[_slot];
  if (value != NIR_NONE)
  {
    return value;
  }
  const NirBlock* block = &_lowerer->func->blocks.items[_block];
  if (!_lowerer->blocks.items[_block].sealed)
  {
    value = NirAddPhi(_lowerer->func, _block, _type);
    LowerPending pending = {_block, value, _slot};
    VEC_PUSH(&_lowerer->pending, pending);
  }
  else if (block->preds.count == 1u)
  {
    value = LowerReadSlot(_lowerer, _slot, _type, block->preds.items[0]);
  }
  else if (block->preds.count == 0)
  {
    /* The entry, or a block nothing reaches: reading an unassigned variable is undefined, and zero keeps
     * the output deterministic. */
    value = LowerConstIn(_lowerer, _block, _type, 0);
  }
  else
  {
    value = NirAddPhi(_lowerer->func, _block, _type);
    LowerWriteSlot(_lowerer, _slot, _block, value); /* breaks the cycle through a loop */
    LowerAddPhiArgs(_lowerer, _slot, value);
  }
  LowerWriteSlot(_lowerer, _slot, _block, value);
  return value;
}

/* Every predecessor of `_block` is known: complete its placeholder phis. */
static void LowerSeal(Lowerer* _lowerer, u32 _block)
{
  NC_ASSERT(!_lowerer->blocks.items[_block].sealed);
  for (u32 i = 0; i < _lowerer->pending.count; i++) /* completing one may add others */
  {
    LowerPending pending = _lowerer->pending.items[i];
    if (pending.block == _block)
    {
      _lowerer->pending.items[i].block = UINT32_MAX;
      LowerAddPhiArgs(_lowerer, pending.slot, pending.phi);
    }
  }
  _lowerer->blocks.items[_block].sealed = true;
}

static void LowerSetBlock(Lowerer* _lowerer, u32 _block)
{
  NirSetBlock(_lowerer->func, _block);
}

/* Code after a jump, a break or a return: a new block that nothing reaches, so NirFinish removes it. */
static void LowerStartUnreachable(Lowerer* _lowerer)
{
  u32 block = LowerNewBlock(_lowerer);
  LowerSeal(_lowerer, block);
  LowerSetBlock(_lowerer, block);
}

static u32 LowerResolve(const Lowerer* _lowerer, u32 _value)
{
  u32 value = _value;
  while (value < _lowerer->aliases.count && _lowerer->aliases.items[value] != NIR_NONE)
  {
    value = _lowerer->aliases.items[value];
  }
  return value;
}

/* Removes the phis whose arguments are all one value or the phi itself, until none is left, then rewrites
 * every use of a removed phi. A phi with no other argument is in a cycle nothing enters; it becomes zero. */
static void LowerRemoveTrivialPhis(Lowerer* _lowerer)
{
  NirFunc* func = _lowerer->func;
  bool changed = true;
  while (changed)
  {
    changed = false;
    for (u32 b = 0; b < func->blocks.count; b++)
    {
      u32 i = 0;
      while (i < func->blocks.items[b].values.count)
      {
        u32 phi = func->blocks.items[b].values.items[i];
        const NirValue* value = NirGet(func, phi);
        if (value->op != (u8)NirOpPhi)
        {
          break;
        }
        const u32* args = nullptr;
        u32 argCount = NirOperands(func, value, &args);
        u32 same = NIR_NONE;
        bool trivial = true;
        for (u32 k = 0; k < argCount && trivial; k++)
        {
          u32 arg = LowerResolve(_lowerer, args[k]);
          if (arg != phi && arg != same)
          {
            trivial = same == NIR_NONE;
            same = arg;
          }
        }
        if (!trivial)
        {
          i++;
          continue;
        }
        if (same == NIR_NONE)
        {
          same = LowerConstIn(_lowerer, b, (NirType)value->type, 0);
        }
        while (_lowerer->aliases.count <= phi)
        {
          VEC_PUSH(&_lowerer->aliases, (u32)NIR_NONE);
        }
        _lowerer->aliases.items[phi] = same;
        NirRemovePhi(func, phi);
        changed = true;
      }
    }
  }
  for (u32 b = 0; b < func->blocks.count; b++)
  {
    const NirBlock* block = &func->blocks.items[b];
    for (u32 i = 0; i < block->values.count; i++)
    {
      u32* operands = nullptr;
      u32 operandCount = NirOperandsMut(func, &func->values.items[block->values.items[i]], &operands);
      for (u32 k = 0; k < operandCount; k++)
      {
        if (operands[k] != NIR_NONE)
        {
          operands[k] = LowerResolve(_lowerer, operands[k]);
        }
      }
    }
  }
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
static void LowerCondBranch(Lowerer* _lowerer, const AstExpr* _expr, u32 _ifTrue, u32 _ifFalse);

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

/* The value of a condition whose evaluation needs control flow: 1 on one path, 0 on the other. */
static u32 LowerTruthByBranch(Lowerer* _lowerer, const AstExpr* _expr)
{
  u32 ifTrue = LowerNewBlock(_lowerer);
  u32 ifFalse = LowerNewBlock(_lowerer);
  u32 join = LowerNewBlock(_lowerer);
  LowerCondBranch(_lowerer, _expr, ifTrue, ifFalse);
  LowerSeal(_lowerer, ifTrue);
  LowerSeal(_lowerer, ifFalse);
  u32 args[2] = {LowerConstIn(_lowerer, ifTrue, NirTypeI32, 1), LowerConstIn(_lowerer, ifFalse, NirTypeI32, 0)};
  LowerSetBlock(_lowerer, ifTrue);
  NirJump(_lowerer->func, join);
  LowerSetBlock(_lowerer, ifFalse);
  NirJump(_lowerer->func, join);
  LowerSeal(_lowerer, join);
  LowerSetBlock(_lowerer, join);
  u32 phi = NirAddPhi(_lowerer->func, join, NirTypeI32);
  NirSetPhiArgs(_lowerer->func, phi, args, 2);
  return phi;
}

static u32 LowerBinary(Lowerer* _lowerer, const AstExpr* _expr)
{
  AstOp op = (AstOp)_expr->op;
  if ((op == AstOpLogAnd || op == AstOpLogOr) && _expr->rhs->hasSideEffects != 0)
  {
    return LowerTruthByBranch(_lowerer, _expr);
  }
  if (op == AstOpLogAnd || op == AstOpLogOr)
  {
    /* Branchless: the right operand has no side effects, and evaluating it cannot trap (Design/05 §2). */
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
  return LowerReadSlot(_lowerer, _name->decl->slot, LowerType(_name->type), _lowerer->func->currentBlock);
}

static void LowerWrite(Lowerer* _lowerer, const AstExpr* _name, u32 _value)
{
  NC_ASSERT(_name->kind == (u8)AstExprKindName && _name->decl != nullptr);
  LowerWriteSlot(_lowerer, _name->decl->slot, _lowerer->func->currentBlock, _value);
}

/* `?:` with an arm that has side effects: only the chosen arm is evaluated. */
static u32 LowerCondByBranch(Lowerer* _lowerer, const AstExpr* _expr)
{
  u32 ifTrue = LowerNewBlock(_lowerer);
  u32 ifFalse = LowerNewBlock(_lowerer);
  u32 join = LowerNewBlock(_lowerer);
  LowerCondBranch(_lowerer, _expr->lhs, ifTrue, ifFalse);
  LowerSeal(_lowerer, ifTrue);
  LowerSeal(_lowerer, ifFalse);
  u32 args[2] = {NIR_NONE, NIR_NONE};
  LowerSetBlock(_lowerer, ifTrue);
  args[0] = LowerTo(_lowerer, _expr->rhs, _expr->type);
  NirJump(_lowerer->func, join);
  LowerSetBlock(_lowerer, ifFalse);
  args[1] = LowerTo(_lowerer, _expr->third, _expr->type);
  NirJump(_lowerer->func, join);
  LowerSeal(_lowerer, join);
  LowerSetBlock(_lowerer, join);
  if (_expr->type->kind == (u8)TypeKindVoid)
  {
    return NIR_NONE;
  }
  u32 phi = NirAddPhi(_lowerer->func, join, LowerType(_expr->type));
  NirSetPhiArgs(_lowerer->func, phi, args, 2);
  return phi;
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
    if (_expr->rhs->hasSideEffects != 0 || _expr->third->hasSideEffects != 0)
    {
      result = LowerCondByBranch(_lowerer, _expr);
      break;
    }
    /* Branchless: neither arm has side effects, and evaluating one cannot trap (Design/05 §2). */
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

/* Ends the current block with a branch on an I32 `_condition`, or with a jump if it is a constant. */
static void LowerBranchOn(Lowerer* _lowerer, u32 _condition, u32 _ifNonzero, u32 _ifZero)
{
  u64 constant = 0;
  if (LowerConstOf(_lowerer, _condition, &constant))
  {
    NirJump(_lowerer->func, constant != 0 ? _ifNonzero : _ifZero);
    return;
  }
  NirBranch(_lowerer->func, _condition, _ifNonzero, _ifZero);
}

/* Ends the current block by going to `_ifTrue` if the scalar `_expr` is nonzero, else to `_ifFalse`.
 * `&&`, `||` and `!` become control flow; anything else is evaluated and tested. */
static void LowerCondBranch(Lowerer* _lowerer, const AstExpr* _expr, u32 _ifTrue, u32 _ifFalse)
{
  AstOp op = (AstOp)_expr->op;
  if (_expr->kind == (u8)AstExprKindBinary && (op == AstOpLogAnd || op == AstOpLogOr))
  {
    u32 next = LowerNewBlock(_lowerer);
    if (op == AstOpLogAnd)
    {
      LowerCondBranch(_lowerer, _expr->lhs, next, _ifFalse);
    }
    else
    {
      LowerCondBranch(_lowerer, _expr->lhs, _ifTrue, next);
    }
    LowerSeal(_lowerer, next);
    LowerSetBlock(_lowerer, next);
    LowerCondBranch(_lowerer, _expr->rhs, _ifTrue, _ifFalse);
    return;
  }
  if (_expr->kind == (u8)AstExprKindUnary && op == AstOpLogNot)
  {
    LowerCondBranch(_lowerer, _expr->lhs, _ifFalse, _ifTrue);
    return;
  }
  u32 value = LowerExpr(_lowerer, _expr);
  NirType type = LowerType(_expr->type);
  if (type == NirTypeI64)
  {
    value = LowerCmp(_lowerer, NirCondNe, value, LowerConst(_lowerer, NirTypeI64, 0));
  }
  /* An I32 is canonical for its C type, so it is zero exactly when the C value is (Design/05 §1). */
  LowerBranchOn(_lowerer, value, _ifTrue, _ifFalse);
}

static void LowerPushTarget(Lowerer* _lowerer, const AstStmt* _stmt, u32 _breakBlock, u32 _continueBlock, u32* _caseBlocks)
{
  LowerTarget target = {_stmt, _breakBlock, _continueBlock, _caseBlocks};
  VEC_PUSH(&_lowerer->targets, target);
}

static const LowerTarget* LowerFindTarget(const Lowerer* _lowerer, const AstStmt* _stmt)
{
  u32 index = _lowerer->targets.count;
  while (index > 0 && _lowerer->targets.items[index - 1u].stmt != _stmt)
  {
    index--;
  }
  NC_ASSERT(index > 0); /* sema resolved every break, continue and case to an enclosing statement */
  return &_lowerer->targets.items[index - 1u];
}

/* Goes to `_block` from the current block, which then ends; later code is unreachable until a label. */
static void LowerJumpAway(Lowerer* _lowerer, u32 _block)
{
  NirJump(_lowerer->func, _block);
  LowerStartUnreachable(_lowerer);
}

/* Falls into `_block`, which starts here, and makes it current. */
static void LowerFallInto(Lowerer* _lowerer, u32 _block)
{
  NirJump(_lowerer->func, _block);
  LowerSetBlock(_lowerer, _block);
}

static void LowerStmt(Lowerer* _lowerer, const AstStmt* _stmt);

static void LowerIf(Lowerer* _lowerer, const AstStmt* _stmt)
{
  u32 thenBlock = LowerNewBlock(_lowerer);
  u32 join = LowerNewBlock(_lowerer);
  u32 elseBlock = _stmt->elseStmt == nullptr ? join : LowerNewBlock(_lowerer);
  LowerCondBranch(_lowerer, _stmt->expr, thenBlock, elseBlock);
  LowerSeal(_lowerer, thenBlock);
  LowerSetBlock(_lowerer, thenBlock);
  LowerStmt(_lowerer, _stmt->body);
  NirJump(_lowerer->func, join);
  if (_stmt->elseStmt != nullptr)
  {
    LowerSeal(_lowerer, elseBlock);
    LowerSetBlock(_lowerer, elseBlock);
    LowerStmt(_lowerer, _stmt->elseStmt);
    NirJump(_lowerer->func, join);
  }
  LowerSeal(_lowerer, join);
  LowerSetBlock(_lowerer, join);
}

/* while, and for: the header tests the condition, the body goes back through `continue`'s block. */
static void LowerLoop(Lowerer* _lowerer, const AstStmt* _stmt)
{
  bool isFor = _stmt->kind == (u8)AstStmtKindFor;
  if (isFor && _stmt->init != nullptr)
  {
    LowerStmt(_lowerer, _stmt->init);
  }
  u32 header = LowerNewBlock(_lowerer);
  u32 body = LowerNewBlock(_lowerer);
  u32 step = isFor ? LowerNewBlock(_lowerer) : header;
  u32 exit = LowerNewBlock(_lowerer);
  LowerFallInto(_lowerer, header);
  if (_stmt->expr != nullptr)
  {
    LowerCondBranch(_lowerer, _stmt->expr, body, exit);
  }
  else
  {
    NirJump(_lowerer->func, body);
  }
  LowerSeal(_lowerer, body);
  LowerSetBlock(_lowerer, body);
  LowerPushTarget(_lowerer, _stmt, exit, step, nullptr);
  LowerStmt(_lowerer, _stmt->body);
  _lowerer->targets.count--;
  if (isFor)
  {
    LowerFallInto(_lowerer, step);
    LowerSeal(_lowerer, step);
    if (_stmt->step != nullptr)
    {
      (void)LowerExpr(_lowerer, _stmt->step);
    }
  }
  NirJump(_lowerer->func, header);
  LowerSeal(_lowerer, header);
  LowerSeal(_lowerer, exit);
  LowerSetBlock(_lowerer, exit);
}

static void LowerDo(Lowerer* _lowerer, const AstStmt* _stmt)
{
  u32 body = LowerNewBlock(_lowerer);
  u32 test = LowerNewBlock(_lowerer);
  u32 exit = LowerNewBlock(_lowerer);
  LowerFallInto(_lowerer, body);
  LowerPushTarget(_lowerer, _stmt, exit, test, nullptr);
  LowerStmt(_lowerer, _stmt->body);
  _lowerer->targets.count--;
  LowerFallInto(_lowerer, test);
  LowerSeal(_lowerer, test);
  LowerCondBranch(_lowerer, _stmt->expr, body, exit);
  LowerSeal(_lowerer, body);
  LowerSeal(_lowerer, exit);
  LowerSetBlock(_lowerer, exit);
}

/* A chain of comparisons in source order, then the body; each case label falls into its block. */
static void LowerSwitch(Lowerer* _lowerer, const AstStmt* _stmt)
{
  const Type* controlType = TypePromote(_stmt->expr->type);
  NirType type = LowerType(controlType);
  u32 value = LowerTo(_lowerer, _stmt->expr, controlType);
  u32 exit = LowerNewBlock(_lowerer);
  u32* caseBlocks = ARENA_NEW_ARRAY(_lowerer->arena, u32, _stmt->caseCount + 1u);
  u32 defaultBlock = exit;
  for (const AstStmt* label = _stmt->firstCase; label != nullptr; label = label->nextCase)
  {
    caseBlocks[label->index] = LowerNewBlock(_lowerer);
    if (label->kind == (u8)AstStmtKindDefault)
    {
      defaultBlock = caseBlocks[label->index];
    }
  }
  for (const AstStmt* label = _stmt->firstCase; label != nullptr; label = label->nextCase)
  {
    if (label->kind != (u8)AstStmtKindCase)
    {
      continue;
    }
    u32 matches = LowerCmp(_lowerer, NirCondEq, value, LowerConst(_lowerer, type, label->caseValue));
    u32 next = LowerNewBlock(_lowerer);
    LowerBranchOn(_lowerer, matches, caseBlocks[label->index], next);
    LowerSeal(_lowerer, next);
    LowerSetBlock(_lowerer, next);
  }
  LowerJumpAway(_lowerer, defaultBlock);
  LowerPushTarget(_lowerer, _stmt, exit, NIR_NONE, caseBlocks);
  LowerStmt(_lowerer, _stmt->body);
  _lowerer->targets.count--;
  NirJump(_lowerer->func, exit);
  LowerSeal(_lowerer, exit);
  LowerSetBlock(_lowerer, exit);
}

static void LowerStmt(Lowerer* _lowerer, const AstStmt* _stmt)
{
  switch ((AstStmtKind)_stmt->kind)
  {
  case AstStmtKindCompound:
    for (const AstStmt* child = _stmt->body; child != nullptr; child = child->next)
    {
      LowerStmt(_lowerer, child);
    }
    break;
  case AstStmtKindExpr:
    (void)LowerExpr(_lowerer, _stmt->expr);
    break;
  case AstStmtKindReturn:
    if (_stmt->expr != nullptr)
    {
      u32 value = LowerTo(_lowerer, _stmt->expr, _lowerer->returnType);
      if (value != NIR_NONE)
      {
        LowerWriteSlot(_lowerer, _lowerer->returnSlot, _lowerer->func->currentBlock, value);
      }
    }
    LowerJumpAway(_lowerer, _lowerer->exitBlock);
    break;
  case AstStmtKindDecl:
    for (const AstDecl* decl = _stmt->decl; decl != nullptr; decl = decl->next)
    {
      if (decl->init != nullptr)
      {
        LowerWriteSlot(_lowerer, decl->slot, _lowerer->func->currentBlock, LowerTo(_lowerer, decl->init, decl->type));
      }
    }
    break;
  case AstStmtKindEmpty:
    break;
  case AstStmtKindIf:
    LowerIf(_lowerer, _stmt);
    break;
  case AstStmtKindWhile:
  case AstStmtKindFor:
    LowerLoop(_lowerer, _stmt);
    break;
  case AstStmtKindDo:
    LowerDo(_lowerer, _stmt);
    break;
  case AstStmtKindSwitch:
    LowerSwitch(_lowerer, _stmt);
    break;
  case AstStmtKindBreak:
    LowerJumpAway(_lowerer, LowerFindTarget(_lowerer, _stmt->target)->breakBlock);
    break;
  case AstStmtKindContinue:
    LowerJumpAway(_lowerer, LowerFindTarget(_lowerer, _stmt->target)->continueBlock);
    break;
  case AstStmtKindCase:
  case AstStmtKindDefault:
  {
    u32 block = LowerFindTarget(_lowerer, _stmt->target)->caseBlocks[_stmt->index];
    LowerFallInto(_lowerer, block);
    LowerSeal(_lowerer, block); /* the dispatch and the fall-through are its only predecessors */
    LowerStmt(_lowerer, _stmt->body);
    break;
  }
  case AstStmtKindGoto:
    LowerJumpAway(_lowerer, _lowerer->labelBlocks[_stmt->target->index]);
    break;
  case AstStmtKindLabel:
    LowerFallInto(_lowerer, _lowerer->labelBlocks[_stmt->index]);
    LowerStmt(_lowerer, _stmt->body);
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
  NirType nirReturnType = LowerType(returnType);
  NirInit(_func, _decl->name, _decl->isStatic != 0, nirReturnType, paramTypes, paramCount);

  Lowerer lowerer;
  memset(&lowerer, 0, sizeof lowerer);
  lowerer.func = _func;
  lowerer.arena = _arena;
  lowerer.slotCount = _decl->slotCount + 1u;
  lowerer.returnSlot = _decl->slotCount;
  lowerer.returnType = returnType;
  LowerBlock entry;
  entry.defs = ARENA_NEW_ARRAY(_arena, u32, lowerer.slotCount);
  entry.sealed = false;
  VEC_PUSH(&lowerer.blocks, entry);
  LowerSeal(&lowerer, 0);
  lowerer.exitBlock = LowerNewBlock(&lowerer);
  lowerer.labelBlocks = ARENA_NEW_ARRAY(_arena, u32, _decl->labelCount + 1u);
  for (u32 i = 0; i < _decl->labelCount; i++)
  {
    lowerer.labelBlocks[i] = LowerNewBlock(&lowerer);
  }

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
    LowerWriteSlot(&lowerer, param->slot, 0, value);
  }

  LowerStmt(&lowerer, _decl->body);
  if (nirReturnType != NirTypeVoid)
  {
    /* Falling off the end: `main` returns 0 (C23 §5.1.2.3.4); any other function's value is unspecified. */
    LowerWriteSlot(&lowerer, lowerer.returnSlot, _func->currentBlock, LowerConst(&lowerer, nirReturnType, 0));
  }
  NirJump(_func, lowerer.exitBlock);
  for (u32 i = 0; i < _decl->labelCount; i++)
  {
    LowerSeal(&lowerer, lowerer.labelBlocks[i]);
  }
  LowerSeal(&lowerer, lowerer.exitBlock);
  LowerSetBlock(&lowerer, lowerer.exitBlock);
  u32 value = nirReturnType == NirTypeVoid ? NIR_NONE : LowerReadSlot(&lowerer, lowerer.returnSlot, nirReturnType, lowerer.exitBlock);
  (void)NirAdd(_func, NirOpRet, NirTypeVoid, value, NIR_NONE, NIR_NONE, 0);

  NirPrune(_func, lowerer.exitBlock);
  LowerRemoveTrivialPhis(&lowerer);
  NirFinish(_func, lowerer.exitBlock);
  VEC_FREE(&lowerer.blocks);
  VEC_FREE(&lowerer.pending);
  VEC_FREE(&lowerer.targets);
  VEC_FREE(&lowerer.aliases);
}
