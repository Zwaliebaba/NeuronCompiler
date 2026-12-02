/* genstmt.c - module in code segment 2212 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_expression_statement @ 2212:000b  [inferred] ---- */
/* Name inferred from: W179 Code has no effect */

/* Name inferred from: W179 Code has no effect */

void gen_expression_statement(Node *n)

{
  if (n->op == OP_COMMA) {
    n = ((Node *)n)->right;
  }
  else if (n->op == OP_37) {
    return;
  }
  if (((n->op != OP_35) || (((Node *)n)->kind != TK_KIND_F)) &&
     (*(char *)((char)n->op + 0x2dea) == '\0')) {
    warning(0xb3);
  }
  return;
}


/* ---- mark_expr_uses @ 2212:005b  [verified] ---- */
/* Walks an expression before codegen: flags variable uses (W170 'use before definition') and register-variable use counts. */

/* Walks an expression before codegen: flags variable uses (W170 'use before definition') and
   register-variable use counts. */

void __stdcall16far mark_expr_uses(Node *n)

{
  byte *pbVar1;
  Type *pTVar2;
  Node *n_00;
  int iVar3;
  Node *pNVar4;
  undefined2 uVar5;
  Node *local_a;
  Node *local_6;
  int iStack_4;
  
  if (n == (Node *)0x0) {
    return;
  }
  cur_line = src_line;
  iVar3 = (int)(char)n->op;
  if (iVar3 == 9) {
    return;
  }
  if (iVar3 < 10) {
    if (iVar3 - 1U < 7) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((iVar3 - 1U) * 2 + 0x95)) {
      case 0x221e5:
        note_si_di_use(*(int *)&((Node *)((Node *)n)->left)->right);
      case 0x221f5:
        check_use_before_definition
                  ((Symbol *)
                   CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                            *(Symbol **)&((Node *)n)->left));
        return;
      case 0x22358:
        return;
      }
    }
  }
  else {
    if (iVar3 == 0x2d) {
                    /* WARNING: Load size is inaccurate */
      mark_expr_uses((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),((Node *)n)->left
                                     ));
      return;
    }
    if (iVar3 < 0x2e) {
      if (iVar3 == 0x17) {
        local_a = ((Node *)n)->left;
        if (local_a->op == OP_BITFIELD) {
          local_a = ((Node *)local_a)->left;
        }
        local_6 = (Node *)0x0;
        iStack_4 = 0;
        pNVar4 = (Node *)local_a;
        uVar5 = (undefined2)((ulong)local_a >> 0x10);
        if (((local_a->op == OP_AUTO) || (local_a->op == OP_REGVAR)) &&
           (*(int *)&pNVar4->left != 0 || *(int *)((int)&pNVar4->left + 2) != 0)) {
          local_6 = (Node *)pNVar4->left;
          iStack_4 = (int)((ulong)pNVar4->left >> 0x10);
          *(undefined2 *)((int)&pNVar4->left + 2) = 0;
          *(undefined2 *)&pNVar4->left = 0;
          if (*(uint *)&local_6[1].type < 0x2000) {
            *(word *)&local_6[1].type = *(int *)&local_6[1].type + loop_weight;
          }
        }
                    /* WARNING: Load size is inaccurate */
        mark_expr_uses((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                        ((Node *)n)->left));
                    /* WARNING: Load size is inaccurate */
        mark_expr_uses((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                        ((Node *)n)->right));
        if (local_6 == (Node *)0x0 && iStack_4 == 0) {
          return;
        }
        pbVar1 = (byte *)((int)&local_6->left + 3);
        *pbVar1 = *pbVar1 | 2;
        *(int *)((int)&pNVar4->left + 2) = iStack_4;
        *(Node **)&pNVar4->left = local_6;
        return;
      }
      if (iVar3 == 0x2c) {
        pTVar2 = ((Node *)n)->type->base;
        if (('\v' < (char)((Type *)pTVar2)->kind) &&
           (pTVar2 = ((Node *)n)->type->base, (char)((Type *)pTVar2)->kind < '\x0f')) {
          float_used = 1;
        }
        n_00 = ((Node *)n)->left;
        pNVar4 = (Node *)n_00;
        uVar5 = (undefined2)((ulong)n_00 >> 0x10);
        if (((n_00->op == OP_GLOBAL) || (n_00->op == OP_AUTO)) &&
           (*(int *)&pNVar4->left != 0 || *(int *)((int)&pNVar4->left + 2) != 0)) {
          pbVar1 = (byte *)((int)&((Node *)pNVar4->left)->left + 3);
          *pbVar1 = *pbVar1 | 0xb;
        }
        mark_expr_uses(n_00);
        return;
      }
    }
    else if (iVar3 == 0x38) {
                    /* WARNING: Load size is inaccurate */
      gen_expression_statement
                ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),((Node *)n)->left));
    }
  }
                    /* WARNING: Load size is inaccurate */
  mark_expr_uses((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),((Node *)n)->left));
                    /* WARNING: Load size is inaccurate */
  mark_expr_uses((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),((Node *)n)->right))
  ;
  return;
}


/* ---- check_use_before_definition @ 2212:023e  [inferred] ---- */
/* Name inferred from: W170 Possible use of '%s' before definition */

/* Name inferred from: W170 Possible use of '%s' before definition */

void check_use_before_definition(Symbol *sym)

{
  if (sym != (Symbol *)0x0) {
    if ((((Symbol *)sym)->flags & 2) == 0) {
      warning(0xaa,*(undefined2 *)&sym->name,*(undefined2 *)((int)&((Symbol *)sym)->name + 2));
    }
    ((Symbol *)sym)->flags = ((Symbol *)sym)->flags | 1;
    if ((uint)((Symbol *)sym)->uses < 0x2000) {
      ((Symbol *)sym)->uses = ((Symbol *)sym)->uses + loop_weight;
    }
  }
  return;
}


/* ---- stmt_expr @ 2212:0280  [verified] ---- */
/* Appends an expression statement (list item kind 0): fold, 'Code has no effect' check, then link. */

/* Appends an expression statement (list item kind 0): fold, 'Code has no effect' check, then link.
    */

void __stdcall16far stmt_expr(Node *e,uchar file,int line,uchar end_file,int end_line)

{
  Stmt *pSVar1;
  Node *n;
  Stmt *s;
  undefined2 uStack_4;
  
  n = fold_expression(e);
  gen_expression_statement(n);
  s = arena_alloc(0x14);
  pSVar1 = (Stmt *)s;
  uStack_4 = (undefined2)((ulong)s >> 0x10);
  s->kind = SK_EXPR;
  mark_expr_uses(n);
  *(undefined2 *)((int)&pSVar1[1].next + 2) = (int)((ulong)n >> 0x10);
  *(Node **)&pSVar1[1].next = (Node *)n;
  *(uchar *)((int)&pSVar1[1].prev + 2) = file;
  (pSVar1 + 1)->kind = (undefined1)line;
  (pSVar1 + 1)->sub = line._1_1_;
  *(uchar *)((int)&pSVar1[1].prev + 3) = end_file;
  *(int *)&pSVar1[1].prev = end_line;
  stmt_append(s);
  return;
}


/* ---- make_deferred_expr_stmt @ 2212:02f6  [inferred] ---- */
/* Builds a kind-0 item without linking it (for-loop step expression); emitted later by stmt_emit_deferred. */

/* Builds a kind-0 item without linking it (for-loop step expression); emitted later by
   stmt_emit_deferred. */

StmtExpr * __stdcall16far
make_deferred_expr_stmt(Node *e,int file,int line,uchar end_file,int end_line)

{
  undefined2 uVar1;
  StmtExpr *pSVar2;
  Node *n;
  StmtExpr *pSVar3;
  
  n = fold_expression(e);
  gen_expression_statement(n);
  pSVar3 = arena_alloc(0x14);
  pSVar2 = (StmtExpr *)pSVar3;
  uVar1 = (undefined2)((ulong)pSVar3 >> 0x10);
  pSVar3->kind = SK_EXPR;
  *(undefined2 *)((int)&pSVar2->expr + 2) = (int)((ulong)n >> 0x10);
  *(Node **)&pSVar2->expr = (Node *)n;
  pSVar2->file = (byte)file;
  pSVar2->line = line;
  if (file == 0) {
    end_file = '\0';
  }
  pSVar2->end_file = end_file;
  pSVar2->end_line = end_line;
  return pSVar3;
}


/* ---- stmt_emit_deferred @ 2212:036b  [inferred] ---- */
/* Links a deferred expression item, temporarily restoring its file/line. */

/* Links a deferred expression item, temporarily restoring its file/line. */

void __stdcall16far stmt_emit_deferred(StmtExpr *s,char *file_name)

{
  undefined4 uVar1;
  StmtExpr *pSVar2;
  undefined2 uVar3;
  
  uVar1 = cur_file_name;
  cur_file_name = file_name;
  uVar3 = (undefined2)((ulong)s >> 0x10);
  pSVar2 = (StmtExpr *)s;
  cur_line = pSVar2->line;
                    /* WARNING: Load size is inaccurate */
  mark_expr_uses((Node *)CONCAT22(*(undefined2 *)((int)&pSVar2->expr + 2),pSVar2->expr));
  cur_file_name = (char *)uVar1;
  stmt_append((Stmt *)s);
  return;
}


/* ---- stmt_if_false_jump @ 2212:03b6  [verified] ---- */
/* if/while condition: assignment-in-condition warning, fold, then gen_cond_jump_false. */

/* if/while condition: assignment-in-condition warning, fold, then gen_cond_jump_false. */

void __stdcall16far
stmt_if_false_jump(Node *cond,Label *target,int file,int line,int end_file,int end_line)

{
  Node *pNVar1;
  
  pNVar1 = check_assignment_in_condition(cond);
  pNVar1 = fold_tree(pNVar1);
  mark_expr_uses(pNVar1);
  gen_cond_jump_false(pNVar1,target,file,line,end_file,end_line);
  return;
}


/* ---- cond_jump_false_simple @ 2212:03f6  [verified] ---- */
/* gen_cond_jump_false with no line info. */

/* gen_cond_jump_false with no line info. */

void __stdcall16far cond_jump_false_simple(Node *cond,Label *target)

{
  gen_cond_jump_false(cond,target,0,0,0,0);
  return;
}


/* ---- gen_cond_jump_false @ 2212:0412  [verified] ---- */
/* Jump to label when the condition is false; recursive over &&, ||, !, ',' and constants. */

/* Jump to label when the condition is false; recursive over &&, ||, !, ',' and constants. */

int gen_cond_jump_false(Node *cond,Label *target,int file,int line,int end_file,int end_line)

{
  NodeOp NVar1;
  Stmt *pSVar2;
  int iVar3;
  Label *target_00;
  Stmt *s;
  undefined2 uStack_8;
  
  NVar1 = cond->op;
  if (NVar1 == OP_ADDR) {
LAB_2212_046d:
    iVar3 = 0;
  }
  else {
    if ((char)NVar1 < '-') {
      if (NVar1 == OP_ICONST) {
        if (*(int *)&((Node *)cond)->left == 0 && *(int *)((int)&((Node *)cond)->left + 2) == 0) {
          stmt_jump(target,(uchar)file,line);
          return -1;
        }
        goto LAB_2212_046d;
      }
      if (NVar1 == OP_NOT) {
                    /* WARNING: Load size is inaccurate */
        gen_cond_jump_true((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)cond)->left + 2),
                                            ((Node *)cond)->left),target,file,line,end_file,end_line
                          );
      }
      else {
LAB_2212_051c:
        if (building_stmt_list == 0) {
          gen_branch_false(cond,target);
        }
        else {
          s = arena_alloc(0x18);
          pSVar2 = (Stmt *)s;
          uStack_8 = (undefined2)((ulong)s >> 0x10);
          s->kind = SK_IF_FALSE;
          *(undefined2 *)((int)&pSVar2[1].next + 2) = target._2_2_;
          *(Label **)&pSVar2[1].next = (Label *)target;
          ((Label *)target)->refs = ((Label *)target)->refs + 1;
          *(undefined2 *)&pSVar2[2].prev = cond._2_2_;
          *(Node **)(pSVar2 + 2) = (Node *)cond;
          *(uchar *)((int)&pSVar2[1].prev + 2) = (uchar)file;
          (pSVar2 + 1)->kind = (undefined1)line;
          (pSVar2 + 1)->sub = line._1_1_;
          *(undefined1 *)((int)&pSVar2[1].prev + 3) = (undefined1)end_file;
          *(int *)&pSVar2[1].prev = end_line;
          stmt_append(s);
        }
      }
    }
    else if (NVar1 == OP_ANDAND) {
                    /* WARNING: Load size is inaccurate */
      gen_cond_jump_false((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)cond)->left + 2),
                                           ((Node *)cond)->left),target,file,line,end_file,end_line)
      ;
                    /* WARNING: Load size is inaccurate */
      cond_jump_false_simple
                ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)cond)->right + 2),
                                  ((Node *)cond)->right),target);
    }
    else {
      if (NVar1 != OP_OROR) goto LAB_2212_051c;
      if (building_stmt_list == 0) {
        target_00 = new_label_with_buf();
      }
      else {
        target_00 = new_label();
      }
                    /* WARNING: Load size is inaccurate */
      gen_cond_jump_true((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)cond)->left + 2),
                                          ((Node *)cond)->left),target_00,file,line,end_file,
                         end_line);
                    /* WARNING: Load size is inaccurate */
      cond_jump_false_simple
                ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)cond)->right + 2),
                                  ((Node *)cond)->right),target);
      stmt_label(target_00);
    }
    iVar3 = 1;
  }
  return iVar3;
}


/* ---- stmt_do_while_jump @ 2212:059a  [verified] ---- */
/* do-while: prepare the condition, then jump back while true. */

/* do-while: prepare the condition, then jump back while true. */

void __stdcall16far
stmt_do_while_jump(Node *cond,Label *target,int file,int line,int end_file,int end_line)

{
  Node *cond_00;
  
  cond_00 = prepare_condition(cond);
  gen_cond_jump_true(cond_00,target,file,line,end_file,end_line);
  return;
}


/* ---- prepare_condition @ 2212:05c5  [verified] ---- */
/* check_assignment_in_condition + fold_tree + mark_expr_uses. */

/* check_assignment_in_condition + fold_tree + mark_expr_uses. */

Node * __stdcall16far prepare_condition(Node *n)

{
  Node *pNVar1;
  
  pNVar1 = check_assignment_in_condition(n);
  pNVar1 = fold_tree(pNVar1);
  mark_expr_uses(pNVar1);
  return pNVar1;
}


/* ---- gen_cond_jump_true @ 2212:05f0  [verified] ---- */
/* Jump to label when the condition is true; recursive over &&, ||, !, relationals. */

/* Jump to label when the condition is true; recursive over &&, ||, !, relationals. */

int __stdcall16far
gen_cond_jump_true(Node *cond,Label *target,int file,int line,int end_file,int end_line)

{
  undefined2 uVar1;
  Node *pNVar2;
  int iVar3;
  Stmt *pSVar4;
  Node *pNVar5;
  undefined2 uVar6;
  Label *target_00;
  Stmt *s;
  undefined2 uStack_8;
  
  iVar3 = (int)(char)cond->op;
  pNVar5 = (Node *)cond;
  uVar6 = (undefined2)((ulong)cond >> 0x10);
  if (iVar3 != 0x26) {
    if (iVar3 < 0x27) {
      if (iVar3 != 0x23) {
        if (iVar3 < 0x24) {
          if (iVar3 == 2) {
            if (*(int *)&pNVar5->left == 0 && *(int *)((int)&pNVar5->left + 2) == 0) {
              return 0;
            }
            goto override_jmp_2212_064b_case_5;
          }
          if (iVar3 != 0x22) goto override_jmp_2212_064b_case_1;
        }
        else if ((iVar3 != 0x24) && (iVar3 != 0x25)) goto override_jmp_2212_064b_case_1;
      }
    }
    else {
      if (0xc < iVar3 - 0x27U) goto override_jmp_2212_064b_case_1;
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((iVar3 - 0x27U) * 2 + 0x650)) {
      case 0x2279c:
override_jmp_2212_064b_case_5:
        stmt_jump(target,(uchar)file,line);
        return -1;
      case 0x227b1:
                    /* WARNING: Load size is inaccurate */
        gen_cond_jump_false((Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->left + 2),pNVar5->left),
                            target,file,line,end_file,end_line);
        return 1;
      case 0x227d0:
        if (building_stmt_list == 0) {
          target_00 = new_label_with_buf();
        }
        else {
          target_00 = new_label();
        }
                    /* WARNING: Load size is inaccurate */
        gen_cond_jump_false((Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->left + 2),pNVar5->left),
                            target_00,file,line,end_file,end_line);
                    /* WARNING: Load size is inaccurate */
        gen_cond_jump_true((Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->right + 2),pNVar5->right),
                           target,0,0,0,0);
        stmt_label(target_00);
        return 1;
      case 0x2282a:
                    /* WARNING: Load size is inaccurate */
        gen_cond_jump_true((Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->left + 2),pNVar5->left),
                           target,file,line,end_file,end_line);
                    /* WARNING: Load size is inaccurate */
        gen_cond_jump_true((Node *)CONCAT22(*(undefined2 *)((int)&pNVar5->right + 2),pNVar5->right),
                           target,0,0,0,0);
        return 1;
      case 0x228b0:
        goto override_jmp_2212_064b_case_1;
      }
    }
  }
  if (pNVar5->left->op == OP_ICONST) {
    pNVar2 = pNVar5->right;
    uVar1 = *(undefined2 *)&pNVar5->left;
    *(undefined2 *)((int)&pNVar5->right + 2) = *(undefined2 *)((int)&pNVar5->left + 2);
    *(undefined2 *)&pNVar5->right = uVar1;
    *(undefined2 *)((int)&pNVar5->left + 2) = (int)((ulong)pNVar2 >> 0x10);
    *(Node **)&pNVar5->left = (Node *)pNVar2;
    iVar3 = swap_relop((int)(char)cond->op);
    cond->op = (NodeOp)iVar3;
  }
override_jmp_2212_064b_case_1:
  if (building_stmt_list == 0) {
    gen_branch_true(cond,target);
  }
  else {
    s = arena_alloc(0x18);
    pSVar4 = (Stmt *)s;
    uStack_8 = (undefined2)((ulong)s >> 0x10);
    s->kind = SK_IF_TRUE;
    *(undefined2 *)((int)&pSVar4[1].next + 2) = target._2_2_;
    *(Label **)&pSVar4[1].next = (Label *)target;
    ((Label *)target)->refs = ((Label *)target)->refs + 1;
    *(undefined2 *)&pSVar4[2].prev = uVar6;
    *(Node **)(pSVar4 + 2) = pNVar5;
    *(uchar *)((int)&pSVar4[1].prev + 2) = (uchar)file;
    (pSVar4 + 1)->kind = (undefined1)line;
    (pSVar4 + 1)->sub = line._1_1_;
    *(undefined1 *)((int)&pSVar4[1].prev + 3) = (undefined1)end_file;
    *(int *)&pSVar4[1].prev = end_line;
    stmt_append(s);
  }
  return 1;
}


/* ---- stmt_return @ 2212:080e  [inferred] ---- */
/* Return statement item (kind 6) with folded expression. */

/* Return statement item (kind 6) with folded expression. */

void __stdcall16far stmt_return(Node *e,uchar file,int line,uchar end_file,int end_line)

{
  Stmt *pSVar1;
  Node *n;
  Stmt *s;
  undefined2 uStack_4;
  
  n = fold_tree(e);
  e._2_2_ = (undefined2)((ulong)n >> 0x10);
  s = arena_alloc(0x14);
  pSVar1 = (Stmt *)s;
  uStack_4 = (undefined2)((ulong)s >> 0x10);
  s->kind = SK_RETURN;
  mark_expr_uses(n);
  *(undefined2 *)((int)&pSVar1[1].next + 2) = e._2_2_;
  *(Node **)&pSVar1[1].next = (Node *)n;
  *(uchar *)((int)&pSVar1[1].prev + 2) = file;
  (pSVar1 + 1)->kind = (undefined1)line;
  (pSVar1 + 1)->sub = line._1_1_;
  *(uchar *)((int)&pSVar1[1].prev + 3) = end_file;
  *(int *)&pSVar1[1].prev = end_line;
  stmt_append(s);
  return;
}


/* ---- stmt_asm_text @ 2212:087f  [inferred] ---- */
/* Inline asm line: written straight to the .asm output, or stored as a list item when buffering. */

/* Inline asm line: written straight to the .asm output, or stored as a list item when buffering. */

void __stdcall16far stmt_asm_text(void *a1,uchar a2,uchar a3,int a4)

{
  void *pvVar1;
  uint uVar2;
  Stmt *pSVar3;
  undefined2 uVar4;
  Stmt *s;
  
  if (building_stmt_list == 0) {
    (*(void *)backend.begin_data_segment)();
    while (pvVar1 = a1, *(char *)a1 != '\0') {
      a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
      out_putc(*(char *)pvVar1);
    }
    out_putc('\r');
    out_putc('\n');
  }
  else {
    func_has_asm = 1;
    uVar2 = strlen(a1);
    s = arena_alloc(uVar2 + 0x15);
    uVar4 = (undefined2)((ulong)s >> 0x10);
    pSVar3 = (Stmt *)s;
    s->kind = SK_ASM;
    *(uchar *)((int)&pSVar3[1].prev + 2) = a3;
    (pSVar3 + 1)->kind = (undefined1)a4;
    (pSVar3 + 1)->sub = a4._1_1_;
    *(undefined1 *)((int)&pSVar3[1].prev + 3) = 0;
    *(undefined2 *)&pSVar3[1].prev = 0;
    pSVar3->sub = a2;
    strcpy((char *)CONCAT22(uVar4,pSVar3 + 2),a1);
    stmt_append(s);
  }
  return;
}


/* ---- stmt_jump @ 2212:0924  [verified] ---- */
/* Unconditional jump: code_jump directly, or a kind-4 list item when buffering the function. */

/* Unconditional jump: code_jump directly, or a kind-4 list item when buffering the function. */

StmtJump * __stdcall16far stmt_jump(Label *target,uchar cond,int line)

{
  StmtJump *pSVar1;
  undefined2 uVar2;
  StmtJump *pSVar3;
  undefined2 uVar4;
  StmtJump *local_6;
  
  if (building_stmt_list == 0) {
    code_jump(target);
  }
  else {
    local_6 = arena_alloc(0x18);
    uVar2 = (undefined2)((ulong)local_6 >> 0x10);
    pSVar1 = (StmtJump *)local_6;
    local_6->kind = SK_JUMP;
    stmt_append((Stmt *)local_6);
    *(undefined2 *)((int)&pSVar1->target + 2) = target._2_2_;
    *(Label **)&pSVar1->target = (Label *)target;
    pSVar1->sub = cond;
    pSVar1->line = line;
    ((Label *)target)->refs = ((Label *)target)->refs + 1;
    uVar4 = *(undefined2 *)&((Label *)target)->user_next;
    *(undefined2 *)((int)&pSVar1->user_next + 2) =
         *(undefined2 *)((int)&((Label *)target)->user_next + 2);
    *(undefined2 *)&pSVar1->user_next = uVar4;
    uVar4 = (undefined2)((ulong)((Label *)target)->user_next >> 0x10);
    pSVar3 = (StmtJump *)((Label *)target)->user_next;
    *(undefined2 *)((int)&pSVar3->user_prev + 2) = uVar2;
    *(StmtJump **)&pSVar3->user_prev = pSVar1;
    *(undefined2 *)((int)&((Label *)target)->user_next + 2) = uVar2;
    *(StmtJump **)&((Label *)target)->user_next = pSVar1;
    *(undefined2 *)((int)&pSVar1->user_prev + 2) = target._2_2_;
    *(Label **)&pSVar1->user_prev = (Label *)target;
  }
  return local_6;
}


/* ---- stmt_append @ 2212:09ce  [verified] ---- */
/* Appends an item to the function's statement list (head 3420:5084, tail 5088). */

/* Appends an item to the function's statement list (head 3420:5084, tail 5088). */

void stmt_append(Stmt *s)

{
  Stmt *pSVar1;
  Stmt *pSVar2;
  Stmt *pSVar3;
  Stmt *pSVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  pSVar3 = stmt_tail;
  pSVar2 = (Stmt *)stmt_tail;
  uVar5 = (undefined2)((ulong)s >> 0x10);
  pSVar4 = (Stmt *)s;
  *(undefined2 *)((int)&pSVar4->prev + 2) = stmt_tail._2_2_;
  *(Stmt **)&pSVar4->prev = pSVar2;
  pSVar1 = s;
  if (pSVar3 != (Stmt *)0x0) {
    uVar6 = (undefined2)((ulong)stmt_tail >> 0x10);
    *(undefined2 *)((int)&((Stmt *)stmt_tail)->next + 2) = uVar5;
    *(Stmt **)&((Stmt *)stmt_tail)->next = pSVar4;
    pSVar1 = (Stmt *)CONCAT22(stmt_head._2_2_,(Stmt *)stmt_head);
  }
  stmt_head = pSVar1;
  *(undefined2 *)((int)&pSVar4->next + 2) = 0;
  *(undefined2 *)&pSVar4->next = 0;
  stmt_tail = s;
  return;
}


/* ---- stmt_label @ 2212:0a20  [verified] ---- */
/* Places a label: code_label directly, or appends it to the list. */

/* Places a label: code_label directly, or appends it to the list. */

void __stdcall16far stmt_label(Label *label)

{
  if (label != (Label *)0x0) {
    if (building_stmt_list == 0) {
      code_label(label);
    }
    else {
      stmt_append((Stmt *)label);
    }
  }
  return;
}


/* ---- gen_function_body @ 2212:0a4c  [verified] ---- */
/* After parsing a function: optimize_jumps (if -O), then prologue/codegen/epilogue via cgfunc. */

/* After parsing a function: optimize_jumps (if -O), then prologue/codegen/epilogue via cgfunc. */

void __stdcall16far gen_function_body(int a1,int a2,int a3,int a4)

{
  if (error_count == 0) {
    cur_line = src_line;
    if (opt_jump_opt != 0) {
      optimize_jumps();
    }
    (*(void *)backend.begin_code_segment)();
    gen_function_prologue();
    building_stmt_list = 0;
    gen_stmt_list((Stmt *)CONCAT22(stmt_head._2_2_,(Stmt *)stmt_head));
    gen_function_epilogue(CONCAT22(a1,a2),a3,a4);
  }
  return;
}


/* ---- begin_function_body @ 2212:0a99  [verified] ---- */
/* Resets the statement list, sets buffering mode, initializes register allocation. */

/* Resets the statement list, sets buffering mode, initializes register allocation. */

void __stdcall16far begin_function_body(int file,int line)

{
  func_line = line;
  func_file = file;
  stmt_tail._2_2_ = 0;
  stmt_tail._0_2_ = (Stmt *)0x0;
  stmt_head._2_2_ = 0;
  stmt_head._0_2_ = (Stmt *)0x0;
  func_has_asm = 0;
  building_stmt_list = 1;
  regalloc_init();
  return;
}


/* ---- stmt_scope_begin @ 2212:0ad3  [verified] ---- */
/* Kind-8 marker item (block scope begin). */

/* Kind-8 marker item (block scope begin). */

StmtScope * __stdcall16far stmt_scope_begin(Scope *scope)

{
  StmtScope *s;
  undefined2 uStack_4;
  
  s = arena_alloc(0xe);
  uStack_4 = (undefined2)((ulong)s >> 0x10);
  s->kind = SK_SCOPE_BEGIN;
  *(undefined2 *)((int)&((StmtScope *)s)->scope + 2) = scope._2_2_;
  *(Scope **)&((StmtScope *)s)->scope = (Scope *)scope;
  stmt_append((Stmt *)s);
  return s;
}


/* ---- stmt_scope_end @ 2212:0b10  [verified] ---- */
/* Kind-9 marker item (block scope end); dropped if the scope declared nothing. */

/* Kind-9 marker item (block scope end); dropped if the scope declared nothing. */

void __stdcall16far stmt_scope_end(StmtScope *begin)

{
  Scope *pSVar1;
  Scope *pSVar2;
  undefined2 uVar3;
  Stmt *s;
  undefined2 uStack_4;
  
  pSVar1 = ((StmtScope *)begin)->scope;
  uVar3 = (undefined2)((ulong)pSVar1 >> 0x10);
  pSVar2 = (Scope *)pSVar1;
  if (*(int *)&pSVar2->symbols == 0 && *(int *)((int)&pSVar2->symbols + 2) == 0) {
    unlink_stmt((Stmt *)begin);
  }
  else {
    s = arena_alloc(0xe);
    uStack_4 = (undefined2)((ulong)s >> 0x10);
    s->kind = SK_SCOPE_END;
    *(undefined2 *)&((Stmt *)s)[1].prev = uVar3;
    *(Scope **)((Stmt *)s + 1) = pSVar2;
    stmt_append(s);
  }
  return;
}


/* ---- stmt_switch_begin @ 2212:0b6b  [inferred] ---- */
/* Switch statement item (30 bytes); becomes the current switch (3420:7438). */

/* Switch statement item (30 bytes); becomes the current switch (3420:7438). */

void __stdcall16far stmt_switch_begin(Node *e,uchar file,int line,uchar end_file,int end_line)

{
  StmtSwitch *pSVar1;
  undefined2 uVar2;
  Node *n;
  StmtSwitch *pSVar3;
  
  n = fold_tree(e);
  e._2_2_ = (undefined2)((ulong)n >> 0x10);
  pSVar3 = arena_alloc(0x1e);
  pSVar1 = (StmtSwitch *)pSVar3;
  uVar2 = (undefined2)((ulong)pSVar3 >> 0x10);
  cur_switch = pSVar3;
  pSVar1->ncases = 0;
  *(undefined2 *)((int)&pSVar1->default_label + 2) = 0;
  *(undefined2 *)&pSVar1->default_label = 0;
  *(undefined2 *)((int)&pSVar1->cases + 2) = 0;
  *(undefined2 *)&pSVar1->cases = 0;
  pSVar3->kind = SK_SWITCH;
  ((StmtSwitch *)cur_switch)->file = file;
  ((StmtSwitch *)cur_switch)->line = line;
  ((StmtSwitch *)cur_switch)->end_file = end_file;
  ((StmtSwitch *)cur_switch)->end_line = end_line;
  mark_expr_uses(n);
  uVar2 = (undefined2)((ulong)cur_switch >> 0x10);
  pSVar1 = (StmtSwitch *)cur_switch;
  *(undefined2 *)((int)&pSVar1->expr + 2) = e._2_2_;
  *(Node **)&pSVar1->expr = (Node *)n;
  stmt_append((Stmt *)CONCAT22((int)((ulong)cur_switch >> 0x10),pSVar1));
  return;
}


/* ---- stmt_switch_end @ 2212:0c0f  [inferred] ---- */
/* Bumps refcounts of the case/default labels of the current switch. */

/* Bumps refcounts of the case/default labels of the current switch. */

void __stdcall16far stmt_switch_end(int a1,int a2)

{
  int *piVar1;
  Label *pLVar2;
  SwitchCase *pSVar3;
  SwitchCase *local_6;
  int iStack_4;
  
  pLVar2 = ((StmtSwitch *)cur_switch)->default_label;
  piVar1 = &((Label *)pLVar2)->refs;
  *piVar1 = *piVar1 + 1;
  for (pSVar3 = ((StmtSwitch *)cur_switch)->cases; local_6 = (SwitchCase *)pSVar3,
      iStack_4 = (int)((ulong)pSVar3 >> 0x10), local_6 != (SwitchCase *)0x0 || iStack_4 != 0;
      pSVar3 = pSVar3->next) {
    piVar1 = &((Label *)local_6->label)->refs;
    *piVar1 = *piVar1 + 1;
  }
  return;
}


/* ---- invert_relop @ 2212:0c56  [verified] ---- */
/* Relational op -> its negation (table 3420:2E2C). */

/* Relational op -> its negation (table 3420:2E2C). */

uchar __stdcall16far invert_relop(int a1)

{
  return (uchar)*(undefined2 *)((a1 + -0x22) * 2 + 0x2e2c);
}


/* ---- swap_relop @ 2212:0c69  [verified] ---- */
/* Relational op -> the op for swapped operands (table 3420:2E38). */

/* Relational op -> the op for swapped operands (table 3420:2E38). */

int __stdcall16far swap_relop(int a1)

{
  return *(int *)((a1 + -0x22) * 2 + 0x2e38);
}


/* ---- tree_uses_value @ 2212:0c7c  [inferred] ---- */
/* 1 if the tree references the given value or label id. */

/* 1 if the tree references the given value or label id. */

int __stdcall16far tree_uses_value(Node *n,int a1)

{
  int iVar1;
  
  if (n == (Node *)0x0) {
    return 0;
  }
  iVar1 = (int)(char)n->op;
  if (iVar1 == 5) {
override_jmp_2212_0ca3_case_3:
    return (uint)(*(int *)&((Node *)n)->right == a1);
  }
  if (iVar1 < 6) {
    if (3 < iVar1 - 1U) {
LAB_2212_0cf4:
                    /* WARNING: Load size is inaccurate */
      iVar1 = tree_uses_value((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                               ((Node *)n)->left),a1);
                    /* WARNING: Load size is inaccurate */
      if ((iVar1 == 0) &&
         (iVar1 = tree_uses_value((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                                   ((Node *)n)->right),a1), iVar1 == 0)) {
        return 0;
      }
      return 1;
    }
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((iVar1 - 1U) * 2 + 0xca8)) {
    case 0x22dee:
      goto override_jmp_2212_0ca3_case_3;
    }
  }
  else if (iVar1 != 8) {
    if (iVar1 < 9) {
      if (iVar1 == 6) goto override_jmp_2212_0ca3_case_3;
      if (iVar1 == 7) {
        return 0;
      }
    }
    else if (iVar1 == 0x2d) {
                    /* WARNING: Load size is inaccurate */
      iVar1 = tree_uses_value((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                               ((Node *)n)->left),a1);
      return iVar1;
    }
    goto LAB_2212_0cf4;
  }
  return 0;
}

