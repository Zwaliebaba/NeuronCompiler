/* a64_frame.c — the frame: prologue, epilogue, stack slots and unwind data, derived together so that
 * they cannot disagree (Design/09).
 *
 * A function that calls, uses x19–x28 or spills gets a chained frame in the shape the packed unwind
 * format describes, with CR = 11:
 *
 *     caller's sp ->  x19 ... x(18 + n)        saveBytes = align16(8n)
 *                     spill slots              [x29, #16] upward
 *     x29 ---------->  x29, x30                localBytes = align16(16 + 8 * slots)
 *                     outgoing arguments       outBytes, only below a full .xdata record
 *     sp ----------->
 *
 * Without an outgoing area the .pdata entry holds packed unwind data; with one, it points at an .xdata
 * record whose epilogue begins with `mov sp, x29`. Every function has one epilogue, at its end. A leaf
 * that needs none of this has no frame and no .pdata: the unwinder then takes the return address from
 * x30 (Design/09 §1). */
#include "a64.h"

#include <string.h>

enum
{
  FRAME_LIMIT_BYTES = 4096,           /* a larger frame needs stack probes (__chkstk), which M3 does not emit */
  FRAME_SHORT_RECORD_MAX_BYTES = 496, /* stp x29, x30, [sp, #-n]! and ldp x29, x30, [sp], #n both reach this */
  FRAME_PACKED_MAX_WORDS = 2047,      /* the packed FunctionLength field is 11 bits */
  FRAME_XDATA_MAX_WORDS = 0x3FFFF,    /* the .xdata FunctionLength field is 18 bits */
  FRAME_MAX_CODE_BYTES = 24,
  UNWIND_SET_FP = 0xE1,
  UNWIND_END = 0xE4,
  UNWIND_NOP = 0xE3
};

typedef struct FrameLayout
{
  u32 regCount; /* x19 upward */
  u32 saveBytes;
  u32 localBytes;
  u32 outBytes;
  bool isFull; /* an .xdata record rather than packed data */
} FrameLayout;

static u32 FrameAlign16(u32 _bytes)
{
  return (_bytes + 15u) & ~15u;
}

static void FrameEmit(A64InsnVec* _out, A64Op _op, u32 _rd, u32 _rm, u32 _rn, u32 _imm)
{
  A64Insn insn;
  memset(&insn, 0, sizeof insn);
  insn.op = (u16)_op;
  insn.rd = _rd;
  insn.rn = _rn;
  insn.rm = _rm;
  insn.ra = A64_REG_ZR;
  insn.imm = _imm;
  VEC_PUSH(_out, insn);
}

/* The signed immediate of a pair, scaled by 8, or of an indexed access, in bytes, as the field holds it. */
static u32 FrameSigned(i32 _value)
{
  return (u32)_value;
}

static void FramePrologue(const FrameLayout* _layout, A64InsnVec* _out)
{
  u32 n = _layout->regCount;
  if (n == 1u)
  {
    FrameEmit(_out, A64OpSTRXpre, A64_FIRST_CALLEE_SAVED, A64_REG_ZR, A64_REG_ZR, FrameSigned(-(i32)_layout->saveBytes));
  }
  else if (n >= 2u)
  {
    FrameEmit(_out, A64OpSTPXpre, A64_FIRST_CALLEE_SAVED, A64_FIRST_CALLEE_SAVED + 1u, A64_REG_ZR,
              FrameSigned(-(i32)(_layout->saveBytes / 8u)));
    u32 k = 2;
    for (; k + 1u < n; k += 2u)
    {
      FrameEmit(_out, A64OpSTPXi, A64_FIRST_CALLEE_SAVED + k, A64_FIRST_CALLEE_SAVED + k + 1u, A64_REG_ZR, k);
    }
    if (k < n)
    {
      FrameEmit(_out, A64OpSTRXui, A64_FIRST_CALLEE_SAVED + k, A64_REG_ZR, A64_REG_ZR, k);
    }
  }
  if (_layout->localBytes <= FRAME_SHORT_RECORD_MAX_BYTES)
  {
    FrameEmit(_out, A64OpSTPXpre, A64_REG_FP, A64_REG_LR, A64_REG_ZR, FrameSigned(-(i32)(_layout->localBytes / 8u)));
  }
  else
  {
    FrameEmit(_out, A64OpSUBXri, A64_REG_ZR, A64_REG_ZR, A64_REG_ZR, _layout->localBytes);
    FrameEmit(_out, A64OpSTPXi, A64_REG_FP, A64_REG_LR, A64_REG_ZR, 0);
  }
  FrameEmit(_out, A64OpADDXri, A64_REG_FP, A64_REG_ZR, A64_REG_ZR, 0); /* mov x29, sp */
  if (_layout->outBytes != 0)
  {
    FrameEmit(_out, A64OpSUBXri, A64_REG_ZR, A64_REG_ZR, A64_REG_ZR, _layout->outBytes);
  }
}

/* The prologue in reverse, instruction for instruction, so that each matches an unwind code. */
static void FrameEpilogue(const FrameLayout* _layout, A64InsnVec* _out)
{
  if (_layout->isFull)
  {
    FrameEmit(_out, A64OpADDXri, A64_REG_ZR, A64_REG_ZR, A64_REG_FP, 0); /* mov sp, x29 */
  }
  if (_layout->localBytes <= FRAME_SHORT_RECORD_MAX_BYTES)
  {
    FrameEmit(_out, A64OpLDPXpost, A64_REG_FP, A64_REG_LR, A64_REG_ZR, _layout->localBytes / 8u);
  }
  else
  {
    FrameEmit(_out, A64OpLDPXi, A64_REG_FP, A64_REG_LR, A64_REG_ZR, 0);
    FrameEmit(_out, A64OpADDXri, A64_REG_ZR, A64_REG_ZR, A64_REG_ZR, _layout->localBytes);
  }
  u32 n = _layout->regCount;
  if (n == 1u)
  {
    FrameEmit(_out, A64OpLDRXpost, A64_FIRST_CALLEE_SAVED, A64_REG_ZR, A64_REG_ZR, _layout->saveBytes);
  }
  else if (n >= 2u)
  {
    u32 pairsEnd = 2;
    while (pairsEnd + 1u < n)
    {
      pairsEnd += 2u;
    }
    if (pairsEnd < n)
    {
      FrameEmit(_out, A64OpLDRXui, A64_FIRST_CALLEE_SAVED + pairsEnd, A64_REG_ZR, A64_REG_ZR, pairsEnd);
    }
    for (u32 k = pairsEnd; k > 2u; k -= 2u)
    {
      FrameEmit(_out, A64OpLDPXi, A64_FIRST_CALLEE_SAVED + k - 2u, A64_FIRST_CALLEE_SAVED + k - 1u, A64_REG_ZR, k - 2u);
    }
    FrameEmit(_out, A64OpLDPXpost, A64_FIRST_CALLEE_SAVED, A64_FIRST_CALLEE_SAVED + 1u, A64_REG_ZR, _layout->saveBytes / 8u);
  }
}

/* ---- Unwind codes (Design/09 §4) ---- */

typedef struct FrameCodes
{
  u8 bytes[FRAME_MAX_CODE_BYTES];
  u32 count;
} FrameCodes;

static void FrameCode8(FrameCodes* _codes, u32 _code)
{
  NC_ASSERT(_codes->count < FRAME_MAX_CODE_BYTES && _code <= 0xFFu);
  _codes->bytes[_codes->count++] = (u8)_code;
}

/* Codes of two bytes are stored most significant byte first. */
static void FrameCode16(FrameCodes* _codes, u32 _code)
{
  FrameCode8(_codes, _code >> 8);
  FrameCode8(_codes, _code & 0xFFu);
}

static void FrameCodeAlloc(FrameCodes* _codes, u32 _bytes)
{
  u32 units = _bytes / 16u;
  if (units < 32u)
  {
    FrameCode8(_codes, units); /* alloc_s */
  }
  else
  {
    NC_ASSERT(units < 2048u);
    FrameCode16(_codes, 0xC000u | units); /* alloc_m */
  }
}

/* The prologue's codes in reverse order of execution, which is also the epilogue's order. Returns the
 * index of the first code the epilogue shares. */
static u32 FrameUnwindCodes(const FrameLayout* _layout, FrameCodes* _codes)
{
  u32 epilogueStart = 0;
  if (_layout->outBytes != 0)
  {
    FrameCodeAlloc(_codes, _layout->outBytes);
    epilogueStart = _codes->count; /* the epilogue's mov sp, x29 undoes it */
  }
  FrameCode8(_codes, UNWIND_SET_FP);
  if (_layout->localBytes <= FRAME_SHORT_RECORD_MAX_BYTES)
  {
    FrameCode8(_codes, 0x80u | (_layout->localBytes / 8u - 1u)); /* save_fplr_x */
  }
  else
  {
    FrameCode8(_codes, 0x40u); /* save_fplr at [sp] */
    FrameCodeAlloc(_codes, _layout->localBytes);
  }
  u32 n = _layout->regCount;
  if (n == 1u)
  {
    FrameCode16(_codes, 0xD400u | (_layout->saveBytes / 8u - 1u)); /* save_reg_x x19 */
  }
  else if (n >= 2u)
  {
    u32 pairsEnd = 2;
    while (pairsEnd + 1u < n)
    {
      pairsEnd += 2u;
    }
    if (pairsEnd < n)
    {
      FrameCode16(_codes, 0xD000u | pairsEnd << 6 | pairsEnd); /* save_reg x(19 + k) at [sp, #8k] */
    }
    for (u32 k = pairsEnd; k > 2u; k -= 2u)
    {
      FrameCode16(_codes, 0xC800u | (k - 2u) << 6 | (k - 2u)); /* save_regp */
    }
    FrameCode8(_codes, 0x20u | _layout->saveBytes / 8u); /* save_r19r20_x */
  }
  FrameCode8(_codes, UNWIND_END);
  return epilogueStart;
}

static void FrameUnwind(A64Func* _func, const FrameLayout* _layout)
{
  u32 wordCount = _func->insns.count;
  if (!_layout->isFull)
  {
    /* Flag 1, FunctionLength, RegF 0, RegI, H 0, CR 3 (chained), FrameSize. */
    u32 frameUnits = (_layout->saveBytes + _layout->localBytes) / 16u;
    _func->unwindKind = (u8)A64UnwindKindPacked;
    _func->packedUnwind = 1u | wordCount << 2 | _layout->regCount << 16 | 3u << 21 | frameUnits << 23;
    return;
  }
  FrameCodes codes;
  memset(&codes, 0, sizeof codes);
  u32 epilogueStart = FrameUnwindCodes(_layout, &codes);
  while (codes.count % 4u != 0)
  {
    FrameCode8(&codes, UNWIND_NOP);
  }
  u32 codeWords = codes.count / 4u;
  NC_ASSERT(wordCount <= FRAME_XDATA_MAX_WORDS && codeWords + 1u <= A64_XDATA_MAX_WORDS && epilogueStart < 32u);
  /* E = 1: one epilogue, at the end, whose codes begin at epilogueStart (Design/09 §4). */
  _func->xdata[0] = wordCount | 1u << 21 | epilogueStart << 22 | codeWords << 27;
  for (u32 i = 0; i < codes.count; i++)
  {
    u32 word = 1u + i / 4u;
    u32 shift = 8u * (i % 4u);
    _func->xdata[word] = (i % 4u == 0 ? 0u : _func->xdata[word]) | (u32)codes.bytes[i] << shift;
  }
  _func->xdataWordCount = 1u + codeWords;
  _func->unwindKind = (u8)A64UnwindKindFull;
}

typedef VEC(u32) FrameWordVec;

/* Removes the Label instructions and records, by block, the index of the instruction each one marked. */
static void FrameStripLabels(A64Func* _func, FrameWordVec* _blockStart)
{
  for (u32 b = 0; b < _func->blockCount; b++)
  {
    VEC_PUSH(_blockStart, UINT32_MAX);
  }
  u32 kept = 0;
  for (u32 i = 0; i < _func->insns.count; i++)
  {
    A64Insn insn = _func->insns.items[i];
    if (insn.op == (u16)A64OpLABEL)
    {
      NC_ASSERT(insn.target < _blockStart->count);
      _blockStart->items[insn.target] = kept;
      continue;
    }
    _func->insns.items[kept++] = insn;
  }
  _func->insns.count = kept;
}

/* Gives each branch its offset in words, now that the prologue has moved the body by `_bodyStart` and
 * the epilogue sits in front of the final ret, and lists the blocks that are branched to. */
static void FrameResolveBranches(A64Func* _func, const FrameWordVec* _blockStart, u32 _bodyStart)
{
  for (u32 i = 0; i < _func->insns.count; i++)
  {
    A64Insn* insn = &_func->insns.items[i];
    A64Form form = A64FormOf((A64Op)insn->op);
    if (form != A64FormBranch && form != A64FormCondBranch && form != A64FormCmpBranch)
    {
      continue;
    }
    NC_ASSERT(insn->target < _blockStart->count && _blockStart->items[insn->target] != UINT32_MAX);
    u32 targetWord = _bodyStart + _blockStart->items[insn->target];
    insn->imm = targetWord - i; /* a signed offset in two's complement */
    /* A conditional branch reaches 1 MiB either way; no function is that large yet (Design/06 §5). */
    NC_ASSERT(form == A64FormBranch || NcFitsSigned((i32)insn->imm, 19));
  }
  for (u32 b = 0; b < _blockStart->count; b++)
  {
    bool isTarget = false;
    for (u32 i = 0; i < _func->insns.count && !isTarget; i++)
    {
      A64Form form = A64FormOf((A64Op)_func->insns.items[i].op);
      isTarget = (form == A64FormBranch || form == A64FormCondBranch || form == A64FormCmpBranch) && _func->insns.items[i].target == b;
    }
    if (isTarget)
    {
      A64Label label = {b, _bodyStart + _blockStart->items[b]};
      VEC_PUSH(&_func->labels, label);
    }
  }
}

bool A64FinishFrame(A64Func* _func, Diag* _diag, const char* _sourceName, const char* _funcName)
{
  FrameWordVec blockStart = {0};
  FrameStripLabels(_func, &blockStart);
  NC_ASSERT(_func->insns.count != 0 && _func->insns.items[_func->insns.count - 1u].op == (u16)A64OpRET);
  FrameLayout layout;
  memset(&layout, 0, sizeof layout);
  bool framed = _func->hasCalls || _func->calleeSavedCount != 0 || _func->spillSlotCount != 0;
  if (framed)
  {
    layout.regCount = _func->calleeSavedCount;
    layout.saveBytes = FrameAlign16(8u * layout.regCount);
    layout.localBytes = FrameAlign16(16u + 8u * _func->spillSlotCount);
    if (layout.localBytes == FRAME_SHORT_RECORD_MAX_BYTES + 16u)
    {
      layout.localBytes += 16u; /* 512 is too far for ldp's post-index: take the long form */
    }
    layout.outBytes = _func->outgoingBytes;
  }
  NC_ASSERT(layout.regCount <= A64_CALLEE_SAVED_REGS && layout.outBytes % 16u == 0);
  u32 frameBytes = layout.saveBytes + layout.localBytes + layout.outBytes;
  u32 incomingBase = layout.saveBytes + layout.localBytes; /* from x29, or from sp without a frame */
  u32 neededBytes = frameBytes;
  for (u32 i = 0; i < _func->insns.count; i++)
  {
    const A64Insn* insn = &_func->insns.items[i];
    if ((insn->flags & A64_FLAG_INCOMING) != 0)
    {
      u32 scale = A64Is64((A64Op)insn->op) ? 8u : 4u;
      u32 endBytes = incomingBase + insn->imm + 8u;
      if ((incomingBase + insn->imm) / scale >= 4096u && endBytes > neededBytes)
      {
        neededBytes = endBytes; /* beyond the reach of a scaled 12-bit offset */
      }
    }
  }
  if (frameBytes >= FRAME_LIMIT_BYTES || neededBytes != frameBytes)
  {
    DiagReport(_diag, _sourceName, 0, 0, DiagIdFrameTooLarge, _funcName, (unsigned)(neededBytes > frameBytes ? neededBytes : frameBytes));
    VEC_FREE(&blockStart);
    return false;
  }

  A64InsnVec out = {0};
  if (framed)
  {
    FramePrologue(&layout, &out);
  }
  u32 bodyStart = out.count;
  for (u32 i = 0; i + 1u < _func->insns.count; i++)
  {
    A64Insn insn = _func->insns.items[i];
    if ((insn.flags & A64_FLAG_INCOMING) != 0)
    {
      u32 scale = A64Is64((A64Op)insn.op) ? 8u : 4u;
      insn.rn = framed ? (u32)A64_REG_FP : (u32)A64_REG_ZR;
      insn.imm = (incomingBase + insn.imm) / scale;
      insn.flags = 0;
    }
    VEC_PUSH(&out, insn);
  }
  if (framed)
  {
    u32 packedCount = out.count + 1u; /* the epilogue below, without mov sp, x29, and the ret */
    packedCount += layout.localBytes <= FRAME_SHORT_RECORD_MAX_BYTES ? 1u : 2u;
    packedCount += layout.regCount == 0 ? 0u : 1u + (layout.regCount - 1u) / 2u;
    layout.isFull = layout.outBytes != 0 || packedCount > FRAME_PACKED_MAX_WORDS;
    FrameEpilogue(&layout, &out);
  }
  VEC_PUSH(&out, _func->insns.items[_func->insns.count - 1u]);
  VEC_FREE(&_func->insns);
  _func->insns = out;
  FrameResolveBranches(_func, &blockStart, bodyStart);
  VEC_FREE(&blockStart);
  _func->frameBytes = frameBytes;
  _func->unwindKind = (u8)A64UnwindKindNone;
  if (framed)
  {
    NC_ASSERT(layout.isFull || _func->insns.count <= FRAME_PACKED_MAX_WORDS);
    FrameUnwind(_func, &layout);
  }
  return true;
}
