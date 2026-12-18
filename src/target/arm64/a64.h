/* a64.h — AArch64 machine IR, instruction selection, register allocation, encoding and listing
 * (Design/06). The back end sees NIR, never the AST. */
#ifndef NC_A64_H
#define NC_A64_H

#include "../../core/arena.h"
#include "../../core/buf.h"
#include "../../core/core.h"
#include "../../core/diag.h"
#include "../../core/vec.h"
#include "../../ir/nir.h"

typedef enum A64Op
{
#define A64_INSN(id, encoding, form, width, mnemonic) A64Op##id,
#include "arm64.def"
#undef A64_INSN
  A64OpCount
} A64Op;

typedef enum A64Form
{
  A64FormRrr,
  A64FormRrrr,
  A64FormRri12,
  A64FormCsel,
  A64FormMovWide,
  A64FormBfm,
  A64FormLdrUi,
  A64FormNone
} A64Form;

/* Condition codes, in their encoding order; the inverse of a condition is `cond ^ 1`. */
typedef enum A64Cond
{
  A64CondEq,
  A64CondNe,
  A64CondHs,
  A64CondLo,
  A64CondMi,
  A64CondPl,
  A64CondVs,
  A64CondVc,
  A64CondHi,
  A64CondLs,
  A64CondGe,
  A64CondLt,
  A64CondGt,
  A64CondLe,
  A64CondAl,
  A64CondNv
} A64Cond;

enum
{
  A64_REG_ZR = 31,           /* xzr/wzr, or sp/wsp where the operand position means the stack pointer */
  A64_FIRST_VREG = 64,       /* registers from here on are virtual */
  A64_ALLOCATABLE_REGS = 16, /* x0–x15: x16–x18 are never used and x19+ need a frame (Design/06 §4) */
  A64_FLAG_COPY = 1          /* a value copy, deleted when its source and destination coincide */
};

typedef struct A64Insn
{
  u16 op;  /* A64Op */
  u8 cond; /* A64Cond, for Csel */
  u8 flags;
  u32 rd;
  u32 rn;
  u32 rm;
  u32 ra;
  u32 imm; /* imm12, imm16, or the scaled imm12 of a load */
  u8 hw;   /* MovWide: the shift in 16-bit steps */
  u8 immr; /* Bfm */
  u8 imms; /* Bfm */
} A64Insn;

typedef VEC(A64Insn) A64InsnVec;

typedef struct A64Func
{
  A64InsnVec insns;
  u32 nextVreg;
} A64Func;

void A64FuncInit(A64Func* _func);
void A64FuncFree(A64Func* _func);
A64Form A64FormOf(A64Op _op);
bool A64Is64(A64Op _op);

/* Selects instructions for a verified NIR function. Side tables live in `_arena`. */
void A64Select(const NirFunc* _nir, Arena* _arena, A64Func* _func);
/* Assigns physical registers. Returns false after reporting NC2030 if 16 registers are not enough. */
bool A64Allocate(A64Func* _func, Arena* _arena, Diag* _diag, const char* _sourceName, const char* _funcName);

/* Encodes one instruction with physical registers. */
u32 A64Encode(const A64Insn* _insn);
/* Appends one instruction in LLVM's syntax with its preferred aliases (Design/06 §5). */
void A64Print(const A64Insn* _insn, Buf* _out);

#endif
