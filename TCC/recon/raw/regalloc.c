/* regalloc.c - module in code segment 21ab of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- regalloc_init @ 21ab:000e  [verified] ---- */
/* Clears the value free list and the live list. */

/* Clears the value free list and the live list. */

void __cdecl16far regalloc_init(void)

{
  regvalue_free._2_2_ = 0;
  regvalue_free._0_2_ = (RegValue *)0x0;
  regvalue_list._2_2_ = 0;
  regvalue_list._0_2_ = (RegValue *)0x0;
  return;
}


/* ---- new_reg_value @ 21ab:0027  [verified] ---- */
/* Allocates a 20-byte register-value record (free list 3420:5004). */

/* Allocates a 20-byte register-value record (free list 3420:5004). */

Node * new_reg_value(int reg)

{
  RegValue *pRVar1;
  RegValue *pRVar2;
  undefined2 uVar3;
  RegValue *pRVar4;
  
  if (regvalue_free == (RegValue *)0x0) {
    pRVar4 = arena_alloc(0x14);
    pRVar1 = regvalue_free;
  }
  else {
    pRVar1 = regvalue_free->next;
    pRVar4 = regvalue_free;
  }
  regvalue_free = pRVar1;
  uVar3 = (undefined2)((ulong)pRVar4 >> 0x10);
  pRVar2 = (RegValue *)pRVar4;
  *(undefined2 *)((int)&pRVar2->next + 2) = regvalue_list._2_2_;
  *(RegValue **)&pRVar4->next = (RegValue *)regvalue_list;
  regvalue_list._0_2_ = pRVar2;
  regvalue_list._2_2_ = uVar3;
  *(undefined2 *)((int)&(pRVar2->node).type + 2) = 0;
  *(undefined2 *)&(pRVar2->node).type = 0;
  (&pRVar2->node)->op = OP_REGVAR;
  (pRVar2->node).kind = TK_NONE;
  *(int *)&(pRVar2->node).right = reg;
  *(undefined2 *)((int)&(pRVar2->node).left + 2) = 0;
  *(undefined2 *)&(pRVar2->node).left = 0;
  return (Node *)CONCAT22(uVar3,&pRVar2->node);
}


/* ---- regalloc_free_values @ 21ab:00b1  [verified] ---- */
/* Returns all live value records to the free list. */

/* Returns all live value records to the free list. */

void __cdecl16far regalloc_free_values(void)

{
  int *piVar1;
  RegValue *pRVar2;
  RegValue *pRVar3;
  int iVar4;
  RegDesc *pRVar5;
  
  while (pRVar3 = regvalue_list, pRVar2 = (RegValue *)regvalue_list, iVar4 = regvalue_list._2_2_,
        (RegValue *)regvalue_list != (RegValue *)0x0 || regvalue_list._2_2_ != 0) {
    piVar1 = (int *)((int)&((RegValue *)regvalue_list)->next + 2);
    regvalue_list = regvalue_list->next;
    *piVar1 = regvalue_free._2_2_;
    *(RegValue **)&pRVar3->next = (RegValue *)regvalue_free;
    regvalue_free._2_2_ = iVar4;
    regvalue_free._0_2_ = pRVar2;
  }
  reg_lru_clock = 0;
  for (pRVar5 = (RegDesc *)(reg_desc + 1); pRVar5->name != (char *)0x0; pRVar5 = pRVar5 + 1) {
    if ('\0' < (char)pRVar5->busy) {
      pRVar5->busy = 0;
      *(undefined2 *)((int)&pRVar5->value + 2) = 0;
      *(undefined2 *)&pRVar5->value = 0;
    }
  }
  return;
}


/* ---- node_in_reg_class @ 21ab:011d  [verified] ---- */
/* 1 if the node is OP_REGVAR in the wanted register (or, with bit 0x8000, in the wanted class mask). */

/* 1 if the node is OP_REGVAR in the wanted register (or, with bit 0x8000, in the wanted class
   mask). */

int __stdcall16far node_in_reg_class(Node *n,int mask)

{
  if ((n != (Node *)0x0) && (n->op == OP_REGVAR)) {
    if ((mask & 0x8000U) == 0) {
      if (*(int *)&((Node *)n)->right == mask) {
        return 1;
      }
    }
    else if ((*(uint *)((int)&reg_desc[0].class_mask + *(int *)&((Node *)n)->right * 0x10) &
             mask & 0x7fffU) != 0) {
      return 1;
    }
  }
  return 0;
}


/* ---- get_reg @ 21ab:016e  [verified] ---- */
/* Gets a register of the wanted class (preferred, allowed), spilling the least recently used one if needed; returns an OP_REGVAR operand node. */

/* Gets a register of the wanted class (preferred, allowed), spilling the least recently used one if
   needed; returns an OP_REGVAR operand node. */

Node * __stdcall16far get_reg(int a1,int a2,uchar a3)

{
  int iVar1;
  int iVar2;
  RegDesc *r;
  Node *pNVar3;
  
  if ((((a1 & 0x8000U) == 0) && ((a2 & 0x8000U) != 0)) &&
     ((*(uint *)((int)&reg_desc[0].class_mask + a1 * 0x10) & a2 & 0x7fff) != 0)) {
    a2 = a1;
  }
  if ((a2 & 0x8000U) == 0) {
    r = (RegDesc *)reg_desc + a2;
    while( true ) {
      iVar1 = reg_is_free_tree(r);
      if (iVar1 != 0) break;
      spill_lru_register();
    }
    iVar1 = a2;
LAB_21ab_0203:
    r->busy = 1;
    r->lru = reg_lru_clock;
    reg_lru_clock = reg_lru_clock + 1;
    pNVar3 = new_reg_value(iVar1);
    *(undefined2 *)((int)&r->value + 2) = (int)((ulong)pNVar3 >> 0x10);
    *(Node **)&r->value = (Node *)pNVar3;
    ((Node *)r->value)->kind = a3;
    mark_reg_busy_tree(r->lo);
    mark_reg_busy_tree(r->hi);
                    /* WARNING: Load size is inaccurate */
    return (Node *)CONCAT22(*(undefined2 *)((int)&r->value + 2),r->value);
  }
  a2 = a2 & 0x7fff;
  if ((a1 & a2) != 0) {
    a2 = a2 & a1;
  }
  do {
    iVar1 = 1;
    for (r = (RegDesc *)(reg_desc + 1); r->name != (char *)0x0; r = r + 1) {
      if ((r->class_mask & a2) != 0) {
        iVar2 = reg_is_free_tree(r);
        if (iVar2 != 0) break;
      }
      iVar1 = iVar1 + 1;
    }
    if (r->name != (char *)0x0) goto LAB_21ab_0203;
    spill_lru_register();
  } while( true );
}


/* ---- spill_lru_register @ 21ab:023d  [verified] ---- */
/* Spills the busy register with the lowest LRU stamp; F1 Register allocation failure if none. */

/* Spills the busy register with the lowest LRU stamp; F1 Register allocation failure if none. */

void __cdecl16near spill_lru_register(void)

{
  RegDesc *pRVar1;
  RegDesc *r;
  
  r = (RegDesc *)0x0;
  for (pRVar1 = (RegDesc *)(reg_desc + 1); pRVar1->name != (char *)0x0; pRVar1 = pRVar1 + 1) {
    if (('\0' < (char)pRVar1->busy) && ((r == (RegDesc *)0x0 || (pRVar1->lru < r->lru)))) {
      r = pRVar1;
    }
  }
  if (r == (RegDesc *)0x0) {
    fatal(1);
  }
                    /* WARNING: Load size is inaccurate */
  spill_value((Node *)CONCAT22(*(undefined2 *)((int)&r->value + 2),r->value),r->class_mask);
  mark_reg_free_tree(r);
  return;
}


/* ---- reg_reset @ 21ab:0286  [verified] ---- */
/* Clears one register's owner and marks it unavailable (busy = -1). */

/* Clears one register's owner and marks it unavailable (busy = -1). */

void __stdcall16far reg_reset(int reg)

{
  int iVar1;
  
  iVar1 = reg * 0x10;
  *(undefined1 *)((int)&reg_desc[0].busy + iVar1) = 0xff;
  *(undefined2 *)((int)&reg_desc[0].value + 2 + iVar1) = 0;
  *(undefined2 *)((int)&reg_desc[0].value + iVar1) = 0;
  return;
}


/* ---- reserve_reg @ 21ab:02a8  [verified] ---- */
/* Spills until a specific register is free, then marks it busy. */

/* Spills until a specific register is free, then marks it busy. */

void __stdcall16far reserve_reg(int reg)

{
  int iVar1;
  int iVar2;
  
  iVar2 = reg * 0x10;
  while( true ) {
    iVar1 = reg_is_free_tree((RegDesc *)reg_desc + reg);
    if (iVar1 != 0) break;
    spill_lru_register();
  }
  *(undefined1 *)((int)&reg_desc[0].busy + iVar2) = 1;
  *(word *)((int)&reg_desc[0].lru + iVar2) = reg_lru_clock;
  reg_lru_clock = reg_lru_clock + 1;
  *(undefined2 *)((int)&reg_desc[0].value + 2 + iVar2) = 0;
  *(undefined2 *)((int)&reg_desc[0].value + iVar2) = 0;
  return;
}


/* ---- free_reg @ 21ab:02e3  [verified] ---- */
/* Frees a register and its halves. */

/* Frees a register and its halves. */

void __stdcall16far free_reg(int reg)

{
  mark_reg_free_tree((RegDesc *)reg_desc + reg);
  return;
}


/* ---- mark_reg_busy_tree @ 21ab:02f8  [verified] ---- */
/* Marks a register descriptor and its sub-registers busy. */

/* Marks a register descriptor and its sub-registers busy. */

void mark_reg_busy_tree(RegDesc *r)

{
  if (r != (RegDesc *)0x0) {
    r->busy = 1;
    r->lru = 25000;
    *(undefined2 *)((int)&r->value + 2) = 0;
    *(undefined2 *)&r->value = 0;
    mark_reg_busy_tree(r->lo);
    mark_reg_busy_tree(r->hi);
  }
  return;
}


/* ---- reg_is_free @ 21ab:0327  [verified] ---- */
/* 1 if a register (and its sub-registers) is free. */

/* 1 if a register (and its sub-registers) is free. */

int __stdcall16far reg_is_free(int reg)

{
  int iVar1;
  
  iVar1 = reg_is_free_tree((RegDesc *)reg_desc + reg);
  return iVar1;
}


/* ---- reg_is_free_tree @ 21ab:033e  [verified] ---- */
/* Recursive free check over sub-registers. */

/* Recursive free check over sub-registers. */

int __stdcall16far reg_is_free_tree(RegDesc *r)

{
  int iVar1;
  
  if (r != (RegDesc *)0x0) {
    if (r->busy != 0) {
      return 0;
    }
    if ((r->has_halves == 0) && (r->lo != (RegDesc *)0x0)) {
      iVar1 = reg_is_free_tree(r->lo);
      if ((iVar1 == 0) || (iVar1 = reg_is_free_tree(r->hi), iVar1 == 0)) {
        return 0;
      }
      return 1;
    }
  }
  return 1;
}


/* ---- free_reg_if_owner @ 21ab:0386  [verified] ---- */
/* Frees the node's register if the node still owns it. */

/* Frees the node's register if the node still owns it. */

void __stdcall16far free_reg_if_owner(Node *n)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)&((Node *)n)->right;
  iVar2 = iVar1 * 0x10;
  if (n == (Node *)CONCAT22(*(undefined2 *)((int)&reg_desc[0].value + 2 + iVar2),
                            (Node *)*(undefined2 *)((int)&reg_desc[0].value + iVar2))) {
    mark_reg_free_tree((RegDesc *)reg_desc + iVar1);
  }
  return;
}


/* ---- mark_reg_free_tree @ 21ab:03b1  [verified] ---- */
/* Marks a register descriptor and its sub-registers free. */

/* Marks a register descriptor and its sub-registers free. */

void mark_reg_free_tree(RegDesc *r)

{
  if (r != (RegDesc *)0x0) {
    r->busy = 0;
    *(undefined2 *)((int)&r->value + 2) = 0;
    *(undefined2 *)&r->value = 0;
    mark_reg_free_tree(r->lo);
    mark_reg_free_tree(r->hi);
  }
  return;
}


/* ---- spill_all_registers @ 21ab:03db  [verified] ---- */
/* Spills every busy register (before calls and inline code). */

/* Spills every busy register (before calls and inline code). */

void __cdecl16far spill_all_registers(void)

{
  RegDesc *pRVar1;
  RegDesc *r;
  
  while( true ) {
    r = (RegDesc *)0x0;
    for (pRVar1 = (RegDesc *)(reg_desc + 1); pRVar1->name != (char *)0x0; pRVar1 = pRVar1 + 1) {
      if (('\0' < (char)pRVar1->busy) && ((r == (RegDesc *)0x0 || (pRVar1->lru < r->lru)))) {
        r = pRVar1;
      }
    }
    if (r == (RegDesc *)0x0) break;
                    /* WARNING: Load size is inaccurate */
    spill_value((Node *)CONCAT22(*(undefined2 *)((int)&r->value + 2),r->value),r->class_mask);
    mark_reg_free_tree(r);
  }
  return;
}


/* ---- take_lo_half @ 21ab:041b  [verified] ---- */
/* Turns a register-pair operand into its low half register. */

/* Turns a register-pair operand into its low half register. */

Node * __stdcall16far take_lo_half(Node *n)

{
  int iVar1;
  Node *pNVar2;
  
  iVar1 = *(int *)&((Node *)n)->right;
  mark_reg_free_tree((RegDesc *)reg_desc + iVar1);
  iVar1 = *(int *)((int)&reg_desc[0].lo + iVar1 * 0x10);
  *(undefined1 *)(iVar1 + 9) = 1;
  *(word *)(iVar1 + 0xe) = reg_lru_clock;
  reg_lru_clock = reg_lru_clock + 1;
  pNVar2 = new_reg_value((iVar1 + -0x126c) / 0x10);
  *(undefined2 *)(iVar1 + 0xc) = (int)((ulong)pNVar2 >> 0x10);
  *(undefined2 *)(iVar1 + 10) = (Node *)pNVar2;
  mark_reg_busy_tree((RegDesc *)*(undefined2 *)(iVar1 + 4));
  mark_reg_busy_tree((RegDesc *)*(undefined2 *)(iVar1 + 6));
  return (Node *)CONCAT22(*(undefined2 *)(iVar1 + 0xc),(Node *)*(undefined2 *)(iVar1 + 10));
}


/* ---- take_hi_half @ 21ab:046f  [verified] ---- */
/* Turns a register-pair operand into its high half register. */

/* Turns a register-pair operand into its high half register. */

Node * __stdcall16far take_hi_half(Node *n)

{
  int iVar1;
  Node *pNVar2;
  
  iVar1 = *(int *)&((Node *)n)->right;
  mark_reg_free_tree((RegDesc *)reg_desc + iVar1);
  iVar1 = *(int *)((int)&reg_desc[0].hi + iVar1 * 0x10);
  *(undefined1 *)(iVar1 + 9) = 1;
  *(word *)(iVar1 + 0xe) = reg_lru_clock;
  reg_lru_clock = reg_lru_clock + 1;
  pNVar2 = new_reg_value((iVar1 + -0x126c) / 0x10);
  *(undefined2 *)(iVar1 + 0xc) = (int)((ulong)pNVar2 >> 0x10);
  *(undefined2 *)(iVar1 + 10) = (Node *)pNVar2;
  mark_reg_busy_tree((RegDesc *)*(undefined2 *)(iVar1 + 4));
  mark_reg_busy_tree((RegDesc *)*(undefined2 *)(iVar1 + 6));
  return (Node *)CONCAT22(*(undefined2 *)(iVar1 + 0xc),(Node *)*(undefined2 *)(iVar1 + 10));
}


/* ---- reg_lo_half @ 21ab:04c3  [verified] ---- */
/* Low-half register index of an operand (itself if not a pair). */

/* Low-half register index of an operand (itself if not a pair). */

Node * __stdcall16far reg_lo_half(Node *n)

{
  int iVar1;
  int in_DX;
  Node *pNVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)n >> 0x10);
  pNVar2 = (Node *)n;
  if (*(int *)((int)&reg_desc[0].lo + *(int *)&pNVar2->right * 0x10) == 0) {
                    /* WARNING: Load size is inaccurate */
    pNVar2 = pNVar2->right;
  }
  else {
    iVar1 = *(int *)((int)&reg_desc[0].lo + *(int *)&pNVar2->right * 0x10) + -0x126c;
    pNVar2 = (Node *)(iVar1 / 0x10);
    in_DX = iVar1 % 0x10;
  }
  return (Node *)CONCAT22(in_DX,pNVar2);
}


/* ---- reg_hi_half @ 21ab:050d  [verified] ---- */
/* High-half register index of an operand (itself if not a pair). */

/* High-half register index of an operand (itself if not a pair). */

Node * __stdcall16far reg_hi_half(Node *n)

{
  int iVar1;
  int in_DX;
  Node *pNVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)n >> 0x10);
  pNVar2 = (Node *)n;
  if (*(int *)((int)&reg_desc[0].hi + *(int *)&pNVar2->right * 0x10) == 0) {
                    /* WARNING: Load size is inaccurate */
    pNVar2 = pNVar2->right;
  }
  else {
    iVar1 = *(int *)((int)&reg_desc[0].hi + *(int *)&pNVar2->right * 0x10) + -0x126c;
    pNVar2 = (Node *)(iVar1 / 0x10);
    in_DX = iVar1 % 0x10;
  }
  return (Node *)CONCAT22(in_DX,pNVar2);
}


/* ---- reg_name @ 21ab:0557  [verified] ---- */
/* Far pointer to the register's name. */

/* Far pointer to the register's name. */

char * __stdcall16far reg_name(Node *n)

{
  return (char *)CONCAT22(0x3420,((RegDesc *)reg_desc + *(int *)&((Node *)n)->right)->name);
}


/* ---- reg_lo_name @ 21ab:0576  [verified] ---- */
/* Name of the low half. */

/* Name of the low half. */

char * __stdcall16far reg_lo_name(Node *n)

{
  return (char *)CONCAT22(0x3420,(char *)*(undefined2 *)
                                          *(undefined2 *)
                                           ((int)&reg_desc[0].lo +
                                           *(int *)&((Node *)n)->right * 0x10));
}


/* ---- reg_hi_name @ 21ab:0598  [verified] ---- */
/* Name of the high half. */

/* Name of the high half. */

char * __stdcall16far reg_hi_name(Node *n)

{
  return (char *)CONCAT22(0x3420,(char *)*(undefined2 *)
                                          *(undefined2 *)
                                           ((int)&reg_desc[0].hi +
                                           *(int *)&((Node *)n)->right * 0x10));
}


/* ---- free_tree_regs @ 21ab:05ba  [verified] ---- */
/* Frees the registers held by an operand tree. */

/* Frees the registers held by an operand tree. */

void free_tree_regs(Node *n)

{
  int iVar1;
  
  do {
    if ((Node *)n == (Node *)0x0 && n._2_2_ == 0) {
      return;
    }
    iVar1 = (int)(char)n->op;
    if (iVar1 == 8) {
      return;
    }
    if (iVar1 < 9) {
      if (iVar1 - 1U < 7) {
                    /* WARNING: Switch is manually overridden */
        switch((undefined4)*(undefined2 *)((iVar1 - 1U) * 2 + 0x5e0)) {
        case 0x220c2:
          free_reg_if_owner(n);
        }
        return;
      }
LAB_21ab_061e:
                    /* WARNING: Load size is inaccurate */
      free_tree_regs((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                      ((Node *)n)->right));
    }
    else {
      if (iVar1 == 0xc) {
        return;
      }
      if (iVar1 < 0xd) {
        if (iVar1 == 9) {
          return;
        }
        if (iVar1 == 10) {
          return;
        }
        if (iVar1 == 0xb) {
          return;
        }
        goto LAB_21ab_061e;
      }
      if (iVar1 != 0x2d) {
        if (iVar1 == 0x3c) {
          return;
        }
        goto LAB_21ab_061e;
      }
    }
    n = ((Node *)n)->left;
  } while( true );
}


/* ---- release_operand @ 21ab:0648  [verified] ---- */
/* Frees the operand's segment register (+4) and its registers. */

/* Frees the operand's segment register (+4) and its registers. */

void __stdcall16far release_operand(Node *n)

{
  if (n != (Node *)0x0) {
    if ((*(char *)((int)&((Node *)n)->type + 2) != '\0') && (((Node *)n)->kind != TK_STRUCT)) {
      free_reg((int)*(char *)((int)&((Node *)n)->type + 2));
    }
  }
  free_tree_regs(n);
  return;
}

