/* fold.c - module in code segment 2d9f of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- fold_expression @ 2d9f:000f  [inferred] ---- */
/* Top-level: distributes/reassociates (2d9f_0048) then folds constants. */

/* Top-level: distributes/reassociates (2d9f_0048) then folds constants. */

Node * __stdcall16far fold_expression(Node *n)

{
  undefined2 unaff_SS;
  
  if (n->op != OP_NULL) {
    reassociate_tree((char *)CONCAT22(unaff_SS,&n),(char *)CONCAT22(unaff_SS,&n),n,3);
    n = fold_tree(n);
  }
  return n;
}


/* ---- reassociate_tree @ 2d9f:0048  [inferred] ---- */

void reassociate_tree(char *a1,char *a2,Node *n,int a3)

{
  int iVar1;
  Node *pNVar2;
  int iVar3;
  undefined2 uVar4;
  Node *pNVar5;
  void *pvVar6;
  Node *pNVar7;
  
  do {
    iVar3 = (int)((ulong)n >> 0x10);
    pNVar2 = (Node *)n;
    pNVar7 = pNVar2->left;
    iVar1 = (int)(char)n->op;
    uVar4 = (undefined2)((ulong)a2 >> 0x10);
    if (iVar1 == 0x19) {
override_jmp_2d9f_007a_case_23:
      if (((*(int *)((char *)a1 + 2) != iVar3) || (*(Node **)a1 != pNVar2)) &&
         (((a3 & 1U) != 0 && (('\0' < (char)pNVar7->op && ((char)pNVar7->op < '\n')))))) {
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
        pNVar5 = make_node(n->op,(Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),
                                                  pNVar2->type),pNVar7,
                           (Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->right + 2),pNVar2->right))
        ;
        pvVar6 = arena_alloc(0x10);
        *(int *)((char *)a2 + 2) = (int)((ulong)pvVar6 >> 0x10);
        *(void **)a2 = (void *)pvVar6;
        F_SCOPY_(*(void **)a2,pNVar7);
        uVar4 = (undefined2)((ulong)*(undefined4 *)a1 >> 0x10);
        iVar1 = (int)*(undefined4 *)a1;
        pNVar7 = make_node('8',(Type *)CONCAT22(*(undefined2 *)(iVar1 + 4),
                                                (Type *)*(undefined2 *)(iVar1 + 2)),pNVar5,
                           (Node *)CONCAT22(*(undefined2 *)((char *)a1 + 2),*(Node **)a1));
        *(int *)((char *)a1 + 2) = (int)((ulong)pNVar7 >> 0x10);
        *(Node **)a1 = (Node *)pNVar7;
override_jmp_2d9f_007a_case_0:
        return;
      }
      goto override_jmp_2d9f_007a_case_5;
    }
    if (iVar1 < 0x1a) {
      if (iVar1 - 1U < 0x18) {
                    /* WARNING: Switch is manually overridden */
        switch((undefined4)*(undefined2 *)((iVar1 - 1U) * 2 + 0x7f)) {
        case 0x2dacb:
          goto override_jmp_2d9f_007a_case_23;
        case 0x2dd01:
          return;
        }
      }
      goto override_jmp_2d9f_007a_case_5;
    }
    if (0xb < iVar1 - 0x2dU) goto override_jmp_2d9f_007a_case_5;
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((iVar1 - 0x2dU) * 2 + 0xc3)) {
    case 0x2db80:
      if ((((*(int *)((char *)a1 + 2) != iVar3) || (*(Node **)a1 != pNVar2)) && ((a3 & 2U) != 0)) &&
         (('\0' < (char)pNVar7->op && ((char)pNVar7->op < '\n')))) {
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
        pNVar5 = make_node((uchar)*(undefined2 *)((char *)s_Do_while_3420_49a9 + 3 + (char)n->op),
                           (Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),pNVar2->type),
                           pNVar7,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->right + 2),
                                                   pNVar2->right));
        pvVar6 = arena_alloc(0x10);
        *(int *)((char *)a2 + 2) = (int)((ulong)pvVar6 >> 0x10);
        *(void **)a2 = (void *)pvVar6;
        F_SCOPY_(*(void **)a2,pNVar7);
        uVar4 = (undefined2)((ulong)*(undefined4 *)a1 >> 0x10);
        iVar1 = (int)*(undefined4 *)a1;
        pNVar7 = make_node('7',(Type *)CONCAT22(*(undefined2 *)(iVar1 + 4),
                                                (Type *)*(undefined2 *)(iVar1 + 2)),
                           (Node *)CONCAT22(*(undefined2 *)((char *)a1 + 2),*(Node **)a1),pNVar5);
        *(int *)((char *)a1 + 2) = (int)((ulong)pNVar7 >> 0x10);
        *(Node **)a1 = (Node *)pNVar7;
        return;
      }
    case 0x2dcb2:
override_jmp_2d9f_007a_case_5:
      if (*(int *)&pNVar2->right != 0 || *(int *)((int)&pNVar2->right + 2) != 0) {
                    /* WARNING: Load size is inaccurate */
        reassociate_tree(a1,(char *)CONCAT22(iVar3,&pNVar2->right),
                         (Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->right + 2),pNVar2->right),a3
                        );
      }
      if (*(int *)&pNVar2->left == 0 && *(int *)((int)&pNVar2->left + 2) == 0) {
        return;
      }
      a2 = (char *)CONCAT22(iVar3,&pNVar2->left);
      n = pNVar2->left;
      break;
    case 0x2dc41:
                    /* WARNING: Load size is inaccurate */
      reassociate_tree(a1,(char *)CONCAT22(iVar3,&pNVar2->left),
                       (Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->left + 2),pNVar2->left),a3);
      return;
    case 0x2dc64:
      if ((a3 & 2U) != 0) {
                    /* WARNING: Load size is inaccurate */
        reassociate_tree(a1,(char *)CONCAT22(iVar3,&pNVar2->right),
                         (Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->right + 2),pNVar2->right),2)
        ;
      }
      a1 = (char *)CONCAT22(iVar3,&pNVar2->left);
      a2 = (char *)CONCAT22(iVar3,&pNVar2->left);
      n = pNVar2->left;
      a3 = 3;
      break;
    case 0x2dd01:
      goto override_jmp_2d9f_007a_case_0;
    }
  } while( true );
}


/* ---- fold_tree @ 2d9f:0318  [verified] ---- */
/* Recursive constant folding over a Node tree (long and long double arithmetic, shift/div by power of two). Stack guard -> fatal 6. */

/* Recursive constant folding over a Node tree (long and long double arithmetic, shift/div by power
   of two). Stack guard -> fatal 6. */

Node * __stdcall16far fold_tree(Node *n)

{
  int *piVar1;
  Node **ppNVar2;
  Node *pNVar3;
  Node *pNVar4;
  uint uVar5;
  int iVar6;
  undefined2 uVar7;
  Node *pNVar8;
  undefined2 uVar9;
  Node *pNVar10;
  Type *to;
  Type *pTStack_16;
  undefined2 uStack_14;
  undefined4 local_12;
  undefined4 local_e;
  
  if ((undefined1 *)((int)register0x00000010 + -0x18) < (undefined1 *)0x78fc) {
    fatal(6);
  }
  if (n == (Node *)0x0) {
    return (Node *)0x0;
  }
  if (n->op == OP_NULL) {
    return n;
  }
  if (n->op == OP_35) {
    return n;
  }
  if ((line_mode != 0) && (n->op == OP_GLOBAL)) {
    pNVar10 = make_int_const((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0);
    return pNVar10;
  }
  if (('\0' < (char)n->op) && ((char)n->op < '\n')) {
    return n;
  }
                    /* WARNING: Load size is inaccurate */
  pNVar10 = fold_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                       ((Node *)n)->left));
  uVar7 = (undefined2)((ulong)pNVar10 >> 0x10);
  pNVar8 = (Node *)pNVar10;
  *(undefined2 *)((int)&((Node *)n)->left + 2) = uVar7;
  *(Node **)&((Node *)n)->left = pNVar8;
  if (n->op == OP_BITFIELD) {
    return n;
  }
                    /* WARNING: Load size is inaccurate */
  local_e = fold_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                       ((Node *)n)->right));
  uVar9 = (undefined2)((ulong)local_e >> 0x10);
  pNVar4 = (Node *)local_e;
  *(undefined2 *)((int)&((Node *)n)->right + 2) = uVar9;
  *(Node **)&((Node *)n)->right = pNVar4;
  uVar5 = (int)(char)n->op - 0xd;
  if (0x2d < uVar5) goto override_jmp_2d9f_03e3_case_5;
                    /* WARNING: Switch is manually overridden */
  local_12 = pNVar10;
  switch((undefined4)*(undefined2 *)(uVar5 * 2 + 1000)) {
  case 0x2de34:
    if (pNVar10->op == n->op) {
      n = fold_rebalance_binary(n,pNVar10,local_e);
    }
    else if (local_e->op == n->op) {
      n = fold_rebalance_binary(n,local_e,pNVar10);
    }
    else if (pNVar10->op == OP_ICONST) {
      *(undefined2 *)((int)&((Node *)n)->left + 2) = uVar9;
      *(Node **)&((Node *)n)->left = pNVar4;
      *(undefined2 *)((int)&((Node *)n)->right + 2) = uVar7;
      *(Node **)&((Node *)n)->right = pNVar8;
    }
    uVar9 = (undefined2)((ulong)n >> 0x10);
    pNVar10 = ((Node *)n)->right;
    pNVar8 = (Node *)pNVar10;
    uVar7 = (undefined2)((ulong)pNVar10 >> 0x10);
    pNVar3 = ((Node *)n)->left;
    if (pNVar10->op == OP_ICONST) {
      iVar6 = *(int *)((int)&pNVar8->left + 2);
      if ((iVar6 < 0) || ((iVar6 < 1 && (*(int *)&pNVar8->left == 0)))) {
        if ((*(int *)&pNVar8->left == 0 && *(int *)((int)&pNVar8->left + 2) == 0) &&
           (pNVar3->op != OP_ICONST)) {
          n->op = OP_COMMA;
          return n;
        }
      }
      else {
        iVar6 = log2_exact(CONCAT22(*(undefined2 *)((int)&pNVar8->left + 2),
                                    *(undefined2 *)&pNVar8->left));
        if (iVar6 == 0) {
          return pNVar3;
        }
        if (0 < iVar6) {
          *(int *)((int)&pNVar8->left + 2) = iVar6 >> 0xf;
          *(int *)&pNVar8->left = iVar6;
          pNVar8->kind = TK_UCHAR;
          n->op = OP_SHL;
        }
      }
    }
    break;
  case 0x2df47:
    if (((local_e->op == OP_ICONST) && (iVar6 = *(int *)((int)&pNVar4->left + 2), -1 < iVar6)) &&
       ((0 < iVar6 || (*(int *)&pNVar4->left != 0)))) {
      iVar6 = log2_exact(CONCAT22(*(undefined2 *)((int)&pNVar4->left + 2),
                                  *(undefined2 *)&pNVar4->left));
      if (iVar6 == 0) {
        return pNVar10;
      }
      if ((0 < iVar6) && ((*(byte *)((char)((Node *)n)->kind + 0x2fb1) & 0x20) != 0)) {
        *(int *)((int)&pNVar4->left + 2) = iVar6 >> 0xf;
        *(int *)&pNVar4->left = iVar6;
        pNVar4->kind = TK_UCHAR;
        n->op = OP_SHR;
      }
    }
    break;
  case 0x2dfba:
    if (((local_e->op == OP_ICONST) && (iVar6 = *(int *)((int)&pNVar4->left + 2), -1 < iVar6)) &&
       ((0 < iVar6 || (*(int *)&pNVar4->left != 0)))) {
      iVar6 = log2_exact(CONCAT22(*(undefined2 *)((int)&pNVar4->left + 2),
                                  *(undefined2 *)&pNVar4->left));
      if (iVar6 == 0) {
        *(undefined2 *)((int)&pNVar4->left + 2) = 0;
        *(undefined2 *)&pNVar4->left = 0;
        return local_e;
      }
      if ((0 < iVar6) && ((*(byte *)((char)((Node *)n)->kind + 0x2fb1) & 0x20) != 0)) {
        ppNVar2 = &pNVar4->left;
        iVar6 = *(int *)ppNVar2;
        *(int *)ppNVar2 = *(int *)ppNVar2 + -1;
        piVar1 = (int *)((int)&pNVar4->left + 2);
        *piVar1 = *piVar1 - (uint)(iVar6 == 0);
        n->op = OP_AND;
      }
    }
    break;
  case 0x2e03b:
    optimize_far_pointers(pNVar10);
    if (pNVar10->op != OP_ADDR) {
      return n;
    }
                    /* WARNING: Load size is inaccurate */
    iVar6 = is_simple_operand((Node *)CONCAT22(*(undefined2 *)((int)&pNVar8->left + 2),pNVar8->left)
                             );
    if (iVar6 == 0) {
      return n;
    }
    pNVar10 = pNVar8->left;
    pNVar8 = (Node *)pNVar10;
    uVar9 = (undefined2)((ulong)pNVar10 >> 0x10);
    uVar7 = *(undefined2 *)&((Node *)n)->type;
    *(undefined2 *)((int)&pNVar8->type + 2) = *(undefined2 *)((int)&((Node *)n)->type + 2);
    *(undefined2 *)&pNVar8->type = uVar7;
    pNVar8->kind = ((Node *)n)->kind;
    return pNVar10;
  case 0x2e09a:
    if (pNVar10->op == OP_DEREF) {
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
      pNVar10 = convert_expr((Node *)CONCAT22(*(undefined2 *)((int)&pNVar8->left + 2),pNVar8->left),
                             (Type *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->type + 2),
                                              ((Node *)n)->type),1,0,0);
      return pNVar10;
    }
    return n;
  case 0x2e0c9:
    if ((local_e->op == OP_ICONST) &&
       (*(int *)&pNVar4->left == 0 && *(int *)((int)&pNVar4->left + 2) == 0)) {
      pNVar10 = convert_expr(pNVar10,((Node *)n)->type,1,0,0);
      return pNVar10;
    }
    if ((pNVar10->op == OP_ADDR) && (local_e->op == OP_ICONST)) {
      if ((pNVar8->left->op == OP_GLOBAL) || (pNVar8->left->op == OP_AUTO)) {
        ppNVar2 = &((Node *)pNVar8->left)->right;
        *(int *)ppNVar2 = *(int *)ppNVar2 + *(int *)&pNVar4->left;
        return pNVar10;
      }
      break;
    }
    if ((pNVar10->op == OP_ICONST) || (pNVar10->op == OP_ADDR)) {
      local_12 = local_e;
      local_e = pNVar10;
    }
    *(undefined2 *)((int)&((Node *)n)->right + 2) = local_e._2_2_;
    *(Node **)&((Node *)n)->right = (Node *)local_e;
    *(undefined2 *)((int)&((Node *)n)->left + 2) = local_12._2_2_;
    *(Node **)&((Node *)n)->left = (Node *)local_12;
  case 0x2e19b:
    if (local_12->op == n->op) {
LAB_2d9f_08a9:
      pNVar10 = fold_rebalance_binary(n,local_12,local_e);
      return pNVar10;
    }
    if (local_e->op == n->op) {
      pNVar10 = fold_rebalance_binary(n,local_e,local_12);
      return pNVar10;
    }
    break;
  case 0x2e1d3:
    if ((local_e->op == OP_ICONST) &&
       (*(int *)&pNVar4->left == 0 && *(int *)((int)&pNVar4->left + 2) == 0)) {
      pNVar8->kind = ((Node *)n)->kind;
      uVar9 = *(undefined2 *)&((Node *)n)->type;
      *(undefined2 *)((int)&pNVar8->type + 2) = *(undefined2 *)((int)&((Node *)n)->type + 2);
      *(undefined2 *)&pNVar8->type = uVar9;
      return pNVar10;
    }
    break;
  case 0x2e212:
    if (local_e->op != OP_ICONST) break;
    if (*(int *)&pNVar4->left == 0 && *(int *)((int)&pNVar4->left + 2) == 0) {
      return pNVar10;
    }
    if ((pNVar10->op == OP_ADDR) &&
       ((pNVar8->left->op == OP_GLOBAL || (pNVar8->left->op == OP_AUTO)))) {
      ppNVar2 = &((Node *)pNVar8->left)->right;
      *(int *)ppNVar2 = *(int *)ppNVar2 - *(int *)&pNVar4->left;
      return pNVar10;
    }
    iVar6 = *(int *)&pNVar4->left;
    *(int *)((int)&pNVar4->left + 2) = -(uint)(iVar6 != 0) - *(int *)((int)&pNVar4->left + 2);
    *(int *)&pNVar4->left = -iVar6;
    n->op = OP_ADD;
    if (pNVar10->op != OP_ADD) break;
    goto LAB_2d9f_08a9;
  case 0x2e2b1:
    if (pNVar10->op != OP_ICONST) {
      return n;
    }
    if (*(int *)&pNVar8->left == 0 && *(int *)((int)&pNVar8->left + 2) == 0) {
                    /* WARNING: Load size is inaccurate */
      return (Node *)CONCAT22(*(undefined2 *)((int)&pNVar4->right + 2),pNVar4->right);
    }
                    /* WARNING: Load size is inaccurate */
    return (Node *)CONCAT22(*(undefined2 *)((int)&pNVar4->left + 2),pNVar4->left);
  case 0x2e2e9:
    if ((pNVar8->kind == TK_PTR_FAR_B) && ((((Type *)pNVar8->type)->flags & 0xf) == 5)) {
      to = basic_type(6,0);
      pNVar10 = convert_expr(pNVar10,to,1,0,0);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)pNVar10 >> 0x10);
      *(Node **)&((Node *)n)->left = (Node *)pNVar10;
      pNVar10 = convert_expr(local_e,to,1,0,0);
      uStack_14 = (undefined2)((ulong)to >> 0x10);
      pTStack_16 = (Type *)to;
      *(undefined2 *)((int)&((Node *)n)->right + 2) = (int)((ulong)pNVar10 >> 0x10);
      *(Node **)&((Node *)n)->right = (Node *)pNVar10;
      *(undefined2 *)((int)&((Node *)n)->type + 2) = uStack_14;
      *(Type **)&((Node *)n)->type = pTStack_16;
      ((Node *)n)->kind = TK_UINT;
    }
    break;
  case 0x2e377:
    if ((local_e->op == OP_ICONST) &&
       (*(int *)&pNVar4->left == 0 && *(int *)((int)&pNVar4->left + 2) == 0)) {
      uVar7 = uVar9;
      iVar6 = narrow_expression(pNVar10);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = uVar7;
      *(int *)&((Node *)n)->left = iVar6;
      pNVar4->kind = *(TypeKind *)(iVar6 + 1);
    }
    else if ((pNVar10->op == OP_ICONST) &&
            (*(int *)&pNVar8->left == 0 && *(int *)((int)&pNVar8->left + 2) == 0)) {
      iVar6 = narrow_expression(local_e);
      *(undefined2 *)((int)&((Node *)n)->right + 2) = uVar9;
      *(int *)&((Node *)n)->right = iVar6;
      pNVar8->kind = *(TypeKind *)(iVar6 + 1);
    }
  }
override_jmp_2d9f_03e3_case_5:
  pNVar10 = fold_float_binary(n);
  return pNVar10;
}


/* ---- fold_float_binary @ 2d9f:0a15  [inferred] ---- */
/* Constant-folds a binary op on floating constants with the __ld_* routines. */

/* Constant-folds a binary op on floating constants with the __ld_* routines. */

Node * __stdcall16far fold_float_binary(Node *n)

{
  undefined2 uVar1;
  Node *pNVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  void *pvVar6;
  Node *pNVar7;
  Node *pNVar8;
  Node *pNVar9;
  undefined2 uVar10;
  Node *pNVar11;
  void *a1;
  long lVar12;
  undefined2 uStack_10;
  void *local_a;
  uint local_8;
  void *local_6;
  uint local_4;
  
  uVar10 = (undefined2)((ulong)n >> 0x10);
  pNVar7 = (Node *)n;
  pNVar11 = pNVar7->left;
  pNVar8 = (Node *)pNVar11;
  uStack_10 = (undefined2)((ulong)pNVar11 >> 0x10);
  pNVar2 = pNVar7->right;
  pNVar9 = (Node *)pNVar2;
  iVar3 = (int)((ulong)pNVar2 >> 0x10);
  if ((pNVar11->op == OP_FCONST) &&
     ((pNVar9 == (Node *)0x0 && iVar3 == 0 || (pNVar2->op == OP_FCONST)))) {
    uVar5 = (int)(char)n->op - 0xd;
    if (uVar5 < 0x1c) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)(uVar5 * 2 + 0xa71)) {
      case 0x2e499:
        uVar4 = __ld_cmp(&pNVar9->left,iVar3,&pNVar8->left,uStack_10);
        uVar5 = (int)(char)n->op - 0x22;
        if (uVar5 < 6) {
                    /* WARNING: Switch is manually overridden */
          switch((undefined4)*(undefined2 *)(uVar5 * 2 + 0xae1)) {
          case 0x2e4dd:
            uVar4 = (uint)(uVar4 == 0);
            break;
          case 0x2e4ec:
            uVar4 = (uint)(uVar4 != 0);
            break;
          case 0x2e4fb:
            uVar4 = (uint)(0 < (int)uVar4);
            break;
          case 0x2e50a:
            uVar4 = (uint)((int)uVar4 < 0);
            break;
          case 0x2e519:
            uVar4 = (uint)(-1 < (int)uVar4);
            break;
          case 0x2e528:
            uVar4 = (uint)((int)uVar4 < 1);
          }
        }
        pNVar11 = make_int_const((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),(long)(int)uVar4)
        ;
        return pNVar11;
      case 0x2e550:
        __ld_add(&pNVar9->left,iVar3,&pNVar8->left,uStack_10);
        return pNVar11;
      case 0x2e56e:
        __ld_sub(&pNVar9->left,iVar3,&pNVar8->left,uStack_10);
        return pNVar11;
      case 0x2e58c:
        __ld_mul(&pNVar9->left,iVar3,&pNVar8->left,uStack_10);
        return pNVar11;
      case 0x2e5aa:
        __ld_div(&pNVar9->left,iVar3,&pNVar8->left,uStack_10);
        return pNVar11;
      case 0x2e5c8:
        pNVar2 = pNVar8 + 1;
        uVar5._0_1_ = pNVar2->op;
        uVar5._1_1_ = pNVar2->kind;
        pNVar2->op = (char)(uVar5 ^ 0x8000);
        pNVar2->kind = (char)((uVar5 ^ 0x8000) >> 8);
        return pNVar11;
      }
    }
LAB_2d9f_10ec:
    return n;
  }
  if (pNVar11->op != OP_ICONST) {
    return n;
  }
  if ((pNVar9 != (Node *)0x0 || iVar3 != 0) && (pNVar2->op != OP_ICONST)) {
    return n;
  }
  local_8 = *(uint *)((int)&pNVar8->left + 2);
                    /* WARNING: Load size is inaccurate */
  local_a = pNVar8->left;
  a1 = (void *)CONCAT22(local_8,local_a);
  if (pNVar9 != (Node *)0x0 || iVar3 != 0) {
    local_4 = *(uint *)((int)&pNVar9->left + 2);
                    /* WARNING: Load size is inaccurate */
    local_6 = pNVar9->left;
  }
  uVar5 = (int)(char)n->op - 0xd;
  if (0x2d < uVar5) {
    return n;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar5 * 2 + 0xc49)) {
  case 0x2e695:
    a1 = (void *)CONCAT22(local_8 + local_4 + (uint)CARRY2((uint)local_a,(uint)local_6),
                          (void *)((int)local_a + (int)local_6));
    break;
  case 0x2e6a4:
    pvVar6 = (void *)F_LXMUL_();
    a1 = (void *)CONCAT22(local_8,pvVar6);
    break;
  case 0x2e6be:
    if (local_6 != (void *)0x0 || local_4 != 0) {
      if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x20) == 0) {
        a1 = (void *)F_LDIV_(0x2000,local_a,local_8,local_6);
      }
      else {
        a1 = (void *)__ldivmod_entry(0x2000,local_a,local_8,local_6);
      }
      break;
    }
    goto LAB_2d9f_0d23;
  case 0x2e70b:
    if (local_6 != (void *)0x0 || local_4 != 0) {
      if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x20) == 0) {
        a1 = (void *)F_LMOD_(0x2000,local_a,local_8,local_6);
      }
      else {
        a1 = (void *)__uldiv32(0x2000,local_a,local_8,local_6);
      }
      break;
    }
LAB_2d9f_0d23:
    error(0x3e);
    break;
  case 0x2e766:
    pvVar6 = (void *)F_LXLSH_();
    a1 = (void *)CONCAT22(local_8,pvVar6);
    break;
  case 0x2e77d:
    if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x20) == 0) {
      pvVar6 = (void *)F_LXRSH_();
      a1 = (void *)CONCAT22(local_8,pvVar6);
    }
    else {
      pvVar6 = (void *)F_LXURSH_();
      a1 = (void *)CONCAT22(local_8,pvVar6);
    }
    break;
  case 0x2e7bc:
    a1 = (void *)CONCAT22(local_8 & local_4,(void *)((uint)local_a & (uint)local_6));
    break;
  case 0x2e7d1:
    a1 = (void *)CONCAT22(local_8 | local_4,(void *)((uint)local_a | (uint)local_6));
    break;
  case 0x2e7e6:
    a1 = (void *)CONCAT22(local_8 ^ local_4,(void *)((uint)local_a ^ (uint)local_6));
    break;
  case 0x2e7fb:
    a1 = (void *)(ulong)(local_a == (void *)0x0);
    break;
  case 0x2e80d:
    a1 = (void *)CONCAT22(-(uint)(local_a != (void *)0x0) - local_8,(void *)-(int)local_a);
    break;
  case 0x2e823:
    a1 = (void *)CONCAT22(~local_8,(void *)~(uint)local_a);
    break;
  case 0x2e836:
    if ((local_8 == local_4) && (local_a == local_6)) {
      uVar5 = 1;
    }
    else {
      uVar5 = 0;
    }
    a1 = (void *)(ulong)uVar5;
    break;
  case 0x2e857:
    if ((local_8 == local_4) && (local_a == local_6)) {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
    a1 = (void *)(ulong)uVar5;
    break;
  case 0x2e878:
    if ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x20) == 0) {
      if (((int)local_4 < (int)local_8) || (((int)local_4 <= (int)local_8 && (local_6 <= local_a))))
      {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    else {
      if ((local_4 < local_8) || ((local_4 <= local_8 && (local_6 <= local_a)))) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    break;
  case 0x2e8cf:
    if ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x20) == 0) {
      if (((int)local_8 < (int)local_4) || (((int)local_8 <= (int)local_4 && (local_a <= local_6))))
      {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    else {
      if ((local_8 < local_4) || ((local_8 <= local_4 && (local_a <= local_6)))) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    break;
  case 0x2e926:
    if ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x20) == 0) {
      if (((int)local_4 < (int)local_8) || ((local_8 == local_4 && (local_6 < local_a)))) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    else {
      if ((local_4 < local_8) || ((local_8 == local_4 && (local_6 < local_a)))) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    break;
  case 0x2e97d:
    if ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x20) == 0) {
      if (((int)local_8 < (int)local_4) || ((local_8 == local_4 && (local_a < local_6)))) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    else {
      if ((local_8 < local_4) || ((local_8 == local_4 && (local_a < local_6)))) {
        uVar5 = 0;
      }
      else {
        uVar5 = 1;
      }
      a1 = (void *)(ulong)uVar5;
    }
    break;
  case 0x2e9d4:
    if ((local_a == (void *)0x0) || (local_6 == (void *)0x0)) {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
    a1 = (void *)(ulong)uVar5;
    break;
  case 0x2e9f1:
    if ((local_a == (void *)0x0) && (local_6 == (void *)0x0)) {
      uVar5 = 0;
    }
    else {
      uVar5 = 1;
    }
    a1 = (void *)(ulong)uVar5;
    break;
  case 0x2ea0e:
    if (pNVar7->kind == TK_KIND7_SIZE2) {
      a1 = (void *)(long)((int)local_a - (int)local_6);
      break;
    }
    if ((((Type *)pNVar7->type)->flags & 6) == 0) {
      a1 = (void *)CONCAT22(-(uint)(local_a < local_6),(void *)((int)local_a - (int)local_6));
      break;
    }
    local_a = (void *)(local_8 * 0x1000 + (int)local_a);
    local_8 = 0;
    local_6 = (void *)(local_4 * 0x1000 + (int)local_6);
    local_4 = 0;
  case 0x2ea59:
    a1 = (void *)CONCAT22((local_8 - local_4) - (uint)(local_a < local_6),
                          (void *)((int)local_a - (int)local_6));
    break;
  case 0x2ea8e:
    goto LAB_2d9f_10ec;
  }
  pNVar8->kind = pNVar7->kind;
  uVar1 = *(undefined2 *)&pNVar7->type;
  *(undefined2 *)((int)&pNVar8->type + 2) = *(undefined2 *)((int)&pNVar7->type + 2);
  *(undefined2 *)&pNVar8->type = uVar1;
  lVar12 = truncate_to_kind(a1,(int)(char)pNVar8->kind);
  *(undefined2 *)((int)&pNVar8->left + 2) = (int)((ulong)lVar12 >> 0x10);
  *(int *)&pNVar8->left = (int)lVar12;
  return pNVar11;
}


/* ---- fold_rebalance_binary @ 2d9f:10f3  [inferred] ---- */

Node * fold_rebalance_binary(Node *n1,Node *n2,Node *n3)

{
  NodeOp NVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  Node *pNVar6;
  Node *pNVar7;
  Node *pNVar8;
  Node *pNVar9;
  undefined2 uVar10;
  Node *pNVar11;
  
  uVar10 = (undefined2)((ulong)n1 >> 0x10);
  pNVar7 = (Node *)n1;
  NVar1 = n1->op;
  *(undefined2 *)((int)&pNVar7->left + 2) = n2._2_2_;
  *(Node **)&pNVar7->left = (Node *)n2;
  *(undefined2 *)((int)&pNVar7->right + 2) = n3._2_2_;
  *(Node **)&pNVar7->right = (Node *)n3;
  pNVar11 = ((Node *)n2)->right;
  pNVar8 = (Node *)pNVar11;
  uVar2 = (undefined2)((ulong)pNVar11 >> 0x10);
  if ((pNVar11->op == OP_ICONST) || (pNVar11->op == OP_ADDR)) {
    if (n3->op == OP_ICONST) {
      ((Node *)n2)->kind = pNVar7->kind;
      uVar3 = *(undefined2 *)&pNVar7->type;
      *(undefined2 *)((int)&((Node *)n2)->type + 2) = *(undefined2 *)((int)&pNVar7->type + 2);
      *(undefined2 *)&((Node *)n2)->type = uVar3;
      if ((*(byte *)((char)((Node *)n3)->kind + 0x2fb1) & 0x14) == 0) {
        pNVar7->kind = pNVar8->kind;
        uVar3 = *(undefined2 *)&pNVar8->type;
        *(undefined2 *)((int)&pNVar7->type + 2) = *(undefined2 *)((int)&pNVar8->type + 2);
        *(undefined2 *)&pNVar7->type = uVar3;
      }
      *(undefined2 *)((int)&pNVar7->left + 2) = uVar2;
      *(Node **)&pNVar7->left = pNVar8;
      pNVar11 = fold_tree(n1);
      *(undefined2 *)((int)&((Node *)n2)->right + 2) = (int)((ulong)pNVar11 >> 0x10);
      *(Node **)&((Node *)n2)->right = (Node *)pNVar11;
      n1 = n2;
    }
    else if (n3->op == OP_ADDR) {
      if (pNVar11->op == OP_ICONST) {
        *(undefined2 *)((int)&pNVar7->right + 2) = uVar2;
        *(Node **)&pNVar7->right = pNVar8;
        *(undefined2 *)((int)&pNVar7->left + 2) = n3._2_2_;
        *(Node **)&pNVar7->left = (Node *)n3;
        pNVar11 = fold_tree(n1);
        *(undefined2 *)((int)&((Node *)n2)->right + 2) = (int)((ulong)pNVar11 >> 0x10);
        *(Node **)&((Node *)n2)->right = (Node *)pNVar11;
        ((Node *)n2)->kind = pNVar7->kind;
        uVar2 = *(undefined2 *)&pNVar7->type;
        *(undefined2 *)((int)&((Node *)n2)->type + 2) = *(undefined2 *)((int)&pNVar7->type + 2);
        *(undefined2 *)&((Node *)n2)->type = uVar2;
        n1 = n2;
      }
    }
    else {
      if (n3->op == NVar1) {
        pNVar9 = (Node *)((Node *)n3)->left;
        uVar3 = (undefined2)((ulong)((Node *)n3)->left >> 0x10);
        pNVar6 = ((Node *)n3)->right;
        uVar5 = (undefined2)((ulong)pNVar6 >> 0x10);
        if ((pNVar6->op == OP_ICONST) || (pNVar6->op == OP_ADDR)) {
          if (pNVar6->op == OP_ICONST) {
            if (((*(byte *)((char)((Node *)n2)->kind + 0x2fb1) & 0x14) == 0) ||
               ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x14) != 0)) {
              ((Node *)n2)->kind = pNVar9->kind;
              uVar5 = *(undefined2 *)&pNVar9->type;
              *(undefined2 *)((int)&((Node *)n2)->type + 2) =
                   *(undefined2 *)((int)&pNVar9->type + 2);
              *(undefined2 *)&((Node *)n2)->type = uVar5;
            }
            *(undefined2 *)((int)&((Node *)n3)->left + 2) = uVar2;
            *(Node **)&((Node *)n3)->left = pNVar8;
          }
          else {
            if (pNVar11->op != OP_ICONST) {
              return n1;
            }
            *(undefined2 *)((int)&((Node *)n3)->left + 2) = uVar5;
            *(Node **)&((Node *)n3)->left = (Node *)pNVar6;
            *(undefined2 *)((int)&((Node *)n3)->right + 2) = uVar2;
            *(Node **)&((Node *)n3)->right = pNVar8;
          }
          pNVar11 = fold_tree(n3);
          *(undefined2 *)((int)&pNVar7->right + 2) = (int)((ulong)pNVar11 >> 0x10);
          *(Node **)&pNVar7->right = (Node *)pNVar11;
          *(undefined2 *)((int)&((Node *)n2)->right + 2) = uVar3;
          *(Node **)&((Node *)n2)->right = pNVar9;
          return n1;
        }
        if ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x14) == 0) {
          if ((*(byte *)((char)((Node *)n2)->kind + 0x2fb1) & 0x14) != 0) {
            ((Node *)n3)->kind = ((Node *)n2)->kind;
            uVar4 = *(undefined2 *)&((Node *)n2)->type;
            *(undefined2 *)((int)&((Node *)n3)->type + 2) =
                 *(undefined2 *)((int)&((Node *)n2)->type + 2);
            *(undefined2 *)&((Node *)n3)->type = uVar4;
          }
        }
        else {
          ((Node *)n2)->kind = pNVar9->kind;
          uVar4 = *(undefined2 *)&pNVar9->type;
          *(undefined2 *)((int)&((Node *)n2)->type + 2) = *(undefined2 *)((int)&pNVar9->type + 2);
          *(undefined2 *)&((Node *)n2)->type = uVar4;
        }
        *(undefined2 *)((int)&((Node *)n3)->left + 2) = n2._2_2_;
        *(Node **)&((Node *)n3)->left = (Node *)n2;
        *(undefined2 *)((int)&((Node *)n2)->right + 2) = uVar3;
        *(Node **)&((Node *)n2)->right = pNVar9;
        *(undefined2 *)((int)&((Node *)n3)->right + 2) = uVar5;
        *(Node **)&((Node *)n3)->right = (Node *)pNVar6;
        *(undefined2 *)((int)&pNVar7->left + 2) = n3._2_2_;
        *(Node **)&pNVar7->left = (Node *)n3;
      }
      else {
        if (((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x14) != 0) ||
           ((*(byte *)((char)((Node *)n3)->kind + 0x2fb1) & 0x14) != 0)) {
          ((Node *)n2)->kind = ((Node *)n3)->kind;
          uVar3 = *(undefined2 *)&((Node *)n3)->type;
          *(undefined2 *)((int)&((Node *)n2)->type + 2) =
               *(undefined2 *)((int)&((Node *)n3)->type + 2);
          *(undefined2 *)&((Node *)n2)->type = uVar3;
        }
        *(undefined2 *)((int)&((Node *)n2)->right + 2) = n3._2_2_;
        *(Node **)&((Node *)n2)->right = (Node *)n3;
      }
      *(undefined2 *)((int)&pNVar7->right + 2) = uVar2;
      *(Node **)&pNVar7->right = pNVar8;
    }
  }
  else if ((n3->op == NVar1) && ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x15) != 0)) {
    pNVar11 = ((Node *)n3)->left;
    pNVar8 = (Node *)((Node *)n3)->right;
    uVar2 = (undefined2)((ulong)((Node *)n3)->right >> 0x10);
    if (((*(byte *)((char)((Node *)n2)->kind + 0x2fb1) & 0x14) != 0) ||
       ((*(byte *)((char)pNVar8->kind + 0x2fb1) & 0x14) != 0)) {
      ((Node *)n3)->kind = ((Node *)n2)->kind;
      uVar3 = *(undefined2 *)&((Node *)n2)->type;
      *(undefined2 *)((int)&((Node *)n3)->type + 2) = *(undefined2 *)((int)&((Node *)n2)->type + 2);
      *(undefined2 *)&((Node *)n3)->type = uVar3;
    }
    *(undefined2 *)((int)&pNVar7->right + 2) = uVar2;
    *(Node **)&pNVar7->right = pNVar8;
    *(undefined2 *)((int)&pNVar7->left + 2) = n3._2_2_;
    *(Node **)&pNVar7->left = (Node *)n3;
    *(undefined2 *)((int)&((Node *)n3)->right + 2) = (int)((ulong)pNVar11 >> 0x10);
    *(Node **)&((Node *)n3)->right = (Node *)pNVar11;
    *(undefined2 *)((int)&((Node *)n3)->left + 2) = n2._2_2_;
    *(Node **)&((Node *)n3)->left = (Node *)n2;
  }
  return n1;
}


/* ---- log2_exact @ 2d9f:1516  [verified] ---- */
/* Shift count if value is a power of two, else -1. Verified. */

/* Shift count if value is a power of two, else -1. Verified. */

int __stdcall16far log2_exact(ulong value)

{
  int iVar1;
  
  if (value != 0) {
    iVar1 = 0;
    while( true ) {
      if ((value & 1) != 0) break;
      value = CONCAT22(value._2_2_ >> 1,
                       (int)(CONCAT12((value & 0x10000) != 0,(undefined2)value) >> 1));
      iVar1 = iVar1 + 1;
    }
    if ((int)(CONCAT12((value & 0x10000) != 0,(undefined2)value) >> 1) == 0 && value._2_2_ >> 1 == 0
       ) {
      return iVar1;
    }
  }
  return -1;
}

