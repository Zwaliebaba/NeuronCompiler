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
  A64FormStrUi,
  A64FormPair,
  A64FormPrePost,
  A64FormCall,
  A64FormBranch,
  A64FormCondBranch,
  A64FormCmpBranch,
  A64FormNone,
  A64FormLabel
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
  A64_REG_FP = 29,             /* x29, the frame pointer */
  A64_REG_LR = 30,             /* x30, the link register */
  A64_REG_ZR = 31,             /* xzr/wzr, or sp/wsp where the operand position means the stack pointer */
  A64_FIRST_VREG = 64,         /* registers from here on are virtual */
  A64_ARG_REGS = 8,            /* x0–x7 pass the first eight arguments (Design/07 §2) */
  A64_CALLER_SAVED_REGS = 16,  /* x0–x15 are allocated freely; x16–x18 are never allocated */
  A64_FIRST_CALLEE_SAVED = 19, /* x19–x28 are allocated too, and saved by the frame (Design/09 §2) */
  A64_CALLEE_SAVED_REGS = 10,
  A64_XDATA_MAX_WORDS = 8, /* the largest .xdata record a frame can need (Design/09 §4) */
  A64_FLAG_COPY = 1,       /* a value copy, deleted when its source and destination coincide */
  A64_FLAG_INCOMING = 2    /* a load from the caller's argument area: imm is the byte offset from sp on entry */
};

typedef enum A64UnwindKind
{
  A64UnwindKindNone,   /* a leaf without a frame: no .pdata */
  A64UnwindKindPacked, /* the .pdata entry holds packed unwind data */
  A64UnwindKindFull    /* the .pdata entry points at an .xdata record */
} A64UnwindKind;

typedef struct A64Insn
{
  u16 op;  /* A64Op */
  u8 cond; /* A64Cond, for Csel */
  u8 flags;
  u32 rd;
  u32 rn;
  u32 rm;
  u32 ra;
  u32 imm;        /* imm12, imm16, the scaled imm12 of a load or store, the signed scaled imm7 of a pair, the
                   signed imm9 of a pre- or post-indexed access, the callee's index for BL, or a branch's
                   signed offset in words once the frame is finished */
  u32 target;     /* a branch or a Label: the block, numbered as in NIR */
  u8 hw;          /* MovWide: the shift in 16-bit steps */
  u8 immr;        /* Bfm */
  u8 imms;        /* Bfm */
  u8 argRegCount; /* BL: the argument registers it reads, x0 upward */
} A64Insn;

typedef VEC(A64Insn) A64InsnVec;

/* A block that is a branch target begins at instruction `wordIndex`; the listing names it. */
typedef struct A64Label
{
  u32 block;
  u32 wordIndex;
} A64Label;

typedef VEC(A64Label) A64LabelVec;

typedef struct A64Func
{
  A64InsnVec insns;
  u32 nextVreg;
  u32 blockCount;           /* isel: the NIR blocks, which the Label instructions number */
  u32 ordinal;              /* the function's position in the unit, for its block labels' names */
  A64LabelVec labels;       /* frame: the branch targets, in order */
  const NirCallee* callees; /* BL's imm indexes these: the NIR function's callees */
  bool hasCalls;
  u32 outgoingBytes;    /* isel: the stack arguments of the largest call */
  u32 calleeSavedCount; /* allocation: x19 upward are used, so the frame saves them */
  u32 spillSlotCount;   /* allocation: 8-byte slots at [x29, #16] upward */
  u32 frameBytes;       /* frame: what the prologue subtracts from sp in all */
  u8 unwindKind;        /* frame: A64UnwindKind */
  u32 packedUnwind;     /* frame: the second word of the .pdata entry, for A64UnwindKindPacked */
  u32 xdataWordCount;   /* frame: the .xdata record, for A64UnwindKindFull */
  u32 xdata[A64_XDATA_MAX_WORDS];
} A64Func;

void A64FuncInit(A64Func* _func);
void A64FuncFree(A64Func* _func);
A64Form A64FormOf(A64Op _op);
bool A64Is64(A64Op _op);

/* Selects instructions for a verified NIR function. Side tables live in `_arena`. */
void A64Select(const NirFunc* _nir, Arena* _arena, A64Func* _func);
/* Assigns physical registers to every virtual register, spilling where they run out (Design/06 §4). */
void A64Allocate(A64Func* _func, Arena* _arena);
/* Adds the prologue and epilogue, places the stack slots and derives the unwind data (Design/09).
 * Returns false after reporting NC2031 if the frame would need stack probes. */
bool A64FinishFrame(A64Func* _func, Diag* _diag, const char* _sourceName, const char* _funcName);

/* Encodes one instruction with physical registers. A BL encodes with a zero offset, for a relocation;
 * a branch with its resolved offset. */
u32 A64Encode(const A64Insn* _insn);
/* Appends one instruction in LLVM's syntax with its preferred aliases (Design/06 §5). `_func` names
 * the callee of a BL and, with its ordinal, the label a branch goes to. */
void A64Print(const A64Func* _func, const A64Insn* _insn, Buf* _out);

#endif
