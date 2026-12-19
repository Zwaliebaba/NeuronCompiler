/* a64_enc.c — the instruction table and the encoder (Design/06 §1, §5). */
#include "a64.h"

#include <string.h>

typedef struct A64InsnInfo
{
  u32 encoding;
  u8 form; /* A64Form */
  u8 is64;
} A64InsnInfo;

enum
{
  A64_WIDTH_W = 0,
  A64_WIDTH_X = 1
};

static const A64InsnInfo A64_INSN_INFO[] = {
#define A64_INSN(id, encoding, form, width, mnemonic) {(u32)(encoding), (u8)A64Form##form, (u8)A64_WIDTH_##width},
#include "arm64.def"
#undef A64_INSN
};

static_assert(sizeof A64_INSN_INFO / sizeof A64_INSN_INFO[0] == (size_t)A64OpCount, "one row per instruction form");

void A64FuncInit(A64Func* _func)
{
  memset(_func, 0, sizeof *_func);
  _func->nextVreg = A64_FIRST_VREG;
}

void A64FuncFree(A64Func* _func)
{
  VEC_FREE(&_func->insns);
  VEC_FREE(&_func->labels);
}

A64Form A64FormOf(A64Op _op)
{
  NC_ASSERT((u32)_op < (u32)A64OpCount);
  return (A64Form)A64_INSN_INFO[_op].form;
}

bool A64Is64(A64Op _op)
{
  NC_ASSERT((u32)_op < (u32)A64OpCount);
  return A64_INSN_INFO[_op].is64 != 0;
}

static u32 A64Reg(u32 _reg)
{
  NC_ASSERT(_reg <= A64_REG_ZR); /* allocation has replaced every virtual register */
  return _reg;
}

u32 A64Encode(const A64Insn* _insn)
{
  NC_ASSERT(_insn->op < (u16)A64OpCount);
  const A64InsnInfo* info = &A64_INSN_INFO[_insn->op];
  u32 bitWidth = info->is64 ? 64u : 32u;
  u32 word = info->encoding;
  switch ((A64Form)info->form)
  {
  case A64FormRrr:
    word |= A64Reg(_insn->rm) << 16 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormRrrr:
    word |= A64Reg(_insn->rm) << 16 | A64Reg(_insn->ra) << 10 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormRri12:
  case A64FormLdrUi:
  case A64FormStrUi:
    NC_ASSERT(NcFitsUnsigned(_insn->imm, 12));
    word |= _insn->imm << 10 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormPair:
    NC_ASSERT(NcFitsSigned((i32)_insn->imm, 7));
    word |= (_insn->imm & 0x7Fu) << 15 | A64Reg(_insn->rm) << 10 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormPrePost:
    NC_ASSERT(NcFitsSigned((i32)_insn->imm, 9));
    word |= (_insn->imm & 0x1FFu) << 12 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormCall:
    break; /* imm26 is zero: the IMAGE_REL_ARM64_BRANCH26 relocation supplies the offset */
  case A64FormBranch:
    NC_ASSERT(NcFitsSigned((i32)_insn->imm, 26));
    word |= _insn->imm & 0x3FFFFFFu;
    break;
  case A64FormCondBranch:
    NC_ASSERT(NcFitsSigned((i32)_insn->imm, 19) && _insn->cond <= (u8)A64CondNv);
    word |= (_insn->imm & 0x7FFFFu) << 5 | (u32)_insn->cond;
    break;
  case A64FormCmpBranch:
    NC_ASSERT(NcFitsSigned((i32)_insn->imm, 19));
    word |= (_insn->imm & 0x7FFFFu) << 5 | A64Reg(_insn->rn);
    break;
  case A64FormCsel:
    NC_ASSERT(_insn->cond <= (u8)A64CondNv);
    word |= A64Reg(_insn->rm) << 16 | (u32)_insn->cond << 12 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormMovWide:
    NC_ASSERT(NcFitsUnsigned(_insn->imm, 16) && (u32)_insn->hw < bitWidth / 16u);
    word |= (u32)_insn->hw << 21 | _insn->imm << 5 | A64Reg(_insn->rd);
    break;
  case A64FormBfm:
    NC_ASSERT((u32)_insn->immr < bitWidth && (u32)_insn->imms < bitWidth);
    word |= (u32)_insn->immr << 16 | (u32)_insn->imms << 10 | A64Reg(_insn->rn) << 5 | A64Reg(_insn->rd);
    break;
  case A64FormNone:
    break;
  default:
    NC_ASSERT(false);
    break;
  }
  return word;
}
