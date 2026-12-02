/* operand.c - module in code segment 14f5 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- spill_value @ 14f5:0000  [verified] ---- */
/* Saves a register value before reuse: push for integer registers, fstp for 8087 slots. */

/* Saves a register value before reuse: push for integer registers, fstp for 8087 slots. */

void __stdcall16far spill_value(Node *n,int a1)

{
  int iVar1;
  RegDesc *r;
  int iVar2;
  Node *pNVar3;
  Insn IVar4;
  
  if (n != (Node *)0x0) {
    if ((a1 & 0x80U) == 0) {
      if ((a1 & 0x108U) == 0) {
        gen_op_n(I_PUSH,n);
      }
      else {
        IVar4 = I_PUSH;
        pNVar3 = reg_hi_half(n);
        gen_op_r(IVar4,(int)(Node *)pNVar3);
        IVar4 = I_PUSH;
        pNVar3 = reg_lo_half(n);
        gen_op_r(IVar4,(int)(Node *)pNVar3);
      }
    }
    else {
      iVar2 = 0;
      for (r = (RegDesc *)(reg_desc + 9); r->name != (char *)0x0; r = r + 1) {
        if (((r->class_mask & 0x80) != 0) && (iVar1 = reg_is_free_tree(r), iVar1 == 0)) {
          iVar2 = iVar2 + 1;
        }
      }
      fpu_discard(iVar2 + -1);
    }
    n->op = OP_COMMA|OP_REGVAR;
  }
  return;
}


/* ---- fpu_discard @ 14f5:0092  [inferred] ---- */
/* Drops an 8087 stack slot (fld/ffree, or a helper call for slot 7). */

/* Drops an 8087 stack slot (fld/ffree, or a helper call for slot 7). */

void __stdcall16far fpu_discard(int a1)

{
  if (a1 == 7) {
    gen_insn(0xc0,0xe,0,0);
  }
  else if (a1 != 0) {
    gen_op_r(I_FLD_0A,a1);
    gen_op_r(I_FFREE,a1 + 1);
  }
  gen_fpu_stack_transfer(0x1a,0xe,-10);
  return;
}


/* ---- gen_fpu_push_double @ 14f5:00e5  [inferred] ---- */
/* FPU store of a double onto the stack (8 bytes). */

/* FPU store of a double onto the stack (8 bytes). */

void __cdecl16far gen_fpu_push_double(void)

{
  gen_fpu_stack_transfer(8,0xd,-8);
  return;
}


/* ---- gen_fpu_load_ldouble @ 14f5:00f7  [inferred] ---- */
/* FPU long-double transfer through a 10-byte stack slot. */

/* FPU long-double transfer through a 10-byte stack slot. */

void __cdecl16far gen_fpu_load_ldouble(void)

{
  gen_fpu_stack_transfer(0x19,0xe,10);
  return;
}


/* ---- gen_move_reg @ 14f5:0109  [verified] ---- */
/* Register-to-register move; push/pop when mov cannot be used (segment registers). */

/* Register-to-register move; push/pop when mov cannot be used (segment registers). */

void __stdcall16far gen_move_reg(int a1,int a2,int a3)

{
  if ((opt_speed == 0) || (a3 == 0)) {
    gen_op_r(I_PUSH,a1);
    gen_op_r(I_POP,a2);
  }
  else {
    gen_op_r_r(I_MOV,a3,a1);
    gen_op_r_r(I_MOV,a2,a3);
  }
  return;
}


/* ---- operand_uses_ds @ 14f5:0154  [verified] ---- */
/* 1 if the operand's segment register (+4) is none or DS. */

/* 1 if the operand's segment register (+4) is none or DS. */

int __stdcall16far operand_uses_ds(Node *n)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)n >> 0x10);
  if ((*(char *)((int)&((Node *)n)->type + 2) == '\0') ||
     (*(char *)((int)&((Node *)n)->type + 2) == '\v')) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- gen_switch_code @ 14f5:0173  [verified] ---- */
/* Switch codegen: evaluates the selector, then picks a jump table when the case range is dense (count*3 >= range), else a search. */

/* Switch codegen: evaluates the selector, then picks a jump table when the case range is dense
   (count*3 >= range), else a search. */

void __stdcall16far gen_switch_code(StmtSwitch *sw)

{
  SwitchCase *cases;
  Stmt *pSVar1;
  StmtSwitch *pSVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)sw >> 0x10);
  pSVar2 = (StmtSwitch *)sw;
  cases = pSVar2->cases;
  pSVar1 = pSVar2->prev;
  regalloc_free_values();
                    /* WARNING: Load size is inaccurate */
  gen_value((Node *)CONCAT22(*(undefined2 *)((int)&pSVar2->expr + 2),pSVar2->expr),1);
  if ((((uint)(pSVar2->ncases * 3) <
        (uint)(*(int *)((int)&((Stmt *)pSVar1)->prev + 2) - ((SwitchCase *)cases)->value)) &&
      (opt_speed == 0)) && (3 < pSVar2->ncases)) {
    gen_switch_table_scan(sw,cases);
  }
  else {
    gen_switch_binary_search(sw,pSVar2->ncases,cases);
  }
  return;
}


/* ---- gen_switch_table_scan @ 14f5:0207  [inferred] ---- */
/* Switch via a value table scanned with a loop (mov cx,count ...). */

/* Switch via a value table scanned with a loop (mov cx,count ...). */

void gen_switch_table_scan(StmtSwitch *sw,SwitchCase *cases)

{
  SwitchCase *pSVar1;
  StmtSwitch *pSVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  Label *label;
  Label *label_00;
  Label *label_01;
  Label *pLVar6;
  
  pSVar1 = cases;
  label = new_label_with_buf();
  label_00 = new_label_with_buf();
  label_01 = new_label_with_buf();
  uVar4 = (undefined2)((ulong)sw >> 0x10);
  pSVar2 = (StmtSwitch *)sw;
  gen_op_r_i(I_MOV,4,pSVar2->ncases);
  pLVar6 = label;
  (*(void *)backend.emit_switch_lookup)();
  code_label(label_01);
  (*(void *)backend.emit_nop_seq)();
  (*(void *)backend.emit_cond_jump)(0x22e4,label_00,3,0x22,pLVar6);
  gen_op_r(I_INC,3);
  gen_op_r(I_INC,3);
  (*(void *)backend.loop)(0x104e,label_01);
                    /* WARNING: Load size is inaccurate */
  code_jump((Label *)CONCAT22(*(undefined2 *)((int)&pSVar2->default_label + 2),pSVar2->default_label
                             ));
  code_label(label_00);
  (*(void *)backend.emit_switch_indexed)(0x22e4,pSVar2->ncases << 1);
  code_label(label);
  for (iVar3 = 0; iVar3 < pSVar2->ncases; iVar3 = iVar3 + 1) {
    (*(void *)backend.emit_word)(0x22e4,((SwitchCase *)cases)->value);
    cases = cases->next;
  }
  for (iVar3 = 0; iVar3 < pSVar2->ncases; iVar3 = iVar3 + 1) {
    uVar5 = (undefined2)((ulong)pSVar1 >> 0x10);
    (*(void *)backend.emit_code)
              (0x22e4,*(undefined2 *)&((SwitchCase *)pSVar1)->label,
               *(undefined2 *)((int)&((SwitchCase *)pSVar1)->label + 2));
    pSVar1 = pSVar1->next;
  }
  return;
}


/* ---- gen_switch_binary_search @ 14f5:0328  [verified] ---- */
/* Recursive binary search over case values; fewer than 4 cases become a compare chain. */

/* Recursive binary search over case values; fewer than 4 cases become a compare chain. */

void gen_switch_binary_search(StmtSwitch *sw,int ncases,SwitchCase *cases)

{
  SwitchCase *pSVar1;
  int iVar2;
  uint ncases_00;
  undefined2 uVar3;
  Label *label;
  undefined4 local_e;
  SwitchCase *local_a;
  
  while( true ) {
    if (ncases < 4) {
      for (iVar2 = 0; iVar2 < ncases; iVar2 = iVar2 + 1) {
        uVar3 = (undefined2)((ulong)cases >> 0x10);
        pSVar1 = (SwitchCase *)cases;
        gen_op_r_i(I_CMP,1,pSVar1->value);
        (*(void *)backend.emit_cond_jump)
                  (0x104e,*(undefined2 *)&pSVar1->label,*(undefined2 *)((int)&pSVar1->label + 2),3);
        cases = cases->next;
      }
                    /* WARNING: Load size is inaccurate */
      code_jump((Label *)CONCAT22(*(undefined2 *)((int)&((StmtSwitch *)sw)->default_label + 2),
                                  ((StmtSwitch *)sw)->default_label));
      return;
    }
    ncases_00 = (uint)ncases >> 1;
    local_e = cases;
    iVar2 = 1;
    while( true ) {
      if (ncases <= iVar2) break;
      if (iVar2 - 1U == ncases_00) {
        local_a = local_e;
      }
      iVar2 = iVar2 + 1;
      local_e = local_e->next;
    }
    if ((uint)(((SwitchCase *)local_e)->value - ((SwitchCase *)cases)->value) <= (uint)(ncases * 3))
    break;
    uVar3 = (undefined2)((ulong)local_a >> 0x10);
    pSVar1 = (SwitchCase *)local_a;
    gen_op_r_i(I_CMP,1,pSVar1->value);
    (*(void *)backend.emit_cond_jump)
              (0x104e,*(undefined2 *)&pSVar1->label,*(undefined2 *)((int)&pSVar1->label + 2),3);
    label = new_label_with_buf();
    (*(void *)backend.emit_cond_jump)
              ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x128,label,3,0x24);
    gen_switch_binary_search(sw,ncases_00,cases);
    code_label(label);
    ncases = ncases - (ncases_00 + 1);
    cases = local_a->next;
  }
  gen_switch_jump_table(sw,ncases,cases,local_e);
  return;
}


/* ---- gen_switch_jump_table @ 14f5:046f  [verified] ---- */
/* Dense switch: sub/cmp/shl then an indirect jump through a table. */

/* Dense switch: sub/cmp/shl then an indirect jump through a table. */

void gen_switch_jump_table(StmtSwitch *sw,int ncases,SwitchCase *first,SwitchCase *last)

{
  SwitchCase *pSVar1;
  StmtSwitch *pSVar2;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  Label *pLVar7;
  
  uVar5 = (undefined2)((ulong)first >> 0x10);
  pSVar1 = (SwitchCase *)first;
  if (pSVar1->value != 0) {
    gen_op_r_i(I_SUB,1,pSVar1->value);
  }
  gen_op_r_i(I_CMP,1,((SwitchCase *)last)->value - pSVar1->value);
  uVar6 = (undefined2)((ulong)sw >> 0x10);
  pSVar2 = (StmtSwitch *)sw;
  (*(void *)backend.emit_cond_jump)
            (0x104e,*(undefined2 *)&pSVar2->default_label,
             *(undefined2 *)((int)&pSVar2->default_label + 2),4,0x24);
  gen_op_r_r(I_MOV,3,1);
  gen_op_r_i(I_SHL,3,1);
  pLVar7 = new_label_with_buf();
  (*(void *)backend.emit_switch_jump)
            ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x128,pLVar7);
  iVar3 = pSVar1->value;
  for (iVar4 = 0; iVar4 < ncases; iVar4 = iVar4 + 1) {
    while( true ) {
      uVar5 = (undefined2)((ulong)first >> 0x10);
      pSVar1 = (SwitchCase *)first;
      if (pSVar1->value <= iVar3) break;
      iVar3 = iVar3 + 1;
      (*(void *)backend.emit_code)
                ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x128,
                 *(undefined2 *)&pSVar2->default_label,
                 *(undefined2 *)((int)&pSVar2->default_label + 2));
    }
    (*(void *)backend.emit_code)
              ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x128,
               *(undefined2 *)&pSVar1->label,*(undefined2 *)((int)&pSVar1->label + 2));
    iVar3 = iVar3 + 1;
    first = first->next;
  }
  return;
}


/* ---- op_has_side_effect @ 14f5:0545  [verified] ---- */
/* 1 for assignment ops, &&, ||, ?:, calls and OP_34. */

/* 1 for assignment ops, &&, ||, ?:, calls and OP_34. */

int op_has_side_effect(int a1)

{
  int iVar1;
  
  if ((((a1 < 0x17) || (0x21 < a1)) && (a1 != 0x33)) &&
     (((a1 != 0x32 && (a1 != 0x30)) && ((a1 != 0x36 && (a1 != 0x34)))))) {
    iVar1 = 0;
  }
  else {
    iVar1 = 1;
  }
  return iVar1;
}


/* ---- gen_operand @ 14f5:057b  [inferred] ---- */
/* Makes a tree addressable as an instruction operand (register, memory or constant), generating code as needed. */

/* Makes a tree addressable as an instruction operand (register, memory or constant), generating
   code as needed. */

Node * __stdcall16far gen_operand(Node *n)

{
  char cVar1;
  undefined2 uVar2;
  Node *n_00;
  Node *n_01;
  int iVar3;
  Node *pNVar4;
  Node *pNVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 unaff_SS;
  Node *pNVar8;
  
  uVar6 = (undefined2)((ulong)n >> 0x10);
  pNVar4 = (Node *)n;
  if (pNVar4->kind == TK_STRUCT) {
    *(undefined1 *)((int)&pNVar4->type + 2) = 0;
  }
  if (n->op == OP_LABEL) {
    if ('\x02' < (char)pNVar4->kind) {
      return n;
    }
  }
  else {
    if (n->op == OP_08) {
      return n;
    }
    if (n->op == OP_AUTO) {
      return n;
    }
    if (n->op == OP_REGVAR) {
      return n;
    }
    if (n->op == OP_FCONST) {
      gen_expr_node((Node **)CONCAT22(unaff_SS,&n),-0x7f80);
      return n;
    }
    if (n->op == OP_GLOBAL) {
      iVar3 = symbol_is_near(n);
      if (iVar3 == 0) {
        return n;
      }
      if (*(char *)((int)&((Node *)n)->type + 2) == '\0') {
        pNVar8 = get_reg(-0x7fed,-0x7fed,'\x03');
        gen_insn(0xcf,0x24,(long)pNVar8,(long)n);
        reserve_reg(10);
        gen_op_r_n(I_MOV,10,pNVar8);
        release_operand(pNVar8);
        *(undefined1 *)((int)&((Node *)n)->type + 2) = 10;
        return n;
      }
      return n;
    }
  }
  if (n->op != OP_DEREF) {
    fatal(0);
  }
  pNVar8 = ((Node *)n)->left;
  uVar6 = (undefined2)((ulong)pNVar8 >> 0x10);
  pNVar4 = (Node *)pNVar8;
  cVar1 = *(char *)((int)&pNVar4->type + 1);
  if (pNVar8->op == OP_ADD) {
    if ((pNVar4->left->op == OP_ADDR) && (pNVar4->right->op == OP_ICONST)) {
      uVar7 = (undefined2)((ulong)pNVar4->left >> 0x10);
      pNVar5 = (Node *)pNVar4->left;
      uVar2 = *(undefined2 *)((int)&pNVar5->left + 2);
      pNVar8 = gen_struct_copy(n,(Node *)CONCAT13((char)((uint)uVar2 >> 8),
                                                  CONCAT12((char)uVar2,*(undefined2 *)&pNVar5->left)
                                                 ),*(int *)&((Node *)pNVar4->right)->left);
      return pNVar8;
    }
  }
  else if (pNVar8->op == OP_ADDR) {
    uVar2 = *(undefined2 *)((int)&pNVar4->left + 2);
    pNVar8 = gen_struct_copy(n,(Node *)CONCAT13((char)((uint)uVar2 >> 8),
                                                CONCAT12((char)uVar2,*(undefined2 *)&pNVar4->left)),
                             0);
    return pNVar8;
  }
  if (pNVar4->kind == TK_PTR_FAR_B) {
    gen_deref_operand(n);
  }
  else {
    iVar3 = segreg_for_modifier((int)cVar1);
    *(undefined1 *)((int)&((Node *)n)->type + 2) = (char)iVar3;
    if (pNVar8->op == OP_ADD) {
      n_00 = pNVar4->left;
      n_01 = pNVar4->right;
      if (n_00->op == OP_LABEL) {
        iVar3 = const_operand_class(n_01);
        if (iVar3 != 0) {
          return n;
        }
        if (n_01->op == OP_ADDR) {
          return n;
        }
        *(undefined2 *)((int)&pNVar4->right + 2) = (int)((ulong)n_00 >> 0x10);
        *(Node **)&pNVar4->right = (Node *)n_00;
        pNVar8 = gen_value(n_01,-0x7fff);
        *(undefined2 *)((int)&pNVar4->left + 2) = (int)((ulong)pNVar8 >> 0x10);
        *(Node **)&pNVar4->left = (Node *)pNVar8;
      }
      else if ((n_01->op == OP_LABEL) || (iVar3 = const_operand_class(n_01), iVar3 != 0)) {
        pNVar8 = gen_value(n_00,-0x7fff);
        *(undefined2 *)((int)&pNVar4->left + 2) = (int)((ulong)pNVar8 >> 0x10);
        *(Node **)&pNVar4->left = (Node *)pNVar8;
      }
      else {
        pNVar8 = gen_value(pNVar8,-0x7fef);
        uVar6 = (undefined2)((ulong)n >> 0x10);
        *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)pNVar8 >> 0x10);
        *(Node **)&((Node *)n)->left = (Node *)pNVar8;
      }
    }
    else {
      if (pNVar8->op == OP_ICONST) {
        return n;
      }
      pNVar8 = gen_force_word_reg(pNVar8,-0x7fef);
      uVar6 = (undefined2)((ulong)n >> 0x10);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)pNVar8 >> 0x10);
      *(Node **)&((Node *)n)->left = (Node *)pNVar8;
    }
  }
  pNVar8 = ((Node *)n)->left;
  *(char *)((int)&((Node *)pNVar8)->type + 1) = cVar1;
  return n;
}


/* ---- gen_deref_operand @ 14f5:0821  [inferred] ---- */
/* Operand for an indirection: loads the pointer into an index register (ES:BX etc.) and folds constant offsets. */

/* WARNING: Removing unreachable block (ram,0x000157f0) */
/* Operand for an indirection: loads the pointer into an index register (ES:BX etc.) and folds
   constant offsets. */

void gen_deref_operand(Node *n)

{
  undefined2 uVar1;
  Node *n_00;
  int iVar2;
  Node *pNVar3;
  Node *pNVar4;
  Node *pNVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  Node *pNVar9;
  Node *local_e;
  
  uVar6 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  *(undefined1 *)((int)&pNVar3->type + 2) = 10;
  pNVar9 = pNVar3->left;
  uVar7 = (undefined2)((ulong)pNVar9 >> 0x10);
  pNVar4 = (Node *)pNVar9;
  if (pNVar9->op == OP_ADD) {
    local_e = pNVar4->left;
    n_00 = pNVar4->right;
    uVar8 = (undefined2)((ulong)n_00 >> 0x10);
    pNVar5 = (Node *)n_00;
    if (n_00->op == OP_ICONST) {
      if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) == 0) {
        if ((*(int *)((int)&pNVar5->left + 2) == 0) && (*(uint *)&pNVar5->left < 0xfff1)) {
LAB_14f5_0a57:
          pNVar9 = gen_value(local_e,-0x7f00);
          *(undefined2 *)((int)&pNVar4->left + 2) = (int)((ulong)pNVar9 >> 0x10);
          *(Node **)&pNVar4->left = (Node *)pNVar9;
          return;
        }
        if (local_e->op == OP_LABEL) {
          return;
        }
      }
      else if (local_e->op == OP_LABEL) {
        pNVar9 = gen_value(n_00,-0x7f00);
        *(undefined2 *)((int)&pNVar4->right + 2) = (int)((ulong)pNVar9 >> 0x10);
        *(Node **)&pNVar4->right = (Node *)pNVar9;
        return;
      }
    }
    else {
      if ((n_00->op == OP_ADDR) &&
         (uVar1 = *(undefined2 *)((int)&pNVar5->left + 2),
         iVar2 = symbol_is_near((Node *)CONCAT13((char)((uint)uVar1 >> 8),
                                                 CONCAT12((char)uVar1,*(undefined2 *)&pNVar5->left))
                               ), iVar2 != 0)) {
        *(undefined1 *)((int)&pNVar3->type + 2) = 10;
        pNVar9 = gen_force_word_reg(local_e,-0x7fef);
        *(undefined2 *)((int)&pNVar4->left + 2) = (int)((ulong)pNVar9 >> 0x10);
        *(Node **)&pNVar4->left = (Node *)pNVar9;
        pNVar9 = get_reg(-0x7fed,-0x7fed,'\x03');
        gen_insn(0xcf,0x24,(long)pNVar9,
                 CONCAT22(*(undefined2 *)((int)&pNVar5->left + 2),*(undefined2 *)&pNVar5->left));
        reserve_reg(10);
        gen_op_r_n(I_MOV,10,pNVar9);
        release_operand(pNVar9);
        return;
      }
      iVar2 = const_operand_class(n_00);
      if (iVar2 != 0) {
        if (local_e->op != OP_LABEL) {
          if (local_e->op != OP_35) {
            local_e = make_node('5',(Type *)0x0,local_e,(Node *)0x0);
          }
          ((Node *)local_e)->kind = TK_USHORT;
          pNVar9 = gen_value(local_e,-0x7fef);
          *(undefined2 *)((int)&pNVar4->left + 2) = (int)((ulong)pNVar9 >> 0x10);
          *(Node **)&pNVar4->left = (Node *)pNVar9;
        }
LAB_14f5_0aba:
        *(undefined1 *)((int)&pNVar3->type + 2) = 0;
        return;
      }
      if (n_00->op == OP_ADDR) {
        if (local_e->op == OP_LABEL) {
          uVar7 = *(undefined2 *)((int)&pNVar5->left + 2);
          iVar2 = symbol_is_near((Node *)CONCAT13((char)((uint)uVar7 >> 8),
                                                  CONCAT12((char)uVar7,*(undefined2 *)&pNVar5->left)
                                                 ));
          if (iVar2 != 0) {
            pNVar9 = get_reg(-0x7fed,-0x7fed,'\x03');
            gen_insn(0xcf,0x24,(long)pNVar9,
                     CONCAT22(*(undefined2 *)((int)&pNVar5->left + 2),*(undefined2 *)&pNVar5->left))
            ;
            reserve_reg(10);
            gen_op_r_n(I_MOV,10,pNVar9);
            release_operand(pNVar9);
            return;
          }
          goto LAB_14f5_0aba;
        }
      }
      else {
        if (local_e->op == OP_LABEL) {
          *(undefined2 *)((int)&pNVar4->right + 2) = (int)((ulong)local_e >> 0x10);
          *(Node **)&pNVar4->right = (Node *)local_e;
          pNVar9 = gen_value(n_00,-0x7f00);
          *(undefined2 *)((int)&pNVar4->left + 2) = (int)((ulong)pNVar9 >> 0x10);
          *(Node **)&pNVar4->left = (Node *)pNVar9;
          return;
        }
        if (n_00->op == OP_LABEL) goto LAB_14f5_0a57;
      }
    }
  }
  pNVar9 = gen_value(pNVar9,-0x7f00);
  *(undefined2 *)((int)&pNVar3->left + 2) = (int)((ulong)pNVar9 >> 0x10);
  *(Node **)&pNVar3->left = (Node *)pNVar9;
  return;
}


/* ---- symbol_is_near @ 14f5:0ac8  [inferred] ---- */
/* 1 if a global symbol is addressable through DS (near data). */

/* 1 if a global symbol is addressable through DS (near data). */

int __stdcall16far symbol_is_near(Node *n)

{
  Node *pNVar1;
  Node *pNVar2;
  int iVar3;
  
  if (n->op == OP_GLOBAL) {
    pNVar1 = ((Node *)n)->left;
    iVar3 = (int)((ulong)pNVar1 >> 0x10);
    pNVar2 = (Node *)pNVar1;
    if ((pNVar2 != (Node *)0x0 || iVar3 != 0) &&
       ((*(char *)((int)&pNVar2[1].type + 2) == '\x05' ||
        ((ds_not_dgroup != 0 &&
         ((*(char *)((int)&pNVar2[1].type + 2) == '\x04' ||
          (*(char *)((int)&pNVar2->left + 2) == '\x02')))))))) {
      return 1;
    }
  }
  return 0;
}


/* ---- gen_binary_operands @ 14f5:0b11  [inferred] ---- */
/* Puts two operands into compatible locations for a binary instruction. */

/* Puts two operands into compatible locations for a binary instruction. */

void __stdcall16far gen_binary_operands(Node **pn1,int mask1,Node **pn2,int mask2)

{
  Node *n;
  int iVar1;
  Node *pNVar2;
  Node *dst;
  Node *pNVar3;
  undefined2 uStack_8;
  Node *local_6;
  undefined2 local_4;
  
  pNVar3 = *pn1;
  if (pNVar3->op == OP_DEREF) goto LAB_14f5_0c35;
  if (pNVar3->op != (OP_COMMA|OP_REGVAR)) {
    return;
  }
  n = *pn2;
  pNVar2 = (Node *)n;
  uStack_8 = (undefined2)((ulong)n >> 0x10);
  iVar1 = is_far_operand(n);
  if ((iVar1 != 0) && (mask1 != -1)) {
    if ((mask1 & 1U) == 0) {
      if ((mask1 & 0x100U) != 0) {
        mask1 = -0x7ff8;
      }
    }
    else {
      mask1 = -0x7fee;
    }
  }
  if ((n->op != OP_REGVAR) ||
     (iVar1 = operand_classes_combine(*(int *)&pNVar2->right,mask1), iVar1 == 0))
  goto LAB_14f5_0c35;
  if ((mask1 == 0x16) && (*(int *)&pNVar2->right != 0x16)) {
    iVar1 = 3;
  }
  else {
    iVar1 = mask2;
  }
  dst = get_reg(mask2,iVar1,pNVar2->kind);
  iVar1 = *(int *)&pNVar2->right;
  if (iVar1 == 9) {
LAB_14f5_0bd9:
    gen_op_nlo_nlo(I_MOV,dst,n);
    gen_op_nhi_nhi(I_MOV,dst,n);
  }
  else {
    if (iVar1 < 10) {
      if ((iVar1 == 7) || (iVar1 == 8)) goto LAB_14f5_0bd9;
    }
    else if ((iVar1 == 0x16) || (iVar1 == 0x17)) goto LAB_14f5_0bd9;
    gen_op_n_n(I_MOV,dst,n);
  }
  local_4 = (undefined2)((ulong)dst >> 0x10);
  local_6 = (Node *)dst;
  *(undefined2 *)((int)(Node **)pn2 + 2) = local_4;
  *(Node **)pn2 = local_6;
  release_operand(n);
LAB_14f5_0c35:
  pNVar3 = gen_value(pNVar3,mask1);
  *(undefined2 *)((int)(Node **)pn1 + 2) = (int)((ulong)pNVar3 >> 0x10);
  *(Node **)pn1 = (Node *)pNVar3;
  return;
}


/* ---- is_far_operand @ 14f5:0c52  [inferred] ---- */
/* 1 for a dereference or a far global. */

/* 1 for a dereference or a far global. */

int is_far_operand(Node *n)

{
  int iVar1;
  
  if ((n->op == OP_DEREF) ||
     ((n->op == OP_GLOBAL && (*(char *)((int)&((Node *)n)->type + 2) == '\n')))) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- operand_classes_combine @ 14f5:0c76  [inferred] ---- */
/* Whether two operand classes can be used in one instruction. */

/* Whether two operand classes can be used in one instruction. */

int operand_classes_combine(int a1,int a2)

{
  uint uVar1;
  
  if (a2 == 7) {
    uVar1 = (uint)(a1 == 3);
  }
  else if (a2 == 0x16) {
    if (((a1 == 1) || (a1 == 2)) || (a1 == 0x16)) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  else if (a1 == a2) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


/* ---- gen_simple_operand @ 14f5:0cc3  [inferred] ---- */
/* Operand as is when addressable, else evaluated to a register. */

/* Operand as is when addressable, else evaluated to a register. */

Node * __stdcall16far gen_simple_operand(Node *n,int mask)

{
  NodeOp NVar1;
  Node *pNVar2;
  
  NVar1 = n->op;
  if (NVar1 != OP_AUTO) {
    if ((char)NVar1 < '\b') {
      if (NVar1 != OP_GLOBAL) {
        if (NVar1 == OP_REGVAR) {
          if (*(int *)&((Node *)n)->right != 0x1a) {
            return n;
          }
        }
        else if ((NVar1 == OP_LABEL) && ('\x02' < (char)((Node *)n)->kind)) goto LAB_14f5_0d0c;
LAB_14f5_0d18:
        pNVar2 = gen_value(n,mask);
        return pNVar2;
      }
    }
    else if ((NVar1 != OP_08) && (NVar1 != OP_DEREF)) goto LAB_14f5_0d18;
  }
LAB_14f5_0d0c:
  pNVar2 = gen_operand(n);
  return pNVar2;
}


/* ---- gen_word_operand @ 14f5:0d2a  [inferred] ---- */
/* Evaluates to a register unless already a word register. */

/* Evaluates to a register unless already a word register. */

Node * __stdcall16far gen_word_operand(Node *n,int mask)

{
  NodeOp NVar1;
  undefined2 uVar2;
  Node *pNVar3;
  Node *pNVar4;
  
  pNVar3 = (Node *)n;
  uVar2 = (undefined2)((ulong)n >> 0x10);
  NVar1 = n->op;
  if (NVar1 == OP_LABEL) {
    if ('\x02' < (char)pNVar3->kind) {
      return n;
    }
  }
  else if ((char)NVar1 < '\x06') {
    if ((NVar1 == OP_ICONST) || ((NVar1 == OP_REGVAR && (*(int *)&pNVar3->right != 0x1a)))) {
      return n;
    }
  }
  else if ((NVar1 == OP_ADDR) && (pNVar3->left->op == OP_GLOBAL)) {
    return n;
  }
  pNVar4 = gen_value(n,mask);
  return pNVar4;
}


/* ---- gen_force_word_reg @ 14f5:0d98  [verified] ---- */
/* gen_value unless the node is already a word-or-larger register. */

/* gen_value unless the node is already a word-or-larger register. */

Node * __stdcall16far gen_force_word_reg(Node *n,int mask)

{
  if ((n->op != OP_LABEL) || ((char)((Node *)n)->kind < '\x03')) {
    n = gen_value(n,mask);
  }
  return n;
}


/* ---- gen_operand_or_value @ 14f5:0dcf  [inferred] ---- */
/* Addressable operand or value in a register. */

/* Addressable operand or value in a register. */

Node * __stdcall16far gen_operand_or_value(Node *n,int mask)

{
  int iVar1;
  Node *pNVar2;
  
  iVar1 = (int)(char)n->op;
  if (iVar1 == 7) goto override_jmp_14f5_0dea_case_0;
  if (iVar1 < 8) {
    if (iVar1 - 1U < 5) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((iVar1 - 1U) * 2 + 0xdef)) {
      case 0x15d5a:
        if (*(int *)&((Node *)n)->right != 0x1a) {
          return n;
        }
        break;
      case 0x15d66:
        if ('\x02' < (char)((Node *)n)->kind) goto override_jmp_14f5_0dea_case_0;
        break;
      case 0x15d70:
override_jmp_14f5_0dea_case_0:
        pNVar2 = gen_operand(n);
        return pNVar2;
      case 0x15d89:
        return n;
      }
    }
  }
  else {
    if ((iVar1 == 8) || (iVar1 == 0x2b)) goto override_jmp_14f5_0dea_case_0;
    if ((iVar1 == 0x2c) && (((Node *)n)->left->op == OP_GLOBAL)) {
      return n;
    }
  }
  pNVar2 = gen_value(n,mask);
  return pNVar2;
}


/* ---- const_operand_class @ 14f5:0e53  [verified] ---- */
/* 1 for an integer constant, 3 for address-of-global plus offset, 0 otherwise. */

/* 1 for an integer constant, 3 for address-of-global plus offset, 0 otherwise. */

int __stdcall16far const_operand_class(Node *n)

{
  int iVar1;
  
  if (n->op == OP_ICONST) {
    iVar1 = 1;
  }
  else if ((n->op == OP_ADDR) && (((Node *)n)->left->op == OP_GLOBAL)) {
    iVar1 = 3;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- is_reg_or_label @ 14f5:0e82  [verified] ---- */
/* 1 for OP_REGVAR or OP_LABEL nodes. */

/* 1 for OP_REGVAR or OP_LABEL nodes. */

int __stdcall16far is_reg_or_label(Node *n)

{
  int iVar1;
  
  if ((n->op == OP_REGVAR) || (n->op == OP_LABEL)) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- gen_bitfield_assign @ 14f5:0e9f  [inferred] ---- */
/* Bit-field store: mask, shift, AND/OR into the containing word. */

/* Bit-field store: mask, shift, AND/OR into the containing word. */

Node * __stdcall16far gen_bitfield_assign(long a1,Node *n,int a2)

{
  uint uVar1;
  Node *pNVar2;
  int iVar3;
  Node *pNVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 unaff_SS;
  undefined4 local_c;
  Node *local_8;
  uint local_4;
  
  pNVar2 = (Node *)*(undefined4 *)((int)a1 + 6);
  local_c._0_2_ = (Node *)pNVar2;
  local_c._2_2_ = (undefined2)((ulong)pNVar2 >> 0x10);
  if (n->op != OP_ICONST) {
    n = gen_value(n,1);
  }
  local_c = gen_operand((Node *)CONCAT22(local_c._2_2_,(Node *)local_c));
  ((Node *)local_c)->kind = TK_SHORT;
  if (n->op != OP_ICONST) {
    gen_binary_operands((Node **)CONCAT22(unaff_SS,&n),1,(Node **)CONCAT22(unaff_SS,&local_c),0);
  }
  uVar5 = (undefined2)((ulong)a1 >> 0x10);
  local_4 = (1 << (*(byte *)((int)a1 + 10) & 0x1f)) - 1;
  local_8 = make_int_const((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),
                           (long)(int)~(local_4 << (*(byte *)((int)a1 + 0xb) & 0x1f)));
  uVar5 = (undefined2)((ulong)local_8 >> 0x10);
  uVar6 = (undefined2)((ulong)a1 >> 0x10);
  if (*(char *)((int)a1 + 10) == '\x01') {
    uVar7 = (undefined2)((ulong)n >> 0x10);
    pNVar4 = (Node *)n;
    if (n->op == OP_ICONST) {
      uVar1 = *(uint *)&pNVar4->left;
      *(undefined2 *)((int)&pNVar4->left + 2) = 0;
      *(uint *)&pNVar4->left = uVar1 & 1;
      if (*(int *)&pNVar4->left == 0 && *(int *)((int)&pNVar4->left + 2) == 0) {
        gen_op_n_n(I_AND,local_c,local_8);
      }
      else {
        iVar3 = 1 << (*(byte *)((int)a1 + 0xb) & 0x1f);
        *(int *)((int)&((Node *)local_8)->left + 2) = iVar3 >> 0xf;
        *(int *)&((Node *)local_8)->left = iVar3;
        gen_op_n_n(I_OR,local_c,local_8);
      }
      release_operand(local_c);
      return n;
    }
  }
  gen_op_n_n(I_AND,local_c,local_8);
  if (n->op == OP_ICONST) {
    uVar5 = (undefined2)((ulong)n >> 0x10);
    pNVar4 = (Node *)n;
    uVar1 = *(uint *)&pNVar4->left;
    *(uint *)((int)&pNVar4->left + 2) = *(uint *)((int)&pNVar4->left + 2) & (int)local_4 >> 0xf;
    *(uint *)&pNVar4->left = uVar1 & local_4;
  }
  else {
    uVar5 = (undefined2)((ulong)local_8 >> 0x10);
    *(uint *)((int)&((Node *)local_8)->left + 2) = (int)local_4 >> 0xf;
    *(uint *)&((Node *)local_8)->left = local_4;
    gen_op_r_n(I_AND,1,local_8);
  }
  local_4 = (uint)*(char *)((int)a1 + 0xb);
  if ((a2 != -1) && (n->op != OP_ICONST)) {
    gen_op_r(I_PUSH,1);
  }
  if (n->op == OP_ICONST) {
    uVar5 = *(undefined2 *)((int)&((Node *)n)->left + 2);
    uVar6 = F_LXLSH_();
    uVar7 = (undefined2)((ulong)n >> 0x10);
    *(undefined2 *)((int)&((Node *)n)->left + 2) = uVar5;
    *(undefined2 *)&((Node *)n)->left = uVar6;
  }
  else {
    gen_shift_const(n,0x26,local_4);
  }
  uVar5 = (undefined2)((ulong)n >> 0x10);
  if ((n->op != OP_ICONST) ||
     (*(int *)&((Node *)n)->left != 0 || *(int *)((int)&((Node *)n)->left + 2) != 0)) {
    gen_op_n_n(I_OR,local_c,n);
  }
  release_operand(local_c);
  if (a2 != -1) {
    if (n->op == OP_ICONST) {
      uVar5 = *(undefined2 *)((int)&((Node *)n)->left + 2);
      uVar6 = F_LXRSH_();
      uVar7 = (undefined2)((ulong)n >> 0x10);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = uVar5;
      *(undefined2 *)&((Node *)n)->left = uVar6;
    }
    else {
      gen_op_r(I_POP,1);
    }
  }
  return n;
}


/* ---- gen_bitfield_op @ 14f5:1103  [inferred] ---- */
/* Bit-field read-modify-write with the field's width (+0xA) and offset (+0xB). */

/* Bit-field read-modify-write with the field's width (+0xA) and offset (+0xB). */

Node * __stdcall16far gen_bitfield_op(Node *n,int a1)

{
  byte bVar1;
  Node *pNVar2;
  int imm;
  uint imm_00;
  undefined2 uVar3;
  Node *pNVar4;
  Node *dst;
  
  pNVar4 = ((Node *)n)->left;
  uVar3 = (undefined2)((ulong)pNVar4 >> 0x10);
  pNVar2 = (Node *)pNVar4;
  imm = 1 << (*(byte *)((int)&pNVar2->right + 1) & 0x1f);
  pNVar4 = gen_operand(pNVar2->left);
  imm_00 = (1 << (*(byte *)&pNVar2->right & 0x1f)) + -1 <<
           (*(byte *)((int)&pNVar2->right + 1) & 0x1f);
  dst = get_reg(a1,-0x7f8d,'\x03');
  gen_op_n_n(I_MOV,dst,pNVar4);
  if ((a1 != -1) && ('\x19' < (char)n->op)) {
    gen_op_n(I_PUSH,dst);
  }
  if ((n->op == OP_POSTINC) || (n->op == OP_ADD_ASG)) {
    gen_op_n_i(I_ADD,dst,imm);
  }
  else {
    gen_op_n_i(I_SUB,dst,imm);
  }
  gen_op_n_i(I_AND,dst,imm_00);
  gen_op_n_i(I_AND,pNVar4,~imm_00);
  gen_op_n_n(I_OR,pNVar4,dst);
  if (a1 != -1) {
    if ('\x19' < (char)n->op) {
      gen_op_n(I_POP,dst);
    }
    if (pNVar2->kind == TK_SHORT) {
      gen_shift_const(dst,0x26,0x10 - ((int)*(char *)((int)&pNVar2->right + 1) +
                                      (int)*(char *)&pNVar2->right));
      gen_shift_const(dst,0x28,0x10 - *(char *)&pNVar2->right);
    }
    else {
      bVar1 = *(byte *)&pNVar2->right;
      gen_shift_const(dst,0x27,(int)*(char *)((int)&pNVar2->right + 1));
      gen_op_n_i(I_AND,dst,(1 << (bVar1 & 0x1f)) + -1);
    }
  }
  return dst;
}


/* ---- gen_shift_const @ 14f5:12b2  [verified] ---- */
/* Shift by a constant: repeated shift-by-1 for small counts (no 186), else mov cl / shift by cl. */

/* Shift by a constant: repeated shift-by-1 for small counts (no 186), else mov cl / shift by cl. */

void __stdcall16far gen_shift_const(Node *n,int a1,int a2)

{
  if (a2 != 0) {
    if (opt_186 == 0) {
      if (a2 < 4) {
        for (; 0 < a2; a2 = a2 + -1) {
          gen_op_n_i(a1,n,1);
        }
      }
      else {
        gen_op_r_i(I_MOV,0x10,a2);
        gen_op_n_r(a1,n,0x10);
      }
    }
    else {
      gen_op_n_i(a1,n,a2);
    }
  }
  return;
}


/* ---- gen_runtime_helper_call @ 14f5:1319  [verified] ---- */
/* Calls the runtime helper for an op/kind pair (name table 3420:18DA) via backend slot 16, e.g. long multiply or divide. */

/* Calls the runtime helper for an op/kind pair (name table 3420:18DA) via backend slot 16, e.g.
   long multiply or divide. */

void __stdcall16far gen_runtime_helper_call(Node *n)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)(((char)n->op + -0xf) * 8 + 0x18da + ((char)((Node *)n)->kind + -8) * 4);
  (*(void *)backend.emit_call)(0x14f5,*puVar1,puVar1[1]);
  return;
}


/* ---- reg_var_register @ 14f5:135a  [verified] ---- */
/* Register for the n-th register variable: si (5) or di (6). */

/* Register for the n-th register variable: si (5) or di (6). */

int __stdcall16far reg_var_register(int a1)

{
  int iVar1;
  
  if (a1 == 0) {
    iVar1 = 5;
  }
  else {
    iVar1 = 6;
  }
  return iVar1;
}


/* ---- segreg_for_modifier @ 14f5:136f  [verified] ---- */
/* Segment register for a _cs/_ds/_es/_ss pointer modifier. */

/* Segment register for a _cs/_ds/_es/_ss pointer modifier. */

int __stdcall16far segreg_for_modifier(int a1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = (a1 & 0xfU) - 1;
  if (uVar1 < 4) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((int)&reg_desc[0x11].value + 1 + uVar1 * 2)) {
    case 0x162df:
      iVar2 = 0xb;
      break;
    case 0x162e4:
      iVar2 = 10;
      break;
    case 0x162e9:
      iVar2 = 0xd;
      break;
    case 0x162ee:
      iVar2 = 0xc;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}


/* ---- flags_set_by_value @ 14f5:13a9  [inferred] ---- */
/* 1 if the instruction that produced the value already set the flags (so no test is needed). */

/* 1 if the instruction that produced the value already set the flags (so no test is needed). */

int __stdcall16far flags_set_by_value(Node *n)

{
  uint uVar1;
  int iVar2;
  Node *pNVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  uVar4 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  if (((*(byte *)((char)pNVar3->kind + 0x2fb1) & 0x20) == 0) &&
     (uVar1 = (int)(char)n->op - 0xd, uVar1 < 0x15)) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((int)&reg_desc[0x16].lru + 1 + uVar1 * 2)) {
    case 0x16355:
      if (pNVar3->right->op == OP_ICONST) {
        uVar5 = (undefined2)((ulong)pNVar3->right >> 0x10);
        pNVar3 = (Node *)pNVar3->right;
        if ((*(int *)((int)&pNVar3->left + 2) == 0) && (*(int *)&pNVar3->left == 1)) {
          return 4;
        }
      }
    case 0x1637c:
      iVar2 = 2;
      break;
    case 0x16381:
      if (pNVar3->right->op == OP_ICONST) {
        uVar5 = (undefined2)((ulong)pNVar3->right >> 0x10);
        pNVar3 = (Node *)pNVar3->right;
        if ((*(int *)((int)&pNVar3->left + 2) == 0) && (*(int *)&pNVar3->left == 1)) {
          return 3;
        }
      }
    case 0x163a8:
      iVar2 = 1;
      break;
    case 0x163ad:
      goto override_jmp_14f5_13d6_case_2;
    }
  }
  else {
override_jmp_14f5_13d6_case_2:
    iVar2 = 0;
  }
  return iVar2;
}


/* ---- gen_push_address @ 14f5:1463  [inferred] ---- */
/* Pushes the address of a global or auto object (lea/push, or seg:offset). */

/* Pushes the address of a global or auto object (lea/push, or seg:offset). */

void __stdcall16far gen_push_address(Node *n)

{
  NodeOp NVar1;
  int iVar2;
  
  NVar1 = n->op;
  if (NVar1 == OP_GLOBAL) {
    iVar2 = symbol_is_near(n);
    if (iVar2 != 0) goto LAB_14f5_14d8;
    if (*(char *)((int)&((Node *)((Node *)n)->left)[1].type + 2) == '\x01') {
      iVar2 = 0xc;
    }
    else {
      iVar2 = 0xb;
    }
    gen_op_r(I_PUSH,iVar2);
  }
  else {
    if ((NVar1 == OP_AUTO) || (NVar1 == OP_08)) {
      *(undefined1 *)((int)&((Node *)n)->type + 2) = 0;
      gen_op_r(I_PUSH,0xd);
      gen_op_r_n(I_LEA,1,n);
      goto LAB_14f5_151b;
    }
LAB_14f5_14d8:
    gen_insn(0xe7,0x24,1,(long)n);
    gen_op_r(I_PUSH,1);
  }
  gen_insn(0xe6,0x24,1,(long)n);
LAB_14f5_151b:
  gen_op_r(I_PUSH,1);
  return;
}


/* ---- gen_fpu_stack_transfer @ 14f5:152c  [inferred] ---- */
/* Moves a value between the 8087 and a temporary stack slot (sub sp, push bp, fwait ...). */

/* Moves a value between the 8087 and a temporary stack slot (sub sp, push bp, fwait ...). */

void __stdcall16far gen_fpu_stack_transfer(int a1,int a2,int a3)

{
  Type *pTVar1;
  Node *pNVar2;
  uchar uVar3;
  
  if (a3 < 0) {
    gen_op_r_i(I_SUB,0x19,-a3);
    sp_offset = sp_offset + a3;
  }
  if (((frame_size == 0) && (param_bytes == 0)) && (opt_std_frame == 0)) {
    gen_op_r(I_PUSH,0x18);
    gen_op_r_r(I_MOV,0x18,0x19);
    uVar3 = '\a';
    pTVar1 = basic_type(a2,0);
    pNVar2 = make_int_leaf(uVar3,pTVar1,2);
    gen_op_n(a1,pNVar2);
    gen_op_r(I_POP,0x18);
  }
  else {
    uVar3 = '\a';
    pTVar1 = basic_type(a2,0);
    pNVar2 = make_int_leaf(uVar3,pTVar1,sp_offset);
    gen_op_n(a1,pNVar2);
  }
  gen_op(I_FWAIT);
  if (0 < a3) {
    gen_op_r_i(I_ADD,0x19,a3);
    sp_offset = sp_offset + a3;
  }
  return;
}


/* ---- gen_float_assign @ 14f5:15f9  [inferred] ---- */
/* Floating-point assignment. */

/* Floating-point assignment. */

Node * __stdcall16far gen_float_assign(Node *n1,Node *n2,Node *n3)

{
  int iVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  undefined2 uVar5;
  bool bVar6;
  Node *pNVar7;
  Node *local_a;
  Node *local_6;
  
  uVar5 = (undefined2)((ulong)n1 >> 0x10);
  bVar6 = -1 < *(char *)&((Node *)n1)->type;
  if (bVar6) {
    local_a = n2;
    n2 = n3;
  }
  else {
    local_a = n3;
  }
  iVar1 = (char)n1->op * 6;
  pcVar4 = (char *)(iVar1 + 0x18b4);
  local_6 = gen_value(n2,-0x7f80);
  if ((((Node *)n1)->kind != TK_LDOUBLE) &&
     ((iVar3 = is_simple_operand(local_a), iVar3 != 0 || (local_a->op == OP_FCONST)))) {
    pNVar7 = gen_operand(local_a);
    release_operand(pNVar7);
    if (local_6->op != OP_REGVAR) {
      gen_fpu_load_ldouble();
      local_6 = get_reg(-0x7f80,-0x7f80,'\r');
    }
    if (bVar6) {
      cVar2 = *(char *)(iVar1 + 0x18b5);
    }
    else {
      cVar2 = *pcVar4;
    }
    gen_op_n((int)cVar2,pNVar7);
    return local_6;
  }
  pNVar7 = gen_value(local_a,-0x7f80);
  release_operand(pNVar7);
  if (local_6->op == OP_REGVAR) {
    if (bVar6) {
      cVar2 = *(char *)(iVar1 + 0x18b5);
    }
    else {
      cVar2 = *pcVar4;
    }
    gen_op((int)cVar2);
  }
  else {
    gen_fpu_load_ldouble();
    local_6 = get_reg(-0x7f80,-0x7f80,'\r');
    if (bVar6) {
      cVar2 = *pcVar4;
    }
    else {
      cVar2 = *(char *)(iVar1 + 0x18b5);
    }
    gen_op((int)cVar2);
  }
  return local_6;
}


/* ---- gen_float_incdec @ 14f5:173c  [inferred] ---- */
/* 8087 code for ++/-- and op= on floating operands (fld1/fadd/fsubr/fstp). */

/* 8087 code for ++/-- and op= on floating operands (fld1/fadd/fsubr/fstp). */

Node * __stdcall16far gen_float_incdec(Node *n1,Node *n2)

{
  Insn IVar1;
  Node *pNVar2;
  undefined2 uVar3;
  Node *dst;
  Node *pNVar4;
  Node *pNVar5;
  
  dst = gen_operand(n2);
  uVar3 = (undefined2)((ulong)n1 >> 0x10);
  pNVar2 = (Node *)n1;
  pNVar4 = get_reg(-0x7f80,-0x7f80,pNVar2->kind);
  pNVar5 = get_reg(-0x7f80,-0x7f80,'\r');
  release_operand(pNVar5);
  if ((n1->op == OP_POSTINC) || (n1->op == OP_POSTDEC)) {
    pNVar5 = get_reg(-0x7f80,-0x7f80,'\r');
    release_operand(pNVar5);
    if (pNVar2->kind == TK_FLOAT) {
      IVar1 = I_FLD_16;
    }
    else {
      IVar1 = I_FLD;
    }
    gen_op_n(IVar1,dst);
    gen_op_r(I_FLD_0A,0);
    gen_op(I_FLD1);
    if (n1->op == OP_POSTINC) {
      IVar1 = I_FADD;
    }
    else {
      IVar1 = I_FSUBR;
    }
    gen_op(IVar1);
    if (pNVar2->kind == TK_FLOAT) {
      IVar1 = I_FSTP_17;
    }
    else {
      IVar1 = I_FSTP;
    }
    gen_op_n(IVar1,dst);
  }
  else {
    if (pNVar2->kind == TK_FLOAT) {
      IVar1 = I_FLD_16;
    }
    else {
      IVar1 = I_FLD;
    }
    gen_op_n(IVar1,dst);
    gen_op(I_FLD1);
    if (n1->op == OP_POSTINC) {
      IVar1 = I_FADD;
    }
    else {
      IVar1 = I_FSUBR;
    }
    gen_op(IVar1);
    if (pNVar2->kind == TK_FLOAT) {
      IVar1 = I_FST_18;
    }
    else {
      IVar1 = I_FST;
    }
    gen_op_n(IVar1,dst);
  }
  release_operand(dst);
  return pNVar4;
}


/* ---- is_long_shl16 @ 14f5:1882  [verified] ---- */
/* Matches (x << 16) on long, for word-move code. */

/* Matches (x << 16) on long, for word-move code. */

int __stdcall16far is_long_shl16(Node *n1,Node *n2)

{
  Node *pNVar1;
  Node *pNVar2;
  undefined2 uVar3;
  
  if ((n1->op == OP_SHL) && ((n2->op == OP_ICONST || (n2->op == OP_35)))) {
    pNVar1 = ((Node *)n1)->right;
    uVar3 = (undefined2)((ulong)pNVar1 >> 0x10);
    if ((pNVar1->op == OP_ICONST) &&
       ((*(int *)((int)&((Node *)pNVar1)->left + 2) == 0 &&
        (*(int *)&((Node *)pNVar1)->left == 0x10)))) {
      uVar3 = (undefined2)((ulong)n2 >> 0x10);
      if ((n2->op != OP_ICONST) || (*(int *)((int)&((Node *)n2)->left + 2) != 0)) {
        pNVar1 = ((Node *)n2)->left;
        uVar3 = (undefined2)((ulong)pNVar1 >> 0x10);
        pNVar2 = (Node *)pNVar1;
        if (pNVar2->kind == TK_PTR_FAR_B) {
          return 0;
        }
        if (pNVar2->kind != TK_USHORT) {
          return 0;
        }
      }
      return 1;
    }
  }
  return 0;
}


/* ---- is_long_shr16 @ 14f5:1905  [verified] ---- */
/* Matches (x >> 16) on long. */

/* Matches (x >> 16) on long. */

int __stdcall16far is_long_shr16(Node *n)

{
  Node *pNVar1;
  undefined2 uVar2;
  
  if (n->op == OP_SHR) {
    pNVar1 = ((Node *)n)->right;
    uVar2 = (undefined2)((ulong)pNVar1 >> 0x10);
    if (((pNVar1->op == OP_ICONST) && (*(int *)((int)&((Node *)pNVar1)->left + 2) == 0)) &&
       (*(int *)&((Node *)pNVar1)->left == 0x10)) {
      return 1;
    }
  }
  return 0;
}


/* ---- gen_into_dxax @ 14f5:193a  [inferred] ---- */
/* Evaluates an operand into DX:AX. */

/* Evaluates an operand into DX:AX. */

void gen_into_dxax(Node *n)

{
  int iVar1;
  Node *n_00;
  
  iVar1 = is_simple_operand(n);
  if (iVar1 == 0) {
    n_00 = gen_value(n,3);
    gen_value(n_00,10);
  }
  else {
    gen_value(n,10);
  }
  return;
}


/* ---- gen_long_helper_op @ 14f5:197b  [inferred] ---- */
/* Long multiply/divide/shift through runtime helpers. */

/* Long multiply/divide/shift through runtime helpers. */

void __stdcall16far gen_long_helper_op(Node *n1,Node *n2,int mask)

{
  Node *in_AX;
  int in_DX;
  uint uVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  Type *type;
  Node *pNVar4;
  uchar op;
  undefined1 uVar5;
  undefined1 uVar6;
  int local_4;
  
  n1 = ((Node *)n1)->left;
  uVar3 = (undefined2)((ulong)n1 >> 0x10);
  if (n1->op == OP_35) {
    ((Node *)n1)->kind = TK_USHORT;
  }
  else {
    uVar5 = *(undefined1 *)&((Node *)n1)->type;
    op = '5';
    type = basic_type(4,0);
    n1 = make_node(op,type,n1,(Node *)0x0);
    in_DX = (int)((ulong)n1 >> 0x10);
    in_AX = (Node *)CONCAT11((char)((ulong)n1 >> 8),uVar5);
    *(undefined1 *)&((Node *)n1)->type = uVar5;
  }
  uVar3 = (undefined2)((ulong)n2 >> 0x10);
  uVar5 = (undefined1)unaff_SS;
  uVar6 = (undefined1)((uint)unaff_SS >> 8);
  if (n2->op == OP_ICONST) {
    ((Node *)n2)->kind = TK_USHORT;
joined_r0x00016974:
    if (mask == -0x7f00) {
      gen_into_dxax(n1);
      n1 = (Node *)CONCAT22(in_DX,in_AX);
      n2 = gen_value(n2,3);
      gen_binary_operands((Node **)CONCAT13(uVar6,CONCAT12(uVar5,&n1)),10,
                          (Node **)CONCAT22(unaff_SS,&n2),3);
LAB_14f5_1ae6:
      local_4 = 7;
      goto LAB_14f5_1b32;
    }
    n1 = gen_value(n1,2);
    n2 = gen_value(n2,1);
    gen_binary_operands((Node **)CONCAT13(uVar6,CONCAT12(uVar5,&n1)),2,
                        (Node **)CONCAT22(unaff_SS,&n2),1);
  }
  else {
    n2 = ((Node *)n2)->left;
    uVar1 = (int)*(char *)&((Node *)n1)->type >> 0xf;
    in_DX = ((int)*(char *)&((Node *)n1)->type ^ uVar1) - uVar1;
    uVar1 = (uint)*(char *)&((Node *)n2)->type;
    uVar2 = (int)uVar1 >> 0xf;
    in_AX = (Node *)((uVar1 ^ uVar2) - uVar2);
    if ((int)in_AX < in_DX) goto joined_r0x00016974;
    if (mask == -0x7f00) {
      pNVar4 = gen_value(n2,3);
      n2 = pNVar4;
      gen_into_dxax(n1);
      n1 = pNVar4;
      gen_binary_operands((Node **)CONCAT13(uVar6,CONCAT12(uVar5,&n2)),3,
                          (Node **)CONCAT22(unaff_SS,&n1),10);
      goto LAB_14f5_1ae6;
    }
    n2 = gen_value(n2,1);
    n1 = gen_value(n1,2);
    gen_binary_operands((Node **)CONCAT13(uVar6,CONCAT12(uVar5,&n2)),1,
                        (Node **)CONCAT22(unaff_SS,&n1),2);
  }
  local_4 = 0x16;
LAB_14f5_1b32:
  release_operand(n1);
  release_operand(n2);
  get_reg(local_4,local_4,'\t');
  return;
}


/* ---- gen_long_to_int @ 14f5:1b5e  [inferred] ---- */
/* Long to int: takes the low/high half. */

/* Long to int: takes the low/high half. */

Node * __stdcall16far gen_long_to_int(Node *n,int mask)

{
  Node *pNVar1;
  undefined2 uVar2;
  Node *pNVar3;
  Node *dst;
  Node *local_a;
  undefined2 uStack_8;
  
  pNVar3 = ((Node *)n)->left;
  pNVar3 = ((Node *)pNVar3)->left;
  uStack_8 = (undefined2)((ulong)pNVar3 >> 0x10);
  local_a = (Node *)pNVar3;
  if (pNVar3->op == OP_35) {
    uVar2 = (undefined2)((ulong)local_a->left >> 0x10);
    pNVar1 = (Node *)local_a->left;
    if (pNVar1->kind == TK_PTR_FAR_B) {
      local_a = pNVar1;
      uStack_8 = uVar2;
    }
  }
  pNVar3 = gen_simple_operand((Node *)CONCAT22(uStack_8,local_a),-0x7ff8);
  if (pNVar3->op == OP_REGVAR) {
    dst = take_hi_half(pNVar3);
    ((Node *)dst)->kind = TK_USHORT;
  }
  else {
    release_operand(pNVar3);
    dst = get_reg(mask,-0x7fed,'\x04');
    gen_insn(0xcb,0x24,(long)dst,(long)pNVar3);
  }
  return dst;
}


/* ---- gen_cond_expr @ 14f5:1c0f  [inferred] ---- */
/* ?: value: both arms into the same register with jump/label. */

/* ?: value: both arms into the same register with jump/label. */

Node * __stdcall16far gen_cond_expr(Node *n1,Node *n2,Label *label1,Label *label2,int mask)

{
  undefined2 uVar1;
  Node *pNVar2;
  int iVar3;
  Node *pNVar4;
  
  pNVar4 = gen_value(n1,mask);
  pNVar2 = (Node *)pNVar4;
  n1._2_2_ = (undefined2)((ulong)pNVar4 >> 0x10);
  if (*(char *)((int)&pNVar2->type + 2) != '\n') {
    iVar3 = (int)*(char *)((int)&pNVar2->type + 2);
    if (iVar3 == 0) {
      iVar3 = 0xb;
    }
    gen_move_reg(iVar3,10,0);
  }
  code_jump(label1);
  code_label(label2);
  release_operand(pNVar4);
  pNVar4 = gen_value(n2,*(int *)&pNVar2->right);
  pNVar2 = (Node *)pNVar4;
  uVar1 = (undefined2)((ulong)pNVar4 >> 0x10);
  if (*(char *)((int)&pNVar2->type + 2) != '\n') {
    iVar3 = (int)*(char *)((int)&pNVar2->type + 2);
    if (iVar3 == 0) {
      iVar3 = 0xb;
    }
    reserve_reg(10);
    gen_move_reg(iVar3,10,0);
    *(undefined1 *)((int)&pNVar2->type + 2) = 10;
  }
  return pNVar4;
}


/* ---- gen_push_float_const @ 14f5:1cc8  [inferred] ---- */
/* Pushes a floating constant (converted with __ld_to_double). */

/* Pushes a floating constant (converted with __ld_to_double). */

void __stdcall16far gen_push_float_const(Node *n)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  undefined2 unaff_SS;
  int *local_e;
  int local_a [3];
  int local_4;
  
  declare_runtime_helper((char *)0x342019dc);
  uVar2 = (int)(char)n->op - 1;
  if (uVar2 < 8) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x1cf2)) {
    case 0x16c52:
      __ld_to_double((Node **)CONCAT22(n._2_2_,&((Node *)n)->left),(int *)CONCAT22(unaff_SS,local_a)
                    );
      _local_e = (int *)CONCAT22(unaff_SS,&local_4);
      while (local_a <= local_e) {
        gen_op_r_i(I_MOV,1,*_local_e);
        gen_op_r(I_PUSH,1);
        uVar1 = (ulong)_local_e >> 0x10;
        _local_e = (int *)CONCAT22((int)uVar1,local_e + -1);
      }
      break;
    case 0x16ca6:
      *(int *)&((Node *)n)->right = *(int *)&((Node *)n)->right + 8;
      ((Node *)n)->kind = TK_SHORT;
      for (iVar3 = 3; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(int *)&((Node *)n)->right = *(int *)&((Node *)n)->right + -2;
        gen_op_n(I_PUSH,n);
      }
      break;
    case 0x16cd4:
      *(int *)&((Node *)n)->right = *(int *)&((Node *)n)->right + 8;
      ((Node *)n)->kind = TK_SHORT;
      gen_operand(n);
      for (iVar3 = 3; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(int *)&((Node *)n)->right = *(int *)&((Node *)n)->right + -2;
        gen_op_n(I_PUSH,n);
      }
    }
  }
  return;
}


/* ---- gen_store_float_const @ 14f5:1dbf  [inferred] ---- */
/* Stores a floating constant word by word. */

/* Stores a floating constant word by word. */

void __stdcall16far gen_store_float_const(Node *n1,Node *n2)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  Node *pNVar4;
  undefined2 uVar5;
  undefined2 unaff_SS;
  Node *pNVar6;
  int *local_e;
  int local_a [3];
  int local_4;
  
  declare_runtime_helper((char *)0x342019dc);
  uVar5 = (undefined2)((ulong)n1 >> 0x10);
  pNVar4 = (Node *)n1;
  *(int *)&pNVar4->right = *(int *)&pNVar4->right + 8;
  pNVar4->kind = TK_SHORT;
  uVar2 = (int)(char)n2->op - 1;
  if (uVar2 < 8) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x1df6)) {
    case 0x16d56:
      __ld_to_double((Node **)CONCAT22(n2._2_2_,&((Node *)n2)->left),
                     (void *)CONCAT13((char)((uint)unaff_SS >> 8),CONCAT12((char)unaff_SS,local_a)))
      ;
      _local_e = (int *)CONCAT22(unaff_SS,&local_4);
      gen_operand(n1);
      while (local_a <= local_e) {
        *(int *)&pNVar4->right = *(int *)&pNVar4->right + -2;
        gen_op_n_i(I_MOV,n1,*_local_e);
        uVar1 = (ulong)_local_e >> 0x10;
        _local_e = (int *)CONCAT22((int)uVar1,local_e + -1);
      }
      break;
    case 0x16db0:
      gen_operand(n1);
      pNVar6 = get_reg(-0x7fee,-0x7fee,'\x03');
      release_operand(pNVar6);
      *(int *)&((Node *)n2)->right = *(int *)&((Node *)n2)->right + 8;
      ((Node *)n2)->kind = TK_SHORT;
      for (iVar3 = 3; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(int *)&((Node *)n2)->right = *(int *)&((Node *)n2)->right + -2;
        gen_op_n_n(I_MOV,pNVar6,n2);
        *(int *)&pNVar4->right = *(int *)&pNVar4->right + -2;
        gen_op_n_n(I_MOV,n1,pNVar6);
      }
      break;
    case 0x16e25:
      pNVar6 = get_reg(-0x7fee,-0x7fee,'\x03');
      *(int *)&((Node *)n2)->right = *(int *)&((Node *)n2)->right + 8;
      ((Node *)n2)->kind = TK_SHORT;
      iVar3 = symbol_is_near(n2);
      if (iVar3 == 0) {
        gen_operand(n1);
      }
      else {
        gen_operand(n2);
      }
      for (iVar3 = 3; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(int *)&((Node *)n2)->right = *(int *)&((Node *)n2)->right + -2;
        gen_op_n_n(I_MOV,pNVar6,n2);
        *(int *)&pNVar4->right = *(int *)&pNVar4->right + -2;
        gen_op_n_n(I_MOV,n1,pNVar6);
      }
      release_operand(pNVar6);
    }
  }
  return;
}


/* ---- fix_reg_operand_class @ 14f5:1f6a  [inferred] ---- */
/* Adjusts an operand's class after register assignment. */

/* Adjusts an operand's class after register assignment. */

void __stdcall16far fix_reg_operand_class(Node *n)

{
  Node *pNVar1;
  Node *pNVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar3 = (undefined2)((ulong)n >> 0x10);
  pNVar1 = (Node *)n;
  uVar4 = (undefined2)((ulong)pNVar1->left >> 0x10);
  pNVar2 = (Node *)pNVar1->left;
  if ((9 < *(uint *)&pNVar2->right) && (*(uint *)&pNVar2->right < 0xe)) {
    n->op = OP_REGVAR|OP_ICONST;
  }
  if ((*(int *)&pNVar1->right == 6) || (*(int *)&pNVar1->right == 5)) {
    n->op = OP_LABEL;
  }
  return;
}


/* ---- gen_expr_root @ 14f5:1fb0  [inferred] ---- */
/* Generates a full expression tree root (statements and conditions); E0 Irreducible expression tree. */

/* Generates a full expression tree root (statements and conditions); E0 Irreducible expression
   tree. */

void __stdcall16far gen_expr_root(Node *n)

{
  bool bVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  
  bVar1 = false;
  if (n != (Node *)0x0) {
    if (n->op == OP_POSTINC) {
      n->op = OP_ADD_ASG;
    }
    else if (n->op == OP_POSTDEC) {
      n->op = OP_SUB_ASG;
    }
    else if ((n->op == OP_CALL) && ((*(byte *)((char)((Node *)n)->kind + 0x2fb1) & 2) != 0)) {
      bVar1 = true;
    }
  }
  while( true ) {
    if (((Node *)n == (Node *)0x0 && n._2_2_ == 0) || (('\0' < (char)n->op && ((char)n->op < '\n')))
       ) break;
    iVar2 = op_has_side_effect((int)(char)n->op);
    if (iVar2 == 0) {
      uVar3 = (undefined2)((ulong)n >> 0x10);
                    /* WARNING: Load size is inaccurate */
      gen_expr_root((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),((Node *)n)->left)
                   );
      uVar3 = (undefined2)((ulong)n >> 0x10);
      if (n->op != OP_BITFIELD) {
                    /* WARNING: Load size is inaccurate */
        gen_expr_root((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                       ((Node *)n)->right));
      }
      goto LAB_14f5_2018;
    }
    iVar2 = gen_expr_node((Node **)CONCAT22(unaff_SS,&n),-1);
    if (iVar2 == 0) {
      fatal(0);
      return;
    }
  }
  release_operand(n);
LAB_14f5_2018:
  if (bVar1) {
    gen_op(I_FSTP_13);
    return;
  }
  return;
}


/* ---- ptrdiff_type @ 14f5:2080  [verified] ---- */
/* Type of a pointer difference: long for huge pointers, else int. */

/* Type of a pointer difference: long for huge pointers, else int. */

Type * __stdcall16far ptrdiff_type(Node *n)

{
  Type *pTVar1;
  
  pTVar1 = ((Node *)n)->type;
  if ((((Type *)pTVar1)->flags & 0xf) == 6) {
    pTVar1 = basic_type(8,0);
  }
  else {
    pTVar1 = (Type *)CONCAT22(type_int._2_2_,(Type *)type_int);
  }
  return pTVar1;
}


/* ---- data_emit_byte @ 14f5:20b1  [verified] ---- */
/* Emits one initialized data byte (OMF directly, or backend slot 12). */

/* Emits one initialized data byte (OMF directly, or backend slot 12). */

int __stdcall16far data_emit_byte(int a1)

{
  int in_AX;
  
  if (cur_segment == 3) {
    omf_put_data_byte((uchar)a1);
  }
  else {
    in_AX = (*(void *)backend.emit_byte)(0x14f5,a1);
  }
  return in_AX;
}


/* ---- note_si_di_use @ 14f5:20d0  [verified] ---- */
/* Records that SI/DI are used as register variables (3420:508E). */

/* Records that SI/DI are used as register variables (3420:508E). */

void __stdcall16far note_si_di_use(int a1)

{
  if ((a1 == 5) && ((char)regvar_level < '\x01')) {
    regvar_level = 1;
  }
  else if (a1 == 6) {
    regvar_level = 2;
  }
  return;
}


/* ---- declare_runtime_helper @ 14f5:20f6  [verified] ---- */
/* Interns a helper name and declares it as an external function symbol. */

/* Interns a helper name and declares it as an external function symbol. */

Node * __stdcall16far declare_runtime_helper(char *name)

{
  int iVar1;
  Ident *pIVar2;
  Type *type;
  Symbol *pSVar3;
  int sclass;
  char *name_00;
  
  pIVar2 = intern_name(name,0);
  name_00 = (char *)CONCAT22((int)((ulong)pIVar2 >> 0x10),&((Ident *)pIVar2)->name);
  sclass = 2;
  if (opt_near_helpers == 0) {
    iVar1 = 9;
  }
  else {
    iVar1 = 0x11;
  }
  type = make_function_type((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0,0,iVar1);
  if (opt_near_helpers == 0) {
    iVar1 = 0x180;
  }
  else {
    iVar1 = 0x80;
  }
  pSVar3 = check_redeclaration(name_00,sclass,type,iVar1);
  ((Symbol *)pSVar3)->uses = 1;
  return (Node *)pSVar3;
}


/* ---- declare_runtime_symbol @ 14f5:2160  [verified] ---- */
/* Interns a name and declares it as an external symbol. */

/* Interns a name and declares it as an external symbol. */

void __stdcall16far declare_runtime_symbol(char *name)

{
  Ident *pIVar1;
  Symbol *pSVar2;
  
  pIVar1 = intern_name(name,0);
  pSVar2 = check_redeclaration((char *)CONCAT22((int)((ulong)pIVar1 >> 0x10),
                                                &((Ident *)pIVar1)->name),2,
                               (Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0x80);
  ((Symbol *)pSVar2)->uses = 1;
  return;
}


/* ---- ref_flags8087 @ 14f5:21a3  [inferred] ---- */
/* When floating point is used (and DS is not the DGROUP), returns a global reference to 'flags8087@' (status word for compares). */

/* When floating point is used (and DS is not the DGROUP), returns a global reference to
   'flags8087@' (status word for compares). */

Node * __cdecl16far ref_flags8087(void)

{
  int iVar1;
  undefined2 uVar2;
  char *pcVar3;
  Node *pNVar4;
  Ident *pIVar5;
  Symbol *sym;
  Node *local_6;
  undefined2 uStack_4;
  
  pcVar3 = (char *)0x14f5;
  if ((opt_model != 5) && ((char *)data_group_name != (char *)0x0 || data_group_name._2_2_ != 0)) {
    pcVar3 = (char *)s_in_function__s_3420_33d8;
    iVar1 = stricmp((char *)CONCAT22(data_group_name._2_2_,(char *)data_group_name),
                    (char *)0x342019e3);
    if (iVar1 == 0) {
      pIVar5 = intern_name((char *)0x342019ea,0);
      sym = check_redeclaration((char *)CONCAT22((int)((ulong)pIVar5 >> 0x10),
                                                 &((Ident *)pIVar5)->name),2,
                                (Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0x80);
      uVar2 = (undefined2)((ulong)sym >> 0x10);
      ((Symbol *)sym)->segkind = 2;
      ((Symbol *)sym)->uses = 1;
      pNVar4 = make_global_ref((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),(char *)sym);
      local_6 = (Node *)pNVar4;
      uStack_4 = (undefined2)((ulong)pNVar4 >> 0x10);
      *(undefined1 *)((int)&local_6->type + 2) = 0;
      goto LAB_14f5_227c;
    }
  }
  if (flags8087_defined == 0) {
    flags8087_offset = data_size;
    (*(void *)backend.begin_data_segment)();
    (*(void *)backend.define_symbol)(pcVar3);
    (*(void *)backend.begin_code_segment)(pcVar3);
  }
  pNVar4 = make_global_ref((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),(char *)0x34202f76);
  local_6 = (Node *)pNVar4;
  uStack_4 = (undefined2)((ulong)pNVar4 >> 0x10);
  *(word *)&local_6->right = flags8087_offset;
  *(undefined2 *)((int)&local_6->type + 2) = 0;
  *(undefined2 *)&local_6->type = 0;
LAB_14f5_227c:
  return (Node *)CONCAT22(uStack_4,local_6);
}

