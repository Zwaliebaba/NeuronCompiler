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
  u8 op;   /* NirOp */
  u8 type; /* NirType of the result */
  u8 cond; /* NirCond, for Cmp */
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

/* One function. The first slice has one block: the values in order, ending in Ret (Design/05 §4). */
typedef struct NirFunc
{
  const char* name;
  bool isStatic;
  u8 returnType; /* NirType */
  u32 paramCount;
  const u8* paramTypes;  /* NirType of each parameter */
  NirValueVec values;    /* values.items[0] is the reserved NIR_NONE */
  NirHandleVec callArgs; /* the arguments of every Call: operands[0] is where a call's run starts, operands[1] its length */
  NirCalleeVec callees;  /* the functions called, each once, in order of first call */
} NirFunc;

void NirInit(NirFunc* _func, const char* _name, bool _isStatic, NirType _returnType, const u8* _paramTypes, u32 _paramCount);
void NirFree(NirFunc* _func);
/* Appends a value and returns its handle. */
u32 NirAdd(NirFunc* _func, NirOp _op, NirType _type, u32 _a, u32 _b, u32 _c, u64 _imm);
const NirValue* NirGet(const NirFunc* _func, u32 _value);
/* Appends a call of `_callee`, which must outlive the function, and returns its handle. */
u32 NirAddCall(NirFunc* _func, NirType _type, const char* _callee, const u32* _args, u32 _argCount);
/* The value operands of `_value`, a Call's arguments included; a Ret's may be NIR_NONE. Returns the count
 * and sets `*_operands` to the first, or to nullptr if there are none. */
u32 NirOperands(const NirFunc* _func, const NirValue* _value, const u32** _operands);

u32 NirTypeBitWidth(NirType _type);
const char* NirOpName(NirOp _op);
u32 NirOperandCount(NirOp _op);

/* Asserts the invariants of Design/05 §3. A failure is a compiler defect. */
void NirVerify(const NirFunc* _func);
/* Appends the function as text. */
void NirPrint(const NirFunc* _func, Buf* _out);

#endif
