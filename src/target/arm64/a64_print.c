/* a64_print.c — the listing, in LLVM's syntax with its preferred aliases (Design/06 §5). The aliases
 * follow llvm-objdump 18, so that the listing can be compared with an independent disassembly. */
#include "a64.h"

#include <inttypes.h>

typedef struct A64PrintInfo
{
  const char* mnemonic;
} A64PrintInfo;

static const A64PrintInfo A64_PRINT_INFO[] = {
#define A64_INSN(id, encoding, form, width, mnemonic) {mnemonic},
#include "arm64.def"
#undef A64_INSN
};

static_assert(sizeof A64_PRINT_INFO / sizeof A64_PRINT_INFO[0] == (size_t)A64OpCount, "one row per instruction form");

static const char* const A64_COND_NAMES[] = {"eq", "ne", "hs", "lo", "mi", "pl", "vs", "vc",
                                             "hi", "ls", "ge", "lt", "gt", "le", "al", "nv"};

/* Appends a register. `_isSp` selects sp/wsp for register 31, else xzr/wzr. */
static void A64PrintReg(Buf* _out, u32 _reg, bool _is64, bool _isSp)
{
  if (_reg == A64_REG_ZR)
  {
    BufAppendText(_out, _isSp ? (_is64 ? "sp" : "wsp") : (_is64 ? "xzr" : "wzr"));
  }
  else if (_reg >= A64_FIRST_VREG)
  {
    BufFormat(_out, "%%v%u", (unsigned)(_reg - A64_FIRST_VREG)); /* before allocation, for debugging */
  }
  else
  {
    BufFormat(_out, "%c%u", _is64 ? 'x' : 'w', (unsigned)_reg);
  }
}

static void A64PrintRegs(Buf* _out, bool _is64, u32 _count, const u32* _regs)
{
  for (u32 i = 0; i < _count; i++)
  {
    if (i != 0)
    {
      BufAppendText(_out, ", ");
    }
    A64PrintReg(_out, _regs[i], _is64, false);
  }
}

static void A64PrintSignedHex(Buf* _out, i64 _value)
{
  if (_value < 0)
  {
    BufFormat(_out, "#-0x%" PRIx64, (u64)0 - (u64)_value);
  }
  else
  {
    BufFormat(_out, "#0x%" PRIx64, (u64)_value);
  }
}

/* True if `_value` is one 16-bit chunk at a 16-bit-aligned position (LLVM's isAnyMOVZMovAlias). */
static bool A64IsMovzValue(u64 _value, u32 _bitWidth)
{
  for (u32 shift = 0; shift + 16u <= _bitWidth; shift += 16u)
  {
    if ((_value & ~((u64)0xFFFF << shift)) == 0)
    {
      return true;
    }
  }
  return false;
}

static void A64PrintMovWide(const A64Insn* _insn, Buf* _out, const char* _mnemonic, bool _is64)
{
  u32 bitWidth = _is64 ? 64u : 32u;
  u64 mask = _is64 ? ~(u64)0 : (u64)0xFFFFFFFF;
  u32 shift = (u32)_insn->hw * 16u;
  u64 chunk = (u64)_insn->imm << shift;
  bool zeroShifted = _insn->imm == 0 && shift != 0;
  if (_insn->op == (u16)A64OpMOVZWi || _insn->op == (u16)A64OpMOVZXi)
  {
    if (!zeroShifted)
    {
      BufAppendText(_out, "mov\t");
      A64PrintReg(_out, _insn->rd, _is64, false);
      BufFormat(_out, ", #0x%" PRIx64, chunk);
      return;
    }
  }
  else if (_insn->op == (u16)A64OpMOVNWi || _insn->op == (u16)A64OpMOVNXi)
  {
    u64 value = ~chunk & mask;
    if (!zeroShifted && !A64IsMovzValue(value, bitWidth))
    {
      BufAppendText(_out, "mov\t");
      A64PrintReg(_out, _insn->rd, _is64, false);
      BufAppendText(_out, ", ");
      i64 signedValue = _is64 ? (i64)value : (i64)(i32)(u32)value;
      A64PrintSignedHex(_out, signedValue);
      return;
    }
  }
  BufFormat(_out, "%s\t", _mnemonic);
  A64PrintReg(_out, _insn->rd, _is64, false);
  BufFormat(_out, ", #0x%x", (unsigned)_insn->imm);
  if (shift != 0)
  {
    BufFormat(_out, ", lsl #%u", (unsigned)shift);
  }
}

static void A64PrintBfm(const A64Insn* _insn, Buf* _out, bool _is64)
{
  bool isSigned = _insn->op == (u16)A64OpSBFMWri || _insn->op == (u16)A64OpSBFMXri;
  u32 bitWidth = _is64 ? 64u : 32u;
  u32 immr = _insn->immr;
  u32 imms = _insn->imms;
  const char* mnemonic = nullptr;
  bool narrowSource = false; /* sxtb x0, w1: the extend aliases name the source as a W register */
  i32 first = -1;
  i32 second = -1;
  if (imms == bitWidth - 1u)
  {
    mnemonic = isSigned ? "asr" : "lsr";
    first = (i32)immr;
  }
  else if (!isSigned && imms + 1u == immr)
  {
    mnemonic = "lsl";
    first = (i32)(bitWidth - 1u - imms);
  }
  else if (immr == 0 && (imms == 7u || imms == 15u || (imms == 31u && isSigned && _is64)) && (isSigned || !_is64))
  {
    mnemonic = imms == 7u ? (isSigned ? "sxtb" : "uxtb") : imms == 15u ? (isSigned ? "sxth" : "uxth") : "sxtw";
    narrowSource = true;
  }
  else if (imms >= immr)
  {
    mnemonic = isSigned ? "sbfx" : "ubfx";
    first = (i32)immr;
    second = (i32)(imms - immr + 1u);
  }
  else
  {
    mnemonic = isSigned ? "sbfiz" : "ubfiz";
    first = (i32)(bitWidth - immr);
    second = (i32)(imms + 1u);
  }
  BufFormat(_out, "%s\t", mnemonic);
  A64PrintReg(_out, _insn->rd, _is64, false);
  BufAppendText(_out, ", ");
  A64PrintReg(_out, _insn->rn, _is64 && !narrowSource, false);
  if (first >= 0)
  {
    BufFormat(_out, ", #%d", (int)first);
  }
  if (second >= 0)
  {
    BufFormat(_out, ", #%d", (int)second);
  }
}

/* `[base, #offset]` with LLVM's spelling: sp for register 31, no offset when it is zero. */
static void A64PrintAddress(Buf* _out, u32 _base, i32 _offsetBytes)
{
  BufAppendText(_out, "[");
  A64PrintReg(_out, _base, true, true);
  if (_offsetBytes != 0)
  {
    BufAppendText(_out, ", ");
    A64PrintSignedHex(_out, _offsetBytes);
  }
  BufAppendText(_out, "]");
}

/* A pre-indexed access prints `[base, #offset]!`, a post-indexed one `[base], #offset`. */
static void A64PrintIndexed(Buf* _out, u32 _base, i32 _offsetBytes, bool _isPost)
{
  if (_isPost)
  {
    A64PrintAddress(_out, _base, 0);
    BufAppendText(_out, ", ");
    A64PrintSignedHex(_out, _offsetBytes);
  }
  else
  {
    A64PrintAddress(_out, _base, _offsetBytes);
    BufAppendText(_out, "!");
  }
}

void A64Print(const A64Func* _func, const A64Insn* _insn, Buf* _out)
{
  NC_ASSERT(_insn->op < (u16)A64OpCount);
  A64Op op = (A64Op)_insn->op;
  bool is64 = A64Is64(op);
  const char* mnemonic = A64_PRINT_INFO[op].mnemonic;
  switch (A64FormOf(op))
  {
  case A64FormRrr:
  {
    bool rnZr = _insn->rn == A64_REG_ZR;
    if ((op == A64OpSUBWrs || op == A64OpSUBXrs) && rnZr)
    {
      BufAppendText(_out, "neg\t");
      A64PrintRegs(_out, is64, 2, (const u32[]){_insn->rd, _insn->rm});
    }
    else if ((op == A64OpSUBSWrs || op == A64OpSUBSXrs) && _insn->rd == A64_REG_ZR)
    {
      BufAppendText(_out, "cmp\t");
      A64PrintRegs(_out, is64, 2, (const u32[]){_insn->rn, _insn->rm});
    }
    else if ((op == A64OpORRWrs || op == A64OpORRXrs) && rnZr)
    {
      BufAppendText(_out, "mov\t");
      A64PrintRegs(_out, is64, 2, (const u32[]){_insn->rd, _insn->rm});
    }
    else if ((op == A64OpORNWrs || op == A64OpORNXrs) && rnZr)
    {
      BufAppendText(_out, "mvn\t");
      A64PrintRegs(_out, is64, 2, (const u32[]){_insn->rd, _insn->rm});
    }
    else
    {
      BufFormat(_out, "%s\t", mnemonic);
      A64PrintRegs(_out, is64, 3, (const u32[]){_insn->rd, _insn->rn, _insn->rm});
    }
    break;
  }
  case A64FormRrrr:
    if (_insn->ra == A64_REG_ZR)
    {
      BufAppendText(_out, op == A64OpMADDWrrr || op == A64OpMADDXrrr ? "mul\t" : "mneg\t");
      A64PrintRegs(_out, is64, 3, (const u32[]){_insn->rd, _insn->rn, _insn->rm});
    }
    else
    {
      BufFormat(_out, "%s\t", mnemonic);
      A64PrintRegs(_out, is64, 4, (const u32[]){_insn->rd, _insn->rn, _insn->rm, _insn->ra});
    }
    break;
  case A64FormRri12:
  {
    bool isCompare = (op == A64OpSUBSWri || op == A64OpSUBSXri) && _insn->rd == A64_REG_ZR;
    bool isAdd = op == A64OpADDWri || op == A64OpADDXri;
    if (isAdd && _insn->imm == 0 && (_insn->rd == A64_REG_ZR || _insn->rn == A64_REG_ZR))
    {
      /* mov to or from sp is add #0 */
      BufAppendText(_out, "mov\t");
      A64PrintReg(_out, _insn->rd, is64, true);
      BufAppendText(_out, ", ");
      A64PrintReg(_out, _insn->rn, is64, true);
      break;
    }
    if (isCompare)
    {
      BufAppendText(_out, "cmp\t");
    }
    else
    {
      BufFormat(_out, "%s\t", mnemonic);
      /* add and sub name register 31 as sp in rd; subs names it as the zero register */
      A64PrintReg(_out, _insn->rd, is64, op != A64OpSUBSWri && op != A64OpSUBSXri);
      BufAppendText(_out, ", ");
    }
    A64PrintReg(_out, _insn->rn, is64, true);
    BufFormat(_out, ", #0x%x", (unsigned)_insn->imm);
    break;
  }
  case A64FormCsel:
  {
    bool isSet =
      (op == A64OpCSINCWr || op == A64OpCSINCXr) && _insn->rn == A64_REG_ZR && _insn->rm == A64_REG_ZR && _insn->cond < (u8)A64CondAl;
    if (isSet)
    {
      BufAppendText(_out, "cset\t");
      A64PrintReg(_out, _insn->rd, is64, false);
      BufFormat(_out, ", %s", A64_COND_NAMES[_insn->cond ^ 1u]);
    }
    else
    {
      BufFormat(_out, "%s\t", mnemonic);
      A64PrintRegs(_out, is64, 3, (const u32[]){_insn->rd, _insn->rn, _insn->rm});
      BufFormat(_out, ", %s", A64_COND_NAMES[_insn->cond & 15u]);
    }
    break;
  }
  case A64FormMovWide:
    A64PrintMovWide(_insn, _out, mnemonic, is64);
    break;
  case A64FormBfm:
    A64PrintBfm(_insn, _out, is64);
    break;
  case A64FormLdrUi:
  case A64FormStrUi:
    BufFormat(_out, "%s\t", mnemonic);
    A64PrintReg(_out, _insn->rd, is64, false);
    BufAppendText(_out, ", ");
    A64PrintAddress(_out, _insn->rn, (i32)(_insn->imm * (is64 ? 8u : 4u)));
    break;
  case A64FormPair:
  {
    BufFormat(_out, "%s\t", mnemonic);
    A64PrintRegs(_out, true, 2, (const u32[]){_insn->rd, _insn->rm});
    BufAppendText(_out, ", ");
    i32 offsetBytes = (i32)_insn->imm * 8;
    if (op == A64OpSTPXi || op == A64OpLDPXi)
    {
      A64PrintAddress(_out, _insn->rn, offsetBytes);
    }
    else
    {
      A64PrintIndexed(_out, _insn->rn, offsetBytes, op == A64OpLDPXpost);
    }
    break;
  }
  case A64FormPrePost:
    BufFormat(_out, "%s\t", mnemonic);
    A64PrintReg(_out, _insn->rd, true, false);
    BufAppendText(_out, ", ");
    A64PrintIndexed(_out, _insn->rn, (i32)_insn->imm, op == A64OpLDRXpost);
    break;
  case A64FormCall:
    NC_ASSERT(_func != nullptr && _func->callees != nullptr);
    BufFormat(_out, "%s\t%s", mnemonic, _func->callees[_insn->imm].name);
    break;
  case A64FormBranch:
  case A64FormCondBranch:
  case A64FormCmpBranch:
    NC_ASSERT(_func != nullptr);
    if (op == A64OpBcc)
    {
      BufFormat(_out, "b.%s\t", A64_COND_NAMES[_insn->cond & 15u]);
    }
    else
    {
      BufFormat(_out, "%s\t", mnemonic);
    }
    if (A64FormOf(op) == A64FormCmpBranch)
    {
      A64PrintReg(_out, _insn->rn, is64, false);
      BufAppendText(_out, ", ");
    }
    BufFormat(_out, ".LBB%u_%u", (unsigned)_func->ordinal, (unsigned)_insn->target);
    break;
  case A64FormNone:
    BufAppendText(_out, mnemonic);
    break;
  default:
    NC_ASSERT(false);
    break;
  }
}
