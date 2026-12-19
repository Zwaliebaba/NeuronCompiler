/* a64_isel.c — instruction selection, block by block in NIR's layout (Design/06 §3). */
#include "a64.h"

#include <string.h>

typedef struct Isel
{
  const NirFunc* nir;
  A64Func* func;
  Arena* arena;
  u32* vregs;      /* the virtual register holding each NIR value, or 0 */
  u32* useCounts;  /* uses by live values */
  bool* live;      /* the value contributes to the result */
  u8* foldOperand; /* Add/Sub: 1 + the index of the operand whose multiply is folded in, or 0 */
  bool* folded;    /* Mul: emitted as part of a madd/msub; Cmp: as part of the branch that uses it */
} Isel;

static const NirValue* IselValue(const Isel* _isel, u32 _value)
{
  return NirGet(_isel->nir, _value);
}

static bool IselIs64(const Isel* _isel, u32 _value)
{
  return IselValue(_isel, _value)->type == (u8)NirTypeI64;
}

static bool IselIsConst(const Isel* _isel, u32 _value)
{
  return IselValue(_isel, _value)->op == (u8)NirOpConst;
}

/* The constant's value, sign-extended from its type's width. */
static i64 IselConstValue(const Isel* _isel, u32 _value)
{
  const NirValue* value = IselValue(_isel, _value);
  return value->type == (u8)NirTypeI64 ? (i64)value->imm : (i64)(i32)(u32)value->imm;
}

static u32 IselNewVreg(Isel* _isel)
{
  return _isel->func->nextVreg++;
}

static A64Insn* IselEmit(Isel* _isel, A64Op _op, u32 _rd, u32 _rn, u32 _rm)
{
  A64Insn insn;
  memset(&insn, 0, sizeof insn);
  insn.op = (u16)_op;
  insn.rd = _rd;
  insn.rn = _rn;
  insn.rm = _rm;
  insn.ra = A64_REG_ZR;
  VEC_PUSH(&_isel->func->insns, insn);
  return &_isel->func->insns.items[_isel->func->insns.count - 1u];
}

static void IselEmitMovWide(Isel* _isel, A64Op _op, u32 _rd, u32 _imm16, u32 _hw)
{
  A64Insn* insn = IselEmit(_isel, _op, _rd, A64_REG_ZR, A64_REG_ZR);
  insn->imm = _imm16;
  insn->hw = (u8)_hw;
}

/* Builds a constant with movz or movn and the fewest movk (Design/06 §3). */
static void IselMaterialize(Isel* _isel, u32 _rd, u64 _value, bool _is64)
{
  u32 chunkCount = _is64 ? 4u : 2u;
  u32 chunks[4] = {0, 0, 0, 0};
  u32 zeroCount = 0;
  u32 onesCount = 0;
  for (u32 i = 0; i < chunkCount; i++)
  {
    chunks[i] = (u32)(_value >> (16u * i)) & 0xFFFFu;
    zeroCount += chunks[i] == 0 ? 1u : 0u;
    onesCount += chunks[i] == 0xFFFFu ? 1u : 0u;
  }
  A64Op movz = _is64 ? A64OpMOVZXi : A64OpMOVZWi;
  A64Op movn = _is64 ? A64OpMOVNXi : A64OpMOVNWi;
  A64Op movk = _is64 ? A64OpMOVKXi : A64OpMOVKWi;
  /* Prefer movz on a tie, as the assembler does: chunks that equal the background need no movk. */
  bool useMovn = onesCount > zeroCount;
  u32 background = useMovn ? 0xFFFFu : 0u;
  bool first = true;
  for (u32 i = 0; i < chunkCount; i++)
  {
    if (chunks[i] == background)
    {
      continue;
    }
    if (first)
    {
      if (useMovn)
      {
        IselEmitMovWide(_isel, movn, _rd, ~chunks[i] & 0xFFFFu, i);
      }
      else
      {
        IselEmitMovWide(_isel, movz, _rd, chunks[i], i);
      }
      first = false;
    }
    else
    {
      IselEmitMovWide(_isel, movk, _rd, chunks[i], i);
    }
  }
  if (first)
  {
    /* Every chunk is the background: 0 or all ones. */
    IselEmitMovWide(_isel, useMovn ? movn : movz, _rd, 0, 0);
  }
}

/* The register holding `_value` for use as an operand. A constant is rematerialized at each use, or
 * is the zero register if it is 0 and the operand position allows that. */
static u32 IselUse(Isel* _isel, u32 _value, bool _allowZr)
{
  const NirValue* value = IselValue(_isel, _value);
  if (value->op == (u8)NirOpConst)
  {
    if (value->imm == 0 && _allowZr)
    {
      return A64_REG_ZR;
    }
    u32 reg = IselNewVreg(_isel);
    IselMaterialize(_isel, reg, value->imm, value->type == (u8)NirTypeI64);
    return reg;
  }
  u32 reg = _isel->vregs[_value];
  NC_ASSERT(reg >= A64_FIRST_VREG);
  return reg;
}

static void IselEmitCopy(Isel* _isel, bool _is64, u32 _rd, u32 _rm)
{
  A64Insn* insn = IselEmit(_isel, _is64 ? A64OpORRXrs : A64OpORRWrs, _rd, A64_REG_ZR, _rm);
  insn->flags = A64_FLAG_COPY;
}

static void IselEmitImm12(Isel* _isel, A64Op _op, u32 _rd, u32 _rn, u32 _imm12)
{
  A64Insn* insn = IselEmit(_isel, _op, _rd, _rn, A64_REG_ZR);
  insn->imm = _imm12;
}

static void IselEmitBfm(Isel* _isel, A64Op _op, u32 _rd, u32 _rn, u32 _immr, u32 _imms)
{
  A64Insn* insn = IselEmit(_isel, _op, _rd, _rn, A64_REG_ZR);
  insn->immr = (u8)_immr;
  insn->imms = (u8)_imms;
}

static void IselEmitRrrr(Isel* _isel, A64Op _op, u32 _rd, u32 _rn, u32 _rm, u32 _ra)
{
  A64Insn* insn = IselEmit(_isel, _op, _rd, _rn, _rm);
  insn->ra = _ra;
}

/* Marks the values that contribute to the result, counts their uses, and picks the multiplies to fold
 * into an add or sub and the comparisons to fold into a branch, each only within one block. */
static void IselAnalyze(Isel* _isel)
{
  const NirFunc* nir = _isel->nir;
  u32* worklist = ARENA_NEW_ARRAY(_isel->arena, u32, nir->values.count + 1u);
  u32 depth = 0;
  for (u32 b = 0; b < nir->blocks.count; b++)
  {
    const NirBlock* block = &nir->blocks.items[b];
    for (u32 i = 0; i < block->values.count; i++)
    {
      u32 handle = block->values.items[i];
      u8 op = nir->values.items[handle].op;
      if (op == (u8)NirOpRet || op == (u8)NirOpCall || op == (u8)NirOpBranch || op == (u8)NirOpJump)
      {
        _isel->live[handle] = true; /* the operations with an effect */
        worklist[depth++] = handle;
      }
    }
  }
  while (depth > 0)
  {
    const NirValue* value = &nir->values.items[worklist[--depth]];
    const u32* operands = nullptr;
    u32 operandCount = NirOperands(nir, value, &operands);
    for (u32 k = 0; k < operandCount; k++)
    {
      u32 operand = operands[k];
      if (operand == NIR_NONE)
      {
        continue;
      }
      _isel->useCounts[operand]++;
      if (!_isel->live[operand])
      {
        _isel->live[operand] = true;
        worklist[depth++] = operand;
      }
    }
  }
  for (u32 b = 0; b < nir->blocks.count; b++)
  {
    const NirBlock* block = &nir->blocks.items[b];
    for (u32 n = 0; n < block->values.count; n++)
    {
      u32 i = block->values.items[n];
      const NirValue* value = &nir->values.items[i];
      if (value->op == (u8)NirOpBranch)
      {
        u32 condition = value->operands[0];
        const NirValue* compare = &nir->values.items[condition];
        if (compare->op == (u8)NirOpCmp && compare->block == b && _isel->useCounts[condition] == 1u)
        {
          _isel->folded[condition] = true;
        }
        continue;
      }
      if (!_isel->live[i] || (value->op != (u8)NirOpAdd && value->op != (u8)NirOpSub))
      {
        continue;
      }
      for (u32 k = 0; k < 2u; k++)
      {
        if (value->op == (u8)NirOpSub && k == 0)
        {
          continue; /* msub computes ra - rn * rm: only a subtracted product folds */
        }
        u32 operand = value->operands[k];
        const NirValue* product = &nir->values.items[operand];
        if (product->op == (u8)NirOpMul && product->block == b && _isel->useCounts[operand] == 1u && !_isel->folded[operand])
        {
          _isel->foldOperand[i] = (u8)(k + 1u);
          _isel->folded[operand] = true;
          break;
        }
      }
    }
  }
}

/* add or sub with an immediate if the constant fits, in either sign; false otherwise. */
static bool IselAddImmediate(Isel* _isel, bool _isSub, bool _is64, u32 _rd, u32 _left, u32 _right)
{
  if (!IselIsConst(_isel, _right) || IselIsConst(_isel, _left))
  {
    return false;
  }
  i64 constant = IselConstValue(_isel, _right);
  if (_isSub)
  {
    constant = (i64)((u64)0 - (u64)constant);
  }
  A64Op add = _is64 ? A64OpADDXri : A64OpADDWri;
  A64Op sub = _is64 ? A64OpSUBXri : A64OpSUBWri;
  if (constant >= 0 && constant < 4096)
  {
    IselEmitImm12(_isel, add, _rd, IselUse(_isel, _left, false), (u32)constant);
    return true;
  }
  if (constant < 0 && constant > -4096)
  {
    IselEmitImm12(_isel, sub, _rd, IselUse(_isel, _left, false), (u32)(0 - constant));
    return true;
  }
  return false;
}

static void IselAddSub(Isel* _isel, u32 _index, u32 _rd)
{
  const NirValue* value = IselValue(_isel, _index);
  bool is64 = value->type == (u8)NirTypeI64;
  bool isSub = value->op == (u8)NirOpSub;
  u32 left = value->operands[0];
  u32 right = value->operands[1];
  u8 fold = _isel->foldOperand[_index];
  if (fold != 0)
  {
    u32 product = value->operands[fold - 1u];
    u32 other = value->operands[2u - fold];
    const NirValue* mul = IselValue(_isel, product);
    u32 rn = IselUse(_isel, mul->operands[0], true);
    u32 rm = IselUse(_isel, mul->operands[1], true);
    u32 ra = IselUse(_isel, other, true);
    A64Op op = isSub ? (is64 ? A64OpMSUBXrrr : A64OpMSUBWrrr) : (is64 ? A64OpMADDXrrr : A64OpMADDWrrr);
    IselEmitRrrr(_isel, op, _rd, rn, rm, ra);
    return;
  }
  if (!isSub && IselIsConst(_isel, left) && !IselIsConst(_isel, right))
  {
    u32 swapped = left;
    left = right;
    right = swapped;
  }
  if (IselAddImmediate(_isel, isSub, is64, _rd, left, right))
  {
    return;
  }
  A64Op op = isSub ? (is64 ? A64OpSUBXrs : A64OpSUBWrs) : (is64 ? A64OpADDXrs : A64OpADDWrs);
  u32 rn = IselUse(_isel, left, true);
  u32 rm = IselUse(_isel, right, true);
  (void)IselEmit(_isel, op, _rd, rn, rm);
}

static A64Cond IselCond(NirCond _cond)
{
  // clang-format off
  static const A64Cond CONDS[] = {A64CondEq, A64CondNe, A64CondLt, A64CondLe, A64CondGt, A64CondGe, A64CondLo, A64CondLs, A64CondHi, A64CondHs};
  // clang-format on
  NC_ASSERT((u32)_cond < (u32)NirCondCount);
  return CONDS[_cond];
}

/* The condition that holds for (b, a) exactly when `_cond` holds for (a, b). */
static NirCond IselSwapCond(NirCond _cond)
{
  // clang-format off
  static const NirCond SWAPPED[] = {NirCondEq, NirCondNe, NirCondSgt, NirCondSge, NirCondSlt, NirCondSle, NirCondUgt, NirCondUge, NirCondUlt, NirCondUle};
  // clang-format on
  return SWAPPED[_cond];
}

/* cmp left, right: with an immediate if right is a constant in 0..4095. */
static void IselCompare(Isel* _isel, u32 _left, u32 _right)
{
  bool is64 = IselIs64(_isel, _left);
  if (IselIsConst(_isel, _right) && !IselIsConst(_isel, _left))
  {
    u64 constant = IselValue(_isel, _right)->imm;
    if (constant < 4096u)
    {
      IselEmitImm12(_isel, is64 ? A64OpSUBSXri : A64OpSUBSWri, A64_REG_ZR, IselUse(_isel, _left, false), (u32)constant);
      return;
    }
  }
  u32 rn = IselUse(_isel, _left, true);
  u32 rm = IselUse(_isel, _right, true);
  (void)IselEmit(_isel, is64 ? A64OpSUBSXrs : A64OpSUBSWrs, A64_REG_ZR, rn, rm);
}

static void IselShift(Isel* _isel, const NirValue* _value, u32 _rd)
{
  bool is64 = _value->type == (u8)NirTypeI64;
  u32 bitWidth = is64 ? 64u : 32u;
  NirOp op = (NirOp)_value->op;
  u32 left = _value->operands[0];
  u32 right = _value->operands[1];
  if (IselIsConst(_isel, right))
  {
    /* The register forms use the count modulo the width; the immediate forms match them. */
    u32 shift = (u32)IselValue(_isel, right)->imm & (bitWidth - 1u);
    u32 rn = IselUse(_isel, left, true);
    if (op == NirOpShl)
    {
      IselEmitBfm(_isel, is64 ? A64OpUBFMXri : A64OpUBFMWri, _rd, rn, (bitWidth - shift) & (bitWidth - 1u), bitWidth - 1u - shift);
    }
    else
    {
      A64Op bfm = op == NirOpAShr ? (is64 ? A64OpSBFMXri : A64OpSBFMWri) : (is64 ? A64OpUBFMXri : A64OpUBFMWri);
      IselEmitBfm(_isel, bfm, _rd, rn, shift, bitWidth - 1u);
    }
    return;
  }
  A64Op shiftOp = A64OpLSLVWr;
  if (op == NirOpShl)
  {
    shiftOp = is64 ? A64OpLSLVXr : A64OpLSLVWr;
  }
  else if (op == NirOpLShr)
  {
    shiftOp = is64 ? A64OpLSRVXr : A64OpLSRVWr;
  }
  else
  {
    shiftOp = is64 ? A64OpASRVXr : A64OpASRVWr;
  }
  u32 rn = IselUse(_isel, left, true);
  u32 rm = IselUse(_isel, right, true);
  (void)IselEmit(_isel, shiftOp, _rd, rn, rm);
}

static void IselExtend(Isel* _isel, const NirValue* _value, u32 _rd)
{
  u32 fromBits = (u32)_value->imm;
  bool toX = _value->type == (u8)NirTypeI64;
  u32 operand = _value->operands[0];
  u32 rn = IselUse(_isel, operand, true);
  if (_value->op == (u8)NirOpSExt)
  {
    if (fromBits == NirTypeBitWidth((NirType)_value->type))
    {
      IselEmitCopy(_isel, toX, _rd, rn);
    }
    else
    {
      IselEmitBfm(_isel, toX ? A64OpSBFMXri : A64OpSBFMWri, _rd, rn, 0, fromBits - 1u);
    }
    return;
  }
  if (fromBits == 32u && toX)
  {
    (void)IselEmit(_isel, A64OpORRWrs, _rd, A64_REG_ZR, rn); /* mov wd, wn clears bits 32–63: not a copy */
  }
  else if (fromBits == 64u || (fromBits == 32u && !toX))
  {
    IselEmitCopy(_isel, toX, _rd, rn);
  }
  else if (fromBits > 32u)
  {
    IselEmitBfm(_isel, A64OpUBFMXri, _rd, rn, 0, fromBits - 1u);
  }
  else
  {
    /* A W-form result also clears bits 32–63, so it serves an I64 result too. */
    IselEmitBfm(_isel, A64OpUBFMWri, _rd, rn, 0, fromBits - 1u);
  }
}

/* A call (Design/07 §3): every argument is computed first, so that nothing is evaluated between the
 * moves into x0–x7 and the BL; the ninth argument on goes to an 8-byte slot of the outgoing area at
 * [sp]; the result arrives in x0. */
static void IselCall(Isel* _isel, const NirValue* _value, u32 _rd)
{
  const u32* args = nullptr;
  u32 argCount = NirOperands(_isel->nir, _value, &args);
  u32* regs = ARENA_NEW_ARRAY(_isel->arena, u32, argCount + 1u);
  for (u32 j = 0; j < argCount; j++)
  {
    regs[j] = IselUse(_isel, args[j], true);
  }
  for (u32 j = A64_ARG_REGS; j < argCount; j++)
  {
    bool is64 = IselIs64(_isel, args[j]);
    A64Insn* store = IselEmit(_isel, is64 ? A64OpSTRXui : A64OpSTRWui, regs[j], A64_REG_ZR, A64_REG_ZR);
    store->imm = 8u * (j - A64_ARG_REGS) / (is64 ? 8u : 4u);
  }
  u32 regArgCount = argCount < A64_ARG_REGS ? argCount : (u32)A64_ARG_REGS;
  for (u32 j = 0; j < regArgCount; j++)
  {
    IselEmitCopy(_isel, IselIs64(_isel, args[j]), j, regs[j]);
  }
  A64Insn* call = IselEmit(_isel, A64OpBL, A64_REG_ZR, A64_REG_ZR, A64_REG_ZR);
  call->imm = (u32)_value->imm;
  call->argRegCount = (u8)regArgCount;
  A64Func* func = _isel->func;
  func->hasCalls = true;
  if (argCount > A64_ARG_REGS)
  {
    u32 outgoingBytes = (8u * (argCount - A64_ARG_REGS) + 15u) & ~15u; /* sp stays 16-byte aligned */
    func->outgoingBytes = outgoingBytes > func->outgoingBytes ? outgoingBytes : func->outgoingBytes;
  }
  if (_rd != 0)
  {
    IselEmitCopy(_isel, _value->type == (u8)NirTypeI64, _rd, 0);
  }
}

static void IselValueInsns(Isel* _isel, u32 _index)
{
  const NirValue* value = IselValue(_isel, _index);
  NirOp op = (NirOp)value->op;
  bool is64 = value->type == (u8)NirTypeI64;
  if (op == NirOpConst)
  {
    return; /* materialized at each use */
  }
  u32 rd = _isel->vregs[_index]; /* assigned before selection: 0 for a void value */
  u32 a = value->operands[0];
  u32 b = value->operands[1];
  switch (op)
  {
  case NirOpParam:
  {
    u32 index = (u32)value->imm;
    if (index < 8u)
    {
      IselEmitCopy(_isel, is64, rd, index); /* arrives in x0–x7 */
    }
    else
    {
      /* The caller's outgoing area, at [sp] on entry. The frame decides the base and the scaled offset
       * once its size is known (Design/09 §3). */
      A64Insn* insn = IselEmit(_isel, is64 ? A64OpLDRXui : A64OpLDRWui, rd, A64_REG_ZR, A64_REG_ZR);
      insn->imm = 8u * (index - 8u);
      insn->flags = A64_FLAG_INCOMING;
    }
    break;
  }
  case NirOpAdd:
  case NirOpSub:
    IselAddSub(_isel, _index, rd);
    break;
  case NirOpMul:
  {
    u32 rn = IselUse(_isel, a, true);
    u32 rm = IselUse(_isel, b, true);
    IselEmitRrrr(_isel, is64 ? A64OpMADDXrrr : A64OpMADDWrrr, rd, rn, rm, A64_REG_ZR);
    break;
  }
  case NirOpUDiv:
  case NirOpSDiv:
  {
    u32 rn = IselUse(_isel, a, true);
    u32 rm = IselUse(_isel, b, true);
    A64Op div = op == NirOpUDiv ? (is64 ? A64OpUDIVXr : A64OpUDIVWr) : (is64 ? A64OpSDIVXr : A64OpSDIVWr);
    (void)IselEmit(_isel, div, rd, rn, rm);
    break;
  }
  case NirOpURem:
  case NirOpSRem:
  {
    u32 rn = IselUse(_isel, a, true);
    u32 rm = IselUse(_isel, b, true);
    u32 quotient = IselNewVreg(_isel);
    A64Op div = op == NirOpURem ? (is64 ? A64OpUDIVXr : A64OpUDIVWr) : (is64 ? A64OpSDIVXr : A64OpSDIVWr);
    (void)IselEmit(_isel, div, quotient, rn, rm);
    IselEmitRrrr(_isel, is64 ? A64OpMSUBXrrr : A64OpMSUBWrrr, rd, quotient, rm, rn);
    break;
  }
  case NirOpAnd:
  case NirOpOr:
  case NirOpXor:
  {
    A64Op logical = A64OpANDWrs;
    if (op == NirOpAnd)
    {
      logical = is64 ? A64OpANDXrs : A64OpANDWrs;
    }
    else if (op == NirOpOr)
    {
      logical = is64 ? A64OpORRXrs : A64OpORRWrs;
    }
    else
    {
      logical = is64 ? A64OpEORXrs : A64OpEORWrs;
    }
    u32 rn = IselUse(_isel, a, true);
    u32 rm = IselUse(_isel, b, true);
    (void)IselEmit(_isel, logical, rd, rn, rm);
    break;
  }
  case NirOpShl:
  case NirOpLShr:
  case NirOpAShr:
    IselShift(_isel, value, rd);
    break;
  case NirOpNeg:
    (void)IselEmit(_isel, is64 ? A64OpSUBXrs : A64OpSUBWrs, rd, A64_REG_ZR, IselUse(_isel, a, true));
    break;
  case NirOpNot:
    (void)IselEmit(_isel, is64 ? A64OpORNXrs : A64OpORNWrs, rd, A64_REG_ZR, IselUse(_isel, a, true));
    break;
  case NirOpCmp:
  {
    NirCond cond = (NirCond)value->cond;
    if (IselIsConst(_isel, a) && !IselIsConst(_isel, b))
    {
      u32 swapped = a;
      a = b;
      b = swapped;
      cond = IselSwapCond(cond);
    }
    IselCompare(_isel, a, b);
    A64Insn* set = IselEmit(_isel, A64OpCSINCWr, rd, A64_REG_ZR, A64_REG_ZR); /* cset rd, cond */
    set->cond = (u8)((u32)IselCond(cond) ^ 1u);
    break;
  }
  case NirOpSelect:
  {
    u32 condition = IselUse(_isel, a, false);
    IselEmitImm12(_isel, IselIs64(_isel, a) ? A64OpSUBSXri : A64OpSUBSWri, A64_REG_ZR, condition, 0);
    u32 rn = IselUse(_isel, b, true);
    u32 rm = IselUse(_isel, value->operands[2], true);
    A64Insn* select = IselEmit(_isel, is64 ? A64OpCSELXr : A64OpCSELWr, rd, rn, rm);
    select->cond = (u8)A64CondNe;
    break;
  }
  case NirOpSExt:
  case NirOpZExt:
    IselExtend(_isel, value, rd);
    break;
  case NirOpTrunc:
    IselEmitCopy(_isel, false, rd, IselUse(_isel, a, true));
    break;
  case NirOpCall:
    IselCall(_isel, value, rd);
    break;
  case NirOpRet:
    if (a != NIR_NONE)
    {
      IselEmitCopy(_isel, IselIs64(_isel, a), 0, IselUse(_isel, a, true)); /* the result goes in x0 */
    }
    (void)IselEmit(_isel, A64OpRET, A64_REG_ZR, A64_REG_ZR, A64_REG_ZR);
    break;
  default:
    NC_ASSERT(false);
    break;
  }
}

static A64Insn* IselEmitBranch(Isel* _isel, A64Op _op, u32 _target)
{
  A64Insn* insn = IselEmit(_isel, _op, A64_REG_ZR, A64_REG_ZR, A64_REG_ZR);
  insn->target = _target;
  return insn;
}

/* The copies into `_to`'s phis on the edge from `_from`, which has no other successor. They are one
 * parallel assignment: when a phi's argument is another phi of the same block, every argument is first
 * copied to a temporary, so that no phi is overwritten before it is read. */
static void IselPhiCopies(Isel* _isel, u32 _from, u32 _to)
{
  const NirFunc* nir = _isel->nir;
  const NirBlock* to = &nir->blocks.items[_to];
  u32 predIndex = 0;
  while (predIndex < to->preds.count && to->preds.items[predIndex] != _from)
  {
    predIndex++;
  }
  NC_ASSERT(predIndex < to->preds.count);
  u32 phiCount = 0;
  bool needsTemps = false;
  while (phiCount < to->values.count && nir->values.items[to->values.items[phiCount]].op == (u8)NirOpPhi)
  {
    u32 phi = to->values.items[phiCount];
    const u32* args = nullptr;
    (void)NirOperands(nir, &nir->values.items[phi], &args);
    const NirValue* source = &nir->values.items[args[predIndex]];
    needsTemps = needsTemps || (_isel->live[phi] && source->op == (u8)NirOpPhi && source->block == _to && args[predIndex] != phi);
    phiCount++;
  }
  u32* temps = ARENA_NEW_ARRAY(_isel->arena, u32, phiCount + 1u);
  for (u32 k = 0; k < phiCount; k++)
  {
    u32 phi = to->values.items[k];
    if (!_isel->live[phi])
    {
      continue;
    }
    const NirValue* value = &nir->values.items[phi];
    const u32* args = nullptr;
    (void)NirOperands(nir, value, &args);
    u32 arg = args[predIndex];
    bool is64 = value->type == (u8)NirTypeI64;
    u32 rd = needsTemps ? IselNewVreg(_isel) : _isel->vregs[phi];
    temps[k] = rd;
    if (IselIsConst(_isel, arg))
    {
      IselMaterialize(_isel, rd, IselValue(_isel, arg)->imm, is64);
    }
    else if (arg != phi || needsTemps)
    {
      IselEmitCopy(_isel, is64, rd, IselUse(_isel, arg, false));
    }
  }
  for (u32 k = 0; k < phiCount && needsTemps; k++)
  {
    u32 phi = to->values.items[k];
    if (_isel->live[phi])
    {
      IselEmitCopy(_isel, nir->values.items[phi].type == (u8)NirTypeI64, _isel->vregs[phi], temps[k]);
    }
  }
}

/* A two-way branch, falling through to whichever successor comes next. A comparison used only here is
 * folded in: into cbz or cbnz against zero, else into cmp and b.cond. */
static void IselBranch(Isel* _isel, const NirValue* _value, u32 _block)
{
  const NirBlock* block = &_isel->nir->blocks.items[_block];
  u32 next = _block + 1u;
  bool invert = block->succs[0] == next;
  u32 target = invert ? block->succs[1] : block->succs[0];
  u32 other = invert ? block->succs[0] : block->succs[1];
  u32 condition = _value->operands[0];
  if (_isel->folded[condition])
  {
    const NirValue* compare = IselValue(_isel, condition);
    NirCond cond = (NirCond)compare->cond;
    u32 a = compare->operands[0];
    u32 b = compare->operands[1];
    if (IselIsConst(_isel, a) && !IselIsConst(_isel, b))
    {
      u32 swapped = a;
      a = b;
      b = swapped;
      cond = IselSwapCond(cond);
    }
    bool isEquality = cond == NirCondEq || cond == NirCondNe;
    if (isEquality && IselIsConst(_isel, b) && IselValue(_isel, b)->imm == 0 && !IselIsConst(_isel, a))
    {
      bool branchIfZero = (cond == NirCondEq) != invert;
      bool is64 = IselIs64(_isel, a);
      A64Op op = branchIfZero ? (is64 ? A64OpCBZX : A64OpCBZW) : (is64 ? A64OpCBNZX : A64OpCBNZW);
      A64Insn* insn = IselEmitBranch(_isel, op, target);
      insn->rn = IselUse(_isel, a, false);
    }
    else
    {
      IselCompare(_isel, a, b);
      A64Insn* insn = IselEmitBranch(_isel, A64OpBcc, target);
      insn->cond = (u8)((u32)IselCond(cond) ^ (invert ? 1u : 0u));
    }
  }
  else
  {
    /* The condition is an I32, canonical, so it is nonzero exactly when the C condition holds. */
    A64Insn* insn = IselEmitBranch(_isel, invert ? A64OpCBZW : A64OpCBNZW, target);
    insn->rn = IselUse(_isel, condition, false);
  }
  if (other != next)
  {
    (void)IselEmitBranch(_isel, A64OpB, other);
  }
}

void A64Select(const NirFunc* _nir, Arena* _arena, A64Func* _func)
{
  u32 count = _nir->values.count;
  Isel isel;
  memset(&isel, 0, sizeof isel);
  isel.nir = _nir;
  isel.func = _func;
  isel.arena = _arena;
  _func->callees = _nir->callees.items;
  _func->blockCount = _nir->blocks.count;
  isel.vregs = ARENA_NEW_ARRAY(_arena, u32, count);
  isel.useCounts = ARENA_NEW_ARRAY(_arena, u32, count);
  isel.live = ARENA_NEW_ARRAY(_arena, bool, count);
  isel.foldOperand = ARENA_NEW_ARRAY(_arena, u8, count);
  isel.folded = ARENA_NEW_ARRAY(_arena, bool, count);
  IselAnalyze(&isel);
  /* Every value gets its register first: a phi's argument may be selected after the copy that reads it. */
  for (u32 b = 0; b < _nir->blocks.count; b++)
  {
    const NirBlock* block = &_nir->blocks.items[b];
    for (u32 n = 0; n < block->values.count; n++)
    {
      u32 i = block->values.items[n];
      const NirValue* value = &_nir->values.items[i];
      if (isel.live[i] && !isel.folded[i] && value->type != (u8)NirTypeVoid && value->op != (u8)NirOpConst)
      {
        isel.vregs[i] = IselNewVreg(&isel);
      }
    }
  }
  NC_ASSERT(_nir->blocks.items[0].preds.count == 0); /* nothing branches to the prologue */
  for (u32 b = 0; b < _nir->blocks.count; b++)
  {
    const NirBlock* block = &_nir->blocks.items[b];
    if (b != 0)
    {
      (void)IselEmitBranch(&isel, A64OpLABEL, b);
    }
    for (u32 n = 0; n < block->values.count; n++)
    {
      u32 i = block->values.items[n];
      const NirValue* value = &_nir->values.items[i];
      if (!isel.live[i] || isel.folded[i] || value->op == (u8)NirOpPhi)
      {
        continue;
      }
      if (value->op == (u8)NirOpJump)
      {
        IselPhiCopies(&isel, b, block->succs[0]);
        if (block->succs[0] != b + 1u)
        {
          (void)IselEmitBranch(&isel, A64OpB, block->succs[0]);
        }
      }
      else if (value->op == (u8)NirOpBranch)
      {
        IselBranch(&isel, value, b);
      }
      else
      {
        IselValueInsns(&isel, i);
      }
    }
  }
}
