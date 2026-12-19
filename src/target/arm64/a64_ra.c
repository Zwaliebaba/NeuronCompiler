/* a64_ra.c — linear-scan register allocation for one block over x0–x15 and x19–x28, with spilling
 * (Design/06 §4).
 *
 * Positions: entry is 0, and instruction i reads its operands at 2i + 1 and writes its result at 2i + 2,
 * so a register read for the last time by an instruction can take that instruction's result. A virtual
 * register lives from its first write to its last read. A physical register holds a needed value from a
 * write (or entry, for x0–x7) to its last read; a call writes all of x0–x15, so nothing live across it
 * can be in one of them. When no register is free, the interval that ends last is spilled to its own
 * stack slot, every reference to it is rewritten through a short-lived temporary, and the scan runs
 * again. Temporaries are never spilled. */
#include "a64.h"

#include <stdlib.h>
#include <string.h>

/* Outside the range of an int, so this is a const object rather than an enumerator. */
static const u32 RA_NONE = 0xFFFFFFFFu;

enum
{
  RA_REG_COUNT = 32,
  RA_MAX_USES = 3
};

typedef struct RaInterval
{
  u32 start;    /* the position of the first write */
  u32 end;      /* the position of the last read, or of the write if it is never read */
  u32 hint;     /* a physical register it is copied to or from, or RA_NONE */
  u32 hintVreg; /* a virtual register it is copied from, or RA_NONE */
  u32 phys;     /* the assigned register, or RA_NONE */
  bool seen;
  bool spilled;
} RaInterval;

typedef struct RaRange
{
  u32 start;
  u32 end;
} RaRange;

typedef VEC(RaRange) RaRangeVec;

typedef struct RaOrder
{
  u32 start;
  u32 vreg;
} RaOrder;

/* The registers an instruction reads and the one it writes, as pointers so they can be rewritten. */
typedef struct RaOperands
{
  u32* uses[RA_MAX_USES];
  u32 useCount;
  u32* def;
} RaOperands;

typedef struct Ra
{
  A64Func* func;
  Arena* arena;
  u32 spillableEnd;      /* virtual registers below this one may be spilled; the rest are temporaries */
  u32* spillSlots;       /* by virtual register below spillableEnd: 1 + its slot, or 0 */
  RaInterval* intervals; /* by virtual register, for this pass */
  RaRangeVec fixed[A64_CALLER_SAVED_REGS];
} Ra;

static void RaOperandsOf(A64Insn* _insn, RaOperands* _ops)
{
  memset(_ops, 0, sizeof *_ops);
  switch (A64FormOf((A64Op)_insn->op))
  {
  case A64FormRrrr:
    _ops->uses[_ops->useCount++] = &_insn->ra;
    _ops->uses[_ops->useCount++] = &_insn->rn;
    _ops->uses[_ops->useCount++] = &_insn->rm;
    _ops->def = &_insn->rd;
    break;
  case A64FormRrr:
  case A64FormCsel:
    _ops->uses[_ops->useCount++] = &_insn->rn;
    _ops->uses[_ops->useCount++] = &_insn->rm;
    _ops->def = &_insn->rd;
    break;
  case A64FormRri12:
  case A64FormBfm:
  case A64FormLdrUi:
    _ops->uses[_ops->useCount++] = &_insn->rn;
    _ops->def = &_insn->rd;
    break;
  case A64FormStrUi:
    _ops->uses[_ops->useCount++] = &_insn->rd;
    _ops->uses[_ops->useCount++] = &_insn->rn;
    break;
  case A64FormMovWide:
    if (_insn->op == (u16)A64OpMOVKWi || _insn->op == (u16)A64OpMOVKXi)
    {
      _ops->uses[_ops->useCount++] = &_insn->rd; /* movk keeps the other chunks */
    }
    _ops->def = &_insn->rd;
    break;
  case A64FormCall: /* its registers are fixed: see RaBuild */
  case A64FormNone:
    break;
  default:
    NC_UNREACHABLE(); /* pairs and indexed accesses belong to the frame, which comes later */
    break;
  }
}

static bool RaIsVirtual(u32 _reg)
{
  return _reg >= A64_FIRST_VREG;
}

static bool RaIsCallerSaved(u32 _reg)
{
  return _reg < A64_CALLER_SAVED_REGS;
}

/* ---- Fixed ranges of x0–x15 ---- */

typedef struct RaFixedState
{
  bool open[A64_CALLER_SAVED_REGS];
  u32 start[A64_CALLER_SAVED_REGS];
  u32 lastRead[A64_CALLER_SAVED_REGS];
} RaFixedState;

static void RaFixedClose(Ra* _ra, RaFixedState* _state, u32 _reg)
{
  if (_state->open[_reg])
  {
    RaRange range = {_state->start[_reg], _state->lastRead[_reg]};
    VEC_PUSH(&_ra->fixed[_reg], range);
    _state->open[_reg] = false;
  }
}

static void RaFixedWrite(Ra* _ra, RaFixedState* _state, u32 _reg, u32 _position)
{
  RaFixedClose(_ra, _state, _reg);
  _state->open[_reg] = true;
  _state->start[_reg] = _position;
  _state->lastRead[_reg] = _position;
}

static void RaFixedRead(RaFixedState* _state, u32 _reg, u32 _position)
{
  NC_ASSERT(_state->open[_reg]); /* nothing reads a caller-saved register it has not written */
  _state->lastRead[_reg] = _position;
}

/* True if `_reg` holds a needed value anywhere in [_start, _end]. The ranges are sorted and disjoint. */
static bool RaFixedConflict(const Ra* _ra, u32 _reg, u32 _start, u32 _end)
{
  if (!RaIsCallerSaved(_reg))
  {
    return false;
  }
  const RaRangeVec* ranges = &_ra->fixed[_reg];
  u32 low = 0;
  u32 high = ranges->count;
  while (low < high) /* the first range that ends at or after _start */
  {
    u32 middle = low + (high - low) / 2u;
    if (ranges->items[middle].end < _start)
    {
      low = middle + 1u;
    }
    else
    {
      high = middle;
    }
  }
  return low < ranges->count && ranges->items[low].start <= _end;
}

/* ---- One pass ---- */

/* Computes the intervals, hints and fixed ranges of the current instructions. */
static void RaBuild(Ra* _ra)
{
  A64Func* func = _ra->func;
  u32 vregCount = func->nextVreg - A64_FIRST_VREG;
  _ra->intervals = ARENA_NEW_ARRAY(_ra->arena, RaInterval, vregCount + 1u);
  for (u32 v = 0; v < vregCount; v++)
  {
    RaInterval* interval = &_ra->intervals[v];
    interval->hint = RA_NONE;
    interval->hintVreg = RA_NONE;
    interval->phys = RA_NONE;
  }
  RaFixedState state;
  memset(&state, 0, sizeof state);
  for (u32 p = 0; p < A64_CALLER_SAVED_REGS; p++)
  {
    _ra->fixed[p].count = 0;
  }
  for (u32 p = 0; p < A64_ARG_REGS; p++)
  {
    RaFixedWrite(_ra, &state, p, 0); /* the incoming arguments */
  }

  for (u32 i = 0; i < func->insns.count; i++)
  {
    A64Insn* insn = &func->insns.items[i];
    u32 readAt = 2u * i + 1u;
    u32 writeAt = 2u * i + 2u;
    RaOperands ops;
    RaOperandsOf(insn, &ops);
    for (u32 k = 0; k < ops.useCount; k++)
    {
      u32 reg = *ops.uses[k];
      if (RaIsVirtual(reg))
      {
        RaInterval* interval = &_ra->intervals[reg - A64_FIRST_VREG];
        NC_ASSERT(interval->seen); /* written before it is read */
        interval->end = readAt;
      }
      else if (RaIsCallerSaved(reg))
      {
        RaFixedRead(&state, reg, readAt);
      }
    }
    if (insn->op == (u16)A64OpBL)
    {
      for (u32 p = 0; p < insn->argRegCount; p++)
      {
        RaFixedRead(&state, p, readAt);
      }
      for (u32 p = 0; p < A64_CALLER_SAVED_REGS; p++)
      {
        RaFixedWrite(_ra, &state, p, writeAt); /* the callee may change all of them */
      }
    }
    if (ops.def != nullptr)
    {
      u32 reg = *ops.def;
      if (RaIsVirtual(reg))
      {
        RaInterval* interval = &_ra->intervals[reg - A64_FIRST_VREG];
        if (!interval->seen)
        {
          interval->seen = true;
          interval->start = writeAt;
        }
        interval->end = writeAt > interval->end ? writeAt : interval->end;
      }
      else if (RaIsCallerSaved(reg))
      {
        RaFixedWrite(_ra, &state, reg, writeAt);
      }
    }
    if ((insn->flags & A64_FLAG_COPY) != 0)
    {
      bool toVirtual = RaIsVirtual(insn->rd);
      bool fromVirtual = RaIsVirtual(insn->rm);
      if (fromVirtual && RaIsCallerSaved(insn->rd))
      {
        _ra->intervals[insn->rm - A64_FIRST_VREG].hint = insn->rd;
      }
      else if (toVirtual && RaIsCallerSaved(insn->rm))
      {
        _ra->intervals[insn->rd - A64_FIRST_VREG].hint = insn->rm;
      }
      else if (toVirtual && fromVirtual)
      {
        _ra->intervals[insn->rd - A64_FIRST_VREG].hintVreg = insn->rm;
      }
    }
  }
  for (u32 p = 0; p < A64_CALLER_SAVED_REGS; p++)
  {
    RaFixedClose(_ra, &state, p);
  }
}

static int RaCompareOrder(const void* _left, const void* _right)
{
  const RaOrder* left = (const RaOrder*)_left;
  const RaOrder* right = (const RaOrder*)_right;
  if (left->start != right->start)
  {
    return left->start < right->start ? -1 : 1;
  }
  return left->vreg < right->vreg ? -1 : (left->vreg > right->vreg ? 1 : 0);
}

static bool RaIsFree(const Ra* _ra, const u32* _owners, u32 _reg, const RaInterval* _interval)
{
  return _reg != RA_NONE && _owners[_reg] == RA_NONE && !RaFixedConflict(_ra, _reg, _interval->start, _interval->end);
}

/* The candidates in order of preference: caller-saved first, so that a frame is only needed when a
 * value lives across a call or the caller-saved registers run out; then x19 upward, lowest first, so
 * that the registers to save are a run from x19 (Design/09 §2). */
static u32 RaCandidate(u32 _index)
{
  return _index < A64_CALLER_SAVED_REGS ? _index : A64_FIRST_CALLEE_SAVED + (_index - A64_CALLER_SAVED_REGS);
}

/* Assigns registers in order of first write. Returns false if it had to spill: the spilled intervals
 * are marked and the pass must be repeated after the rewrite. */
static bool RaScan(Ra* _ra)
{
  A64Func* func = _ra->func;
  u32 vregCount = func->nextVreg - A64_FIRST_VREG;
  RaOrder* order = ARENA_NEW_ARRAY(_ra->arena, RaOrder, vregCount + 1u);
  u32 orderCount = 0;
  for (u32 v = 0; v < vregCount; v++)
  {
    if (_ra->intervals[v].seen)
    {
      order[orderCount].start = _ra->intervals[v].start;
      order[orderCount].vreg = v;
      orderCount++;
    }
  }
  if (orderCount > 1u)
  {
    qsort(order, orderCount, sizeof *order, RaCompareOrder);
  }

  u32 owners[RA_REG_COUNT]; /* the interval (by vreg index) holding each register, or RA_NONE */
  for (u32 p = 0; p < RA_REG_COUNT; p++)
  {
    owners[p] = RA_NONE;
  }
  u32 candidateCount = A64_CALLER_SAVED_REGS + A64_CALLEE_SAVED_REGS;
  bool complete = true;
  for (u32 n = 0; n < orderCount; n++)
  {
    u32 v = order[n].vreg;
    RaInterval* interval = &_ra->intervals[v];
    for (u32 p = 0; p < RA_REG_COUNT; p++)
    {
      if (owners[p] != RA_NONE && _ra->intervals[owners[p]].end < interval->start)
      {
        owners[p] = RA_NONE;
      }
    }
    u32 chosen = RA_NONE;
    if (RaIsFree(_ra, owners, interval->hint, interval))
    {
      chosen = interval->hint;
    }
    if (chosen == RA_NONE && interval->hintVreg != RA_NONE)
    {
      u32 hinted = _ra->intervals[interval->hintVreg - A64_FIRST_VREG].phys;
      chosen = RaIsFree(_ra, owners, hinted, interval) ? hinted : RA_NONE;
    }
    for (u32 c = 0; c < candidateCount && chosen == RA_NONE; c++)
    {
      u32 reg = RaCandidate(c);
      chosen = RaIsFree(_ra, owners, reg, interval) ? reg : RA_NONE;
    }
    if (chosen != RA_NONE)
    {
      interval->phys = chosen;
      owners[chosen] = v;
      continue;
    }

    /* Spill whichever ends last: this interval, or one holding a register this one could otherwise
     * have. Ties keep this interval, which is the cheaper rewrite. */
    u32 victim = RA_NONE;
    u32 victimEnd = 0;
    u32 victimReg = RA_NONE;
    if (v + A64_FIRST_VREG < _ra->spillableEnd)
    {
      victim = v;
      victimEnd = interval->end;
    }
    for (u32 c = 0; c < candidateCount; c++)
    {
      u32 reg = RaCandidate(c);
      u32 owner = owners[reg];
      if (owner == RA_NONE || owner + A64_FIRST_VREG >= _ra->spillableEnd || RaFixedConflict(_ra, reg, interval->start, interval->end))
      {
        continue;
      }
      if (victim == RA_NONE || _ra->intervals[owner].end > victimEnd)
      {
        victim = owner;
        victimEnd = _ra->intervals[owner].end;
        victimReg = reg;
      }
    }
    NC_ASSERT(victim != RA_NONE); /* only temporaries are live, and they always fit */
    _ra->intervals[victim].spilled = true;
    complete = false;
    if (victim != v)
    {
      _ra->intervals[victim].phys = RA_NONE;
      interval->phys = victimReg;
      owners[victimReg] = v;
    }
  }
  return complete;
}

/* ---- Rewrites ---- */

static void RaPushLoadStore(A64InsnVec* _out, A64Op _op, u32 _reg, u32 _slot)
{
  A64Insn insn;
  memset(&insn, 0, sizeof insn);
  insn.op = (u16)_op;
  insn.rd = _reg;
  insn.rn = A64_REG_FP;
  insn.rm = A64_REG_ZR;
  insn.ra = A64_REG_ZR;
  insn.imm = 2u + _slot; /* [x29, #16 + 8 * slot], above the frame record (Design/09 §3) */
  VEC_PUSH(_out, insn);
}

/* Gives each newly spilled interval a slot and routes every reference to it through a temporary:
 * reloaded before a read, stored after a write. */
static void RaRewriteSpills(Ra* _ra)
{
  A64Func* func = _ra->func;
  u32 vregCount = func->nextVreg - A64_FIRST_VREG;
  for (u32 v = 0; v < vregCount; v++)
  {
    if (_ra->intervals[v].spilled)
    {
      NC_ASSERT(v + A64_FIRST_VREG < _ra->spillableEnd && _ra->spillSlots[v] == 0);
      _ra->spillSlots[v] = ++func->spillSlotCount;
    }
  }
  A64InsnVec out = {0};
  for (u32 i = 0; i < func->insns.count; i++)
  {
    A64Insn insn = func->insns.items[i];
    RaOperands ops;
    RaOperandsOf(&insn, &ops);
    u32 spilledRegs[RA_MAX_USES];
    u32 temps[RA_MAX_USES];
    u32 tempCount = 0;
    for (u32 k = 0; k < ops.useCount; k++)
    {
      u32 reg = *ops.uses[k];
      if (!RaIsVirtual(reg) || reg >= _ra->spillableEnd || _ra->spillSlots[reg - A64_FIRST_VREG] == 0)
      {
        continue;
      }
      u32 t = 0;
      while (t < tempCount && spilledRegs[t] != reg)
      {
        t++;
      }
      if (t == tempCount)
      {
        spilledRegs[t] = reg;
        temps[t] = func->nextVreg++;
        tempCount++;
        RaPushLoadStore(&out, A64OpLDRXui, temps[t], _ra->spillSlots[reg - A64_FIRST_VREG] - 1u);
      }
      *ops.uses[k] = temps[t];
    }
    u32 storeTemp = RA_NONE;
    u32 storeSlot = 0;
    if (ops.def != nullptr && RaIsVirtual(*ops.def) && *ops.def < _ra->spillableEnd && _ra->spillSlots[*ops.def - A64_FIRST_VREG] != 0)
    {
      u32 reg = *ops.def;
      storeSlot = _ra->spillSlots[reg - A64_FIRST_VREG] - 1u;
      u32 t = 0;
      while (t < tempCount && spilledRegs[t] != reg)
      {
        t++;
      }
      storeTemp = t < tempCount ? temps[t] : func->nextVreg++; /* movk reads and writes the same one */
      *ops.def = storeTemp;
    }
    VEC_PUSH(&out, insn);
    if (storeTemp != RA_NONE)
    {
      RaPushLoadStore(&out, A64OpSTRXui, storeTemp, storeSlot);
    }
  }
  VEC_FREE(&func->insns);
  func->insns = out;
}

/* Replaces every virtual register with its register and deletes the copies that became moves of a
 * register to itself. */
static void RaRewriteAssigned(Ra* _ra)
{
  A64Func* func = _ra->func;
  u32 calleeSavedEnd = 0;
  u32 kept = 0;
  for (u32 i = 0; i < func->insns.count; i++)
  {
    A64Insn insn = func->insns.items[i];
    RaOperands ops;
    RaOperandsOf(&insn, &ops);
    for (u32 k = 0; k < ops.useCount; k++)
    {
      if (RaIsVirtual(*ops.uses[k]))
      {
        *ops.uses[k] = _ra->intervals[*ops.uses[k] - A64_FIRST_VREG].phys;
      }
    }
    if (ops.def != nullptr && RaIsVirtual(*ops.def))
    {
      *ops.def = _ra->intervals[*ops.def - A64_FIRST_VREG].phys;
      if (*ops.def >= A64_FIRST_CALLEE_SAVED && *ops.def + 1u - A64_FIRST_CALLEE_SAVED > calleeSavedEnd)
      {
        calleeSavedEnd = *ops.def + 1u - A64_FIRST_CALLEE_SAVED;
      }
    }
    NC_ASSERT(insn.rd < A64_FIRST_VREG && insn.rn < A64_FIRST_VREG && insn.rm < A64_FIRST_VREG && insn.ra < A64_FIRST_VREG);
    if ((insn.flags & A64_FLAG_COPY) != 0 && insn.rd == insn.rm)
    {
      continue;
    }
    func->insns.items[kept++] = insn;
  }
  func->insns.count = kept;
  func->calleeSavedCount = calleeSavedEnd;
}

void A64Allocate(A64Func* _func, Arena* _arena)
{
  Ra ra;
  memset(&ra, 0, sizeof ra);
  ra.func = _func;
  ra.arena = _arena;
  ra.spillableEnd = _func->nextVreg;
  ra.spillSlots = ARENA_NEW_ARRAY(_arena, u32, _func->nextVreg - A64_FIRST_VREG + 1u);
  for (;;)
  {
    RaBuild(&ra);
    if (RaScan(&ra))
    {
      break;
    }
    RaRewriteSpills(&ra);
  }
  RaRewriteAssigned(&ra);
  for (u32 p = 0; p < A64_CALLER_SAVED_REGS; p++)
  {
    VEC_FREE(&ra.fixed[p]);
  }
}
