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

/* A zeroed scratch array of `_count` handles, freed with NcFree. */
static u32* NirScratch(u32 _count)
{
  size_t sizeBytes = (size_t)(_count == 0 ? 1u : _count) * sizeof(u32);
  u32* items = NcRealloc(nullptr, sizeBytes);
  memset(items, 0, sizeBytes);
  return items;
}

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
  NirSetBlock(_func, NirAddBlock(_func));
}

static void NirFreeBlock(NirBlock* _block)
{
  VEC_FREE(&_block->values);
  VEC_FREE(&_block->preds);
}

void NirFree(NirFunc* _func)
{
  for (u32 i = 0; i < _func->blocks.count; i++)
  {
    NirFreeBlock(&_func->blocks.items[i]);
  }
  VEC_FREE(&_func->blocks);
  VEC_FREE(&_func->layout);
  VEC_FREE(&_func->values);
  VEC_FREE(&_func->callArgs);
  VEC_FREE(&_func->phiArgs);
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

u32 NirAddBlock(NirFunc* _func)
{
  NirBlock block;
  memset(&block, 0, sizeof block);
  block.terminator = NIR_NONE;
  u32 index = _func->blocks.count;
  VEC_PUSH(&_func->blocks, block);
  return index;
}

void NirSetBlock(NirFunc* _func, u32 _block)
{
  NC_ASSERT(_block < _func->blocks.count);
  NirBlock* block = &_func->blocks.items[_block];
  if (!block->started)
  {
    block->started = true;
    VEC_PUSH(&_func->layout, _block);
  }
  _func->currentBlock = _block;
}

bool NirIsTerminator(NirOp _op)
{
  return _op == NirOpJump || _op == NirOpBranch || _op == NirOpRet;
}

static void NirInsertHandle(NirHandleVec* _vec, u32 _index, u32 _handle)
{
  NC_ASSERT(_index <= _vec->count);
  VEC_PUSH(_vec, _handle);
  memmove(&_vec->items[_index + 1u], &_vec->items[_index], (size_t)(_vec->count - 1u - _index) * sizeof(u32));
  _vec->items[_index] = _handle;
}

static void NirRemoveHandle(NirHandleVec* _vec, u32 _handle)
{
  u32 index = 0;
  while (index < _vec->count && _vec->items[index] != _handle)
  {
    index++;
  }
  NC_ASSERT(index < _vec->count);
  memmove(&_vec->items[index], &_vec->items[index + 1u], (size_t)(_vec->count - 1u - index) * sizeof(u32));
  _vec->count--;
}

/* Appends `_value` to the current block: a terminator at the end, anything else before the terminator. */
static u32 NirAppend(NirFunc* _func, NirValue* _value)
{
  u32 blockIndex = _func->currentBlock;
  _value->block = blockIndex;
  u32 handle = _func->values.count;
  VEC_PUSH(&_func->values, *_value);
  NirBlock* block = &_func->blocks.items[blockIndex];
  if (NirIsTerminator((NirOp)_value->op))
  {
    NC_ASSERT(block->terminator == NIR_NONE);
    block->terminator = handle;
    VEC_PUSH(&block->values, handle);
  }
  else if (block->terminator != NIR_NONE)
  {
    NirInsertHandle(&block->values, block->values.count - 1u, handle);
  }
  else
  {
    VEC_PUSH(&block->values, handle);
  }
  return handle;
}

u32 NirAdd(NirFunc* _func, NirOp _op, NirType _type, u32 _a, u32 _b, u32 _c, u64 _imm)
{
  NC_ASSERT(_op != NirOpPhi && _op != NirOpJump && _op != NirOpBranch && _op != NirOpCall);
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
  return NirAppend(_func, &value);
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
  NirValue value;
  memset(&value, 0, sizeof value);
  value.op = (u8)NirOpCall;
  value.type = (u8)_type;
  value.operands[0] = argStart;
  value.operands[1] = _argCount;
  value.imm = calleeIndex;
  return NirAppend(_func, &value);
}

static u32 NirPhiCount(const NirFunc* _func, const NirBlock* _block)
{
  u32 count = 0;
  while (count < _block->values.count && _func->values.items[_block->values.items[count]].op == (u8)NirOpPhi)
  {
    count++;
  }
  return count;
}

u32 NirAddPhi(NirFunc* _func, u32 _block, NirType _type)
{
  NC_ASSERT(_block < _func->blocks.count && _block != 0);
  NirValue value;
  memset(&value, 0, sizeof value);
  value.op = (u8)NirOpPhi;
  value.type = (u8)_type;
  value.block = _block;
  value.operands[0] = _func->phiArgs.count;
  u32 handle = _func->values.count;
  VEC_PUSH(&_func->values, value);
  NirBlock* block = &_func->blocks.items[_block];
  NirInsertHandle(&block->values, NirPhiCount(_func, block), handle);
  return handle;
}

void NirSetPhiArgs(NirFunc* _func, u32 _phi, const u32* _args, u32 _argCount)
{
  NC_ASSERT(_phi != NIR_NONE && _phi < _func->values.count && _func->values.items[_phi].op == (u8)NirOpPhi);
  NC_ASSERT(_argCount == _func->blocks.items[_func->values.items[_phi].block].preds.count);
  u32 argStart = _func->phiArgs.count;
  for (u32 i = 0; i < _argCount; i++)
  {
    VEC_PUSH(&_func->phiArgs, _args[i]);
  }
  _func->values.items[_phi].operands[0] = argStart;
  _func->values.items[_phi].operands[1] = _argCount;
}

void NirRemovePhi(NirFunc* _func, u32 _phi)
{
  NC_ASSERT(_phi != NIR_NONE && _phi < _func->values.count && _func->values.items[_phi].op == (u8)NirOpPhi);
  NirRemoveHandle(&_func->blocks.items[_func->values.items[_phi].block].values, _phi);
}

static void NirAddEdge(NirFunc* _func, u32 _from, u32 _to)
{
  NC_ASSERT(_to < _func->blocks.count);
  NirBlock* from = &_func->blocks.items[_from];
  NC_ASSERT(from->succCount < 2u);
  from->succs[from->succCount++] = _to;
  VEC_PUSH(&_func->blocks.items[_to].preds, _from);
}

void NirJump(NirFunc* _func, u32 _target)
{
  NirValue value;
  memset(&value, 0, sizeof value);
  value.op = (u8)NirOpJump;
  (void)NirAppend(_func, &value);
  NirAddEdge(_func, _func->currentBlock, _target);
}

void NirBranch(NirFunc* _func, u32 _condition, u32 _ifNonzero, u32 _ifZero)
{
  if (_ifNonzero == _ifZero)
  {
    NirJump(_func, _ifNonzero);
    return;
  }
  NirValue value;
  memset(&value, 0, sizeof value);
  value.op = (u8)NirOpBranch;
  value.operands[0] = _condition;
  (void)NirAppend(_func, &value);
  NirAddEdge(_func, _func->currentBlock, _ifNonzero);
  NirAddEdge(_func, _func->currentBlock, _ifZero);
}

/* A Call's and a Phi's operands are a run of NirFunc.callArgs or NirFunc.phiArgs. */
static bool NirRun(const NirValue* _value, u32* _start, u32* _count)
{
  NC_ASSERT((u32)_value->op < (u32)NirOpCount);
  if (_value->op != (u8)NirOpCall && _value->op != (u8)NirOpPhi)
  {
    *_start = 0;
    *_count = NIR_OP_INFO[_value->op].operandCount;
    return false;
  }
  *_start = _value->operands[0];
  *_count = _value->operands[1];
  return true;
}

u32 NirOperands(const NirFunc* _func, const NirValue* _value, const u32** _operands)
{
  u32 start = 0;
  u32 count = 0;
  if (!NirRun(_value, &start, &count))
  {
    *_operands = _value->operands;
    return count;
  }
  const NirHandleVec* run = _value->op == (u8)NirOpCall ? &_func->callArgs : &_func->phiArgs;
  NC_ASSERT((u64)start + count <= run->count);
  *_operands = count == 0 ? nullptr : &run->items[start];
  return count;
}

u32 NirOperandsMut(NirFunc* _func, NirValue* _value, u32** _operands)
{
  u32 start = 0;
  u32 count = 0;
  if (!NirRun(_value, &start, &count))
  {
    *_operands = _value->operands;
    return count;
  }
  NirHandleVec* run = _value->op == (u8)NirOpCall ? &_func->callArgs : &_func->phiArgs;
  NC_ASSERT((u64)start + count <= run->count);
  *_operands = count == 0 ? nullptr : &run->items[start];
  return count;
}

/* Drops the predecessors that are not reachable, and the phi arguments that came from them. */
static void NirPrunePreds(NirFunc* _func, u32 _block, const u32* _reachable)
{
  NirBlock* block = &_func->blocks.items[_block];
  u32 phiCount = NirPhiCount(_func, block);
  u32 kept = 0;
  for (u32 i = 0; i < block->preds.count; i++)
  {
    if (_reachable[block->preds.items[i]] == 0)
    {
      continue;
    }
    for (u32 k = 0; k < phiCount; k++)
    {
      const NirValue* phi = &_func->values.items[block->values.items[k]];
      u32* args = &_func->phiArgs.items[phi->operands[0]];
      args[kept] = args[i];
    }
    block->preds.items[kept++] = block->preds.items[i];
  }
  for (u32 k = 0; k < phiCount; k++)
  {
    _func->values.items[block->values.items[k]].operands[1] = kept;
  }
  block->preds.count = kept;
}

/* An exit block nothing reaches (the function never returns) keeps only its Ret, which returns zero. */
static void NirDetachExit(NirFunc* _func, u32 _exitBlock)
{
  NirBlock* exitBlock = &_func->blocks.items[_exitBlock];
  exitBlock->preds.count = 0;
  u32 ret = exitBlock->terminator;
  NC_ASSERT(ret != NIR_NONE && _func->values.items[ret].op == (u8)NirOpRet);
  exitBlock->values.count = 0;
  VEC_PUSH(&exitBlock->values, ret);
  if (_func->returnType != (u8)NirTypeVoid)
  {
    u32 saved = _func->currentBlock;
    _func->currentBlock = _exitBlock;
    u32 zero = NirAdd(_func, NirOpConst, (NirType)_func->returnType, NIR_NONE, NIR_NONE, NIR_NONE, 0);
    _func->currentBlock = saved;
    _func->values.items[ret].operands[0] = zero;
  }
}

/* Puts a block on the edge from `_from`, which ends in a Branch, to its successor `_succIndex`. */
static u32 NirSplitEdge(NirFunc* _func, u32 _from, u32 _succIndex)
{
  u32 target = _func->blocks.items[_from].succs[_succIndex];
  u32 split = NirAddBlock(_func);
  u32 saved = _func->currentBlock;
  _func->currentBlock = split;
  NirValue jump;
  memset(&jump, 0, sizeof jump);
  jump.op = (u8)NirOpJump;
  (void)NirAppend(_func, &jump);
  _func->currentBlock = saved;
  NirBlock* splitBlock = &_func->blocks.items[split];
  splitBlock->succs[0] = target;
  splitBlock->succCount = 1;
  VEC_PUSH(&splitBlock->preds, _from);
  NirBlock* targetBlock = &_func->blocks.items[target];
  u32 index = 0;
  while (index < targetBlock->preds.count && targetBlock->preds.items[index] != _from)
  {
    index++;
  }
  NC_ASSERT(index < targetBlock->preds.count);
  targetBlock->preds.items[index] = split;
  _func->blocks.items[_from].succs[_succIndex] = split;
  return split;
}

/* 1 for each block reachable from the entry; freed with NcFree. */
static u32* NirReachable(const NirFunc* _func, u32 _exitBlock)
{
  u32 blockCount = _func->blocks.count;
  NC_ASSERT(_exitBlock < blockCount && _exitBlock != 0);
  u32* reachable = NirScratch(blockCount);
  u32* stack = NirScratch(blockCount);
  u32 depth = 0;
  reachable[0] = 1;
  stack[depth++] = 0;
  while (depth > 0)
  {
    const NirBlock* block = &_func->blocks.items[stack[--depth]];
    for (u32 k = 0; k < block->succCount; k++)
    {
      u32 succ = block->succs[k];
      if (reachable[succ] == 0)
      {
        reachable[succ] = 1;
        stack[depth++] = succ;
      }
    }
  }
  NcFree(stack);
  return reachable;
}

void NirPrune(NirFunc* _func, u32 _exitBlock)
{
  u32* reachable = NirReachable(_func, _exitBlock);
  if (reachable[_exitBlock] == 0)
  {
    NirDetachExit(_func, _exitBlock);
    reachable[_exitBlock] = 1;
  }
  for (u32 i = 0; i < _func->blocks.count; i++)
  {
    if (reachable[i] != 0)
    {
      NirPrunePreds(_func, i, reachable);
    }
  }
  NcFree(reachable);
}

void NirFinish(NirFunc* _func, u32 _exitBlock)
{
  u32 blockCount = _func->blocks.count;
  u32* reachable = NirReachable(_func, _exitBlock);
  reachable[_exitBlock] = 1; /* NirPrune has left it alone with its Ret if nothing reaches it */

  /* The order blocks were started in, the exit last; then a block for each edge from a Branch to a block
   * with phis, where the phi copies go, placed just before the target. */
  NirHandleVec order = {0};
  for (u32 i = 0; i < _func->layout.count; i++)
  {
    u32 index = _func->layout.items[i];
    if (reachable[index] != 0 && index != _exitBlock)
    {
      VEC_PUSH(&order, index);
    }
  }
  VEC_PUSH(&order, _exitBlock);
  NcFree(reachable);
  NirHandleVec splitTargets = {0}; /* the target of split block blockCount + i */
  for (u32 i = 0; i < order.count; i++)
  {
    u32 from = order.items[i];
    for (u32 k = 0; k < 2u; k++)
    {
      const NirBlock* block = &_func->blocks.items[from];
      if (block->succCount == 2u && NirPhiCount(_func, &_func->blocks.items[block->succs[k]]) != 0)
      {
        u32 target = block->succs[k];
        u32 split = NirSplitEdge(_func, from, k);
        NC_ASSERT(split == blockCount + splitTargets.count);
        VEC_PUSH(&splitTargets, target);
      }
    }
  }
  NirHandleVec layout = {0};
  for (u32 i = 0; i < order.count; i++)
  {
    for (u32 k = 0; k < splitTargets.count; k++)
    {
      if (splitTargets.items[k] == order.items[i])
      {
        VEC_PUSH(&layout, blockCount + k);
      }
    }
    VEC_PUSH(&layout, order.items[i]);
  }
  VEC_FREE(&order);
  VEC_FREE(&splitTargets);

  /* Renumber: block layout.items[i] becomes block i. */
  u32 allCount = _func->blocks.count;
  u32* newIndex = NirScratch(allCount);
  u32* placed = NirScratch(allCount);
  NirBlockVec blocks = {0};
  for (u32 i = 0; i < layout.count; i++)
  {
    newIndex[layout.items[i]] = i;
    placed[layout.items[i]] = 1;
    VEC_PUSH(&blocks, _func->blocks.items[layout.items[i]]);
  }
  for (u32 i = 0; i < allCount; i++)
  {
    if (placed[i] == 0)
    {
      NirFreeBlock(&_func->blocks.items[i]);
    }
  }
  VEC_FREE(&_func->blocks);
  _func->blocks = blocks;
  for (u32 i = 0; i < _func->blocks.count; i++)
  {
    NirBlock* block = &_func->blocks.items[i];
    for (u32 k = 0; k < block->succCount; k++)
    {
      block->succs[k] = newIndex[block->succs[k]];
    }
    for (u32 k = 0; k < block->preds.count; k++)
    {
      block->preds.items[k] = newIndex[block->preds.items[k]];
    }
    for (u32 k = 0; k < block->values.count; k++)
    {
      _func->values.items[block->values.items[k]].block = i;
    }
  }
  NcFree(newIndex);
  NcFree(placed);
  VEC_FREE(&layout);
  VEC_FREE(&_func->layout);
  _func->currentBlock = 0;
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

/* What the verifier knows about the function: where each value is placed, and the dominator tree. */
typedef struct NirCheck
{
  const NirFunc* func;
  u32* valueBlock; /* the block holding each value, plus one; zero if none does */
  u32* valueIndex; /* its index in that block */
  u32* idom;       /* the immediate dominator of each block; the entry's is itself */
} NirCheck;

static bool NirDominates(const NirCheck* _check, u32 _a, u32 _b)
{
  u32 b = _b;
  while (b != _a && b != 0)
  {
    b = _check->idom[b];
  }
  return b == _a;
}

/* Cooper, Harvey and Kennedy, "A Simple, Fast Dominance Algorithm", over a reverse postorder. Asserts that
 * every block is reachable from the entry. */
static void NirComputeDominators(NirCheck* _check)
{
  const NirFunc* func = _check->func;
  u32 count = func->blocks.count;
  u32* postorder = NirScratch(count);
  u32* postIndex = NirScratch(count);
  u32* visited = NirScratch(count);
  u32* stackBlock = NirScratch(count);
  u32* stackNext = NirScratch(count);
  u32 postCount = 0;
  u32 depth = 1;
  visited[0] = 1;
  while (depth > 0)
  {
    u32 top = stackBlock[depth - 1u];
    const NirBlock* block = &func->blocks.items[top];
    if (stackNext[depth - 1u] < block->succCount)
    {
      u32 succ = block->succs[stackNext[depth - 1u]++];
      if (visited[succ] == 0)
      {
        visited[succ] = 1;
        stackBlock[depth] = succ;
        stackNext[depth] = 0;
        depth++;
      }
      continue;
    }
    postIndex[top] = postCount;
    postorder[postCount++] = top;
    depth--;
  }
  /* Every block is reachable, except an exit block nothing reaches, which holds only its Ret. */
  u32 last = count - 1u;
  NC_ASSERT(postCount == count || (postCount + 1u == count && visited[last] == 0 && func->blocks.items[last].preds.count == 0));
  u32* idom = _check->idom;
  for (u32 i = 0; i < count; i++)
  {
    idom[i] = count; /* not yet known */
  }
  idom[0] = 0;
  bool changed = true;
  while (changed)
  {
    changed = false;
    for (u32 i = postCount; i-- > 0;)
    {
      u32 b = postorder[i];
      if (b == 0)
      {
        continue;
      }
      const NirBlock* block = &func->blocks.items[b];
      u32 newIdom = count;
      for (u32 k = 0; k < block->preds.count; k++)
      {
        u32 pred = block->preds.items[k];
        if (idom[pred] == count)
        {
          continue;
        }
        if (newIdom == count)
        {
          newIdom = pred;
          continue;
        }
        u32 x = pred;
        u32 y = newIdom;
        while (x != y)
        {
          while (postIndex[x] < postIndex[y])
          {
            x = idom[x];
          }
          while (postIndex[y] < postIndex[x])
          {
            y = idom[y];
          }
        }
        newIdom = x;
      }
      if (idom[b] != newIdom)
      {
        idom[b] = newIdom;
        changed = true;
      }
    }
  }
  if (visited[last] == 0)
  {
    idom[last] = 0; /* its values use only each other */
  }
  NcFree(postorder);
  NcFree(postIndex);
  NcFree(visited);
  NcFree(stackBlock);
  NcFree(stackNext);
}

/* The definition of `_operand` is placed and dominates the point of use: index `_useIndex` of block
 * `_useBlock`, or for a phi argument the end of that predecessor (`_useIndex` is then UINT32_MAX). */
static void NirVerifyUse(const NirCheck* _check, u32 _operand, u32 _useBlock, u32 _useIndex)
{
  NC_ASSERT(_operand != NIR_NONE && _operand < _check->func->values.count);
  NC_ASSERT(_check->valueBlock[_operand] != 0);
  u32 defBlock = _check->valueBlock[_operand] - 1u;
  if (defBlock == _useBlock)
  {
    NC_ASSERT(_check->valueIndex[_operand] < _useIndex);
  }
  else
  {
    NC_ASSERT(NirDominates(_check, defBlock, _useBlock));
  }
  NC_ASSERT(NirIsInt(_check->func->values.items[_operand].type));
}

/* A call's arguments are integers; its result is an integer or void. */
static void NirVerifyCall(const NirCheck* _check, u32 _handle)
{
  const NirFunc* func = _check->func;
  const NirValue* value = &func->values.items[_handle];
  NC_ASSERT(value->type == (u8)NirTypeVoid || NirIsInt(value->type));
  NC_ASSERT(value->operands[2] == NIR_NONE && value->imm < func->callees.count);
  const u32* args = nullptr;
  u32 argCount = NirOperands(func, value, &args);
  for (u32 i = 0; i < argCount; i++)
  {
    NirVerifyUse(_check, args[i], value->block, _check->valueIndex[_handle]);
  }
}

/* A phi has one argument of its own type per predecessor, defined on the way in from it. */
static void NirVerifyPhi(const NirCheck* _check, u32 _handle)
{
  const NirFunc* func = _check->func;
  const NirValue* value = &func->values.items[_handle];
  const NirBlock* block = &func->blocks.items[value->block];
  NC_ASSERT(NirIsInt(value->type) && value->block != 0);
  const u32* args = nullptr;
  u32 argCount = NirOperands(func, value, &args);
  NC_ASSERT(argCount == block->preds.count);
  for (u32 i = 0; i < argCount; i++)
  {
    NirVerifyUse(_check, args[i], block->preds.items[i], UINT32_MAX);
    NC_ASSERT(func->values.items[args[i]].type == value->type);
  }
}

static void NirVerifyValue(const NirCheck* _check, u32 _handle)
{
  const NirFunc* func = _check->func;
  const NirValue* value = &func->values.items[_handle];
  NirOp op = (NirOp)value->op;
  NC_ASSERT((u32)op < (u32)NirOpCount);
  if (op == NirOpCall)
  {
    NirVerifyCall(_check, _handle);
    return;
  }
  if (op == NirOpPhi)
  {
    NirVerifyPhi(_check, _handle);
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
      NC_ASSERT(op == NirOpRet && func->returnType == (u8)NirTypeVoid);
      continue;
    }
    NirVerifyUse(_check, operand, value->block, _check->valueIndex[_handle]);
    operandTypes[i] = func->values.items[operand].type;
  }

  switch (op)
  {
  case NirOpParam:
    NC_ASSERT(value->imm < func->paramCount && value->type == func->paramTypes[value->imm]);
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
  case NirOpJump:
    NC_ASSERT(value->type == (u8)NirTypeVoid);
    break;
  case NirOpBranch:
    NC_ASSERT(value->type == (u8)NirTypeVoid && operandTypes[0] == (u8)NirTypeI32);
    break;
  case NirOpRet:
    NC_ASSERT(value->type == (u8)NirTypeVoid);
    NC_ASSERT(value->operands[0] == NIR_NONE || operandTypes[0] == func->returnType);
    break;
  default: /* the binary operations */
    NC_ASSERT(operandCount == 2u && NirIsInt(value->type) && operandTypes[0] == value->type && operandTypes[1] == value->type);
    break;
  }
}

/* A block's shape and its edges: phis first, one terminator last, its successors those of the terminator,
 * each edge recorded at both ends, the Ret block last, and no edge from a Branch to a block with phis. */
static void NirVerifyBlock(const NirFunc* _func, u32 _index)
{
  const NirBlock* block = &_func->blocks.items[_index];
  u32 count = block->values.count;
  NC_ASSERT(count >= 1u && block->terminator == block->values.items[count - 1u]);
  bool inPhis = true;
  for (u32 i = 0; i < count; i++)
  {
    const NirValue* value = &_func->values.items[block->values.items[i]];
    NC_ASSERT(value->block == _index);
    NC_ASSERT(NirIsTerminator((NirOp)value->op) == (i == count - 1u));
    if (value->op != (u8)NirOpPhi)
    {
      inPhis = false;
    }
    NC_ASSERT(inPhis || value->op != (u8)NirOpPhi);
  }
  NirOp terminator = (NirOp)_func->values.items[block->terminator].op;
  u32 succCount = terminator == NirOpBranch ? 2u : terminator == NirOpJump ? 1u : 0u;
  NC_ASSERT(block->succCount == succCount);
  NC_ASSERT((terminator == NirOpRet) == (_index == _func->blocks.count - 1u));
  NC_ASSERT(succCount < 2u || block->succs[0] != block->succs[1]);
  for (u32 k = 0; k < succCount; k++)
  {
    NC_ASSERT(block->succs[k] < _func->blocks.count);
    const NirBlock* succ = &_func->blocks.items[block->succs[k]];
    u32 seen = 0;
    for (u32 p = 0; p < succ->preds.count; p++)
    {
      seen += succ->preds.items[p] == _index ? 1u : 0u;
    }
    NC_ASSERT(seen == 1u);
    NC_ASSERT(succCount < 2u || NirPhiCount(_func, succ) == 0);
  }
  for (u32 p = 0; p < block->preds.count; p++)
  {
    u32 pred = block->preds.items[p];
    NC_ASSERT(pred < _func->blocks.count);
    const NirBlock* predBlock = &_func->blocks.items[pred];
    NC_ASSERT((predBlock->succCount >= 1u && predBlock->succs[0] == _index) ||
              (predBlock->succCount == 2u && predBlock->succs[1] == _index));
  }
}

void NirVerify(const NirFunc* _func)
{
  u32 blockCount = _func->blocks.count;
  NC_ASSERT(blockCount >= 1u && _func->layout.count == 0);
  NirCheck check;
  check.func = _func;
  check.valueBlock = NirScratch(_func->values.count);
  check.valueIndex = NirScratch(_func->values.count);
  check.idom = NirScratch(blockCount);
  for (u32 b = 0; b < blockCount; b++)
  {
    NirVerifyBlock(_func, b);
    const NirBlock* block = &_func->blocks.items[b];
    for (u32 i = 0; i < block->values.count; i++)
    {
      u32 handle = block->values.items[i];
      NC_ASSERT(handle != NIR_NONE && handle < _func->values.count && check.valueBlock[handle] == 0);
      check.valueBlock[handle] = b + 1u;
      check.valueIndex[handle] = i;
    }
  }
  NirComputeDominators(&check);
  for (u32 b = 0; b < blockCount; b++)
  {
    const NirBlock* block = &_func->blocks.items[b];
    for (u32 i = 0; i < block->values.count; i++)
    {
      NirVerifyValue(&check, block->values.items[i]);
    }
  }
  NcFree(check.valueBlock);
  NcFree(check.valueIndex);
  NcFree(check.idom);
}

static void NirPrintValue(const NirFunc* _func, u32 _handle, Buf* _out)
{
  const NirValue* value = &_func->values.items[_handle];
  NirOp op = (NirOp)value->op;
  if (value->type != (u8)NirTypeVoid)
  {
    BufFormat(_out, "  %%%u = ", (unsigned)_handle);
  }
  else
  {
    BufAppendText(_out, "  ");
  }
  BufAppendText(_out, NIR_OP_INFO[op].spelling);
  if (op == NirOpCall || op == NirOpPhi)
  {
    const u32* args = nullptr;
    u32 argCount = NirOperands(_func, value, &args);
    if (value->type != (u8)NirTypeVoid)
    {
      BufFormat(_out, " %s", NIR_TYPE_NAMES[value->type]);
    }
    if (op == NirOpCall)
    {
      BufFormat(_out, " @%s(", _func->callees.items[value->imm].name);
    }
    for (u32 k = 0; k < argCount; k++)
    {
      if (op == NirOpCall)
      {
        BufFormat(_out, "%s%%%u", k == 0 ? "" : ", ", (unsigned)args[k]);
      }
      else
      {
        BufFormat(_out, "%s[%%%u, b%u]", k == 0 ? " " : ", ", (unsigned)args[k],
                  (unsigned)_func->blocks.items[value->block].preds.items[k]);
      }
    }
    BufAppendText(_out, op == NirOpCall ? ")\n" : "\n");
    return;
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
  if (op == NirOpJump || op == NirOpBranch)
  {
    const NirBlock* block = &_func->blocks.items[value->block];
    for (u32 k = 0; k < block->succCount; k++)
    {
      BufFormat(_out, "%sb%u", separator, (unsigned)block->succs[k]);
      separator = ", ";
    }
  }
  BufAppendText(_out, "\n");
}

void NirPrint(const NirFunc* _func, Buf* _out)
{
  BufFormat(_out, "func %s(", _func->name);
  for (u32 i = 0; i < _func->paramCount; i++)
  {
    BufFormat(_out, "%s%s", i == 0 ? "" : ", ", NIR_TYPE_NAMES[_func->paramTypes[i]]);
  }
  BufFormat(_out, ") -> %s\n", NIR_TYPE_NAMES[_func->returnType]);
  for (u32 b = 0; b < _func->blocks.count; b++)
  {
    const NirBlock* block = &_func->blocks.items[b];
    BufFormat(_out, "b%u:\n", (unsigned)b);
    for (u32 i = 0; i < block->values.count; i++)
    {
      NirPrintValue(_func, block->values.items[i], _out);
    }
  }
}
