/* check.c - module in code segment 2fbe of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- check_operand_allowed @ 2fbe:0004  [verified] ---- */
/* Rejects operand kinds not allowed for an op class (table 3420:4A83). */

/* Rejects operand kinds not allowed for an op class (table 3420:4A83). */

int check_operand_allowed(Node *a1,uchar a2)

{
  int iVar1;
  
  iVar1 = (int)(char)((Node *)a1)->kind;
  if (((iVar1 < 7) || (*(char *)(iVar1 + 0x4a83) == '\0')) ||
     ((a2 & *(byte *)(iVar1 + 0x4a83)) != 0)) {
    iVar1 = 0;
  }
  else {
    error(*(int *)((iVar1 + -7) * 2 + 0x4a98));
    iVar1 = 1;
  }
  return iVar1;
}


/* ---- expr_identifier @ 2fbe:0049  [inferred] ---- */
/* Name inferred from: E72 Undefined symbol, E73 Improper use of a typedef symbol */

/* Name inferred from: E72 Undefined symbol, E73 Improper use of a typedef symbol */

Node * __stdcall16far expr_identifier(char *name)

{
  Type *type;
  undefined2 uVar1;
  uint uVar2;
  Symbol *pSVar3;
  Node *pNVar4;
  Node *pNStack_e;
  Symbol *local_6;
  undefined2 uStack_4;
  
  pSVar3 = lookup_symbol(name);
  local_6 = (Symbol *)pSVar3;
  uStack_4 = (undefined2)((ulong)pSVar3 >> 0x10);
  if (pSVar3 == (Symbol *)0x0) {
    if (line_mode != 0) {
      pNVar4 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                               CONCAT12((char)type_int._2_2_,(Type *)type_int)),0);
      return pNVar4;
    }
    error(0x48,(char *)name,(char)((ulong)name >> 0x10));
    if ((char *)cur_func_name == (char *)0x0 && cur_func_name._2_2_ == 0) goto LAB_2fbe_01b1;
    pSVar3 = new_symbol(name,5,(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0);
    local_6 = (Symbol *)pSVar3;
    uStack_4 = (undefined2)((ulong)pSVar3 >> 0x10);
    local_6->flags = 0x23;
  }
  type = local_6->type;
  uVar2 = (int)(char)local_6->sclass - 1;
  if (0xc < uVar2) {
override_jmp_2fbe_00e7_case_6:
    error(0x49);
LAB_2fbe_01b1:
    pNVar4 = new_null_node();
    return pNVar4;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0xec)) {
  case 0x2fce6:
    pNStack_e = make_sym_leaf('\x04',type,(Symbol *)CONCAT22(uStack_4,local_6));
    uVar1 = (undefined2)((ulong)pNStack_e >> 0x10);
    *(int *)&((Node *)pNStack_e)->right = local_6->offset;
    note_si_di_use(*(int *)&((Node *)pNStack_e)->right);
    break;
  case 0x2fd1a:
    if (*(int *)&local_6->type == 0 && *(int *)((int)&local_6->type + 2) == 0) {
      fatal(2);
    }
  case 0x2fd32:
    pNStack_e = make_global_ref(type,(char *)CONCAT22(uStack_4,local_6));
    break;
  case 0x2fd4b:
    pNStack_e = make_sym_leaf('\a',type,(Symbol *)CONCAT22(uStack_4,local_6));
    break;
  case 0x2fd67:
    pNStack_e = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                CONCAT12((char)type_int._2_2_,(Type *)type_int)),
                               (long)local_6->offset);
    break;
  case 0x2fd86:
    goto override_jmp_2fbe_00e7_case_6;
  }
  pNVar4 = decay_array(pNStack_e);
  return pNVar4;
}


/* ---- decay_array @ 2fbe:01c9  [verified] ---- */
/* Array-valued expression -> pointer to first element (marks the symbol as address-taken). */

/* Array-valued expression -> pointer to first element (marks the symbol as address-taken). */

Node * __stdcall16far decay_array(Node *n)

{
  byte *pbVar1;
  Type *pTVar2;
  Node *pNVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  if (pNVar3->kind == TK_ARRAY) {
    pbVar1 = (byte *)((int)&((Node *)pNVar3->left)->left + 3);
    *pbVar1 = *pbVar1 | 8;
    pTVar2 = pNVar3->type;
                    /* WARNING: Load size is inaccurate */
    n = make_array_address((Type *)CONCAT22(*(undefined2 *)((int)&((Type *)pTVar2)->base + 2),
                                            pTVar2->base),n);
  }
  uVar4 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  if (pNVar3->kind == TK_KIND_11) {
                    /* WARNING: Load size is inaccurate */
    n = make_array_address((Type *)CONCAT22(*(undefined2 *)((int)&pNVar3->type + 2),pNVar3->type),n)
    ;
  }
  return n;
}


/* ---- make_array_address @ 2fbe:0225  [verified] ---- */
/* OP_ADDR node with a pointer-to-element type. */

/* OP_ADDR node with a pointer-to-element type. */

Node * make_array_address(Type *elem,Node *n)

{
  uchar op;
  uchar a1;
  Type *type;
  Node *pNVar1;
  
  a1 = '\0';
  if ((n->op == OP_GLOBAL) &&
     (pNVar1 = ((Node *)n)->left, *(char *)((int)&((Node *)pNVar1)[1].type + 2) == '\x05')) {
    a1 = '\x05';
  }
  op = ',';
  type = make_pointer_type_temp(elem,a1);
  pNVar1 = make_node(op,type,n,(Node *)0x0);
  return pNVar1;
}


/* ---- compound_assign_needs_rewrite @ 2fbe:0267  [inferred] ---- */
/* 1 if lhs op= rhs must be rewritten as lhs = lhs op rhs (long/float types for some ops). */

/* 1 if lhs op= rhs must be rewritten as lhs = lhs op rhs (long/float types for some ops). */

int compound_assign_needs_rewrite(int a1,Node *n)

{
  Node *pNVar1;
  undefined2 uVar2;
  
  if (((a1 != 0x1a) && (a1 != 0x1c)) && (a1 != 0x1b)) {
    uVar2 = (undefined2)((ulong)n >> 0x10);
    pNVar1 = (Node *)n;
    if ((pNVar1->kind == TK_LONG) || (pNVar1->kind == TK_ULONG)) {
      if ((a1 != 0x18) && (a1 != 0x19)) {
        return 1;
      }
    }
    else {
      if (pNVar1->kind == TK_FLOAT) {
        return 1;
      }
      if (pNVar1->kind == TK_DOUBLE) {
        return 1;
      }
      if (pNVar1->kind == TK_LDOUBLE) {
        return 1;
      }
    }
    if ((n->op != OP_BITFIELD) && (n->op != OP_REGVAR)) {
      return 0;
    }
  }
  return 1;
}


/* ---- build_expr @ 2fbe:02cd  [verified] ---- */
/* Semantic checks + node construction for unary/binary operators (op property table 3420:4A3C). Errors: Lvalue required, Cannot modify a const object, Invalid indirection, pointer arithmetic errors. Was misnamed check_modifiable_lvalue. */

/* Semantic checks + node construction for unary/binary operators (op property table 3420:4A3C).
   Errors: Lvalue required, Cannot modify a const object, Invalid indirection, pointer arithmetic
   errors. Was misnamed check_modifiable_lvalue. */

Node * __stdcall16far build_expr(int op,Node *left,Node *right)

{
  byte *pbVar1;
  TypeKind TVar2;
  int iVar3;
  uint uVar4;
  Node *pNVar5;
  Type *pTVar6;
  Node *pNVar7;
  Node *pNVar8;
  uint uVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  undefined2 uVar13;
  Node *pNVar14;
  Type *pTVar15;
  Node *pNVar16;
  Type *pTVar17;
  uchar uVar18;
  undefined1 uVar19;
  undefined1 uVar20;
  Node *local_12;
  Type *pTStack_e;
  int local_4;
  
  uVar10 = (undefined2)((ulong)left >> 0x10);
  pNVar5 = (Node *)left;
  if (pNVar5->kind == TK_NONE) {
    pNVar14 = (Node *)func_0x000202f2();
    return pNVar14;
  }
  if ((right != (Node *)0x0) && (((Node *)right)->kind == TK_NONE)) {
    return right;
  }
  if (right == (Node *)0x0) {
    right = left;
  }
  if ((op < 0xd) || (0x33 < op)) {
    uVar9 = 0;
  }
  else {
    uVar9 = *(uint *)((op + -0xd) * 2 + 0x4a3c);
  }
  if ((uVar9 & 0x8000) != 0) {
    iVar3 = is_lvalue(left);
    if (iVar3 == 0) {
      error(0x4a);
    }
    else {
      if (((((Type *)pNVar5->type)->flags & 0x40) == 0) &&
         ((pNVar5->kind != TK_STRUCT ||
          (uVar11 = *(undefined2 *)((int)&pNVar5->type + 2),
          iVar3 = struct_has_const_member
                            (CONCAT13((char)((uint)uVar11 >> 8),
                                      CONCAT12((char)uVar11,*(undefined2 *)&pNVar5->type)),'@'),
          iVar3 == 0)))) goto LAB_2fbe_038e;
      error(0x3f);
    }
    goto LAB_2fbe_0b86;
  }
LAB_2fbe_038e:
  pNVar7 = (Node *)right;
  uVar11 = (undefined2)((ulong)right >> 0x10);
  if (((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) != 0) ||
     ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) != 0)) {
    uVar9 = uVar9 & 0xffef;
  }
  iVar3 = check_operand_allowed(left,(uchar)uVar9);
  if ((iVar3 != 0) || (iVar3 = check_operand_allowed(right,(uchar)uVar9), iVar3 != 0))
  goto LAB_2fbe_0b86;
  uVar18 = (uchar)op;
  if ((0x17 < op) && ((op < 0x22 && (iVar3 = compound_assign_needs_rewrite(op,left), iVar3 != 0))))
  {
    pNVar14 = rewrite_compound_assign(op,left,right);
    return pNVar14;
  }
  iVar3 = 0x6b;
  local_4 = 0xa4;
  if (0x26 < op - 0xdU) goto override_jmp_2fbe_0423_case_2;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((op - 0xdU) * 2 + 0x428)) {
  case 0x30056:
    if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 8) == 0) {
      error(0x4e);
    }
    else {
      pTVar17 = pNVar5->type;
      pTVar15 = pTVar17->base;
      uVar11 = (undefined2)((ulong)pTVar15 >> 0x10);
      pTVar6 = (Type *)pTVar15;
      if (pTVar6->kind != TK_KIND_F) {
        if (pTVar6->kind == TK_ARRAY) {
          pNVar14 = make_node('+',pTVar15,left,(Node *)0x0);
          uVar18 = ',';
                    /* WARNING: Load size is inaccurate */
          pTVar17 = make_pointer_type_temp
                              ((Type *)CONCAT22(*(undefined2 *)((int)&pTVar6->base + 2),
                                                pTVar15->base),((Type *)pTVar17)->flags);
          left = make_node(uVar18,pTVar17,pNVar14,(Node *)0x0);
        }
        else if (pTVar6->kind != TK_KIND_11) {
          if ((left->op == OP_ADDR) &&
             (uVar12 = *(undefined2 *)((int)&pNVar5->left + 2),
             iVar3 = is_simple_operand((Node *)CONCAT13((char)((uint)uVar12 >> 8),
                                                        CONCAT12((char)uVar12,
                                                                 *(undefined2 *)&pNVar5->left))),
             iVar3 != 0)) {
            left = pNVar5->left;
            uVar10 = (undefined2)((ulong)left >> 0x10);
            pNVar5 = (Node *)left;
            *(undefined2 *)((int)&pNVar5->type + 2) = uVar11;
            *(Type **)&pNVar5->type = pTVar6;
            pNVar5->kind = pTVar6->kind;
          }
          else {
            left = make_node(uVar18,pTVar15,left,(Node *)0x0);
          }
        }
        goto LAB_2fbe_0edc;
      }
      error(0x40);
    }
    break;
  case 0x30179:
    if (left->op == OP_ADDR) {
      pTVar17 = pNVar5->type;
      uVar11 = (undefined2)((ulong)pNVar5->left >> 0x10);
      pNVar7 = (Node *)pNVar5->left;
      if ((*(int *)((int)&((Type *)pTVar17)->base + 2) == *(int *)((int)&pNVar7->type + 2)) &&
         (*(int *)&pTVar17->base == *(int *)&pNVar7->type)) {
        warning(0xa3);
      }
      else {
        uVar12 = (undefined2)((ulong)pNVar5->left >> 0x10);
        pNVar7 = (Node *)pNVar5->left;
        uVar11 = *(undefined2 *)((int)&pNVar7->type + 2);
        pTVar17 = make_pointer_type_temp
                            ((Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                              CONCAT12((char)uVar11,*(undefined2 *)&pNVar7->type)),
                             ((Type *)pNVar5->type)->flags);
        *(undefined2 *)((int)&pNVar5->type + 2) = (int)((ulong)pTVar17 >> 0x10);
        *(Type **)&pNVar5->type = (Type *)pTVar17;
      }
      goto LAB_2fbe_0edc;
    }
    iVar3 = is_register_object(left);
    if (((iVar3 == 0) && (left->op != OP_BITFIELD)) && (iVar3 = is_lvalue(left), iVar3 != 0)) {
      if (left->op == OP_DEREF) {
        left = pNVar5->left;
        pNVar7 = (Node *)left;
        uVar12 = (undefined2)((ulong)left >> 0x10);
        uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
        pTVar17 = make_pointer_type_temp
                            ((Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                              CONCAT12((char)uVar11,*(undefined2 *)&pNVar5->type)),
                             ((Type *)pNVar7->type)->flags);
        uVar10 = (undefined2)((ulong)pTVar17 >> 0x10);
        *(undefined2 *)((int)&pNVar7->type + 2) = uVar10;
        *(Type **)&pNVar7->type = (Type *)pTVar17;
        pNVar7->kind = ((Type *)pTVar17)->kind;
      }
      else {
        if (left->op != OP_COND) {
          if ((left->op == OP_GLOBAL) || (left->op == OP_AUTO)) {
            pbVar1 = (byte *)((int)&((Node *)pNVar5->left)->left + 3);
            *pbVar1 = *pbVar1 | 8;
          }
          uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
          pNVar14 = make_array_address((Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                                        CONCAT12((char)uVar11,
                                                                 *(undefined2 *)&pNVar5->type)),left
                                      );
          return pNVar14;
        }
        uVar13 = (undefined2)((ulong)pNVar5->right >> 0x10);
        pNVar8 = (Node *)pNVar5->right;
                    /* WARNING: Load size is inaccurate */
        pNVar14 = build_expr(0x2c,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar8->left + 2),
                                                   pNVar8->left),(Node *)0x0);
        uVar12 = (undefined2)((ulong)pNVar14 >> 0x10);
        pNVar7 = (Node *)pNVar14;
        *(undefined2 *)((int)&pNVar8->left + 2) = uVar12;
        *(Node **)&pNVar8->left = pNVar7;
                    /* WARNING: Load size is inaccurate */
        pNVar14 = build_expr(0x2c,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar8->right + 2),
                                                   pNVar8->right),(Node *)0x0);
        *(undefined2 *)((int)&pNVar8->right + 2) = (int)((ulong)pNVar14 >> 0x10);
        *(Node **)&pNVar8->right = (Node *)pNVar14;
        TVar2 = pNVar7->kind;
        pNVar8->kind = TVar2;
        pNVar5->kind = TVar2;
        uVar11 = *(undefined2 *)((int)&pNVar7->type + 2);
        uVar12 = *(undefined2 *)&pNVar7->type;
        *(undefined2 *)((int)&pNVar8->type + 2) = uVar11;
        *(undefined2 *)&pNVar8->type = uVar12;
        *(undefined2 *)((int)&pNVar5->type + 2) = uVar11;
        *(undefined2 *)&pNVar5->type = uVar12;
      }
      goto LAB_2fbe_0edc;
    }
    error(0x59);
    break;
  case 0x3032b:
    pNVar14 = check_assignment_in_condition(left);
    left = make_node('*',type_int,pNVar14,(Node *)0x0);
    goto LAB_2fbe_0edc;
  case 0x30357:
    pNVar14 = promote_argument(left);
    goto LAB_2fbe_0797;
  case 0x30368:
    pNVar14 = promote_operand(left);
LAB_2fbe_0797:
    uVar10 = (undefined2)((ulong)pNVar14 >> 0x10);
                    /* WARNING: Load size is inaccurate */
    left = make_node(uVar18,(Type *)CONCAT22(*(undefined2 *)((int)&((Node *)pNVar14)->type + 2),
                                             ((Node *)pNVar14)->type),pNVar14,(Node *)0x0);
    goto LAB_2fbe_0edc;
  case 0x30395:
    if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) == 0) {
      if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 2) != 0) {
        pNVar14 = rewrite_float_postincdec(op,left);
        return pNVar14;
      }
      pNVar14 = make_int_const(type_int,1);
      local_12 = (Node *)pNVar14;
      uVar11 = (undefined2)((ulong)pNVar14 >> 0x10);
    }
    else {
      pNVar14 = pointer_scale(left);
      local_12 = (Node *)pNVar14;
      uVar11 = (undefined2)((ulong)pNVar14 >> 0x10);
    }
                    /* WARNING: Load size is inaccurate */
    left = make_node(uVar18,(Type *)CONCAT22(*(undefined2 *)((int)&pNVar5->type + 2),pNVar5->type),
                     left,(Node *)CONCAT22(uVar11,local_12));
    goto LAB_2fbe_0edc;
  case 0x30413:
    if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) == 0) {
      if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) != 0) {
        pNVar14 = scale_index(left,right);
        uVar10 = *(undefined2 *)((int)&pNVar7->type + 2);
        left = make_add_node((Type *)CONCAT13((char)((uint)uVar10 >> 8),
                                              CONCAT12((char)uVar10,*(undefined2 *)&pNVar7->type)),
                             right,pNVar14);
        goto LAB_2fbe_0edc;
      }
      goto override_jmp_2fbe_0423_case_2;
    }
    pTVar17 = pNVar5->type;
    if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) == 0) {
      pNVar14 = scale_index(right,left);
      left = make_add_node(pTVar17,left,pNVar14);
      goto LAB_2fbe_0edc;
    }
LAB_2fbe_08fc:
    error(0x5a);
    break;
  case 0x304ba:
    if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) != 0) {
      if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) == 0) {
        pNVar14 = scale_index(right,left);
                    /* WARNING: Load size is inaccurate */
        pNVar14 = make_node(uVar18,(Type *)CONCAT22(*(undefined2 *)((int)&pNVar5->type + 2),
                                                    pNVar5->type),left,pNVar14);
        return pNVar14;
      }
      goto LAB_2fbe_08fc;
    }
    if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) == 0) goto override_jmp_2fbe_0423_case_2;
    error(0x5b);
    break;
  case 0x3053d:
    if ((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) == 0) {
      if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) == 0) goto override_jmp_2fbe_0423_case_2;
    }
    else {
      if ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) == 0) {
        pNVar14 = scale_index(right,left);
                    /* WARNING: Load size is inaccurate */
        left = make_node(uVar18,(Type *)CONCAT22(*(undefined2 *)((int)&pNVar5->type + 2),
                                                 pNVar5->type),left,pNVar14);
        goto LAB_2fbe_0edc;
      }
      if (op != 0x19) {
        uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
        right = convert_expr(right,(Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                                    CONCAT12((char)uVar11,
                                                             *(undefined2 *)&pNVar5->type)),0,0,0);
        uVar10 = (undefined2)((ulong)right >> 0x10);
        pNVar14 = pointer_scale(left);
        if (((Node *)right)->kind == TK_PTR_FAR_B) {
          iVar3 = 8;
        }
        else {
          iVar3 = 5;
        }
        pTVar17 = basic_type(iVar3,0);
        if ((((Type *)pTVar17)->kind == TK_LONG) &&
           (pTVar15 = ((Node *)right)->type, (((Type *)pTVar15)->flags & 0xf) == 5)) {
          pTVar15 = basic_type(6,0);
          left = convert_expr(left,pTVar15,1,0,0);
          right = convert_expr(right,pTVar15,1,0,0);
        }
        pNVar16 = make_node(':',pTVar17,left,right);
        uVar10 = (undefined2)((ulong)pNVar16 >> 0x10);
                    /* WARNING: Load size is inaccurate */
        left = make_node('\x10',(Type *)CONCAT22(*(undefined2 *)((int)&((Node *)pNVar16)->type + 2),
                                                 ((Node *)pNVar16)->type),pNVar16,pNVar14);
        goto LAB_2fbe_0edc;
      }
    }
    error(0x5c);
    break;
  case 0x306c7:
    if (left->op != OP_ICONST) {
      left = check_assignment_in_condition(left);
    }
    if (right->op != OP_COLON) {
      error(0x3b);
    }
                    /* WARNING: Load size is inaccurate */
    left = make_node('0',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar7->type + 2),pNVar7->type),left
                     ,right);
    goto LAB_2fbe_0edc;
  case 0x30719:
    iVar3 = 0x6a;
    local_4 = 0xa5;
    if ((pNVar5->kind != TK_STRUCT) && (pNVar7->kind != TK_STRUCT))
    goto override_jmp_2fbe_0423_case_2;
    uVar12 = *(undefined2 *)((int)&pNVar5->type + 2);
    uVar13 = *(undefined2 *)((int)&pNVar7->type + 2);
    iVar3 = types_compatible((Type *)CONCAT13((char)((uint)uVar12 >> 8),
                                              CONCAT12((char)uVar12,*(undefined2 *)&pNVar5->type)),
                             (Type *)CONCAT13((char)((uint)uVar13 >> 8),
                                              CONCAT12((char)uVar13,*(undefined2 *)&pNVar7->type)),1
                            );
    if (iVar3 != 0) {
                    /* WARNING: Load size is inaccurate */
      left = make_node('\x17',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar5->type + 2),pNVar5->type)
                       ,left,right);
      goto LAB_2fbe_0edc;
    }
    error(0x4c);
    break;
  case 0x30794:
    iVar3 = 0x6c;
    local_4 = 0xa6;
    if (((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) == 0) &&
       ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) == 0)) {
      right = fold_tree(right);
      left = fold_tree(left);
      if (right->op == OP_ICONST) {
        if (left->op != OP_ICONST) {
          check_constant_comparison(right,(int)(char)((Node *)left)->kind);
        }
      }
      else {
        check_constant_comparison(left,(int)(char)((Node *)right)->kind);
      }
    }
    else if (((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) != 0) &&
            ((*(byte *)((char)pNVar7->kind + 0x2fb1) & 0x14) != 0)) {
      if ((pNVar7->kind == TK_PTR_FAR_B) && (pNVar5->kind != TK_PTR_FAR_B)) {
        uVar10 = *(undefined2 *)((int)&pNVar7->type + 2);
        left = check_pointer_compare
                         (left,(Type *)CONCAT13((char)((uint)uVar10 >> 8),
                                                CONCAT12((char)uVar10,*(undefined2 *)&pNVar7->type))
                         );
      }
      else {
        uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
        right = check_pointer_compare
                          (right,(Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                                  CONCAT12((char)uVar11,*(undefined2 *)&pNVar5->type
                                                          )));
      }
    }
  case 0x308c4:
override_jmp_2fbe_0423_case_2:
    if ((uVar9 & 0x2000) == 0) {
      if ((uVar9 & 0x4000) != 0) {
        right = promote_operand(right);
        left = promote_operand(left);
      }
    }
    else {
      right = promote_argument(right);
      left = promote_argument(left);
    }
    uVar4 = uVar9 & 3;
    uVar19 = (undefined1)((ulong)right >> 0x10);
    uVar20 = (undefined1)((ulong)right >> 0x18);
    if (uVar4 == 3) {
      pTVar17 = basic_type(2,0);
      right = convert_expr((Node *)CONCAT13(uVar20,CONCAT12(uVar19,(Node *)right)),pTVar17,1,0,0);
    }
    else {
      pNVar5 = (Node *)left;
      uVar10 = (undefined2)((ulong)left >> 0x10);
      if (uVar4 == 1) {
LAB_2fbe_0e3e:
        uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
        right = convert_expr(right,(Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                                    CONCAT12((char)uVar11,
                                                             *(undefined2 *)&pNVar5->type)),0,iVar3,
                             local_4);
      }
      else if (uVar4 == 2) {
        pTVar17 = basic_type(2,0);
        right = convert_expr((Node *)CONCAT13(uVar20,CONCAT12(uVar19,(Node *)right)),pTVar17,0,iVar3
                             ,local_4);
      }
      else if ((((*(byte *)((char)pNVar5->kind + 0x2fb1) & 0x14) == 0) || (right->op != OP_ICONST))
              || (*(int *)&((Node *)right)->left != 0 ||
                  *(int *)((int)&((Node *)right)->left + 2) != 0)) {
        if ((((*(byte *)((char)((Node *)right)->kind + 0x2fb1) & 0x14) == 0) ||
            (left->op != OP_ICONST)) ||
           (*(int *)&pNVar5->left != 0 || *(int *)((int)&pNVar5->left + 2) != 0)) {
          if ((char)((Node *)right)->kind < (char)pNVar5->kind) goto LAB_2fbe_0e3e;
        }
        else {
          uVar10 = *(undefined2 *)((int)&((Node *)right)->type + 2);
          left = convert_expr(left,(Type *)CONCAT13((char)((uint)uVar10 >> 8),
                                                    CONCAT12((char)uVar10,
                                                             *(undefined2 *)&((Node *)right)->type))
                              ,1,0,0);
        }
      }
      else {
        uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
        right = convert_expr(right,(Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                                    CONCAT12((char)uVar11,
                                                             *(undefined2 *)&pNVar5->type)),1,0,0);
      }
      if ((uVar9 & 4) == 0) {
        uVar10 = (undefined2)((ulong)right >> 0x10);
        pNVar5 = (Node *)right;
        if ((char)((Node *)left)->kind < (char)pNVar5->kind) {
          uVar11 = *(undefined2 *)((int)&pNVar5->type + 2);
          left = convert_expr(left,(Type *)CONCAT13((char)((uint)uVar11 >> 8),
                                                    CONCAT12((char)uVar11,
                                                             *(undefined2 *)&pNVar5->type)),0,iVar3,
                              local_4);
        }
      }
    }
    if ((uVar9 & 8) == 0) {
      pTStack_e = (Type *)((Node *)left)->type;
      uVar10 = (undefined2)((ulong)((Node *)left)->type >> 0x10);
    }
    else {
      pTStack_e = (Type *)type_int;
      uVar10 = (undefined2)((ulong)type_int >> 0x10);
    }
    left = make_node(uVar18,(Type *)CONCAT22(uVar10,pTStack_e),left,right);
    goto LAB_2fbe_0edc;
  case 0x30887:
    pNVar14 = check_assignment_in_condition(left);
    pNVar16 = check_assignment_in_condition(right);
    left = make_node(uVar18,type_int,pNVar14,pNVar16);
    goto LAB_2fbe_0edc;
  }
LAB_2fbe_0b86:
  left = new_null_node();
LAB_2fbe_0edc:
  return left;
}


/* ---- build_init_assign @ 2fbe:0ee4  [verified] ---- */
/* Assignment node for an initializer: struct compatibility (E76 Illegal structure operation) and conversion. */

/* Assignment node for an initializer: struct compatibility (E76 Illegal structure operation) and
   conversion. */

Node * __stdcall16far build_init_assign(Node *n1,Node *n2)

{
  undefined2 uVar1;
  int iVar2;
  Node *pNVar3;
  undefined2 uVar4;
  Node *right;
  
  uVar4 = (undefined2)((ulong)n1 >> 0x10);
  pNVar3 = (Node *)n1;
  if (pNVar3->kind != TK_NONE) {
    if ((n2 == (Node *)0x0) || (((Node *)n2)->kind != TK_NONE)) {
      if ((pNVar3->kind == TK_STRUCT) || (((Node *)n2)->kind == TK_STRUCT)) {
        uVar1 = *(undefined2 *)((int)&pNVar3->type + 2);
                    /* WARNING: Load size is inaccurate */
        iVar2 = types_compatible((Type *)CONCAT13((char)((uint)uVar1 >> 8),
                                                  CONCAT12((char)uVar1,*(undefined2 *)&pNVar3->type)
                                                 ),
                                 (Type *)CONCAT22(*(undefined2 *)((int)&((Node *)n2)->type + 2),
                                                  ((Node *)n2)->type),1);
        if (iVar2 == 0) {
          error(0x4c);
          n1 = new_null_node();
        }
        else {
                    /* WARNING: Load size is inaccurate */
          n1 = make_node('\x17',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar3->type + 2),
                                                 pNVar3->type),n1,n2);
        }
      }
      else {
                    /* WARNING: Load size is inaccurate */
        right = convert_expr(n2,(Type *)CONCAT22(*(undefined2 *)((int)&pNVar3->type + 2),
                                                 pNVar3->type),0,0x6a,0xa5);
                    /* WARNING: Load size is inaccurate */
        n1 = make_node('\x17',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar3->type + 2),pNVar3->type)
                       ,n1,right);
      }
    }
    else {
      n1 = n2;
    }
  }
  return n1;
}


/* ---- check_assignment_in_condition @ 2fbe:0fcc  [inferred] ---- */
/* Name inferred from: W182 Possibly incorrect assignment */

/* Name inferred from: W182 Possibly incorrect assignment */

Node * __stdcall16far check_assignment_in_condition(Node *n)

{
  Node *right;
  int op;
  
  if (n->op == OP_ASSIGN) {
    warning(0xb6);
  }
  if (((((char)n->op < '\"') || ('\'' < (char)n->op)) && (n->op != OP_ANDAND)) &&
     ((n->op != OP_OROR && (n->op != OP_NOT)))) {
    op = 0x23;
    right = make_int_const((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0);
    n = build_expr(op,n,right);
  }
  return n;
}


/* ---- check_struct_by_value @ 2fbe:1034  [inferred] ---- */
/* Name inferred from: W183 Structure passed by value */

/* Name inferred from: W183 Structure passed by value */

Node * check_struct_by_value(Node *n)

{
  Node *pNVar1;
  Node *local_6;
  undefined2 uStack_4;
  
  if (n == (Node *)0x0) {
    n._2_2_ = 0;
    n._0_2_ = (Node *)0x0;
  }
  else {
    pNVar1 = n;
    if (n->op == OP_ARGLIST) {
                    /* WARNING: Load size is inaccurate */
      pNVar1 = check_struct_by_value
                         ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                           ((Node *)n)->left));
      *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)pNVar1 >> 0x10);
      *(Node **)&((Node *)n)->left = (Node *)pNVar1;
      pNVar1 = ((Node *)n)->right;
    }
    uStack_4 = (undefined2)((ulong)pNVar1 >> 0x10);
    local_6 = (Node *)pNVar1;
    if (local_6->kind == TK_STRUCT) {
      warning(0xb7);
    }
    else {
      pNVar1 = promote_argument(pNVar1);
      if (n->op == OP_ARGLIST) {
        *(undefined2 *)((int)&((Node *)n)->right + 2) = (int)((ulong)pNVar1 >> 0x10);
        *(Node **)&((Node *)n)->right = (Node *)pNVar1;
      }
      else {
        n = pNVar1;
      }
    }
  }
  return (Node *)CONCAT22(n._2_2_,(Node *)n);
}


/* ---- convert_switch_selector @ 2fbe:10cb  [inferred] ---- */
/* convert_expr(int) for a switch selector. */

/* convert_expr(int) for a switch selector. */

Node * __stdcall16far convert_switch_selector(Node *n,Type *t)

{
  Node *pNVar1;
  
  pNVar1 = convert_expr(n,t,0,0x6b,0xa4);
  return pNVar1;
}


/* ---- narrow_tree @ 2fbe:10ee  [inferred] ---- */
/* Rewrites a tree to compute in a narrower type. */

/* Rewrites a tree to compute in a narrower type. */

Node * narrow_tree(Node *n,Type *to)

{
  byte bVar1;
  int iVar2;
  long lVar3;
  Node *pNVar4;
  
  if ((n == (Node *)0x0) || (n->op == OP_NULL)) {
    return (Node *)0x0;
  }
  bVar1 = *(byte *)((char)n->op + 0x4ab0);
  if ((uint)(int)(char)bVar1 < 4) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((char *)s_jmp_word_ptr_cs___3420_112e + 4 + (char)bVar1 * 2))
    {
    case 0x30d1a:
      pNVar4 = convert_expr(n,to,1,0,0);
      return pNVar4;
    case 0x30d36:
                    /* WARNING: Load size is inaccurate */
      lVar3 = truncate_to_kind((void *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                                ((Node *)n)->left),(int)(char)((Type *)to)->kind);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)lVar3 >> 0x10);
      *(int *)&((Node *)n)->left = (int)lVar3;
      break;
    case 0x30d5d:
      iVar2 = (int)(char)((Node *)((Node *)n)->left)->kind;
      if (9 < iVar2) {
        *(undefined2 *)((int)&((Node *)n)->type + 2) = to._2_2_;
        *(Type **)&((Node *)n)->type = (Type *)to;
        ((Node *)n)->kind = ((Type *)to)->kind;
        return n;
      }
      if (*(char *)((char)((Type *)to)->kind + 0x232) <= *(char *)(iVar2 + 0x232)) {
                    /* WARNING: Load size is inaccurate */
        pNVar4 = narrow_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                              ((Node *)n)->left),to);
        return pNVar4;
      }
    }
  }
  else {
    if ((bVar1 & 0x10) != 0) {
                    /* WARNING: Load size is inaccurate */
      pNVar4 = narrow_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                            ((Node *)n)->left),to);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)pNVar4 >> 0x10);
      *(Node **)&((Node *)n)->left = (Node *)pNVar4;
    }
    if ((bVar1 & 0x20) != 0) {
                    /* WARNING: Load size is inaccurate */
      pNVar4 = narrow_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                            ((Node *)n)->right),to);
      *(undefined2 *)((int)&((Node *)n)->right + 2) = (int)((ulong)pNVar4 >> 0x10);
      *(Node **)&((Node *)n)->right = (Node *)pNVar4;
    }
  }
  ((Node *)n)->kind = ((Type *)to)->kind;
  *(undefined2 *)((int)&((Node *)n)->type + 2) = to._2_2_;
  *(Type **)&((Node *)n)->type = (Type *)to;
  return n;
}


/* ---- required_type @ 2fbe:124f  [inferred] ---- */
/* Smallest type that an expression's value needs (for narrowing). */

/* Smallest type that an expression's value needs (for narrowing). */

Type * required_type(Node *n)

{
  uint uVar1;
  int iVar2;
  Type *pTVar3;
  Type *local_e;
  int iStack_c;
  undefined4 local_a;
  
  if (n == (Node *)0x0) {
    return (Type *)0x0;
  }
  uVar1 = (uint)*(char *)((char)n->op + 0x4af2);
  if (uVar1 != 0) {
    if (uVar1 == 2) {
      iVar2 = (int)(char)((Node *)((Node *)n)->left)->kind;
      if ((iVar2 < 10) && (*(char *)(iVar2 + 0x232) < *(char *)((char)((Node *)n)->kind + 0x232))) {
                    /* WARNING: Load size is inaccurate */
        pTVar3 = required_type((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                                ((Node *)n)->left));
        return pTVar3;
      }
    }
    else {
      if (uVar1 != 3) {
        if ((uVar1 & 0x40) == 0) {
          local_e = (Type *)0x0;
          iStack_c = 0;
        }
        else {
                    /* WARNING: Load size is inaccurate */
          pTVar3 = required_type((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                                  ((Node *)n)->left));
          local_e = (Type *)pTVar3;
          iStack_c = (int)((ulong)pTVar3 >> 0x10);
        }
        if ((uVar1 & 0x80) == 0) {
          local_a = (Type *)0x0;
        }
        else {
                    /* WARNING: Load size is inaccurate */
          local_a = required_type((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                                   ((Node *)n)->right));
        }
        if ((local_e == (Type *)0x0 && iStack_c == 0) ||
           (((Type *)local_a != (Type *)0x0 || local_a._2_2_ != 0 &&
            ((char)local_e->kind <= (char)((Type *)local_a)->kind)))) {
          return local_a;
        }
        return (Type *)CONCAT22(iStack_c,local_e);
      }
      iVar2 = *(int *)((int)&((Node *)n)->left + 2);
      uVar1 = *(uint *)&((Node *)n)->left;
      if ((iVar2 < int_kind_limits[0].min._2_2_) ||
         ((((iVar2 == int_kind_limits[0].min._2_2_ && (uVar1 < (uint)int_kind_limits[0].min)) ||
           (int_kind_limits[0].max._2_2_ < iVar2)) ||
          ((iVar2 == int_kind_limits[0].max._2_2_ && ((uint)int_kind_limits[0].max < uVar1)))))) {
        if ((int_kind_limits[1].max._2_2_ < iVar2) ||
           ((iVar2 == int_kind_limits[1].max._2_2_ && ((uint)int_kind_limits[1].max < uVar1)))) {
          if (((iVar2 < int_kind_limits[2].min._2_2_) ||
              (((iVar2 == int_kind_limits[2].min._2_2_ && (uVar1 < (uint)int_kind_limits[2].min)) ||
               (int_kind_limits[2].max._2_2_ < iVar2)))) ||
             ((iVar2 == int_kind_limits[2].max._2_2_ && ((uint)int_kind_limits[2].max < uVar1)))) {
            if ((int_kind_limits[3].max._2_2_ < iVar2) ||
               ((iVar2 == int_kind_limits[3].max._2_2_ && ((uint)int_kind_limits[3].max < uVar1))))
            {
              if (((iVar2 < int_kind_limits[4].min._2_2_) ||
                  (((iVar2 == int_kind_limits[4].min._2_2_ && (uVar1 < (uint)int_kind_limits[4].min)
                    ) || (int_kind_limits[4].max._2_2_ < iVar2)))) ||
                 ((iVar2 == int_kind_limits[4].max._2_2_ && ((uint)int_kind_limits[4].max < uVar1)))
                 ) {
                if ((int_kind_limits[5].max._2_2_ < iVar2) ||
                   ((iVar2 == int_kind_limits[5].max._2_2_ && ((uint)int_kind_limits[5].max < uVar1)
                    ))) goto LAB_2fbe_13ad;
                iVar2 = 6;
              }
              else {
                iVar2 = 5;
              }
            }
            else {
              iVar2 = 4;
            }
          }
          else {
            iVar2 = 3;
          }
        }
        else {
          iVar2 = 2;
        }
      }
      else {
        iVar2 = 1;
      }
      if (iVar2 < (char)((Node *)n)->kind) {
        pTVar3 = basic_type(iVar2,0);
        return pTVar3;
      }
    }
  }
LAB_2fbe_13ad:
                    /* WARNING: Load size is inaccurate */
  return (Type *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->type + 2),((Node *)n)->type);
}


/* ---- narrow_expression @ 2fbe:144e  [inferred] ---- */
/* Narrows int/long arithmetic when the result type allows (called by fold_tree). */

/* Narrows int/long arithmetic when the result type allows (called by fold_tree). */

int __stdcall16far narrow_expression(Node *n)

{
  Type *to;
  Node *pNVar1;
  undefined2 uStack_4;
  
  if ((((n != (Node *)0x0) && ('\x02' < (char)((Node *)n)->kind)) &&
      ((char)((Node *)n)->kind < '\n')) && (*(char *)((char)n->op + 0x4af2) != '\0')) {
    to = required_type(n);
    uStack_4 = (undefined2)((ulong)to >> 0x10);
    if (((Type *)to)->kind != ((Node *)n)->kind) {
      pNVar1 = narrow_tree(n,to);
      return (int)(Node *)pNVar1;
    }
  }
  return (int)(Node *)n;
}


/* ---- check_pointer_assign @ 2fbe:14b6  [verified] ---- */
/* Pointer assignment checks: W176 Suspicious pointer conversion, W190 Mixing pointers to signed and unsigned char. */

/* Pointer assignment checks: W176 Suspicious pointer conversion, W190 Mixing pointers to signed and
   unsigned char. */

void check_pointer_assign(Type *t1,Type *t2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  
  iVar3 = pointer_targets_compatible(t1,t2,2);
  if (iVar3 == 0) {
    bVar1 = ((Type *)t1->base)->flags;
    bVar2 = ((Type *)t2->base)->flags;
    if (((((char)((Type *)t1->base)->kind < '\x03') && ((char)((Type *)t2->base)->kind < '\x03')) &&
        ((bVar1 & 0x80) <= (bVar2 & 0x80))) &&
       (((bVar1 & 0x40) <= (bVar2 & 0x40) && (iVar3 = pointer_kinds_compatible(t1,t2), iVar3 != 0)))
       ) {
      warning(0xbe);
    }
    else {
      warning(0xb0);
    }
  }
  return;
}


/* ---- convert_expr @ 2fbe:1562  [verified] ---- */
/* Converts an expression to a type: constant conversions folded (__ld_*), pointer checks, W177 Conversion may lose significant digits, E93 Incompatible type conversion. */

/* Converts an expression to a type: constant conversions folded (__ld_*), pointer checks, W177
   Conversion may lose significant digits, E93 Incompatible type conversion. */

Node * __stdcall16far convert_expr(Node *e,Type *to,int explicit,int ctx2,int ctx1)

{
  byte *pbVar1;
  undefined2 uVar2;
  Node *pNVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  undefined2 unaff_SS;
  Node *pNVar7;
  long lVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined1 local_12 [10];
  int local_8;
  uint local_6;
  uint local_4;
  
  if (e->op == OP_NULL) {
    return e;
  }
  pNVar7 = fold_tree(e);
  uVar6 = (undefined2)((ulong)pNVar7 >> 0x10);
  pNVar3 = (Node *)pNVar7;
                    /* WARNING: Load size is inaccurate */
  if (to == (Type *)CONCAT22(*(undefined2 *)((int)&pNVar3->type + 2),pNVar3->type)) {
    return pNVar7;
  }
  iVar4 = (int)(char)pNVar3->kind;
  local_8 = (int)(char)((Type *)to)->kind;
  uVar10 = (undefined1)((ulong)pNVar7 >> 0x10);
  if (local_8 - 7U < 0xc) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((local_8 - 7U) * 2 + 0x15c9)) {
    case 0x311c1:
      error_incompatible_conversion();
      return pNVar7;
    case 0x311c7:
      optimize_far_pointers(pNVar7);
      iVar4 = (int)(char)pNVar3->kind;
      if (((explicit == 0) && ((*(byte *)(iVar4 + 0x2fb1) & 1) != 0)) &&
         ((pNVar7->op != OP_ICONST ||
          (*(int *)&pNVar3->left != 0 || *(int *)((int)&pNVar3->left + 2) != 0)))) {
        if ((local_8 == 0xb) || ((iVar4 != 8 && (iVar4 != 9)))) {
          warning(ctx1);
        }
        else {
          error(ctx2);
        }
      }
      if (((pNVar7->op == OP_ADDR) && (iVar4 == local_8)) &&
         (uVar2 = *(undefined2 *)((int)&pNVar3->type + 2),
         iVar5 = types_compatible((Type *)CONCAT13((char)((uint)uVar2 >> 8),
                                                   CONCAT12((char)uVar2,*(undefined2 *)&pNVar3->type
                                                           )),to,2), iVar5 != 0))
      goto LAB_2fbe_197d;
      if ((explicit == 0) && ((*(byte *)(iVar4 + 0x2fb1) & 0x14) != 0)) {
        uVar2 = *(undefined2 *)((int)&pNVar3->type + 2);
        check_pointer_assign
                  ((Type *)CONCAT13((char)((uint)uVar2 >> 8),
                                    CONCAT12((char)uVar2,*(undefined2 *)&pNVar3->type)),to);
      }
      break;
    case 0x315dc:
      goto override_jmp_2fbe_15c4_case_8;
    }
  }
  if (iVar4 - 7U < 0xc) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((iVar4 - 7U) * 2 + 0x169e)) {
    case 0x31296:
      if (((local_8 == 5) || (local_8 == 6)) && (explicit == 0)) {
        warning(0xb1);
      }
      break;
    case 0x312ba:
      if ((*(byte *)(local_8 + 0x2fb1) & 2) != 0) {
        error_incompatible_conversion();
      }
      if ((explicit == 0) && ((*(byte *)(local_8 + 0x2fb1) & 1) != 0)) {
        if (iVar4 == 0xb) {
          if ((local_8 != 8) && (local_8 != 9)) {
LAB_2fbe_1712:
            error(ctx2);
            goto LAB_2fbe_1728;
          }
        }
        else if ((local_8 == 8) || (local_8 == 9)) goto LAB_2fbe_1712;
        warning(ctx1);
      }
LAB_2fbe_1728:
      if (((pNVar7->op == OP_ICONST) && (local_8 == 0xb)) && (iVar4 != 0xb))
      goto override_jmp_2fbe_15c4_case_8;
      if ((local_8 == iVar4) && ((((Type *)to)->flags & 7) == (((Type *)pNVar3->type)->flags & 7)))
      goto LAB_2fbe_197d;
      break;
    case 0x3134a:
      if ((*(byte *)(local_8 + 0x2fb1) & 0x14) != 0) goto override_jmp_2fbe_1699_case_11;
      break;
    case 0x31356:
      error(0x40);
      break;
    case 0x31363:
override_jmp_2fbe_1699_case_11:
      error_incompatible_conversion();
    }
  }
  iVar5 = is_simple_operand(pNVar7);
  if (((iVar5 == 0) || ((*(byte *)(iVar4 + 0x2fb1) & 2) != 0)) ||
     ((*(byte *)(local_8 + 0x2fb1) & 2) != 0)) {
    if (((pNVar7->op != OP_ADDR) || ((*(byte *)(local_8 + 0x2fb1) & 0x14) == 0)) &&
       ((*(int *)(iVar4 * 2 + 0x23e) != *(int *)(local_8 * 2 + 0x23e) ||
        (((Type *)pNVar3->type)->flags != ((Type *)to)->flags)))) {
      if (pNVar7->op == OP_ICONST) {
        if (((local_8 == 0xc) || (local_8 == 0xd)) || (local_8 == 0xe)) {
          if ((*(byte *)(iVar4 + 0x2fb1) & 0x20) == 0) {
            __ld_from_long(local_12,unaff_SS,*(undefined2 *)&pNVar3->left,
                           (char)*(undefined2 *)((int)&pNVar3->left + 2));
          }
          else {
            __ld_from_ulong(local_12,unaff_SS,*(undefined2 *)&pNVar3->left,
                            (char)*(undefined2 *)((int)&pNVar3->left + 2));
          }
          uVar10 = (undefined1)unaff_SS;
          if (local_8 == 0xc) {
            __ld_round_to_float(local_12,uVar10);
          }
          else if (local_8 == 0xd) {
            __ld_round_to_double(local_12,uVar10);
          }
          pNVar7 = make_float_const((char *)CONCAT13((char)((uint)unaff_SS >> 8),
                                                     CONCAT12(uVar10,local_12)),local_8);
          return pNVar7;
        }
        uVar2 = *(undefined2 *)((int)&pNVar3->left + 2);
        lVar8 = truncate_to_kind((void *)CONCAT13((char)((uint)uVar2 >> 8),
                                                  CONCAT12((char)uVar2,*(undefined2 *)&pNVar3->left)
                                                 ),local_8);
        *(undefined2 *)((int)&pNVar3->left + 2) = (int)((ulong)lVar8 >> 0x10);
        *(int *)&pNVar3->left = (int)lVar8;
      }
      else {
        if (pNVar7->op != OP_FCONST) {
          if (((local_8 < 10) && (iVar4 < 10)) &&
             (*(char *)(local_8 + 0x232) < *(char *)(iVar4 + 0x232))) {
            if (*(char *)((char)pNVar7->op + 0x4ab0) != '\0') {
              pNVar7 = narrow_tree(pNVar7,to);
              return pNVar7;
            }
          }
          else if (((local_8 == 0xc) && (iVar4 == 0xd)) &&
                  ((pNVar7->op == OP_35 && (((Node *)pNVar3->left)->kind == TK_FLOAT)))) {
                    /* WARNING: Load size is inaccurate */
            return (Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->left + 2),pNVar3->left);
          }
          goto override_jmp_2fbe_15c4_case_8;
        }
        if (local_8 == 0xc) {
          __ld_round_to_float(&pNVar3->left,uVar10);
        }
        else if (local_8 == 0xd) {
          __ld_round_to_double(&pNVar3->left,uVar10);
        }
        else if (local_8 != 0xe) {
          if ((*(byte *)(local_8 + 0x2fb1) & 0x20) == 0) {
            uVar9 = __ld_to_long(&pNVar3->left,uVar10);
            *(undefined2 *)((int)&pNVar3->left + 2) = (int)((ulong)uVar9 >> 0x10);
            *(int *)&pNVar3->left = (int)uVar9;
          }
          else {
            uVar9 = __ld_to_ulong(&pNVar3->left,uVar10);
            *(undefined2 *)((int)&pNVar3->left + 2) = (int)((ulong)uVar9 >> 0x10);
            *(int *)&pNVar3->left = (int)uVar9;
          }
          pNVar7->op = OP_ICONST;
        }
      }
    }
  }
  else {
    local_6 = type_sizeof(to);
    uVar2 = *(undefined2 *)((int)&pNVar3->type + 2);
    local_4 = type_sizeof((Type *)CONCAT13((char)((uint)uVar2 >> 8),
                                           CONCAT12((char)uVar2,*(undefined2 *)&pNVar3->type)));
    if (local_4 < local_6) {
override_jmp_2fbe_15c4_case_8:
      pNVar7 = make_node('5',to,pNVar7,(Node *)0x0);
      return pNVar7;
    }
    if ((pNVar7->op == OP_AUTO) && (local_6 < local_4)) {
      if ((*(byte *)((int)&((Node *)pNVar3->left)->left + 3) & 0x40) != 0)
      goto override_jmp_2fbe_15c4_case_8;
      pbVar1 = (byte *)((int)&((Node *)pNVar3->left)->left + 3);
      *pbVar1 = *pbVar1 | 8;
    }
  }
  pNVar3->kind = (TypeKind)local_8;
LAB_2fbe_197d:
  *(undefined2 *)((int)&pNVar3->type + 2) = to._2_2_;
  *(Type **)&pNVar3->type = (Type *)to;
  return pNVar7;
}


/* ---- check_pointer_compare @ 2fbe:1a1c  [verified] ---- */
/* Pointer comparison compatibility (same warnings as assignment). */

/* Pointer comparison compatibility (same warnings as assignment). */

Node * check_pointer_compare(Node *n,Type *t)

{
  Type *t1;
  int iVar1;
  Node *pNVar2;
  
  t1 = ((Node *)n)->type;
  iVar1 = pointer_targets_compatible(t1,t,3);
  if (iVar1 == 0) {
    if (((char)((Type *)t1->base)->kind < '\x03') && ((char)((Type *)t->base)->kind < '\x03')) {
      iVar1 = pointer_kinds_compatible(t1,t);
      if (iVar1 != 0) {
        warning(0xbe);
        goto LAB_2fbe_1a89;
      }
    }
    warning(0xb0);
  }
LAB_2fbe_1a89:
  pNVar2 = convert_expr(n,t,1,0,0);
  return pNVar2;
}


/* ---- arg_matches_param @ 2fbe:1aa7  [inferred] ---- */
/* Prototype check: does an argument's type fit the parameter type. */

/* Prototype check: does an argument's type fit the parameter type. */

int arg_matches_param(void *a1,void *a2)

{
  undefined2 *puVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)a1 >> 0x10);
  pvVar4 = (void *)a1;
  if (a2 == (void *)CONCAT22(*(undefined2 *)((int)pvVar4 + 4),
                             (void *)*(undefined2 *)((int)pvVar4 + 2)))
  goto override_jmp_2fbe_1b03_case_9;
  iVar3 = (int)*(char *)((int)(void *)a2 + 4);
  if (((iVar3 == 0x10) || (iVar3 == 0x11)) || (iVar3 == 0x12)) goto override_jmp_2fbe_1b03_case_17;
  uVar2 = (int)*(char *)((int)pvVar4 + 1) - 1;
  if (uVar2 < 0x12) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x1b08)) {
    case 0x3170c:
      if ((*(byte *)(iVar3 + 0x2fb1) & 0x14) != 0) {
        if (*(char *)((int)*(undefined4 *)a2 + 4) == '\x11') {
          puVar1 = (undefined2 *)*(undefined4 *)((int)pvVar4 + 2);
          iVar3 = types_compatible((Type *)CONCAT22(*(undefined2 *)((int)(void *)a2 + 2),
                                                    *(Type **)a2),
                                   (Type *)CONCAT22(((undefined2 *)puVar1)[1],(Type *)*puVar1),1);
          if (iVar3 == 0) break;
        }
        goto override_jmp_2fbe_1b03_case_9;
      }
      break;
    case 0x31747:
      if ((((*(char *)a1 == '\x02') &&
           (*(int *)((int)pvVar4 + 6) == 0 && *(int *)((int)pvVar4 + 8) == 0)) &&
          ((*(byte *)(iVar3 + 0x2fb1) & 0x14) != 0)) || ((iVar3 < 0xf || (iVar3 == 0x13))))
      goto override_jmp_2fbe_1b03_case_9;
      break;
    case 0x3176f:
      goto override_jmp_2fbe_1b03_case_9;
    }
override_jmp_2fbe_1b03_case_17:
    iVar3 = 0;
  }
  else {
override_jmp_2fbe_1b03_case_9:
    iVar3 = 1;
  }
  return iVar3;
}


/* ---- error_incompatible_conversion @ 2fbe:1b98  [verified] ---- */
/* error(E93 Incompatible type conversion). */

/* error(E93 Incompatible type conversion). */

void __cdecl16near error_incompatible_conversion(void)

{
  error(0x5d);
  return;
}


/* ---- pointer_kinds_compatible @ 2fbe:1ba4  [inferred] ---- */
/* Compares pointer kinds and memory-model modifiers. */

/* Compares pointer kinds and memory-model modifiers. */

int pointer_kinds_compatible(Type *t1,Type *t2)

{
  Type *pTVar1;
  Type *pTVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar5 = (undefined2)((ulong)t1 >> 0x10);
  pTVar1 = (Type *)t1;
  bVar3 = pTVar1->flags & 0xf;
  uVar6 = (undefined2)((ulong)t2 >> 0x10);
  pTVar2 = (Type *)t2;
  bVar4 = pTVar2->flags & 0xf;
  if (pTVar2->kind == TK_PTR_NEAR_A) {
    if (pTVar1->kind != TK_PTR_NEAR_A) {
      return 0;
    }
  }
  else if (pTVar2->kind == TK_PTR_FAR_B) {
    if (((pTVar1->kind == TK_PTR_FAR_B) && (bVar3 != bVar4)) && (bVar3 == 6)) {
      return 0;
    }
  }
  else {
    if (pTVar1->kind != TK_KIND7_SIZE2) {
      return 0;
    }
    if (bVar3 != bVar4) {
      return 0;
    }
  }
  return 1;
}


/* ---- pointer_targets_compatible @ 2fbe:1c14  [verified] ---- */
/* Pointer compatibility: kinds, void*, then types_compatible on the pointees. */

/* Pointer compatibility: kinds, void*, then types_compatible on the pointees. */

int pointer_targets_compatible(Type *t1,Type *t2,int strict)

{
  int iVar1;
  
  iVar1 = pointer_kinds_compatible(t1,t2);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else if ((((Type *)t1->base)->kind == TK_KIND_F) || (((Type *)t2->base)->kind == TK_KIND_F)) {
    iVar1 = 1;
  }
  else {
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
    iVar1 = types_compatible((Type *)CONCAT22(*(undefined2 *)((int)&((Type *)t1)->base + 2),t1->base
                                             ),
                             (Type *)CONCAT22(*(undefined2 *)((int)&((Type *)t2)->base + 2),t2->base
                                             ),strict);
  }
  return iVar1;
}


/* ---- pointer_scale @ 2fbe:1c6d  [verified] ---- */
/* Constant node with sizeof(*p) for pointer arithmetic; E94 Size of structure or array not known. */

/* Constant node with sizeof(*p) for pointer arithmetic; E94 Size of structure or array not known.
    */

Node * pointer_scale(Node *n)

{
  uint uVar1;
  Node *pNVar2;
  undefined2 uVar3;
  Type *pTVar4;
  Node *pNVar5;
  
  uVar3 = (undefined2)((ulong)n >> 0x10);
  pNVar2 = (Node *)n;
  if ((*(byte *)((char)pNVar2->kind + 0x2fb1) & 0x14) == 0) {
                    /* WARNING: Load size is inaccurate */
    uVar1 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),pNVar2->type));
  }
  else {
    pTVar4 = pNVar2->type;
                    /* WARNING: Load size is inaccurate */
    uVar1 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&((Type *)pTVar4)->base + 2),
                                         pTVar4->base));
  }
  if (uVar1 == 0) {
    error(0x5e);
  }
  pTVar4 = ptrdiff_type(n);
  pNVar5 = make_int_const(pTVar4,(ulong)uVar1);
  return pNVar5;
}


/* ---- scale_index @ 2fbe:1cd7  [verified] ---- */
/* index * sizeof(element) as an int node. */

/* index * sizeof(element) as an int node. */

Node * scale_index(Node *n1,Node *n2)

{
  Type *to;
  Node *pNVar1;
  Node *right;
  uchar op;
  
  to = ptrdiff_type(n2);
  op = '\x0f';
  pNVar1 = convert_expr(n1,to,0,0x6b,0xa4);
  right = pointer_scale(n2);
  pNVar1 = make_node(op,to,pNVar1,right);
  return pNVar1;
}


/* ---- build_array_index @ 2fbe:1d2c  [verified] ---- */
/* a[i] -> *(a + i*size). */

/* a[i] -> *(a + i*size). */

Node * __stdcall16far build_array_index(Node *n1,Node *n2)

{
  Node *pNVar1;
  Node *pNVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  Node *pNVar5;
  
  uVar3 = (undefined2)((ulong)n1 >> 0x10);
  pNVar1 = (Node *)n1;
  pNVar5 = n1;
  if (pNVar1->kind != TK_NONE) {
    uVar4 = (undefined2)((ulong)n2 >> 0x10);
    pNVar2 = (Node *)n2;
    pNVar5 = n2;
    if (pNVar2->kind != TK_NONE) {
      if ((*(byte *)((char)pNVar1->kind + 0x2fb1) & 0x14) == 0) {
        pNVar5 = scale_index(n1,n2);
                    /* WARNING: Load size is inaccurate */
        pNVar5 = make_add_node((Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),pNVar2->type
                                               ),n2,pNVar5);
      }
      else {
        pNVar5 = scale_index(n2,n1);
                    /* WARNING: Load size is inaccurate */
        pNVar5 = make_add_node((Type *)CONCAT22(*(undefined2 *)((int)&pNVar1->type + 2),pNVar1->type
                                               ),n1,pNVar5);
      }
      pNVar5 = build_expr(0x2b,pNVar5,(Node *)0x0);
    }
  }
  return pNVar5;
}


/* ---- promote_argument @ 2fbe:1de1  [verified] ---- */
/* Default argument promotion (table 3420:0268: char->int, float->double ...). */

/* Default argument promotion (table 3420:0268: char->int, float->double ...). */

Node * promote_argument(Node *n)

{
  int iVar1;
  Type *to;
  
  iVar1 = (int)(char)((Node *)n)->kind;
  if (*(int *)(iVar1 * 2 + 0x268) != 0) {
    to = basic_type(*(int *)(iVar1 * 2 + 0x268),0);
    n = convert_expr(n,to,0,0,0);
  }
  return n;
}


/* ---- promote_operand @ 2fbe:1e2c  [verified] ---- */
/* Usual promotion for an operand (kinds > 7). */

/* Usual promotion for an operand (kinds > 7). */

Node * promote_operand(Node *n)

{
  int iVar1;
  Type *to;
  
  iVar1 = (int)(char)((Node *)n)->kind;
  if (((7 < iVar1) && (iVar1 != 0xf)) && (*(int *)(iVar1 * 2 + 0x268) != 0)) {
    to = basic_type(*(int *)(iVar1 * 2 + 0x268),0);
    n = convert_expr(n,to,0,0,0);
  }
  return n;
}


/* ---- is_register_object @ 2fbe:1e81  [inferred] ---- */
/* Nonzero if the operand is a register variable or register pseudo-variable (cannot take its address). */

/* Nonzero if the operand is a register variable or register pseudo-variable (cannot take its
   address). */

int is_register_object(void *a1)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (*(char *)a1 == '\a') {
    uVar1 = *(undefined4 *)((int)(void *)a1 + 6);
    uVar2 = (int)*(char *)((int)uVar1 + 9) & 0x40;
  }
  else if ((*(char *)a1 == '\x04') || (*(char *)a1 == '\x06')) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


/* ---- is_lvalue @ 2fbe:1eb5  [verified] ---- */
/* 1 if the tree designates an object. */

/* 1 if the tree designates an object. */

int __stdcall16far is_lvalue(void *a1)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  iVar1 = (int)*(char *)a1;
  pvVar2 = (void *)a1;
  uVar4 = (undefined2)((ulong)a1 >> 0x10);
  if (iVar1 != 8) {
    if (iVar1 < 9) {
      if (6 < iVar1 - 1U) {
        return 0;
      }
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((iVar1 - 1U) * 2 + 0x1ede)) {
      case 0x31b35:
        goto LAB_2fbe_1f57;
      }
    }
    else if (iVar1 != 0x2d) {
      if (0x2d < iVar1) {
        if (iVar1 != 0x30) {
          return 0;
        }
        if (*(char *)((int)pvVar2 + 1) != '\x12') {
          return 0;
        }
        uVar5 = (undefined2)((ulong)*(undefined4 *)((int)pvVar2 + 10) >> 0x10);
        iVar3 = (int)*(undefined4 *)((int)pvVar2 + 10);
        iVar1 = is_lvalue((void *)CONCAT22(*(undefined2 *)(iVar3 + 8),
                                           (void *)*(undefined2 *)(iVar3 + 6)));
        if ((iVar1 == 0) ||
           (iVar1 = is_lvalue((void *)CONCAT22(*(undefined2 *)(iVar3 + 0xc),
                                               (void *)*(undefined2 *)(iVar3 + 10))), iVar1 == 0)) {
          return 0;
        }
        return 1;
      }
      if ((iVar1 != 9) && (iVar1 != 0x2b)) {
        return 0;
      }
    }
  }
  if (*(char *)((int)pvVar2 + 1) != '\x10') {
    return 1;
  }
LAB_2fbe_1f57:
  return 0;
}


/* ---- check_constant_comparison @ 2fbe:1f5d  [inferred] ---- */
/* Name inferred from: W167 Constant out of range in comparison */

/* Name inferred from: W167 Constant out of range in comparison */

void check_constant_comparison(void *a1,int a2)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  long lVar6;
  
  if (*(char *)a1 != '\x02') {
    return;
  }
  if (7 < a2) {
    return;
  }
  pvVar2 = (void *)a1;
  uVar5 = (undefined2)((ulong)a1 >> 0x10);
  if (((a2 == 2) || (a2 == 4)) || (a2 == 6)) {
    uVar1 = *(uint *)((int)&int_kind_limits[0].min + 2 + (a2 + -1) * 8);
    if ((uVar1 <= *(uint *)((int)pvVar2 + 8)) &&
       ((*(uint *)((int)pvVar2 + 8) != uVar1 ||
        ((uint)((IntRange *)int_kind_limits + a2 + -1)->min <= *(uint *)((int)pvVar2 + 6))))) {
      iVar3 = (a2 + -1) * 8;
      uVar1 = *(uint *)((int)&int_kind_limits[0].max + 2 + iVar3);
      if ((*(uint *)((int)pvVar2 + 8) < uVar1) ||
         ((*(uint *)((int)pvVar2 + 8) <= uVar1 &&
          (*(uint *)((int)pvVar2 + 6) <= *(uint *)((int)&int_kind_limits[0].max + iVar3)))))
      goto LAB_2fbe_205c;
    }
  }
  else {
    iVar3 = *(int *)((int)&int_kind_limits[0].min + 2 + (a2 + -1) * 8);
    if ((iVar3 <= *(int *)((int)pvVar2 + 8)) &&
       ((*(int *)((int)pvVar2 + 8) != iVar3 ||
        ((uint)((IntRange *)int_kind_limits + a2 + -1)->min <= *(uint *)((int)pvVar2 + 6))))) {
      iVar4 = (a2 + -1) * 8;
      iVar3 = *(int *)((int)&int_kind_limits[0].max + 2 + iVar4);
      if ((*(int *)((int)pvVar2 + 8) < iVar3) ||
         ((*(int *)((int)pvVar2 + 8) <= iVar3 &&
          (*(uint *)((int)pvVar2 + 6) <= *(uint *)((int)&int_kind_limits[0].max + iVar4))))) {
LAB_2fbe_205c:
        lVar6 = truncate_to_kind((void *)CONCAT22(*(undefined2 *)((int)pvVar2 + 8),
                                                  (void *)*(undefined2 *)((int)pvVar2 + 6)),a2);
        *(undefined2 *)((int)pvVar2 + 8) = (int)((ulong)lVar6 >> 0x10);
        *(undefined2 *)((int)pvVar2 + 6) = (int)lVar6;
        *(undefined1 *)((int)pvVar2 + 1) = (undefined1)a2;
        return;
      }
    }
  }
  warning(0xa7);
  return;
}


/* ---- truncate_to_kind @ 2fbe:2085  [verified] ---- */
/* Truncates/sign-extends a long constant to an integer kind (masks at 3420:1238...). */

/* Truncates/sign-extends a long constant to an integer kind (masks at 3420:1238...). */

long __stdcall16far truncate_to_kind(void *a1,int a2)

{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  
  if (a2 - 1U < 6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((a2 - 1U) * 2 + 0x209d)) {
    case 0x31c89:
      pvVar1 = (void *)((uint)(void *)a1 & (uint)int_kind_limits[1].max);
      uVar2 = a1._2_2_ & int_kind_limits[1].max._2_2_;
      a1 = (void *)CONCAT22(uVar2,pvVar1);
      uVar3 = int_kind_limits[1].max._2_2_ + (0xfffe < (uint)int_kind_limits[1].max);
      if (((int)uVar3 >> 1 & uVar2) != 0 ||
          ((uint)(CONCAT12((uVar3 & 1) != 0,(uint)int_kind_limits[1].max + 1) >> 1) & (uint)pvVar1)
          != 0) {
        a1 = (void *)CONCAT22(~int_kind_limits[1].max._2_2_ | uVar2,
                              (void *)(~(uint)int_kind_limits[1].max | (uint)pvVar1));
      }
      break;
    case 0x31cd5:
      a1 = (void *)CONCAT22(a1._2_2_ & int_kind_limits[1].max._2_2_,
                            (void *)((uint)(void *)a1 & (uint)int_kind_limits[1].max));
      break;
    case 0x31cec:
      pvVar1 = (void *)((uint)(void *)a1 & (uint)int_kind_limits[3].max);
      uVar2 = a1._2_2_ & int_kind_limits[3].max._2_2_;
      a1 = (void *)CONCAT22(uVar2,pvVar1);
      uVar3 = int_kind_limits[3].max._2_2_ + (0xfffe < (uint)int_kind_limits[3].max);
      if (((int)uVar3 >> 1 & uVar2) != 0 ||
          ((uint)(CONCAT12((uVar3 & 1) != 0,(uint)int_kind_limits[3].max + 1) >> 1) & (uint)pvVar1)
          != 0) {
        a1 = (void *)CONCAT22(~int_kind_limits[3].max._2_2_ | uVar2,
                              (void *)(~(uint)int_kind_limits[3].max | (uint)pvVar1));
      }
      break;
    case 0x31d37:
      a1 = (void *)CONCAT22(a1._2_2_ & int_kind_limits[3].max._2_2_,
                            (void *)((uint)(void *)a1 & (uint)int_kind_limits[3].max));
      break;
    case 0x31d4d:
      pvVar1 = (void *)((uint)(void *)a1 & (uint)int_kind_limits[5].max);
      uVar2 = a1._2_2_ & int_kind_limits[5].max._2_2_;
      a1 = (void *)CONCAT22(uVar2,pvVar1);
      uVar3 = int_kind_limits[5].max._2_2_ + (0xfffe < (uint)int_kind_limits[5].max);
      if (((int)uVar3 >> 1 & uVar2) != 0 ||
          ((uint)(CONCAT12((uVar3 & 1) != 0,(uint)int_kind_limits[5].max + 1) >> 1) & (uint)pvVar1)
          != 0) {
        a1 = (void *)CONCAT22(~int_kind_limits[5].max._2_2_ | uVar2,
                              (void *)(~(uint)int_kind_limits[5].max | (uint)pvVar1));
      }
      break;
    case 0x31d95:
      a1 = (void *)CONCAT22(a1._2_2_ & int_kind_limits[5].max._2_2_,
                            (void *)((uint)(void *)a1 & (uint)int_kind_limits[5].max));
    }
  }
  return (long)a1;
}


/* ---- build_member_access @ 2fbe:21d3  [verified] ---- */
/* s.m / p->m: looks up the member (E72 Undefined symbol), then build_member_ref. */

/* s.m / p->m: looks up the member (E72 Undefined symbol), then build_member_ref. */

Node * __stdcall16far build_member_access(Node *n,char *name)

{
  Type *pTVar1;
  Member *pMVar2;
  Type *pTVar3;
  undefined2 uVar4;
  Member *pMVar5;
  Node *pNVar6;
  
  pTVar1 = ((Node *)n)->type->base;
  uVar4 = (undefined2)((ulong)pTVar1 >> 0x10);
  pTVar3 = (Type *)pTVar1;
                    /* WARNING: Load size is inaccurate */
  pMVar5 = lookup_struct_member
                     (name,(Tag *)CONCAT22(*(undefined2 *)((int)&pTVar3->tag + 2),pTVar3->tag),0);
  pMVar2 = (Member *)pMVar5;
  uVar4 = (undefined2)((ulong)pMVar5 >> 0x10);
  if (pMVar5 == (Member *)0x0) {
    error(0x48,(char *)name,name._2_2_);
    pNVar6 = new_null_node();
  }
  else {
                    /* WARNING: Load size is inaccurate */
    pNVar6 = build_member_ref(n,(Type *)CONCAT22(*(undefined2 *)((int)&pMVar2->type + 2),
                                                 pMVar2->type),pMVar2->offset);
  }
  return pNVar6;
}


/* ---- build_member_ref @ 2fbe:223c  [verified] ---- */
/* Member reference: address + offset, dereferenced; bit-fields become OP_BITFIELD. */

/* Member reference: address + offset, dereferenced; bit-fields become OP_BITFIELD. */

Node * __stdcall16far build_member_ref(Node *n,Type *t,int a1)

{
  Type *pTVar1;
  byte a1_00;
  undefined2 uVar2;
  Type *pTVar3;
  Node *pNVar4;
  
  pTVar3 = ((Node *)n)->type;
  a1_00 = ((Type *)pTVar3)->flags & 0xf;
  if (a1_00 == 6) {
    a1_00 = 5;
  }
  pTVar3 = make_pointer_type_temp(t,a1_00);
  n = convert_expr(n,pTVar3,1,0,0);
  if (a1 != 0) {
    pNVar4 = make_int_const((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),(ulong)(uint)a1);
    pNVar4 = make_add_node(pTVar3,n,pNVar4);
    n = fold_tree(pNVar4);
  }
  n = build_expr(0x2b,n,(Node *)0x0);
  uVar2 = (undefined2)((ulong)n >> 0x10);
  if (((Node *)n)->kind == TK_BITFIELD) {
    pTVar3 = ((Node *)n)->type;
    uVar2 = (undefined2)((ulong)pTVar3 >> 0x10);
    pTVar1 = (Type *)pTVar3;
                    /* WARNING: Load size is inaccurate */
    n = make_bitfield_node((Type *)CONCAT22(*(undefined2 *)((int)&pTVar1->base + 2),pTVar3->base),n,
                           (uchar)pTVar1->dim,(uchar)pTVar1->pad6);
  }
  return n;
}


/* ---- build_call_expr @ 2fbe:232d  [inferred] ---- */
/* Name inferred from: E97 Call of non-function, W191/W188 call with no prototype */

/* Name inferred from: E97 Call of non-function, W191/W188 call with no prototype */

Node * __stdcall16far build_call_expr(Node *n1,Node *n2)

{
  Type *pTVar1;
  undefined4 uVar2;
  void *pvVar3;
  bool bVar4;
  undefined1 uVar5;
  Node *pNVar6;
  void *pvVar7;
  undefined2 uVar8;
  uint uVar9;
  Node *pNVar10;
  int a3;
  int a2;
  undefined1 uVar11;
  int local_e;
  int local_c;
  Type *local_a;
  
  bVar4 = false;
  uVar8 = (undefined2)((ulong)n1 >> 0x10);
  pNVar6 = (Node *)n1;
  if (pNVar6->kind != TK_NONE) {
    pTVar1 = pNVar6->type;
    if (((*(byte *)((char)((Type *)pTVar1)->kind + 0x2fb1) & 0x14) == 0) ||
       (((Type *)pTVar1->base)->kind != TK_KIND_11)) {
      error(0x61);
      pNVar10 = new_null_node();
      return pNVar10;
    }
    if ((n1->op == OP_ADDR) && (pNVar6->left->op == OP_GLOBAL)) {
      local_a = pTVar1->base;
      n1 = pNVar6->left;
      uVar8 = (undefined2)((ulong)n1 >> 0x10);
      pNVar10 = ((Node *)n1)->left;
      uVar2._0_1_ = pNVar10->op;
      uVar2._1_1_ = pNVar10->kind;
      uVar2._2_2_ = *(undefined2 *)&pNVar10->type;
      local_e = (int)uVar2;
      pNVar10 = ((Node *)n1)->left;
      local_c = uVar2._2_2_;
      if (*(char *)((int)&((Node *)pNVar10)->left + 2) == '\r') {
        bVar4 = true;
      }
    }
    else {
      local_a = pTVar1->base;
      n1 = make_node('+',local_a,n1,(Node *)0x0);
      local_c = 0;
      local_e = 0;
    }
    pvVar3 = ((Type *)local_a)->tag;
    uVar9 = (uint)((ulong)pvVar3 >> 0x10);
    pvVar7 = (void *)pvVar3;
    arg_number = 1;
    if (((uint)pvVar7 | uVar9) == 0) {
      if (bVar4) {
        n2 = fold_tree(n2);
        pNVar10 = ((Node *)n1)->left;
        expand_intrinsic_call(*(int *)&((Node *)pNVar10)->right,n2);
      }
      else {
        n2 = check_struct_by_value(n2);
        if (n1->op == OP_GLOBAL) {
          warning(0xbf,local_e,(char)local_c);
        }
        else {
          warning(0xbc);
        }
      }
    }
    else {
      uVar11 = *(undefined1 *)((int)pvVar7 + 0x18);
      uVar5 = (undefined1)(((uint)pvVar7 | uVar9) >> 8);
      a2 = *(int *)((int)pvVar7 + 6);
      a3 = *(int *)((int)pvVar7 + 4);
      pNVar10 = check_struct_by_value(n2);
      n2 = check_too_few_args(CONCAT11(uVar5,uVar11),a2,a3,pNVar10,local_c,local_e);
    }
    n1 = make_node('6',local_a->base,n1,n2);
  }
  return n1;
}


/* ---- check_call_argument @ 2fbe:24db  [inferred] ---- */
/* Name inferred from: E84/E85 Type mismatch in parameter, E86 Extra parameter in call */

/* Name inferred from: E84/E85 Type mismatch in parameter, E86 Extra parameter in call */

long check_call_argument(int a1,char *a2,Node *n,int a3,int a4)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  long lVar5;
  
  if (n == (Node *)0x0) {
    n._2_2_ = 0;
    n._0_2_ = (Node *)0x0;
  }
  else {
    if (n->op == OP_ARGLIST) {
                    /* WARNING: Load size is inaccurate */
      lVar5 = check_call_argument(a1,a2,(Node *)CONCAT22(*(undefined2 *)
                                                          ((int)&((Node *)n)->left + 2),
                                                         ((Node *)n)->left),a3,a4);
      *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)lVar5 >> 0x10);
      *(int *)&((Node *)n)->left = (int)lVar5;
                    /* WARNING: Load size is inaccurate */
      lVar5 = check_call_argument(a1,a2,(Node *)CONCAT22(*(undefined2 *)
                                                          ((int)&((Node *)n)->right + 2),
                                                         ((Node *)n)->right),a3,a4);
      *(undefined2 *)((int)&((Node *)n)->right + 2) = (int)((ulong)lVar5 >> 0x10);
      *(int *)&((Node *)n)->right = (int)lVar5;
    }
    else {
      piVar1 = *(int **)a2;
      iVar4 = (int)((ulong)piVar1 >> 0x10);
      piVar3 = (int *)piVar1;
      if (piVar3 == (int *)0x0 && iVar4 == 0) {
        if ((char)a1 == '\0') {
          if (a4 == 0 && a3 == 0) {
            iVar4 = 0x56;
          }
          else {
            iVar4 = 0x57;
          }
          error(iVar4,a4,a3);
        }
      }
      else {
        iVar2 = piVar3[2];
        *(int *)((char *)a2 + 2) = piVar3[3];
        *(int *)a2 = iVar2;
        iVar2 = arg_matches_param(n,(void *)CONCAT22(piVar3[7],(void *)piVar3[6]));
        if (iVar2 == 0) {
          if (*piVar1 == 0 && piVar3[1] == 0) {
            if (a4 == 0 && a3 == 0) {
              iVar4 = 0x54;
            }
            else {
              iVar4 = 0x52;
            }
            error(iVar4,arg_number,a4,a3);
          }
          else {
            if (a4 == 0 && a3 == 0) {
              iVar2 = 0x55;
            }
            else {
              iVar2 = 0x53;
            }
            error(iVar2,*piVar1,piVar3[1],a4,a3);
          }
        }
        else {
          n = convert_expr(n,(Type *)CONCAT22(piVar3[7],(Type *)piVar3[6]),0,0x6b,0xa4);
        }
        arg_number = arg_number + 1;
      }
    }
  }
  return CONCAT22(n._2_2_,(Node *)n);
}


/* ---- check_too_few_args @ 2fbe:263c  [inferred] ---- */
/* Name inferred from: E80 Too few parameters in call */

/* Name inferred from: E80 Too few parameters in call */

Node * check_too_few_args(int a1,int a2,int a3,Node *n,int a4,int a5)

{
  int msgno;
  undefined2 unaff_SS;
  Node *pNVar1;
  
  pNVar1 = (Node *)check_call_argument(a1,(char *)CONCAT22(unaff_SS,&a3),n,a4,a5);
  if (a3 != 0 || a2 != 0) {
    if (a5 == 0 && a4 == 0) {
      msgno = 0x50;
    }
    else {
      msgno = 0x51;
    }
    error(msgno);
  }
  return pNVar1;
}


/* ---- is_zero_const @ 2fbe:268c  [verified] ---- */
/* 1 for the integer constant 0. */

/* 1 for the integer constant 0. */

int is_zero_const(void *a1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)a1 >> 0x10);
  if ((*(char *)a1 == '\x02') &&
     (*(int *)((int)(void *)a1 + 6) == 0 && *(int *)((int)(void *)a1 + 8) == 0)) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- optimize_far_pointers @ 2fbe:26ad  [inferred] ---- */
/* Turns far-pointer arithmetic into near when the segment is known to be DS. */

/* Turns far-pointer arithmetic into near when the segment is known to be DS. */

void __stdcall16far optimize_far_pointers(Node *n)

{
  int iVar1;
  Type *pTVar2;
  
  if (ds_not_dgroup == 0) {
    iVar1 = far_ptr_segment_known(n);
    if (iVar1 != 0) {
      pTVar2 = ((Node *)n)->type;
                    /* WARNING: Load size is inaccurate */
      pTVar2 = make_pointer_type_temp
                         ((Type *)CONCAT22(*(undefined2 *)((int)&((Type *)pTVar2)->base + 2),
                                           pTVar2->base),(uchar)iVar1);
      retype_far_to_near(n,pTVar2);
    }
  }
  return;
}


/* ---- retype_far_to_near @ 2fbe:26ed  [inferred] ---- */
/* Recursive helper for optimize_far_pointers. */

/* Recursive helper for optimize_far_pointers. */

void retype_far_to_near(Node *n,Type *t)

{
  int iVar1;
  
  if (n == (Node *)0x0) {
    return;
  }
  if (((Node *)n)->kind != TK_PTR_FAR_B) {
    return;
  }
  *(undefined2 *)((int)&((Node *)n)->type + 2) = t._2_2_;
  *(Type **)&((Node *)n)->type = (Type *)t;
  ((Node *)n)->kind = ((Type *)t)->kind;
  iVar1 = (int)(char)n->op;
  if (iVar1 == 8) {
    return;
  }
  if (iVar1 < 9) {
    if (iVar1 - 1U < 7) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)
             *(undefined2 *)
              ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x123 + (iVar1 - 1U) * 2)) {
      case 0x3237b:
        goto override_jmp_2fbe_273c_case_0;
      }
    }
override_jmp_2fbe_273c_case_5:
                    /* WARNING: Load size is inaccurate */
    retype_far_to_near((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                        ((Node *)n)->left),t);
  }
  else {
    if (iVar1 == 0x2d) {
      return;
    }
    if (iVar1 < 0x2e) {
      if (iVar1 == 9) {
        return;
      }
      if (iVar1 == 0x2b) {
        return;
      }
      if (iVar1 == 0x2c) {
        return;
      }
      goto override_jmp_2fbe_273c_case_5;
    }
    if (iVar1 == 0x35) {
      return;
    }
    if (iVar1 != 0x38) goto override_jmp_2fbe_273c_case_5;
  }
                    /* WARNING: Load size is inaccurate */
  retype_far_to_near((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                      ((Node *)n)->right),t);
override_jmp_2fbe_273c_case_0:
  return;
}


/* ---- far_ptr_segment_known @ 2fbe:279f  [inferred] ---- */
/* Recursive: is the far pointer's segment provably DS (near symbols). */

/* Recursive: is the far pointer's segment provably DS (near symbols). */

int far_ptr_segment_known(Node *n)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  if (((n == (Node *)0x0) || (((Node *)n)->kind != TK_PTR_FAR_B)) ||
     ((((Type *)((Node *)n)->type)->flags & 7) == 6)) goto override_jmp_2fbe_27e4_case_0;
  uVar1 = (int)(char)n->op - 1;
  if (uVar1 < 0x38) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)
           *(undefined2 *)((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x1cb + uVar1 * 2)
          ) {
    case 0x32439:
      if ((((Type *)((Node *)n)->type)->flags & 0xf) != 6) {
        if (((Node *)n)->left->op == OP_GLOBAL) {
                    /* WARNING: Load size is inaccurate */
          iVar3 = symbol_is_near((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                                  ((Node *)n)->left));
          if (iVar3 == 0) {
            return 7;
          }
        }
        else if ((((Node *)n)->left->op != OP_CALL) && (((Node *)n)->left->op != OP_DEREF)) {
          return 3;
        }
      }
      break;
    case 0x32497:
                    /* WARNING: Load size is inaccurate */
      iVar3 = far_ptr_segment_known
                        ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                          ((Node *)n)->left));
                    /* WARNING: Load size is inaccurate */
      if ((iVar3 != 0) &&
         (iVar2 = far_ptr_segment_known
                            ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                              ((Node *)n)->right)), iVar2 == iVar3))
      goto LAB_2fbe_2907;
      break;
    case 0x324c1:
      goto override_jmp_2fbe_27e4_case_5;
    case 0x324d9:
      goto override_jmp_2fbe_27e4_case_55;
    }
override_jmp_2fbe_27e4_case_0:
    iVar3 = 0;
  }
  else {
override_jmp_2fbe_27e4_case_5:
                    /* WARNING: Load size is inaccurate */
    iVar3 = far_ptr_segment_known
                      ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                        ((Node *)n)->left));
    if (iVar3 == 0) {
override_jmp_2fbe_27e4_case_55:
                    /* WARNING: Load size is inaccurate */
      iVar3 = far_ptr_segment_known
                        ((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                          ((Node *)n)->right));
      return iVar3;
    }
  }
LAB_2fbe_2907:
  return iVar3;
}


/* ---- make_add_node @ 2fbe:290c  [verified] ---- */
/* make_node(OP_ADD, type, left, right). */

/* make_node(OP_ADD, type, left, right). */

Node * make_add_node(Type *t,Node *n1,Node *n2)

{
  Node *pNVar1;
  
  pNVar1 = make_node('\r',t,n1,n2);
  return pNVar1;
}


/* ---- is_simple_operand @ 2fbe:292d  [verified] ---- */
/* 1 for OP_LABEL, OP_08, OP_AUTO, OP_GLOBAL, OP_DEREF leaves. */

/* 1 for OP_LABEL, OP_08, OP_AUTO, OP_GLOBAL, OP_DEREF leaves. */

int __stdcall16far is_simple_operand(Node *n)

{
  int iVar1;
  
  if ((((n->op == OP_LABEL) || (n->op == OP_08)) || (n->op == OP_AUTO)) ||
     ((n->op == OP_GLOBAL || (n->op == OP_DEREF)))) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- struct_has_const_member @ 2fbe:295c  [verified] ---- */
/* 1 if a struct type has a member with the given flag (0x40 const). */

/* 1 if a struct type has a member with the given flag (0x40 const). */

int struct_has_const_member(long a1,uchar a2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int local_6;
  
  uVar2 = *(undefined4 *)((int)a1 + 8);
  uVar2 = *(undefined4 *)((int)uVar2 + 4);
  local_6 = (int)uVar2;
  iVar3 = (int)((ulong)uVar2 >> 0x10);
  while( true ) {
    if (local_6 == 0 && iVar3 == 0) {
      return 0;
    }
    if ((a2 & *(byte *)((int)*(undefined4 *)(local_6 + 0xc) + 5)) != 0) break;
    puVar1 = (undefined4 *)(local_6 + 4);
    local_6 = (int)*puVar1;
    iVar3 = (int)((ulong)*puVar1 >> 0x10);
  }
  return 1;
}

