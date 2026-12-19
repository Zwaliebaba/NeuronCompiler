/* nir.c */
#include "nir.h"

#include <inttypes.h>
#include <string.h>

typedef struct NirOpInfo
{
  const char* spelling;
  u8 operandCount;
} NirOpInfo;

static const NirOpInfo NIR_OP_INFO[] = {
#define NIR_OP(name, operands, spelling) {spelling, (u8)(operands)},
#include "nir.def"
#undef NIR_OP
};

static_assert(sizeof NIR_OP_INFO / sizeof NIR_OP_INFO[0] == (size_t)NirOpCount, "one row per operation");

static const char* const NIR_COND_NAMES[] = {"eq", "ne", "slt", "sle", "sgt", "sge", "ult", "ule", "ugt", "uge"};

static_assert(sizeof NIR_COND_NAMES / sizeof NIR_COND_NAMES[0] == (size_t)NirCondCount, "one name per condition");

static const char* const NIR_TYPE_NAMES[] = {"void", "i32", "i64"};

void NirInit(NirFunc* _func, const char* _name, bool _isStatic, NirType _returnType, const u8* _paramTypes, u32 _paramCount)
{
  memset(_func, 0, sizeof *_func);
  _func->name = _name;
  _func->isStatic = _isStatic;
  _func->returnType = (u8)_returnType;
  _func->paramTypes = _paramTypes;
  _func->paramCount = _paramCount;
  NirValue none;
  memset(&none, 0, sizeof none);
  VEC_PUSH(&_func->values, none);
}

void NirFree(NirFunc* _func)
{
  VEC_FREE(&_func->values);
  VEC_FREE(&_func->callArgs);
  VEC_FREE(&_func->callees);
}

u32 NirTypeBitWidth(NirType _type)
{
  u32 bitWidth = 0;
  if (_type == NirTypeI32)
  {
    bitWidth = 32;
  }
  else if (_type == NirTypeI64)
  {
    bitWidth = 64;
  }
  return bitWidth;
}

u32 NirAdd(NirFunc* _func, NirOp _op, NirType _type, u32 _a, u32 _b, u32 _c, u64 _imm)
{
  NirValue value;
  memset(&value, 0, sizeof value);
  value.op = (u8)_op;
  value.type = (u8)_type;
  value.operands[0] = _a;
  value.operands[1] = _b;
  value.operands[2] = _c;
  value.imm = _imm;
  if (_op == NirOpConst && _type == NirTypeI32)
  {
    value.imm = _imm & 0xFFFFFFFFu;
  }
  u32 handle = _func->values.count;
  VEC_PUSH(&_func->values, value);
  return handle;
}

const NirValue* NirGet(const NirFunc* _func, u32 _value)
{
  NC_ASSERT(_value != NIR_NONE && _value < _func->values.count);
  return &_func->values.items[_value];
}

u32 NirAddCall(NirFunc* _func, NirType _type, const char* _callee, const u32* _args, u32 _argCount)
{
  u32 calleeIndex = 0;
  while (calleeIndex < _func->callees.count && strcmp(_func->callees.items[calleeIndex].name, _callee) != 0)
  {
    calleeIndex++;
  }
  if (calleeIndex == _func->callees.count)
  {
    NirCallee callee = {_callee};
    VEC_PUSH(&_func->callees, callee);
  }
  u32 argStart = _func->callArgs.count;
  for (u32 i = 0; i < _argCount; i++)
  {
    VEC_PUSH(&_func->callArgs, _args[i]);
  }
  return NirAdd(_func, NirOpCall, _type, argStart, _argCount, NIR_NONE, calleeIndex);
}

u32 NirOperands(const NirFunc* _func, const NirValue* _value, const u32** _operands)
{
  NC_ASSERT((u32)_value->op < (u32)NirOpCount);
  if (_value->op != (u8)NirOpCall)
  {
    *_operands = _value->operands;
    return NIR_OP_INFO[_value->op].operandCount;
  }
  u32 argStart = _value->operands[0];
  u32 argCount = _value->operands[1];
  NC_ASSERT((u64)argStart + argCount <= _func->callArgs.count);
  *_operands = argCount == 0 ? nullptr : &_func->callArgs.items[argStart];
  return argCount;
}

const char* NirOpName(NirOp _op)
{
  NC_ASSERT((u32)_op < (u32)NirOpCount);
  return NIR_OP_INFO[_op].spelling;
}

u32 NirOperandCount(NirOp _op)
{
  NC_ASSERT((u32)_op < (u32)NirOpCount);
  return NIR_OP_INFO[_op].operandCount;
}

static bool NirIsInt(u8 _type)
{
  return _type == (u8)NirTypeI32 || _type == (u8)NirTypeI64;
}

/* A call's arguments are integers defined before it; its result is an integer or void. */
static void NirVerifyCall(const NirFunc* _func, u32 _index)
{
  const NirValue* value = &_func->values.items[_index];
  NC_ASSERT(value->type == (u8)NirTypeVoid || NirIsInt(value->type));
  NC_ASSERT(value->operands[2] == NIR_NONE && value->imm < _func->callees.count);
  const u32* args = nullptr;
  u32 argCount = NirOperands(_func, value, &args);
  for (u32 i = 0; i < argCount; i++)
  {
    NC_ASSERT(args[i] != NIR_NONE && args[i] < _index);
    NC_ASSERT(NirIsInt(_func->values.items[args[i]].type));
  }
}

static void NirVerifyValue(const NirFunc* _func, u32 _index)
{
  const NirValue* value = &_func->values.items[_index];
  NirOp op = (NirOp)value->op;
  NC_ASSERT((u32)op < (u32)NirOpCount);
  if (op == NirOpCall)
  {
    NirVerifyCall(_func, _index);
    return;
  }
  u32 operandCount = NIR_OP_INFO[op].operandCount;
  u8 operandTypes[NIR_MAX_OPERANDS] = {0, 0, 0};
  for (u32 i = 0; i < NIR_MAX_OPERANDS; i++)
  {
    u32 operand = value->operands[i];
    if (i >= operandCount)
    {
      NC_ASSERT(operand == NIR_NONE);
      continue;
    }
    if (operand == NIR_NONE)
    {
      NC_ASSERT(op == NirOpRet && _func->returnType == (u8)NirTypeVoid);
      continue;
    }
    NC_ASSERT(operand < _index); /* defined before use: one block, in order */
    operandTypes[i] = _func->values.items[operand].type;
    NC_ASSERT(NirIsInt(operandTypes[i]));
  }

  switch (op)
  {
  case NirOpParam:
    NC_ASSERT(value->imm < _func->paramCount && value->type == _func->paramTypes[value->imm]);
    break;
  case NirOpConst:
    NC_ASSERT(NirIsInt(value->type));
    NC_ASSERT(value->type == (u8)NirTypeI64 || value->imm <= 0xFFFFFFFFu);
    break;
  case NirOpNeg:
  case NirOpNot:
    NC_ASSERT(NirIsInt(value->type) && operandTypes[0] == value->type);
    break;
  case NirOpCmp:
    NC_ASSERT(value->type == (u8)NirTypeI32 && operandTypes[0] == operandTypes[1] && value->cond < (u8)NirCondCount);
    break;
  case NirOpSelect:
    NC_ASSERT(NirIsInt(value->type) && operandTypes[1] == value->type && operandTypes[2] == value->type);
    break;
  case NirOpSExt:
  case NirOpZExt:
  {
    u32 fromBits = NirTypeBitWidth((NirType)operandTypes[0]);
    NC_ASSERT(NirIsInt(value->type) && NirTypeBitWidth((NirType)value->type) >= fromBits);
    NC_ASSERT(value->imm >= 1u && value->imm <= fromBits);
    break;
  }
  case NirOpTrunc:
    NC_ASSERT(value->type == (u8)NirTypeI32 && operandTypes[0] == (u8)NirTypeI64);
    break;
  case NirOpRet:
    NC_ASSERT(value->type == (u8)NirTypeVoid);
    NC_ASSERT(value->operands[0] == NIR_NONE || operandTypes[0] == _func->returnType);
    break;
  default: /* the binary operations */
    NC_ASSERT(operandCount == 2u && NirIsInt(value->type) && operandTypes[0] == value->type && operandTypes[1] == value->type);
    break;
  }
}

void NirVerify(const NirFunc* _func)
{
  u32 count = _func->values.count;
  NC_ASSERT(count >= 2u);
  for (u32 i = 1; i < count; i++)
  {
    NirVerifyValue(_func, i);
    bool isTerminator = _func->values.items[i].op == (u8)NirOpRet;
    NC_ASSERT(isTerminator == (i == count - 1u)); /* exactly one terminator, at the end */
  }
}

void NirPrint(const NirFunc* _func, Buf* _out)
{
  BufFormat(_out, "func %s(", _func->name);
  for (u32 i = 0; i < _func->paramCount; i++)
  {
    BufFormat(_out, "%s%s", i == 0 ? "" : ", ", NIR_TYPE_NAMES[_func->paramTypes[i]]);
  }
  BufFormat(_out, ") -> %s\n", NIR_TYPE_NAMES[_func->returnType]);
  for (u32 i = 1; i < _func->values.count; i++)
  {
    const NirValue* value = &_func->values.items[i];
    NirOp op = (NirOp)value->op;
    if (value->type != (u8)NirTypeVoid)
    {
      BufFormat(_out, "  %%%u = ", (unsigned)i);
    }
    else
    {
      BufAppendText(_out, "  ");
    }
    BufAppendText(_out, NIR_OP_INFO[op].spelling);
    if (op == NirOpCall)
    {
      const u32* args = nullptr;
      u32 argCount = NirOperands(_func, value, &args);
      if (value->type != (u8)NirTypeVoid)
      {
        BufFormat(_out, " %s", NIR_TYPE_NAMES[value->type]);
      }
      BufFormat(_out, " @%s(", _func->callees.items[value->imm].name);
      for (u32 k = 0; k < argCount; k++)
      {
        BufFormat(_out, "%s%%%u", k == 0 ? "" : ", ", (unsigned)args[k]);
      }
      BufAppendText(_out, ")\n");
      continue;
    }
    if (op == NirOpCmp)
    {
      BufFormat(_out, " %s", NIR_COND_NAMES[value->cond]);
    }
    if (value->type != (u8)NirTypeVoid)
    {
      BufFormat(_out, " %s", NIR_TYPE_NAMES[value->type]);
    }
    const char* separator = " ";
    for (u32 k = 0; k < NIR_OP_INFO[op].operandCount; k++)
    {
      if (value->operands[k] != NIR_NONE)
      {
        BufFormat(_out, "%s%%%u", separator, (unsigned)value->operands[k]);
        separator = ", ";
      }
    }
    if (op == NirOpConst || op == NirOpParam || op == NirOpSExt || op == NirOpZExt)
    {
      BufFormat(_out, "%s%" PRIu64, separator, value->imm);
    }
    BufAppendText(_out, "\n");
  }
}
