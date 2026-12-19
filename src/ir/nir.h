/* nir.h — NIR, the typed SSA intermediate representation (Design/05). */
#ifndef NC_NIR_H
#define NC_NIR_H

#include "../core/buf.h"
#include "../core/core.h"
#include "../core/vec.h"

typedef enum NirOp
{
#define NIR_OP(name, operands, spelling) NirOp##name,
#include "nir.def"
#undef NIR_OP
  NirOpCount
} NirOp;

typedef enum NirType
{
  NirTypeVoid,
  NirTypeI32,
  NirTypeI64
} NirType;

typedef enum NirCond
{
  NirCondEq,
  NirCondNe,
  NirCondSlt,
  NirCondSle,
  NirCondSgt,
  NirCondSge,
  NirCondUlt,
  NirCondUle,
  NirCondUgt,
  NirCondUge,
  NirCondCount
} NirCond;

enum
{
  NIR_NONE = 0, /* the reserved value handle: "no value" */
  NIR_MAX_OPERANDS = 3
};

typedef struct NirValue
{
  u8 op;     /* NirOp */
  u8 type;   /* NirType of the result */
  u8 cond;   /* NirCond, for Cmp */
  u32 block; /* the block that holds it */
  u32 operands[NIR_MAX_OPERANDS];
  u64 imm; /* Const: the value, truncated to the type; Param: the index; SExt/ZExt: the source width in bits;
            * Call: the callee's index in NirFunc.callees */
} NirValue;

typedef VEC(NirValue) NirValueVec;
typedef VEC(u32) NirHandleVec;

typedef struct NirCallee
{
  const char* name; /* owned by the caller of NirAddCall */
} NirCallee;

typedef VEC(NirCallee) NirCalleeVec;

/* A block: its phis, then its other values, then exactly one terminator (Design/05 §1). */
typedef struct NirBlock
{
  NirHandleVec values;
  NirHandleVec preds; /* the predecessors, in the order of every phi's arguments */
  u32 succs[2];       /* Jump: succs[0]; Branch: the target when the condition is nonzero, then when it is zero */
  u32 succCount;
  u32 terminator; /* its terminator, or NIR_NONE while it has none */
  bool started;   /* NirSetBlock has made it current at least once */
} NirBlock;

typedef VEC(NirBlock) NirBlockVec;

/* One function. Block 0 is the entry. After NirFinish the blocks are in layout order, every block is
 * reachable from the entry, the block holding Ret is last, and no edge from a block with two successors
 * leads to a block with phis (Design/05 §4). */
typedef struct NirFunc
{
  const char* name;
  bool isStatic;
  u8 returnType; /* NirType */
  u32 paramCount;
  const u8* paramTypes;  /* NirType of each parameter */
  NirValueVec values;    /* values.items[0] is the reserved NIR_NONE */
  NirBlockVec blocks;    /* blocks.items[0] is the entry */
  NirHandleVec layout;   /* until NirFinish: the blocks in the order they were first made current */
  u32 currentBlock;      /* where NirAdd appends */
  NirHandleVec callArgs; /* the arguments of every Call: operands[0] is where a call's run starts, operands[1] its length */
  NirHandleVec phiArgs;  /* the arguments of every Phi, in the same form, one per predecessor */
  NirCalleeVec callees;  /* the functions called, each once, in order of first call */
} NirFunc;

void NirInit(NirFunc* _func, const char* _name, bool _isStatic, NirType _returnType, const u8* _paramTypes, u32 _paramCount);
void NirFree(NirFunc* _func);
/* Adds an empty block and returns its number. NirInit adds the entry, block 0, and makes it current. */
u32 NirAddBlock(NirFunc* _func);
/* Makes `_block` the one NirAdd appends to. The first time a block is made current fixes its place in the
 * layout NirFinish chooses. */
void NirSetBlock(NirFunc* _func, u32 _block);
/* Appends a value to the current block, before its terminator if it has one, and returns its handle. */
u32 NirAdd(NirFunc* _func, NirOp _op, NirType _type, u32 _a, u32 _b, u32 _c, u64 _imm);
const NirValue* NirGet(const NirFunc* _func, u32 _value);
/* Appends a call of `_callee`, which must outlive the function, and returns its handle. */
u32 NirAddCall(NirFunc* _func, NirType _type, const char* _callee, const u32* _args, u32 _argCount);
/* Adds a phi with no arguments yet after the phis of `_block`, and returns its handle. */
u32 NirAddPhi(NirFunc* _func, u32 _block, NirType _type);
/* Gives a phi its arguments, one per predecessor of its block, in their order. */
void NirSetPhiArgs(NirFunc* _func, u32 _phi, const u32* _args, u32 _argCount);
/* Takes a phi out of its block, once every use of it has been or will be replaced. */
void NirRemovePhi(NirFunc* _func, u32 _phi);
/* End the current block with a jump to `_target`, or with a branch on `_condition` (an I32). */
void NirJump(NirFunc* _func, u32 _target);
void NirBranch(NirFunc* _func, u32 _condition, u32 _ifNonzero, u32 _ifZero);
/* The value operands of `_value`, the arguments of a Call or a Phi included; a Ret's may be NIR_NONE.
 * Returns the count and sets `*_operands` to the first, or to nullptr if there are none. */
u32 NirOperands(const NirFunc* _func, const NirValue* _value, const u32** _operands);
/* The same, writable, so that a pass can replace operands. */
u32 NirOperandsMut(NirFunc* _func, NirValue* _value, u32** _operands);
bool NirIsTerminator(NirOp _op);
/* Drops the edges from blocks unreachable from the entry, and their phi arguments. If nothing reaches
 * `_exitBlock`, the function never returns: its Ret is left alone in the block, returning zero. */
void NirPrune(NirFunc* _func, u32 _exitBlock);
/* After NirPrune: removes the unreachable blocks, puts `_exitBlock` last, splits the edges that need a
 * block for their phi copies, and renumbers the blocks in that order (Design/05 §4). */
void NirFinish(NirFunc* _func, u32 _exitBlock);

u32 NirTypeBitWidth(NirType _type);
const char* NirOpName(NirOp _op);
u32 NirOperandCount(NirOp _op);

/* Asserts the invariants of Design/05 §3. A failure is a compiler defect. */
void NirVerify(const NirFunc* _func);
/* Appends the function as text. */
void NirPrint(const NirFunc* _func, Buf* _out);

#endif
