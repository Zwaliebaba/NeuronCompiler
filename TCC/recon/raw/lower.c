/* lower.c - module in code segment 23da of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_stmt_list @ 23da:000f  [verified] ---- */
/* Code generation for a buffered function: walks the statement list (labels, jumps, conditional jumps, expressions, switch, scope markers, line markers). */

/* Code generation for a buffered function: walks the statement list (labels, jumps, conditional
   jumps, expressions, switch, scope markers, line markers). */

void __stdcall16far gen_stmt_list(Stmt *list)

{
  Stmt *pSVar1;
  undefined2 unaff_SS;
  void *pvVar2;
  Stmt *local_a;
  int iStack_8;
  undefined4 uStack_6;
  
  pSVar1 = list;
  if (opt_asm_output == 0) {
    while( true ) {
      local_a = (Stmt *)pSVar1;
      iStack_8 = (int)((ulong)pSVar1 >> 0x10);
      if (local_a == (Stmt *)0x0 && iStack_8 == 0) break;
      if (pSVar1->kind == SK_LABEL) {
        pvVar2 = xalloc(2);
        *(int *)&local_a[1].prev = (int)((ulong)pvVar2 >> 0x10);
        *(void **)(local_a + 1) = (void *)pvVar2;
      }
      pSVar1 = local_a->next;
    }
  }
  while( true ) {
    if ((Stmt *)list == (Stmt *)0x0 && list._2_2_ == 0) break;
    poll_ctrl_break();
    if (debug_gen_trace != 0) {
      printf(s_gen__lx__d__3420_2e4a,(Stmt *)list,list._2_2_);
    }
    if ((uint)(int)(char)list->kind < 10) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((char)list->kind * 2 + 0x9c)) {
      case 0x23e50:
        gen_line_markers((StmtExpr *)list);
        (*(void *)backend.inline_text)
                  (0x2000,CONCAT11((char)((uint)((Stmt *)list + 2) >> 8),((Stmt *)list)->sub),
                   (Stmt *)list + 2);
        break;
      case 0x23e73:
        regalloc_free_values();
        uStack_6._2_2_ = (undefined2)((ulong)((Stmt *)list)[1].next >> 0x10);
        uStack_6._0_2_ = (Node *)(Node *)((Stmt *)list)[1].next;
        lower_tree((Node **)CONCAT22(unaff_SS,&uStack_6));
        gen_line_markers((StmtExpr *)list);
        gen_expr_root((Node *)CONCAT22(uStack_6._2_2_,(Node *)uStack_6));
        break;
      case 0x23ea6:
        regalloc_free_values();
        uStack_6._2_2_ = (undefined2)((ulong)((Stmt *)list)[1].next >> 0x10);
        uStack_6._0_2_ = (Node *)(Node *)((Stmt *)list)[1].next;
        lower_tree((Node **)CONCAT22(unaff_SS,&uStack_6));
        gen_line_markers((StmtExpr *)list);
        gen_return_value((Node *)CONCAT22(uStack_6._2_2_,(Node *)uStack_6));
        break;
      case 0x23ed9:
        code_marker_d((void *)CONCAT22(*(undefined2 *)&((Stmt *)list)[1].prev,
                                       *(void **)((Stmt *)list + 1)));
        break;
      case 0x23eec:
        code_marker_e((void *)CONCAT22(*(undefined2 *)&((Stmt *)list)[1].prev,
                                       *(void **)((Stmt *)list + 1)));
        break;
      case 0x23eff:
        code_label((Label *)list);
        break;
      case 0x23f0d:
        code_line_marker((int)(char)((Stmt *)list)->sub,*(int *)((int)&((Stmt *)list)[1].next + 2));
        code_jump((Label *)CONCAT22(*(undefined2 *)&((Stmt *)list)[2].prev,
                                    *(Label **)((Stmt *)list + 2)));
        break;
      case 0x23f32:
        regalloc_free_values();
        uStack_6._2_2_ = (undefined2)((ulong)*(Node **)((Stmt *)list + 2) >> 0x10);
        uStack_6._0_2_ = (Node *)*(Node **)((Stmt *)list + 2);
        lower_tree((Node **)CONCAT22(unaff_SS,&uStack_6));
        gen_line_markers((StmtExpr *)list);
        gen_branch_true((Node *)CONCAT22(uStack_6._2_2_,(Node *)uStack_6),
                        (Label *)CONCAT22(*(undefined2 *)((int)&((Stmt *)list)[1].next + 2),
                                          *(Label **)&((Stmt *)list)[1].next));
        break;
      case 0x23f6f:
        regalloc_free_values();
        uStack_6._2_2_ = (undefined2)((ulong)*(Node **)((Stmt *)list + 2) >> 0x10);
        uStack_6._0_2_ = (Node *)*(Node **)((Stmt *)list + 2);
        lower_tree((Node **)CONCAT22(unaff_SS,&uStack_6));
        gen_line_markers((StmtExpr *)list);
        gen_branch_false((Node *)CONCAT22(uStack_6._2_2_,(Node *)uStack_6),
                         (Label *)CONCAT22(*(undefined2 *)((int)&((Stmt *)list)[1].next + 2),
                                           *(Label **)&((Stmt *)list)[1].next));
        break;
      case 0x23fac:
        gen_switch((StmtSwitch *)list);
        lower_tree((Node **)CONCAT22(list._2_2_,&((Stmt *)list)[1].next));
        gen_line_markers((StmtExpr *)list);
        gen_switch_code((StmtSwitch *)list);
      }
    }
    list = ((Stmt *)list)->next;
  }
  return;
}


/* ---- gen_line_markers @ 23da:0257  [verified] ---- */
/* Emits code_line_marker for a statement's start/end lines. */

/* Emits code_line_marker for a statement's start/end lines. */

void gen_line_markers(StmtExpr *s)

{
  StmtExpr *pSVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)s >> 0x10);
  pSVar1 = (StmtExpr *)s;
  if (pSVar1->file != 0) {
    code_line_marker((uint)pSVar1->file,pSVar1->line);
  }
  if (((pSVar1->end_file != 0) && (pSVar1->end_file == pSVar1->file)) &&
     (pSVar1->end_line != pSVar1->line)) {
    code_line_marker((uint)pSVar1->end_file,pSVar1->end_line);
  }
  return;
}


/* ---- gen_line_marker_frag @ 23da:0299  [inferred] ---- */
/* Fragment: code_line_marker for an initializer. */

/* Fragment: code_line_marker for an initializer. */

void gen_line_marker_frag(int a1,int a2)

{
  int in_BX;
  undefined2 unaff_ES;
  int in_stack_00000000;
  
  code_line_marker(in_stack_00000000,*(int *)(in_BX + 0xc));
  return;
}


/* ---- gen_switch @ 23da:02a6  [inferred] ---- */
/* Collects the case labels of a switch into a local table and picks a jump table, compare chain or binary search. */

/* Collects the case labels of a switch into a local table and picks a jump table, compare chain or
   binary search. */

void gen_switch(StmtSwitch *sw)

{
  undefined2 uVar1;
  SwitchCase *pSVar2;
  undefined4 uVar3;
  undefined2 *puVar4;
  SwitchCase *pSVar5;
  StmtSwitch *pSVar6;
  int iVar7;
  int iVar8;
  undefined2 uVar9;
  undefined2 unaff_SS;
  undefined4 local_40a;
  undefined4 local_6;
  
  iVar7 = 0;
  uVar9 = (undefined2)((ulong)sw >> 0x10);
  pSVar6 = (StmtSwitch *)sw;
  pSVar2 = pSVar6->cases;
  while( true ) {
    local_6._0_2_ = (SwitchCase *)pSVar2;
    pSVar5 = (SwitchCase *)local_6;
    local_6._2_2_ = (int)((ulong)pSVar2 >> 0x10);
    if ((SwitchCase *)local_6 == (SwitchCase *)0x0 && local_6._2_2_ == 0) break;
    *(int *)((int)&local_40a + iVar7 * 4 + 2) = local_6._2_2_;
    local_6 = pSVar2;
    *(SwitchCase **)(&local_40a + iVar7) = pSVar5;
    pSVar2 = local_6->next;
    iVar7 = iVar7 + 1;
  }
  for (iVar7 = 0; iVar8 = iVar7, iVar7 < pSVar6->ncases; iVar7 = iVar7 + 1) {
    while (iVar8 = iVar8 + 1, iVar8 < pSVar6->ncases) {
      if (*(int *)((int)(&local_40a)[iVar8] + 4) < *(int *)((int)(&local_40a)[iVar7] + 4)) {
        uVar3 = (&local_40a)[iVar7];
        uVar1 = *(undefined2 *)(&local_40a + iVar8);
        *(undefined2 *)((int)&local_40a + iVar7 * 4 + 2) =
             *(undefined2 *)((int)&local_40a + iVar8 * 4 + 2);
        *(undefined2 *)(&local_40a + iVar7) = uVar1;
        *(undefined2 *)((int)&local_40a + iVar8 * 4 + 2) = (int)((ulong)uVar3 >> 0x10);
        *(int *)(&local_40a + iVar8) = (int)uVar3;
      }
    }
  }
  iVar7 = pSVar6->ncases;
  local_6._0_2_ = (SwitchCase *)0x0;
  local_6._2_2_ = 0;
  for (; iVar7 != 0; iVar7 = iVar7 + -1) {
    puVar4 = (undefined2 *)(&local_40a)[iVar7 + -1];
    ((undefined2 *)puVar4)[1] = local_6._2_2_;
    *puVar4 = (SwitchCase *)local_6;
    local_6._0_2_ = (SwitchCase *)(int)(&local_40a)[iVar7 + -1];
    local_6._2_2_ = (int)((ulong)(&local_40a)[iVar7 + -1] >> 0x10);
  }
  *(undefined2 *)((int)&pSVar6->cases + 2) = local_6._2_2_;
  *(SwitchCase **)&pSVar6->cases = (SwitchCase *)local_6;
  iVar7 = pSVar6->ncases + -1;
  uVar1 = *(undefined2 *)(&local_40a + iVar7);
  *(undefined2 *)((int)&pSVar6->prev + 2) = *(undefined2 *)((int)&local_40a + iVar7 * 4 + 2);
  *(undefined2 *)&pSVar6->prev = uVar1;
  return;
}


/* ---- gen_expr_discard @ 23da:0419  [verified] ---- */
/* Evaluates an expression for its side effects only (gen_expr_node with wanted = 0xFFFF). */

/* Evaluates an expression for its side effects only (gen_expr_node with wanted = 0xFFFF). */

void __stdcall16far gen_expr_discard(Node *n)

{
  int iVar1;
  undefined2 unaff_SS;
  
  while( true ) {
    if ((Node *)n == (Node *)0x0 && n._2_2_ == 0) {
      return;
    }
    if (n->op == OP_REGVAR) break;
    iVar1 = gen_expr_node((Node **)CONCAT22(unaff_SS,&n),-1);
    if (iVar1 == 0) {
      fatal(0);
      return;
    }
  }
  release_operand(n);
  return;
}


/* ---- gen_value @ 23da:0458  [verified] ---- */
/* Evaluates a tree until regalloc says the result is in an acceptable place (arg 1 = allowed-location mask); E0 Irreducible expression tree otherwise. */

/* Evaluates a tree until regalloc says the result is in an acceptable place (arg 1 =
   allowed-location mask); E0 Irreducible expression tree otherwise. */

Node * __stdcall16far gen_value(Node *n,int mask)

{
  int iVar1;
  undefined2 unaff_SS;
  
  do {
    iVar1 = node_in_reg_class(n,mask);
    if (iVar1 != 0) {
      return n;
    }
  } while (((Node *)n != (Node *)0x0 || n._2_2_ != 0) &&
          (iVar1 = gen_expr_node((Node **)CONCAT22(unaff_SS,&n),mask), iVar1 != 0));
  fatal(0);
  return n;
}


/* ---- lower_tree @ 23da:049b  [inferred] ---- */
/* Pre-codegen lowering: struct member offsets folded into AUTO/GLOBAL leaves, address arithmetic, constant placement. */

/* Pre-codegen lowering: struct member offsets folded into AUTO/GLOBAL leaves, address arithmetic,
   constant placement. */

void __stdcall16far lower_tree(Node **pn)

{
  NodeOp NVar1;
  byte bVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  Node *pNVar11;
  Node *pNVar12;
  undefined2 uVar13;
  Node *pNVar14;
  Type *pTVar15;
  uchar uVar16;
  undefined1 uVar17;
  undefined1 uVar18;
  undefined4 local_1c;
  Node *local_18;
  undefined2 uStack_16;
  undefined1 local_c;
  undefined2 uStack_8;
  Node *local_6;
  
  local_1c = *pn;
  uVar13 = (undefined2)((ulong)local_1c >> 0x10);
  pNVar11 = (Node *)local_1c;
  uVar17 = (undefined1)((ulong)local_1c >> 0x10);
  uVar18 = (undefined1)((ulong)local_1c >> 0x18);
  if (pNVar11->kind == TK_STRUCT) {
    NVar1 = local_1c->op;
    if (NVar1 != OP_GLOBAL) {
      if (NVar1 == OP_AUTO) {
        *(int *)&pNVar11->right = *(int *)&pNVar11->right + *(int *)&((Node *)pNVar11->left)->right;
        return;
      }
      if ((NVar1 != OP_DEREF) &&
         (*(int *)&pNVar11->right != 0 || *(int *)((int)&pNVar11->right + 2) != 0)) {
        lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->right)));
      }
      lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->left)));
      return;
    }
    uStack_16 = (undefined2)((ulong)pNVar11->left >> 0x10);
    local_18 = (Node *)pNVar11->left;
    if (*(char *)((int)&local_18->left + 2) != '\x04') {
      return;
    }
    if (*(char *)((int)&local_18[1].type + 2) == '\x02') {
      uVar3 = 0x2f76;
    }
    else {
      uVar3 = 0x2f9e;
    }
    *(undefined2 *)((int)&pNVar11->left + 2) = 0x3420;
    *(undefined2 *)&pNVar11->left = uVar3;
LAB_23da_0516:
    *(int *)&pNVar11->right = *(int *)&pNVar11->right + *(int *)&local_18->right;
    return;
  }
  pNVar11->kind = *(TypeKind *)((char)pNVar11->kind * 2 + 0x23e);
  *(byte *)((int)&pNVar11->type + 1) = ((Type *)pNVar11->type)->flags;
  *(undefined1 *)((int)&pNVar11->type + 2) = 0;
  *(undefined1 *)&pNVar11->type = 0;
  iVar4 = (int)(char)local_1c->op;
  if (iVar4 == 0x17) {
override_jmp_23da_05c8_case_2:
    if (pNVar11->left->op != OP_BITFIELD) goto override_jmp_23da_05a2_case_4;
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->right)));
    pNVar14 = pNVar11->left;
    uVar13 = (undefined2)((ulong)pNVar14 >> 0x10);
    pNVar11 = (Node *)pNVar14;
    lower_tree((Node **)CONCAT13((char)((ulong)pNVar14 >> 0x18),
                                 CONCAT12((char)((ulong)pNVar14 >> 0x10),&pNVar11->left)));
    *(char *)&pNVar11->type = -*(char *)&((Node *)pNVar11->left)->type;
    goto LAB_23da_0978;
  }
  if (iVar4 < 0x18) {
    if (iVar4 - 1U < 9) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((iVar4 - 1U) * 2 + 0x5a7)) {
      case 0x24387:
        fix_reg_operand_class(local_1c);
        return;
      case 0x24395:
        local_1c->op = OP_08;
        *(word *)&pNVar11->right = *(int *)&pNVar11->right + param_bytes + param_offset_base;
        return;
      case 0x243aa:
        uStack_16 = (undefined2)((ulong)pNVar11->left >> 0x10);
        local_18 = (Node *)pNVar11->left;
        if ((*(byte *)((int)&local_18->left + 3) & 0x80) != 0) {
          local_1c->op = OP_LABEL;
          iVar4 = reg_var_register(*(int *)&local_18[1].type);
          *(int *)&pNVar11->right = iVar4;
          return;
        }
        goto LAB_23da_0516;
      case 0x243de:
        uVar3 = (undefined2)((ulong)pNVar11->left >> 0x10);
        pNVar12 = (Node *)pNVar11->left;
        if (*(char *)((int)&pNVar12->left + 2) == '\x04') {
          if (*(char *)((int)&pNVar12[1].type + 2) == '\x02') {
            uVar5 = 0x2f76;
          }
          else {
            uVar5 = 0x2f9e;
          }
          *(undefined2 *)((int)&pNVar11->left + 2) = 0x3420;
          *(undefined2 *)&pNVar11->left = uVar5;
          *(int *)&pNVar11->right = *(int *)&pNVar11->right + *(int *)&pNVar12->right;
        }
        iVar4 = symbol_is_near(local_1c);
        if (iVar4 == 0) {
          return;
        }
        goto LAB_23da_0938;
      case 0x2482f:
        return;
      }
    }
    goto override_jmp_23da_05a2_case_4;
  }
  if (0xc < iVar4 - 0x2cU) goto override_jmp_23da_05a2_case_4;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((iVar4 - 0x2cU) * 2 + 0x5cd)) {
  case 0x24431:
    local_6 = pNVar11->left;
    uVar3 = (undefined2)((ulong)local_6 >> 0x10);
    if ((*(byte *)((char)pNVar11->kind + 0x2fb1) & 0x20) == 0) {
      iVar4 = 0x10 - ((int)*(char *)((int)&pNVar11->right + 1) + (int)*(char *)&pNVar11->right);
      ((Node *)local_6)->kind = TK_INT;
      if (iVar4 != 0) {
        pNVar14 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                  CONCAT12((char)type_int._2_2_,(Type *)type_int)),
                                 (long)iVar4);
        ((Node *)pNVar14)->kind = TK_UCHAR;
        local_6 = make_node('\x12',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),local_6,pNVar14
                           );
      }
      iVar4 = 0x10 - *(char *)&pNVar11->right;
      if (iVar4 != 0) {
        pNVar14 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                  CONCAT12((char)type_int._2_2_,(Type *)type_int)),
                                 (long)iVar4);
        ((Node *)pNVar14)->kind = TK_UCHAR;
        local_6 = make_node('\x13',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),local_6,pNVar14
                           );
        ((Node *)local_6)->kind = LAB_3420_0248;
      }
    }
    else {
      bVar2 = *(byte *)&pNVar11->right;
      ((Node *)local_6)->kind = TK_INT;
      if (*(char *)((int)&pNVar11->right + 1) != '\0') {
        pNVar14 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                  CONCAT12((char)type_int._2_2_,(Type *)type_int)),
                                 (long)(int)*(char *)((int)&pNVar11->right + 1));
        uStack_8 = (undefined2)((ulong)pNVar14 >> 0x10);
        ((Node *)pNVar14)->kind = TK_UCHAR;
        uVar16 = '\x13';
        pTVar15 = basic_type(4,0);
        local_6 = make_node(uVar16,pTVar15,local_6,pNVar14);
      }
      pNVar14 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                CONCAT12((char)type_int._2_2_,(Type *)type_int)),
                               (long)((1 << (bVar2 & 0x1f)) + -1));
      uVar16 = '\x14';
      pTVar15 = basic_type(4,0);
      local_6 = make_node(uVar16,pTVar15,local_6,pNVar14);
    }
    local_1c._2_2_ = (undefined2)((ulong)local_6 >> 0x10);
    local_1c._0_2_ = (Node *)local_6;
    *(undefined2 *)((int)(Node **)pn + 2) = local_1c._2_2_;
    *(Node **)pn = (Node *)local_1c;
    local_1c = local_6;
  case 0x246ee:
override_jmp_23da_05a2_case_4:
    uVar17 = (undefined1)((ulong)local_1c >> 0x10);
    uVar18 = (undefined1)((ulong)local_1c >> 0x18);
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&((Node *)local_1c)->left)));
    if (*(int *)&((Node *)local_1c)->right != 0 ||
        *(int *)((int)&((Node *)local_1c)->right + 2) != 0) {
      lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&((Node *)local_1c)->right)));
    }
LAB_23da_0978:
    uVar6 = node_reg_need(local_1c);
    uVar13 = *(undefined2 *)((int)&((Node *)local_1c)->left + 2);
    iVar4 = node_reg_need((Node *)CONCAT13((char)((uint)uVar13 >> 8),
                                           CONCAT12((char)uVar13,
                                                    *(undefined2 *)&((Node *)local_1c)->left)));
    uVar7 = (uint)*(char *)&((Node *)((Node *)local_1c)->left)->type;
    uVar9 = (int)uVar7 >> 0xf;
    uVar9 = (uVar7 ^ uVar9) - uVar9;
    if ((local_1c->op == OP_POSTINC) || (local_1c->op == OP_POSTDEC)) {
      uVar9 = uVar9 + uVar6;
    }
    *(undefined1 *)((int)&((Node *)local_1c)->type + 2) = 0;
    if ((local_1c->op == OP_BITFIELD) ||
       (*(int *)&((Node *)local_1c)->right == 0 &&
        *(int *)((int)&((Node *)local_1c)->right + 2) == 0)) {
      if ((int)uVar9 < (int)uVar6) {
        uVar9 = uVar6 & 0xff;
      }
      *(char *)&((Node *)local_1c)->type = -(char)uVar9;
    }
    else {
      uVar13 = *(undefined2 *)((int)&((Node *)local_1c)->right + 2);
      iVar8 = node_reg_need((Node *)CONCAT13((char)((uint)uVar13 >> 8),
                                             CONCAT12((char)uVar13,
                                                      *(undefined2 *)&((Node *)local_1c)->right)));
      uVar7 = (uint)*(char *)&((Node *)((Node *)local_1c)->right)->type;
      uVar10 = (int)uVar7 >> 0xf;
      uVar10 = (uVar7 ^ uVar10) - uVar10;
      if ((int)(uVar10 + iVar4) < (int)(uVar9 + iVar8)) {
        uVar7 = uVar10 + iVar4;
      }
      else {
        uVar7 = uVar9 + iVar8;
      }
      if ((int)uVar6 <= (int)uVar7) {
        uVar6 = uVar7;
      }
      if ((int)uVar6 < (int)uVar9) {
        uVar6 = uVar9;
      }
      uVar7 = uVar10;
      if ((int)uVar10 <= (int)uVar6) {
        uVar7 = uVar6;
      }
      local_c = (undefined1)uVar7;
      *(undefined1 *)&((Node *)local_1c)->type = local_c;
      if (((int)uVar10 <= (int)uVar9) &&
         (((uVar9 != uVar10 || ((char)local_1c->op < '\x17')) || ('!' < (char)local_1c->op)))) {
        *(char *)&((Node *)local_1c)->type = -*(char *)&((Node *)local_1c)->type;
      }
    }
    break;
  case 0x245d7:
    goto override_jmp_23da_05c8_case_2;
  case 0x24628:
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->left)));
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->right)));
    *(undefined1 *)&pNVar11->type = *(undefined1 *)&((Node *)pNVar11->right)->type;
    break;
  case 0x2465b:
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->left)));
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->right)));
    *(undefined1 *)&pNVar11->type = *(undefined1 *)&((Node *)pNVar11->left)->type;
    break;
  case 0x2468e:
    lower_tree((Node **)CONCAT13(uVar18,CONCAT12(uVar17,&pNVar11->left)));
    uVar3 = *(undefined2 *)((int)&pNVar11->left + 2);
    iVar4 = is_simple_operand((Node *)CONCAT13((char)((uint)uVar3 >> 8),
                                               CONCAT12((char)uVar3,*(undefined2 *)&pNVar11->left)))
    ;
    if (iVar4 == 0) {
      *(undefined1 *)&pNVar11->type = DAT_3420_186e;
      return;
    }
    if ((pNVar11->left->op != OP_AUTO) && (pNVar11->left->op != OP_08)) {
      *(undefined1 *)&pNVar11->type = 0;
      return;
    }
LAB_23da_0938:
    *(undefined1 *)&pNVar11->type = 1;
  }
  return;
}


/* ---- node_reg_need @ 23da:0a97  [verified] ---- */
/* Register need of a node, from table 3420:1567 indexed by op*14 + kind (4 for kinds >= 15). */

/* Register need of a node, from table 3420:1567 indexed by op*14 + kind (4 for kinds >= 15). */

int node_reg_need(Node *n)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)n >> 0x10);
  if ((char)((Node *)n)->kind < '\x0f') {
    iVar1 = (int)*(char *)((char)n->op * 0xe + (int)(char)((Node *)n)->kind + 0x1567);
  }
  else {
    iVar1 = 4;
  }
  return iVar1;
}


/* ---- tree_has_side_effects @ 23da:0ace  [inferred] ---- */
/* 1 if the tree contains an op with side effects (assignment, call, inc/dec). */

/* 1 if the tree contains an op with side effects (assignment, call, inc/dec). */

int __stdcall16far tree_has_side_effects(Node *n)

{
  uint uVar1;
  int iVar2;
  
  while( true ) {
    if ((Node *)n == (Node *)0x0 && n._2_2_ == 0) break;
    uVar1 = (int)(char)n->op - 1;
    if (0x35 < uVar1) {
override_jmp_23da_0ae5_case_5:
                    /* WARNING: Load size is inaccurate */
      if ((*(int *)&((Node *)n)->right != 0 || *(int *)((int)&((Node *)n)->right + 2) != 0) &&
         (iVar2 = tree_has_side_effects
                            ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                              ((Node *)n)->right)), iVar2 != 0)) {
LAB_2493_0002:
        return 1;
      }
      goto override_jmp_23da_0ae5_case_44;
    }
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0xaea)) {
    case 0x248f6:
      goto override_jmp_23da_0ae5_case_5;
    case 0x24913:
      goto LAB_2493_0002;
    case 0x24918:
override_jmp_23da_0ae5_case_44:
      n = ((Node *)n)->left;
      break;
    case 0x24930:
      goto LAB_2493_0002;
    }
  }
LAB_2493_0002:
  return 0;
}

