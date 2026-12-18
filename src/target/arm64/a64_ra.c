/* a64_ra.c — linear-scan register allocation for one block over x0–x15 (Design/06 §4). */
#include "a64.h"

#include <string.h>

/* Outside the range of an int, so these are const objects rather than enumerators. */
static const u32 RA_NONE = 0xFFFFFFFFu;  /* no register, no owner */
static const u32 RA_FIXED = 0xFFFFFFFEu; /* owned by an incoming argument that has not been read yet */

typedef struct RaInterval
{
  u32 start; /* index of the defining instruction */
  u32 end;   /* index of the last instruction that reads or writes it */
  u32 hint;  /* the physical register it would like, or RA_NONE */
  u32 phys;  /* the assigned register, or RA_NONE */
  bool seen;
} RaInterval;

/* The registers an instruction reads, as pointers so they can be rewritten; returns the count. */
static u32 RaUses(A64Insn* _insn, u32** _uses)
{
  u32 count = 0;
  switch (A64FormOf((A64Op)_insn->op))
  {
  case A64FormRrrr:
    _uses[count++] = &_insn->ra;
    _uses[count++] = &_insn->rn;
    _uses[count++] = &_insn->rm;
    break;
  case A64FormRrr:
  case A64FormCsel:
    _uses[count++] = &_insn->rn;
    _uses[count++] = &_insn->rm;
    break;
  case A64FormRri12:
  case A64FormBfm:
  case A64FormLdrUi:
    _uses[count++] = &_insn->rn;
    break;
  case A64FormMovWide:
    if (_insn->op == (u16)A64OpMOVKWi || _insn->op == (u16)A64OpMOVKXi)
    {
      _uses[count++] = &_insn->rd; /* movk keeps the other chunks */
    }
    break;
  case A64FormNone:
    break;
  default:
    NC_ASSERT(false);
    break;
  }
  return count;
}

static bool RaDefines(const A64Insn* _insn)
{
  return A64FormOf((A64Op)_insn->op) != A64FormNone;
}

static bool RaIsVirtual(u32 _reg)
{
  return _reg >= A64_FIRST_VREG && _reg != RA_NONE;
}

static bool RaIsAllocatable(u32 _reg)
{
  return _reg < A64_ALLOCATABLE_REGS;
}

bool A64Allocate(A64Func* _func, Arena* _arena, Diag* _diag, const char* _sourceName, const char* _funcName)
{
  u32 insnCount = _func->insns.count;
  u32 vregCount = _func->nextVreg - A64_FIRST_VREG;
  RaInterval* intervals = ARENA_NEW_ARRAY(_arena, RaInterval, vregCount + 1u);
  for (u32 v = 0; v < vregCount; v++)
  {
    intervals[v].hint = RA_NONE;
    intervals[v].phys = RA_NONE;
  }
  u32 fixedEnd[A64_ALLOCATABLE_REGS];
  bool physWritten[A64_ALLOCATABLE_REGS];
  for (u32 p = 0; p < A64_ALLOCATABLE_REGS; p++)
  {
    fixedEnd[p] = RA_NONE;
    physWritten[p] = false;
  }

  /* Live intervals, hints, and the argument registers read before anything writes them. */
  for (u32 i = 0; i < insnCount; i++)
  {
    A64Insn* insn = &_func->insns.items[i];
    u32* uses[3] = {nullptr, nullptr, nullptr};
    u32 useCount = RaUses(insn, uses);
    for (u32 k = 0; k < useCount; k++)
    {
      u32 reg = *uses[k];
      if (RaIsVirtual(reg))
      {
        RaInterval* interval = &intervals[reg - A64_FIRST_VREG];
        NC_ASSERT(interval->seen); /* defined before use */
        interval->end = i;
      }
      else if (RaIsAllocatable(reg) && !physWritten[reg])
      {
        fixedEnd[reg] = i;
      }
      else
      {
        NC_ASSERT(reg == A64_REG_ZR || RaIsAllocatable(reg));
      }
    }
    if (RaDefines(insn))
    {
      u32 reg = insn->rd;
      if (RaIsVirtual(reg))
      {
        RaInterval* interval = &intervals[reg - A64_FIRST_VREG];
        if (!interval->seen)
        {
          interval->seen = true;
          interval->start = i;
        }
        interval->end = i;
      }
      else if (RaIsAllocatable(reg))
      {
        physWritten[reg] = true;
      }
    }
    if ((insn->flags & A64_FLAG_COPY) != 0)
    {
      if (RaIsVirtual(insn->rm) && RaIsAllocatable(insn->rd))
      {
        intervals[insn->rm - A64_FIRST_VREG].hint = insn->rd;
      }
      else if (RaIsVirtual(insn->rd) && RaIsAllocatable(insn->rm))
      {
        intervals[insn->rd - A64_FIRST_VREG].hint = insn->rm;
      }
    }
  }

  /* The scan. A register whose last read is at instruction i may be written by instruction i. */
  u32 owners[A64_ALLOCATABLE_REGS];
  u32 ownerEnds[A64_ALLOCATABLE_REGS];
  for (u32 p = 0; p < A64_ALLOCATABLE_REGS; p++)
  {
    owners[p] = fixedEnd[p] == RA_NONE ? RA_NONE : RA_FIXED;
    ownerEnds[p] = fixedEnd[p];
  }
  for (u32 i = 0; i < insnCount; i++)
  {
    for (u32 p = 0; p < A64_ALLOCATABLE_REGS; p++)
    {
      if (owners[p] != RA_NONE && ownerEnds[p] <= i)
      {
        owners[p] = RA_NONE;
      }
    }
    const A64Insn* insn = &_func->insns.items[i];
    if (!RaDefines(insn))
    {
      continue;
    }
    u32 reg = insn->rd;
    if (RaIsAllocatable(reg))
    {
      NC_ASSERT(owners[reg] == RA_NONE); /* only the result copy writes a fixed register, at the end */
      continue;
    }
    if (!RaIsVirtual(reg))
    {
      continue;
    }
    RaInterval* interval = &intervals[reg - A64_FIRST_VREG];
    if (interval->start != i)
    {
      continue; /* a later write of the same register, such as movk */
    }
    u32 chosen = RA_NONE;
    if (interval->hint != RA_NONE && owners[interval->hint] == RA_NONE)
    {
      chosen = interval->hint;
    }
    for (u32 p = 0; p < A64_ALLOCATABLE_REGS && chosen == RA_NONE; p++)
    {
      if (owners[p] == RA_NONE)
      {
        chosen = p;
      }
    }
    if (chosen == RA_NONE)
    {
      DiagReport(_diag, _sourceName, 0, 0, DiagIdTooManyRegisters, _funcName);
      return false;
    }
    interval->phys = chosen;
    owners[chosen] = reg;
    /* A dead definition still needs its register for the instruction that writes it. */
    ownerEnds[chosen] = interval->end > i ? interval->end : i + 1u;
  }

  /* Rewrite, and delete the copies that allocation made redundant. */
  u32 kept = 0;
  for (u32 i = 0; i < insnCount; i++)
  {
    A64Insn insn = _func->insns.items[i];
    u32* uses[3] = {nullptr, nullptr, nullptr};
    u32 useCount = RaUses(&insn, uses);
    for (u32 k = 0; k < useCount; k++)
    {
      if (RaIsVirtual(*uses[k]))
      {
        *uses[k] = intervals[*uses[k] - A64_FIRST_VREG].phys;
      }
    }
    if (RaDefines(&insn) && RaIsVirtual(insn.rd))
    {
      insn.rd = intervals[insn.rd - A64_FIRST_VREG].phys;
    }
    if ((insn.flags & A64_FLAG_COPY) != 0 && insn.rd == insn.rm)
    {
      continue;
    }
    _func->insns.items[kept++] = insn;
  }
  _func->insns.count = kept;
  return true;
}
