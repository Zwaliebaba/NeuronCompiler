/* jumpopt.c - module in code segment 20a7 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- optimize_jumps @ 20a7:000a  [inferred] ---- */
/* Jump optimizer over the function's statement list (head 3420:5084, tail 5088; prev +2, next +6). Repeats until no change (flag 3420:5000): jump-to-jump, jump-to-next, dead code after jumps, cross-jumping (tail merging). */

/* Jump optimizer over the function's statement list (head 3420:5084, tail 5088; prev +2, next +6).
   Repeats until no change (flag 3420:5000): jump-to-jump, jump-to-next, dead code after jumps,
   cross-jumping (tail merging). */

void __cdecl16far optimize_jumps(void)

{
  Label **ppLVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  Node *s2;
  Stmt *pSVar6;
  undefined4 uVar7;
  StmtCond *c;
  StmtKind SVar8;
  byte bVar9;
  ulong uVar10;
  StmtCond *pSVar11;
  uint uVar12;
  int iVar13;
  StmtJump *pSVar14;
  Stmt *pSVar15;
  Stmt *pSVar16;
  undefined2 uVar17;
  Stmt *pSVar18;
  Stmt *pSVar19;
  StmtJump *pSVar20;
  StmtCond *to;
  StmtCond *local_1a;
  int iStack_18;
  undefined4 uStack_16;
  undefined4 uStack_12;
  StmtCond *local_e;
  Stmt *pSStack_a;
  int iStack_8;
  undefined4 uStack_6;
  
  do {
    jumps_changed = 0;
    pSVar11 = (StmtCond *)stmt_head;
LAB_20a7_062c:
    c = pSVar11;
    local_1a = (StmtCond *)c;
    iStack_18 = (int)((ulong)c >> 0x10);
    if (local_1a != (StmtCond *)0x0 || iStack_18 != 0) {
      poll_ctrl_break();
      local_e = (StmtCond *)local_1a->next;
      uVar12 = (int)(char)c->kind - 1;
      pSVar11 = local_e;
      if (uVar12 < 5) {
                    /* WARNING: Switch is manually overridden */
        switch((undefined4)*(undefined2 *)(uVar12 * 2 + 0x4f)) {
        case 0x20ac9:
          iVar13 = cross_jump_label((Label *)c);
          pSVar11 = local_e;
          if (iVar13 == 0) {
            uStack_16 = next_real_stmt((Stmt *)c);
            if (uStack_16 != (Stmt *)0x0) {
              while( true ) {
                if (((Stmt *)uStack_16 == (Stmt *)0x0 && uStack_16._2_2_ == 0) ||
                   (uStack_16->kind == SK_LABEL)) break;
                unlink_stmt(uStack_16);
                local_e = (StmtCond *)local_1a->next;
                uStack_16 = next_real_stmt((Stmt *)c);
              }
              if ((((Stmt *)uStack_16 != (Stmt *)0x0 || uStack_16._2_2_ != 0) &&
                  (*(int *)((int)&local_1a->cond + 2) == uStack_16._2_2_)) &&
                 (*(Stmt **)&local_1a->cond == (Stmt *)uStack_16)) goto code_r0x00021043;
            }
            pSVar11 = local_e;
            if (*(int *)&local_1a->cond != 0 || *(int *)((int)&local_1a->cond + 2) != 0) {
              pSVar20 = (StmtJump *)
                        next_real_stmt((Stmt *)CONCAT22(*(undefined2 *)((int)&local_1a->cond + 2),
                                                        *(Stmt **)&local_1a->cond));
              uStack_16._2_2_ = (int)((ulong)pSVar20 >> 0x10);
              if ((pSVar20->kind == SK_JUMP) &&
                 ((*(int *)((int)&((StmtJump *)pSVar20)->target + 2) !=
                   *(int *)((int)&local_1a->cond + 2) ||
                  (*(int *)&((StmtJump *)pSVar20)->target != *(int *)&local_1a->cond)))) {
                retarget_jump((StmtJump *)c,pSVar20);
              }
              s2 = local_1a->cond;
              pSVar11 = local_e;
              if (*(int *)&((Node *)s2)[1].left == 1) {
                remove_dead_after_jump((Stmt *)c,(Stmt *)s2);
                pSVar11 = local_e;
              }
            }
          }
          goto LAB_20a7_062c;
        case 0x20bbf:
          if (local_1a->target->op == OP_ICONST) {
            pSVar19 = local_1a[1].prev;
            while( true ) {
              pSStack_a = (Stmt *)pSVar19;
              iStack_8 = (int)((ulong)pSVar19 >> 0x10);
              if ((pSStack_a == (Stmt *)0x0 && iStack_8 == 0) ||
                 (*(int *)((int)&pSStack_a->prev + 2) == *(int *)&((Label *)local_1a->target)->next)
                 ) break;
              pSVar19 = *(Stmt **)pSVar19;
            }
            pSVar20 = arena_alloc(0x18);
            uStack_12._2_2_ = (int)((ulong)pSVar20 >> 0x10);
            pSVar20->kind = SK_JUMP;
            if (pSStack_a == (Stmt *)0x0 && iStack_8 == 0) {
              pSVar19 = (Stmt *)*(undefined4 *)((int)&local_1a->cond + 2);
              uVar17 = (undefined2)((ulong)pSVar19 >> 0x10);
              pSVar15 = (Stmt *)pSVar19;
            }
            else {
              uVar17 = (undefined2)((ulong)pSStack_a->next >> 0x10);
              pSVar15 = (Stmt *)pSStack_a->next;
            }
            pSVar19 = local_1a[1].prev;
            while( true ) {
              pSStack_a = (Stmt *)pSVar19;
              iStack_8 = (int)((ulong)pSVar19 >> 0x10);
              if (pSStack_a == (Stmt *)0x0 && iStack_8 == 0) break;
              pSVar6 = (Stmt *)pSStack_a->next + 2;
              *(int *)pSVar6 = *(int *)pSVar6 + -1;
              pSVar19 = *(Stmt **)pSVar19;
            }
            uVar7 = *(undefined4 *)((int)&local_1a->cond + 2);
            piVar2 = (int *)((int)uVar7 + 0x14);
            *piVar2 = *piVar2 + -1;
            *(undefined2 *)((int)&((StmtJump *)pSVar20)->target + 2) = uVar17;
            *(Stmt **)&((StmtJump *)pSVar20)->target = pSVar15;
            label_add_user(pSVar20);
            insert_stmt_after((Stmt *)pSVar20,(Stmt *)c);
            unlink_stmt((Stmt *)c);
          }
          else {
            uStack_6 = (Stmt *)0x0;
            pSVar19 = local_1a[1].prev;
            while( true ) {
              pSStack_a = (Stmt *)pSVar19;
              iStack_8 = (int)((ulong)pSVar19 >> 0x10);
              if (pSStack_a == (Stmt *)0x0 && iStack_8 == 0) break;
              pSVar6 = pSStack_a->next;
              pSVar16 = (Stmt *)pSVar6;
              uStack_12._2_2_ = (int)((ulong)pSVar6 >> 0x10);
              pSVar18 = next_real_stmt(pSVar6);
              pSVar15 = (Stmt *)pSVar18;
              uStack_16._2_2_ = (int)((ulong)pSVar18 >> 0x10);
              if ((pSVar18->kind == SK_JUMP) &&
                 ((*(int *)&pSVar15[2].prev != uStack_12._2_2_ ||
                  (*(Stmt **)(pSVar15 + 2) != pSVar16)))) {
                *(int *)(pSVar16 + 2) = *(int *)(pSVar16 + 2) + -1;
                uVar17 = *(undefined2 *)&pSVar15[2].prev;
                pSVar15 = *(Stmt **)(pSVar15 + 2);
                *(undefined2 *)((int)&pSStack_a->next + 2) = uVar17;
                *(Stmt **)&pSStack_a->next = pSVar15;
                uStack_12 = (Stmt *)CONCAT22(uVar17,pSVar15);
                *(int *)(pSVar15 + 2) = *(int *)(pSVar15 + 2) + 1;
code_r0x00020d52:
                jumps_changed = 1;
                pSVar6 = uStack_12;
              }
              else if (pSVar18->kind == SK_LABEL) {
                *(int *)(pSVar16 + 2) = *(int *)(pSVar16 + 2) + -1;
                *(undefined2 *)((int)&pSStack_a->next + 2) = uStack_16._2_2_;
                *(Stmt **)&pSStack_a->next = pSVar15;
                *(int *)(pSVar15 + 2) = *(int *)(pSVar15 + 2) + 1;
                uStack_12 = pSVar18;
                goto code_r0x00020d52;
              }
              uStack_12 = pSVar6;
              iVar13._0_1_ = (local_1a + 1)->kind;
              iVar13._1_1_ = (local_1a + 1)->sub;
              if ((iVar13 == uStack_12._2_2_) &&
                 ((Stmt *)*(int *)((int)&local_1a->cond + 2) == (Stmt *)uStack_12)) {
                *(int *)((Stmt *)uStack_12 + 2) = *(int *)((Stmt *)uStack_12 + 2) + -1;
                if ((Stmt *)uStack_6 == (Stmt *)0x0 && uStack_6._2_2_ == 0) {
                  uVar17 = *(undefined2 *)pSVar19;
                  *(undefined2 *)((int)&local_1a[1].prev + 2) = *(undefined2 *)&pSStack_a->prev;
                  *(undefined2 *)&local_1a[1].prev = uVar17;
                }
                else {
                  SVar8 = pSVar19->kind;
                  bVar9 = pSVar19->sub;
                  *(undefined2 *)&((Stmt *)uStack_6)->prev = *(undefined2 *)&pSStack_a->prev;
                  uStack_6->kind = SVar8;
                  uStack_6->sub = bVar9;
                }
                *(int *)&local_1a->cond = *(int *)&local_1a->cond + -1;
                jumps_changed = 1;
              }
              else {
                uStack_6 = pSVar19;
              }
              pSVar19 = *(Stmt **)pSVar19;
            }
            uVar17._0_1_ = (local_1a + 1)->kind;
            uVar17._1_1_ = (local_1a + 1)->sub;
            pSVar19 = next_real_stmt((Stmt *)CONCAT22(uVar17,(Stmt *)*(undefined2 *)
                                                                      ((int)&local_1a->cond + 2)));
            pSVar15 = (Stmt *)pSVar19;
            uVar10 = (ulong)pSVar19 >> 0x10;
            uVar17 = (undefined2)uVar10;
            if ((pSVar19->kind == SK_JUMP) &&
               ((iVar3._0_1_ = (local_1a + 1)->kind, iVar3._1_1_ = (local_1a + 1)->sub,
                iVar3 != *(int *)&pSVar15[2].prev ||
                (iVar4._0_1_ = (pSVar15 + 2)->kind, iVar4._1_1_ = (pSVar15 + 2)->sub,
                *(int *)((int)&local_1a->cond + 2) != iVar4)))) {
              uVar7 = *(undefined4 *)((int)&local_1a->cond + 2);
              piVar2 = (int *)((int)uVar7 + 0x14);
              *piVar2 = *piVar2 + -1;
              uVar5 = *(undefined2 *)&pSVar15[2].prev;
              uVar17 = *(undefined2 *)(pSVar15 + 2);
              (local_1a + 1)->kind = (char)uVar5;
              (local_1a + 1)->sub = (char)((uint)uVar5 >> 8);
              *(undefined2 *)((int)&local_1a->cond + 2) = uVar17;
              uVar7 = *(undefined4 *)((int)&local_1a->cond + 2);
              piVar2 = (int *)((int)uVar7 + 0x14);
              *piVar2 = *piVar2 + 1;
code_r0x00020e64:
              jumps_changed = 1;
            }
            else if (pSVar19->kind == SK_LABEL) {
              uVar7 = *(undefined4 *)((int)&local_1a->cond + 2);
              piVar2 = (int *)((int)uVar7 + 0x14);
              *piVar2 = *piVar2 + -1;
              (local_1a + 1)->kind = (char)uVar10;
              (local_1a + 1)->sub = (char)(uVar10 >> 8);
              *(int *)((int)&local_1a->cond + 2) = (int)pSVar15;
              *(int *)(pSVar15 + 2) = *(int *)(pSVar15 + 2) + 1;
              goto code_r0x00020e64;
            }
            if (*(int *)&local_1a->cond != 0) {
              pSVar19 = next_real_stmt((Stmt *)c);
              uVar17 = (undefined2)((ulong)pSVar19 >> 0x10);
              pSVar11 = local_e;
              if (((pSVar19 != (Stmt *)0x0) && (pSVar11 = local_e, pSVar19->kind != SK_LABEL)) &&
                 (pSVar11 = local_e,
                 *(int *)&((Stmt *)pSVar19)->next != 0 ||
                 *(int *)((int)&((Stmt *)pSVar19)->next + 2) != 0)) {
                unlink_stmt(pSVar19);
                pSVar11 = (StmtCond *)local_1a->next;
              }
              goto LAB_20a7_062c;
            }
            pSVar20 = arena_alloc(0x18);
            uStack_12._2_2_ = (int)((ulong)pSVar20 >> 0x10);
            pSVar20->kind = SK_JUMP;
            uVar7 = *(undefined4 *)((int)&local_1a->cond + 2);
            iVar13 = (int)uVar7;
            uVar17 = (undefined2)((ulong)uVar7 >> 0x10);
            *(undefined2 *)((int)&((StmtJump *)pSVar20)->target + 2) = uVar17;
            *(int *)&((StmtJump *)pSVar20)->target = iVar13;
            piVar2 = (int *)(iVar13 + 0x14);
            *piVar2 = *piVar2 + -1;
            label_add_user(pSVar20);
            insert_stmt_after((Stmt *)pSVar20,(Stmt *)c);
            c->kind = SK_EXPR;
          }
          break;
        case 0x20f1c:
          pSVar20 = (StmtJump *)next_real_stmt((Stmt *)c);
          uStack_16._2_2_ = (int)((ulong)pSVar20 >> 0x10);
          if ((*(int *)((int)&local_1a->target + 2) == uStack_16._2_2_) &&
             (*(StmtJump **)&local_1a->target == (StmtJump *)pSVar20)) {
                    /* WARNING: Load size is inaccurate */
            iVar13 = tree_has_side_effects
                               ((Node *)CONCAT22(*(undefined2 *)((int)&local_1a->cond + 2),
                                                 local_1a->cond));
            if (iVar13 == 0) {
              unlink_stmt((Stmt *)c);
            }
            else {
              uVar17 = *(undefined2 *)&local_1a->cond;
              *(undefined2 *)((int)&local_1a->target + 2) =
                   *(undefined2 *)((int)&local_1a->cond + 2);
              *(undefined2 *)&local_1a->target = uVar17;
              c->kind = SK_EXPR;
            }
            jumps_changed = 1;
            ppLVar1 = &((StmtJump *)pSVar20)->target;
            *(int *)ppLVar1 = *(int *)ppLVar1 + -1;
            pSVar11 = local_e;
            goto LAB_20a7_062c;
          }
          if (pSVar20->kind == SK_JUMP) {
            shortcut_jump_to_jump(c,pSVar20);
            local_e = (StmtCond *)local_1a->next;
          }
          pSVar11 = local_e;
          if (*(int *)&local_1a->target == 0 && *(int *)((int)&local_1a->target + 2) == 0)
          goto LAB_20a7_062c;
          pSVar20 = (StmtJump *)
                    next_real_stmt((Stmt *)CONCAT22(*(undefined2 *)((int)&local_1a->target + 2),
                                                    *(Stmt **)&local_1a->target));
          pSVar14 = (StmtJump *)pSVar20;
          uStack_16._2_2_ = (int)((ulong)pSVar20 >> 0x10);
          if ((pSVar20->kind == SK_JUMP) &&
             ((*(int *)((int)&pSVar14->target + 2) != *(int *)((int)&local_1a->target + 2) ||
              (*(int *)&pSVar14->target != *(int *)&local_1a->target)))) {
            retarget_jump_nolink(c,pSVar20);
            pSVar11 = local_e;
            goto LAB_20a7_062c;
          }
          pSVar11 = local_e;
          if (pSVar20->kind != SK_LABEL) goto LAB_20a7_062c;
          piVar2 = &((Label *)local_1a->target)->refs;
          *piVar2 = *piVar2 + -1;
          *(undefined2 *)((int)&local_1a->target + 2) = uStack_16._2_2_;
          *(StmtJump **)&local_1a->target = pSVar14;
          *(int *)&pSVar14->target = *(int *)&pSVar14->target + 1;
          break;
        case 0x21032:
          if ((func_has_asm == 0) && (*(int *)&local_1a->cond == 0)) {
code_r0x00021043:
            unlink_stmt((Stmt *)c);
            pSVar11 = local_e;
          }
          else if (*(int *)&local_1a->cond == 0) {
            cross_jump_label2((Stmt *)c);
            pSVar11 = local_e;
          }
          else {
            to = (StmtCond *)next_real_stmt((Stmt *)c);
            pSVar11 = local_e;
            if ((to != (StmtCond *)0x0) && (pSVar11 = local_e, to->kind == SK_LABEL)) {
              retarget_label_users((Label *)c,(Label *)to);
              pSVar11 = to;
            }
          }
          goto LAB_20a7_062c;
        }
        jumps_changed = 1;
        pSVar11 = local_e;
      }
      goto LAB_20a7_062c;
    }
    if (jumps_changed == 0) {
      return;
    }
  } while( true );
}


/* ---- retarget_label_users @ 20a7:0646  [inferred] ---- */
/* Moves every jump that references label A to label B. */

/* Moves every jump that references label A to label B. */

void retarget_label_users(Label *from,Label *to)

{
  StmtJump *pSVar1;
  undefined2 uVar2;
  StmtJump *local_a;
  
  pSVar1 = ((Label *)from)->user_next;
  uVar2 = (undefined2)((ulong)pSVar1 >> 0x10);
  local_a = (StmtJump *)pSVar1;
  while ((StmtJump *)from != (StmtJump *)CONCAT22(uVar2,local_a)) {
    pSVar1 = local_a->user_next;
    label_remove_user((StmtJump *)CONCAT22(uVar2,local_a));
    *(undefined2 *)((int)&local_a->target + 2) = to._2_2_;
    *(Label **)&local_a->target = (Label *)to;
    label_add_user((StmtJump *)CONCAT22(uVar2,local_a));
    jumps_changed = 1;
    local_a = (StmtJump *)pSVar1;
    uVar2 = (undefined2)((ulong)pSVar1 >> 0x10);
  }
  return;
}


/* ---- label_add_user @ 20a7:06ae  [verified] ---- */
/* Links a jump into its target label's user ring (+10/+0xE) and bumps the label refcount (+0x14). */

/* Links a jump into its target label's user ring (+10/+0xE) and bumps the label refcount (+0x14).
    */

void label_add_user(StmtJump *j)

{
  int iVar1;
  StmtJump *pSVar2;
  Label *pLVar3;
  StmtJump *pSVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar5 = (undefined2)((ulong)j >> 0x10);
  pSVar2 = (StmtJump *)j;
  pLVar3 = (Label *)pSVar2->target;
  iVar1 = (int)((ulong)pSVar2->target >> 0x10);
  if (pLVar3 == (Label *)0x0 && iVar1 == 0) {
    *(undefined2 *)((int)&pSVar2->user_next + 2) = uVar5;
    *(StmtJump **)&pSVar2->user_next = pSVar2;
    *(undefined2 *)((int)&pSVar2->user_prev + 2) = uVar5;
    *(StmtJump **)&pSVar2->user_prev = pSVar2;
  }
  else {
    pLVar3->refs = pLVar3->refs + 1;
    uVar6 = *(undefined2 *)&pLVar3->user_next;
    *(undefined2 *)((int)&pSVar2->user_next + 2) = *(undefined2 *)((int)&pLVar3->user_next + 2);
    *(undefined2 *)&pSVar2->user_next = uVar6;
    uVar6 = (undefined2)((ulong)pLVar3->user_next >> 0x10);
    pSVar4 = (StmtJump *)pLVar3->user_next;
    *(undefined2 *)((int)&pSVar4->user_prev + 2) = uVar5;
    *(StmtJump **)&pSVar4->user_prev = pSVar2;
    *(undefined2 *)((int)&pLVar3->user_next + 2) = uVar5;
    *(StmtJump **)&pLVar3->user_next = pSVar2;
    *(int *)((int)&pSVar2->user_prev + 2) = iVar1;
    *(Label **)&pSVar2->user_prev = pLVar3;
  }
  return;
}


/* ---- label_remove_user @ 20a7:0734  [verified] ---- */
/* Unlinks a jump from its label's user ring and decrements the refcount. */

/* Unlinks a jump from its label's user ring and decrements the refcount. */

void label_remove_user(StmtJump *j)

{
  int *piVar1;
  undefined2 uVar2;
  StmtJump *pSVar3;
  StmtJump *pSVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar5 = (undefined2)((ulong)j >> 0x10);
  pSVar3 = (StmtJump *)j;
  piVar1 = &((Label *)pSVar3->target)->refs;
  *piVar1 = *piVar1 + -1;
  uVar2 = *(undefined2 *)&pSVar3->user_next;
  uVar6 = (undefined2)((ulong)pSVar3->user_prev >> 0x10);
  pSVar4 = (StmtJump *)pSVar3->user_prev;
  *(undefined2 *)((int)&pSVar4->user_next + 2) = *(undefined2 *)((int)&pSVar3->user_next + 2);
  *(undefined2 *)&pSVar4->user_next = uVar2;
  uVar2 = *(undefined2 *)&pSVar3->user_prev;
  uVar6 = (undefined2)((ulong)pSVar3->user_next >> 0x10);
  pSVar4 = (StmtJump *)pSVar3->user_next;
  *(undefined2 *)((int)&pSVar4->user_prev + 2) = *(undefined2 *)((int)&pSVar3->user_prev + 2);
  *(undefined2 *)&pSVar4->user_prev = uVar2;
  return;
}


/* ---- cross_jump_label @ 20a7:0774  [inferred] ---- */
/* Tail merging: if a label user's preceding statement equals the one before the label, share it. Returns nonzero on change. */

/* Tail merging: if a label user's preceding statement equals the one before the label, share it.
   Returns nonzero on change. */

int cross_jump_label(Label *label)

{
  StmtJump *pSVar1;
  int iVar2;
  undefined2 uVar3;
  Stmt *a;
  Stmt *b;
  StmtJump *local_16;
  undefined2 uStack_14;
  undefined4 local_6;
  
  a = prev_real_stmt((Stmt *)label);
  if (a != (Stmt *)0x0) {
    local_16 = (StmtJump *)((Label *)label)->user_next;
    uStack_14 = (int)((ulong)((Label *)label)->user_next >> 0x10);
    while ((StmtJump *)label != (StmtJump *)CONCAT22(uStack_14,local_16)) {
      pSVar1 = local_16->user_next;
      b = prev_real_stmt((Stmt *)CONCAT22(uStack_14,local_16));
      uVar3 = (undefined2)((ulong)b >> 0x10);
      if ((b != (Stmt *)0x0) && (iVar2 = stmts_equal(a,b), iVar2 != 0)) {
        local_6 = (Label *)prev_real_stmt(b);
        label_remove_user((StmtJump *)label);
        unlink_stmt(a);
        if (((Label *)local_6 == (Label *)0x0 && (int)((ulong)local_6 >> 0x10) == 0) ||
           (local_6->op != SK_LABEL)) {
          local_6 = new_label();
                    /* WARNING: Load size is inaccurate */
          insert_stmt_after((Stmt *)local_6,
                            (Stmt *)CONCAT22(*(undefined2 *)((int)&((Stmt *)b)->prev + 2),
                                             ((Stmt *)b)->prev));
        }
        ((Label *)label + 1)->op = local_6._2_1_;
        ((Label *)label + 1)->sub = local_6._3_1_;
        ((Label *)label)->refs = (int)(Label *)local_6;
        label_add_user((StmtJump *)label);
        return 1;
      }
      local_16 = (StmtJump *)pSVar1;
      uStack_14 = (int)((ulong)pSVar1 >> 0x10);
    }
  }
  return 0;
}


/* ---- cross_jump_label2 @ 20a7:0867  [inferred] ---- */
/* Second tail-merging variant. */

/* Second tail-merging variant. */

void cross_jump_label2(Stmt *s)

{
  StmtJump *pSVar1;
  undefined2 uVar2;
  int iVar3;
  Stmt *a;
  Stmt *b;
  StmtJump *local_16;
  undefined2 uStack_14;
  undefined4 local_6;
  
  a = prev_real_stmt(s);
  uVar2 = (undefined2)((ulong)a >> 0x10);
  if (a != (Stmt *)0x0) {
    local_16 = (StmtJump *)*(StmtJump **)((Stmt *)s + 1);
    uStack_14 = (int)((ulong)*(StmtJump **)((Stmt *)s + 1) >> 0x10);
    while ((StmtJump *)s != (StmtJump *)CONCAT22(uStack_14,local_16)) {
      pSVar1 = local_16->user_next;
      b = prev_real_stmt((Stmt *)CONCAT22(uStack_14,local_16));
      if ((b != (Stmt *)0x0) && (iVar3 = stmts_equal(a,b), iVar3 != 0)) {
        local_6 = (Label *)prev_real_stmt(a);
        label_remove_user((StmtJump *)CONCAT22(uStack_14,local_16));
        unlink_stmt(b);
        if (((Label *)local_6 == (Label *)0x0 && (int)((ulong)local_6 >> 0x10) == 0) ||
           (local_6->op != SK_LABEL)) {
          local_6 = new_label();
                    /* WARNING: Load size is inaccurate */
          insert_stmt_after((Stmt *)local_6,
                            (Stmt *)CONCAT22(*(undefined2 *)((int)&((Stmt *)a)->prev + 2),
                                             ((Stmt *)a)->prev));
        }
        *(undefined2 *)((int)&local_16->target + 2) = local_6._2_2_;
        *(Label **)&local_16->target = (Label *)local_6;
        label_add_user((StmtJump *)CONCAT22(uStack_14,local_16));
        return;
      }
      local_16 = (StmtJump *)pSVar1;
      uStack_14 = (int)((ulong)pSVar1 >> 0x10);
    }
  }
  return;
}


/* ---- stmts_equal @ 20a7:0955  [verified] ---- */
/* Structural equality of two statement-list items (kinds 0..6). */

/* Structural equality of two statement-list items (kinds 0..6). */

int stmts_equal(Stmt *a,Stmt *b)

{
  int iVar1;
  Stmt *pSVar2;
  Stmt *pSVar3;
  int iVar4;
  Stmt *pSVar6;
  Stmt *pSVar5;
  undefined2 uVar8;
  undefined2 uVar7;
  Stmt *local_a;
  int iStack_8;
  Stmt *local_6;
  int iStack_4;
  
  if ((a->kind != b->kind) || (6 < (uint)(int)(char)a->kind)) {
LAB_20a7_0a93:
    return 0;
  }
                    /* WARNING: Switch is manually overridden */
  pSVar5 = (Stmt *)a;
  uVar7 = (undefined2)((ulong)a >> 0x10);
  pSVar6 = (Stmt *)b;
  uVar8 = (undefined2)((ulong)b >> 0x10);
  switch((undefined4)*(undefined2 *)((char)a->kind * 2 + 0x985)) {
  case 0x21403:
    if (*(int *)((int)&pSVar5[1].next + 2) != *(int *)((int)&pSVar6[1].next + 2)) {
      return 0;
    }
    if (*(int *)&pSVar5[1].next != *(int *)&pSVar6[1].next) {
      return 0;
    }
    iVar4 = trees_equal((Node *)CONCAT22(*(undefined2 *)&pSVar5[2].prev,*(Node **)(pSVar5 + 2)),
                        (Node *)CONCAT22(*(undefined2 *)&pSVar6[2].prev,*(Node **)(pSVar6 + 2)));
    break;
  case 0x21441:
    iVar4._0_1_ = (pSVar5 + 2)->kind;
    iVar4._1_1_ = (pSVar5 + 2)->sub;
    iVar1._0_1_ = (pSVar6 + 2)->kind;
    iVar1._1_1_ = (pSVar6 + 2)->sub;
    if (iVar4 != iVar1) {
      return 0;
    }
    if (*(int *)((int)&pSVar5[2].prev + 2) != *(int *)((int)&pSVar6[2].prev + 2)) {
      return 0;
    }
    if (*(int *)&pSVar5[2].prev != *(int *)&pSVar6[2].prev) {
      return 0;
    }
    pSVar2 = pSVar5[2].next;
    pSVar3 = pSVar6[2].next;
    while( true ) {
      local_a = (Stmt *)pSVar2;
      iStack_8 = (int)((ulong)pSVar2 >> 0x10);
      if (local_a == (Stmt *)0x0 && iStack_8 == 0) break;
      local_6 = (Stmt *)pSVar3;
      iStack_4 = (int)((ulong)pSVar3 >> 0x10);
      if (local_6 == (Stmt *)0x0 && iStack_4 == 0) break;
      if (*(int *)((int)&local_a->prev + 2) != *(int *)((int)&local_6->prev + 2)) {
        return 0;
      }
      if (*(int *)((int)&local_a->next + 2) != *(int *)((int)&local_6->next + 2)) {
        return 0;
      }
      if (*(int *)&local_a->next != *(int *)&local_6->next) {
        return 0;
      }
      pSVar2 = *(Stmt **)pSVar2;
      pSVar3 = *(Stmt **)pSVar3;
    }
  case 0x214e2:
    iVar4 = trees_equal((Node *)CONCAT22(*(undefined2 *)((int)&pSVar5[1].next + 2),
                                         *(Node **)&pSVar5[1].next),
                        (Node *)CONCAT22(*(undefined2 *)((int)&pSVar6[1].next + 2),
                                         *(Node **)&pSVar6[1].next));
    break;
  case 0x21501:
    goto LAB_20a7_0a93;
  }
  return iVar4;
}


/* ---- trees_equal @ 20a7:0a9a  [verified] ---- */
/* Structural equality of two expression trees (op, kind, type flags, leaves). */

/* Structural equality of two expression trees (op, kind, type flags, leaves). */

int trees_equal(Node *a,Node *b)

{
  NodeOp NVar1;
  int iVar2;
  
  if (a == (Node *)0x0) {
    return (uint)(b == (Node *)0x0);
  }
  if ((((b == (Node *)0x0) || (a->op != b->op)) || (((Node *)a)->kind != ((Node *)b)->kind)) ||
     (((Type *)((Node *)a)->type)->flags != ((Type *)((Node *)b)->type)->flags)) {
    return 0;
  }
  NVar1 = a->op;
  if (NVar1 != OP_REGVAR) {
    if ((char)NVar1 < '\x05') {
      if (NVar1 != OP_GLOBAL) {
        if (NVar1 == OP_ICONST) {
          if ((*(int *)((int)&((Node *)a)->left + 2) == *(int *)((int)&((Node *)b)->left + 2)) &&
             (*(int *)&((Node *)a)->left == *(int *)&((Node *)b)->left)) {
            return 1;
          }
          return 0;
        }
        if (NVar1 == OP_FCONST) {
          iVar2 = 0;
          while( true ) {
            if (9 < iVar2) {
              return 1;
            }
            if (*(char *)((int)&((Node *)a)->left + iVar2) !=
                *(char *)((int)&((Node *)b)->left + iVar2)) break;
            iVar2 = iVar2 + 1;
          }
          return 0;
        }
LAB_20a7_0c04:
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
        iVar2 = trees_equal((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)a)->left + 2),
                                             ((Node *)a)->left),
                            (Node *)CONCAT22(*(undefined2 *)((int)&((Node *)b)->left + 2),
                                             ((Node *)b)->left));
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
        if ((iVar2 == 0) ||
           (iVar2 = trees_equal((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)a)->right + 2),
                                                 ((Node *)a)->right),
                                (Node *)CONCAT22(*(undefined2 *)((int)&((Node *)b)->right + 2),
                                                 ((Node *)b)->right)), iVar2 == 0)) {
          return 0;
        }
        return 1;
      }
    }
    else if (NVar1 != OP_AUTO) {
      if (NVar1 == OP_VARARGS) {
        return 1;
      }
      if (NVar1 == OP_BITFIELD) {
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
        if (((*(char *)&((Node *)a)->right == *(char *)&((Node *)b)->right) &&
            (*(char *)((int)&((Node *)a)->right + 1) == *(char *)((int)&((Node *)b)->right + 1))) &&
           (iVar2 = trees_equal((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)a)->left + 2),
                                                 ((Node *)a)->left),
                                (Node *)CONCAT22(*(undefined2 *)((int)&((Node *)b)->left + 2),
                                                 ((Node *)b)->left)), iVar2 != 0)) {
          return 1;
        }
        return 0;
      }
      goto LAB_20a7_0c04;
    }
  }
  if (((*(int *)((int)&((Node *)a)->left + 2) == *(int *)((int)&((Node *)b)->left + 2)) &&
      (*(int *)&((Node *)a)->left == *(int *)&((Node *)b)->left)) &&
     (*(int *)&((Node *)a)->right == *(int *)&((Node *)b)->right)) {
    iVar2 = 1;
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}


/* ---- remove_dead_after_jump @ 20a7:0c4a  [inferred] ---- */
/* Deletes unreachable statements after an unconditional jump, up to the next label. */

/* Deletes unreachable statements after an unconditional jump, up to the next label. */

void remove_dead_after_jump(Stmt *s1,Stmt *s2)

{
  Stmt *pSVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  Stmt *pSVar4;
  Stmt *pSVar5;
  Stmt *pSVar6;
  undefined2 uVar7;
  Stmt *pSVar8;
  Stmt *local_e;
  undefined2 uStack_c;
  
  pSVar8 = prev_real_stmt(s2);
  if ((pSVar8 != (Stmt *)0x0) && (pSVar8->kind == SK_JUMP)) {
    pSVar8 = ((Stmt *)s2)->next;
    while( true ) {
      local_e = (Stmt *)pSVar8;
      uStack_c = (undefined2)((ulong)pSVar8 >> 0x10);
      if (pSVar8 == (Stmt *)0x0) break;
      if (pSVar8->kind == SK_LABEL) {
        return;
      }
      if ((pSVar8->kind == SK_JUMP) || (pSVar8->kind == SK_SWITCH)) break;
      pSVar8 = local_e->next;
    }
    if (pSVar8 != (Stmt *)0x0) {
      if (s1 == pSVar8) {
        while( true ) {
          pSVar8 = next_real_stmt(s2);
          if ((s2->kind == SK_IF_FALSE) || (s2->kind == SK_IF_TRUE)) {
            pSVar1 = (Stmt *)((Stmt *)s2)[1].next + 2;
            *(int *)pSVar1 = *(int *)pSVar1 + -1;
          }
          unlink_stmt(s2);
          if (s1 == s2) break;
          s2 = pSVar8;
        }
      }
      else {
        pSVar4 = (Stmt *)((Stmt *)s1)->next;
        uVar2 = (undefined2)((ulong)((Stmt *)s1)->next >> 0x10);
        pSVar5 = (Stmt *)local_e->next;
        uVar3 = (undefined2)((ulong)local_e->next >> 0x10);
        uVar7 = (undefined2)((ulong)((Stmt *)s2)->prev >> 0x10);
        pSVar6 = (Stmt *)((Stmt *)s2)->prev;
        *(undefined2 *)((int)&pSVar6->next + 2) = uVar3;
        *(Stmt **)&pSVar6->next = pSVar5;
        *(undefined2 *)((int)&pSVar5->prev + 2) = uVar7;
        *(Stmt **)&pSVar5->prev = pSVar6;
        *(undefined2 *)((int)&local_e->next + 2) = uVar2;
        *(Stmt **)&local_e->next = pSVar4;
        *(undefined2 *)((int)&pSVar4->prev + 2) = uStack_c;
        *(Stmt **)&pSVar4->prev = local_e;
        *(undefined2 *)((int)&((Stmt *)s1)->next + 2) = s2._2_2_;
        *(Stmt **)&((Stmt *)s1)->next = (Stmt *)s2;
        *(undefined2 *)((int)&((Stmt *)s2)->prev + 2) = s1._2_2_;
        *(Stmt **)&((Stmt *)s2)->prev = (Stmt *)s1;
        unlink_stmt(s1);
        unlink_stmt(s2);
      }
    }
  }
  return;
}


/* ---- shortcut_jump_to_jump @ 20a7:0db7  [inferred] ---- */
/* Jump to a jump: retarget to the final label. */

/* Jump to a jump: retarget to the final label. */

void shortcut_jump_to_jump(StmtCond *c,StmtJump *j)

{
  int *piVar1;
  undefined2 uVar2;
  int iVar3;
  StmtKind SVar4;
  StmtCond *pSVar5;
  undefined2 uVar6;
  Stmt *pSVar7;
  
  pSVar7 = next_real_stmt((Stmt *)j);
  iVar3 = (int)((ulong)pSVar7 >> 0x10);
  if (((pSVar7 != (Stmt *)0x0) &&
      (uVar6 = (undefined2)((ulong)c >> 0x10), pSVar5 = (StmtCond *)c,
      *(int *)((int)&pSVar5->target + 2) == iVar3)) && (*(Stmt **)&pSVar5->target == (Stmt *)pSVar7)
     ) {
    pSVar7 = (Stmt *)pSVar7 + 2;
    *(int *)pSVar7 = *(int *)pSVar7 + -1;
    uVar2 = *(undefined2 *)&((StmtJump *)j)->target;
    *(undefined2 *)((int)&pSVar5->target + 2) = *(undefined2 *)((int)&((StmtJump *)j)->target + 2);
    *(undefined2 *)&pSVar5->target = uVar2;
    piVar1 = &((Label *)pSVar5->target)->refs;
    *piVar1 = *piVar1 + 1;
    if (c->kind == SK_IF_TRUE) {
      SVar4 = SK_IF_FALSE;
    }
    else {
      SVar4 = SK_IF_TRUE;
    }
    c->kind = SVar4;
    unlink_stmt((Stmt *)j);
  }
  return;
}


/* ---- retarget_jump @ 20a7:0e30  [verified] ---- */
/* Moves one jump to another label (unlink, relink). */

/* Moves one jump to another label (unlink, relink). */

void retarget_jump(StmtJump *j,StmtJump *via)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  label_remove_user(j);
  uVar2 = (undefined2)((ulong)via >> 0x10);
  uVar1 = *(undefined2 *)&((StmtJump *)via)->target;
  *(undefined2 *)((int)&((StmtJump *)j)->target + 2) =
       *(undefined2 *)((int)&((StmtJump *)via)->target + 2);
  *(undefined2 *)&((StmtJump *)j)->target = uVar1;
  label_add_user(j);
  jumps_changed = 1;
  return;
}


/* ---- retarget_jump_nolink @ 20a7:0e63  [verified] ---- */
/* Changes a jump's target and refcounts without the user ring. */

/* Changes a jump's target and refcounts without the user ring. */

void retarget_jump_nolink(StmtCond *c,StmtJump *j)

{
  int *piVar1;
  undefined2 uVar2;
  StmtCond *pSVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  uVar4 = (undefined2)((ulong)c >> 0x10);
  pSVar3 = (StmtCond *)c;
  piVar1 = &((Label *)pSVar3->target)->refs;
  *piVar1 = *piVar1 + -1;
  uVar5 = (undefined2)((ulong)j >> 0x10);
  uVar2 = *(undefined2 *)&((StmtJump *)j)->target;
  *(undefined2 *)((int)&pSVar3->target + 2) = *(undefined2 *)((int)&((StmtJump *)j)->target + 2);
  *(undefined2 *)&pSVar3->target = uVar2;
  if (*(int *)&pSVar3->target != 0 || *(int *)((int)&pSVar3->target + 2) != 0) {
    piVar1 = &((Label *)pSVar3->target)->refs;
    *piVar1 = *piVar1 + 1;
  }
  jumps_changed = 1;
  return;
}


/* ---- unlink_stmt @ 20a7:0ea3  [verified] ---- */
/* Removes a statement from the list (fixes head/tail; labels lose their user link). */

/* Removes a statement from the list (fixes head/tail; labels lose their user link). */

void __stdcall16far unlink_stmt(Stmt *s)

{
  undefined2 uVar1;
  Stmt *pSVar2;
  Stmt *pSVar3;
  Stmt *pSVar4;
  undefined2 uVar5;
  
  if (s == stmt_head) {
    stmt_head = ((Stmt *)s)->next;
  }
  if (s == stmt_tail) {
    stmt_tail = ((Stmt *)s)->prev;
  }
  if (s->kind == SK_JUMP) {
    label_remove_user((StmtJump *)s);
  }
  if (*(int *)&((Stmt *)s)->prev != 0 || *(int *)((int)&((Stmt *)s)->prev + 2) != 0) {
    uVar1 = *(undefined2 *)&((Stmt *)s)->next;
    uVar5 = (undefined2)((ulong)((Stmt *)s)->prev >> 0x10);
    pSVar4 = (Stmt *)((Stmt *)s)->prev;
    *(undefined2 *)((int)&pSVar4->next + 2) = *(undefined2 *)((int)&((Stmt *)s)->next + 2);
    *(undefined2 *)&pSVar4->next = uVar1;
  }
  pSVar2 = stmt_head;
  pSVar3 = stmt_tail;
  if (*(int *)&((Stmt *)s)->next != 0 || *(int *)((int)&((Stmt *)s)->next + 2) != 0) {
    uVar1 = *(undefined2 *)&((Stmt *)s)->prev;
    uVar5 = (undefined2)((ulong)((Stmt *)s)->next >> 0x10);
    pSVar4 = (Stmt *)((Stmt *)s)->next;
    *(undefined2 *)((int)&pSVar4->prev + 2) = *(undefined2 *)((int)&((Stmt *)s)->prev + 2);
    *(undefined2 *)&pSVar4->prev = uVar1;
    pSVar2 = stmt_head;
    pSVar3 = stmt_tail;
  }
  stmt_tail._2_2_ = (undefined2)((ulong)pSVar3 >> 0x10);
  stmt_tail._0_2_ = (Stmt *)pSVar3;
  stmt_head._2_2_ = (undefined2)((ulong)pSVar2 >> 0x10);
  stmt_head._0_2_ = (Stmt *)pSVar2;
  jumps_changed = 1;
  return;
}


/* ---- insert_stmt_after @ 20a7:0f44  [verified] ---- */
/* Inserts stmt after 'after' (null = at head). */

/* Inserts stmt after 'after' (null = at head). */

void insert_stmt_after(Stmt *s,Stmt *after)

{
  Stmt *pSVar1;
  undefined2 uVar2;
  
  if (after == (Stmt *)0x0) {
    uVar2 = (undefined2)((ulong)stmt_head >> 0x10);
    pSVar1 = (Stmt *)stmt_head;
    *(undefined2 *)((int)&pSVar1->prev + 2) = s._2_2_;
    *(Stmt **)&pSVar1->prev = (Stmt *)s;
    *(undefined2 *)((int)&((Stmt *)s)->next + 2) = stmt_head._2_2_;
    *(Stmt **)&((Stmt *)s)->next = pSVar1;
    stmt_head = s;
  }
  else {
    uVar2 = (undefined2)((ulong)((Stmt *)after)->next >> 0x10);
    pSVar1 = (Stmt *)((Stmt *)after)->next;
    *(undefined2 *)((int)&pSVar1->prev + 2) = s._2_2_;
    *(Stmt **)&pSVar1->prev = (Stmt *)s;
    uVar2 = *(undefined2 *)&((Stmt *)after)->next;
    *(undefined2 *)((int)&((Stmt *)s)->next + 2) = *(undefined2 *)((int)&((Stmt *)after)->next + 2);
    *(undefined2 *)&((Stmt *)s)->next = uVar2;
    *(undefined2 *)((int)&((Stmt *)after)->next + 2) = s._2_2_;
    *(Stmt **)&((Stmt *)after)->next = (Stmt *)s;
  }
  *(undefined2 *)((int)&((Stmt *)s)->prev + 2) = after._2_2_;
  *(Stmt **)&((Stmt *)s)->prev = (Stmt *)after;
  jumps_changed = 1;
  return;
}


/* ---- next_real_stmt @ 20a7:0fd2  [verified] ---- */
/* Next item, skipping kinds 8..11 (markers). */

/* WARNING: Switch with 1 destination removed at 0x00021a69 */
/* Next item, skipping kinds 8..11 (markers). */

Stmt * next_real_stmt(Stmt *s)

{
  do {
    s = ((Stmt *)s)->next;
    if ((Stmt *)s == (Stmt *)0x0 && (int)((ulong)s >> 0x10) == 0) {
      return s;
    }
  } while ((int)(char)s->kind - 8U < 4);
  return s;
}


/* ---- prev_real_stmt @ 20a7:1010  [verified] ---- */
/* Previous item, skipping kinds 8..11 (markers). */

/* WARNING: Switch with 1 destination removed at 0x00021aa7 */
/* Previous item, skipping kinds 8..11 (markers). */

Stmt * prev_real_stmt(Stmt *s)

{
  do {
    s = ((Stmt *)s)->prev;
    if ((Stmt *)s == (Stmt *)0x0 && (int)((ulong)s >> 0x10) == 0) {
      return s;
    }
  } while ((int)(char)s->kind - 8U < 4);
  return s;
}

