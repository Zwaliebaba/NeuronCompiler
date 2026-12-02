/* branch.c - module in code segment 2b7c of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_branch_true @ 2b7c:000b  [inferred] ---- */
/* Compare-and-branch for a relational node (ops 0x22..0x27): long compares via gen_long_compare_branch, others via gen_compare + backend slot 20. */

/* WARNING: Switch with 1 destination removed at 0x0002b7ed */
/* Compare-and-branch for a relational node (ops 0x22..0x27): long compares via
   gen_long_compare_branch, others via gen_compare + backend slot 20. */

void __stdcall16far gen_branch_true(Node *cond,Label *target)

{
  Node *pNVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  Node *local_a;
  Node *local_6;
  
  iVar2 = (int)(char)cond->op;
  if (iVar2 - 0x22U < 6) {
                    /* WARNING: Switch is manually overridden */
    uVar5 = 0x2000;
    pNVar1 = ((Node *)cond)->left;
    local_6 = ((Node *)cond)->right;
    if ((pNVar1->op == OP_ICONST) ||
       ((local_a = pNVar1, '\0' < *(char *)&((Node *)cond)->type && (pNVar1->op != OP_REGVAR)))) {
      uVar5 = 0x2212;
      iVar2 = swap_relop(iVar2);
      local_a = local_6;
      local_6 = pNVar1;
    }
    uVar4 = (undefined2)((ulong)local_a >> 0x10);
    iVar3 = (int)(char)((Node *)local_a)->kind;
    if (((iVar3 == 8) || (iVar3 == 9)) ||
       ((iVar3 == 0xb && ((*(byte *)((int)&((Node *)local_a)->type + 1) & 0xf) != 6)))) {
      gen_long_compare_branch(iVar2,local_a,local_6,target._2_2_,(int)(Label *)target);
    }
    else {
      iVar2 = gen_compare(iVar2,local_a,local_6);
      (*(void *)backend.emit_cond_jump)(uVar5,target,iVar3,iVar2);
    }
  }
  else {
    gen_test_zero(cond);
    (*(void *)backend.emit_cond_jump)
              ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x55e,target,
               (int)(char)((Node *)cond)->kind,0x23);
  }
  return;
}


/* ---- gen_branch_false @ 2b7c:011d  [inferred] ---- */
/* Inverts a relational op (stmtgen_2212_0c56) and branches; non-relational values are tested against zero. */

/* WARNING: Switch with 1 destination removed at 0x0002b8f3 */
/* Inverts a relational op (stmtgen_2212_0c56) and branches; non-relational values are tested
   against zero. */

void __stdcall16far gen_branch_false(Node *cond,Label *target)

{
  NodeOp NVar1;
  
  if ((int)(char)cond->op - 0x22U < 6) {
                    /* WARNING: Switch is manually overridden */
    NVar1 = invert_relop((int)(char)cond->op);
    cond->op = NVar1;
    gen_branch_true(cond,target);
  }
  else {
    gen_test_zero(cond);
    (*(void *)backend.emit_cond_jump)
              ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x55e,target,
               (int)(char)((Node *)cond)->kind,0x22);
  }
  return;
}


/* ---- gen_test_zero @ 2b7c:018b  [verified] ---- */
/* Sets flags from a value: test/cmp for integers, ftst/fstsw/sahf for floats. */

/* Sets flags from a value: test/cmp for integers, ftst/fstsw/sahf for floats. */

void gen_test_zero(Node *n)

{
  Node **ppNVar1;
  uint uVar2;
  int iVar3;
  Node *pNVar4;
  undefined2 uVar5;
  undefined2 unaff_SS;
  Node *pNVar6;
  Node *pNVar7;
  undefined4 local_a;
  undefined4 local_6;
  
  uVar5 = (undefined2)((ulong)n >> 0x10);
  pNVar4 = (Node *)n;
  uVar2 = (int)(char)pNVar4->kind - 1;
  if (0xd < uVar2) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x1ac)) {
  case 0x2b988:
    pNVar7 = gen_simple_operand(n,-0x7ff8);
    if (pNVar7->op == OP_REGVAR) {
      gen_insn(0xda,0x32,(long)pNVar7,(long)pNVar7);
    }
    else {
      pNVar6 = get_reg(-0x7fee,-0x7fee,'\x03');
      release_operand(pNVar6);
      gen_insn(0xca,0x24,(long)pNVar6,(long)pNVar7);
      gen_insn(0xcb,0x32,(long)pNVar6,(long)pNVar7);
    }
    release_operand(pNVar7);
    break;
  case 0x2ba21:
    if (n->op == OP_AND) {
      pNVar7 = pNVar4->right;
      local_6._0_2_ = (Node *)pNVar7;
      local_6._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
      pNVar6 = pNVar4->left;
      local_a._0_2_ = (Node *)pNVar6;
      local_a._2_2_ = (undefined2)((ulong)pNVar6 >> 0x10);
      if (*(char *)&pNVar4->type < '\0') {
        pNVar7 = gen_word_operand(pNVar7,-0x7fed);
        local_6._0_2_ = (Node *)pNVar7;
        local_6._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        pNVar7 = gen_simple_operand((Node *)CONCAT22(local_a._2_2_,(Node *)local_a),-0x7fed);
        local_a._0_2_ = (Node *)pNVar7;
        local_a._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        gen_binary_operands((Node **)CONCAT22(unaff_SS,&local_6),-0x7fed,
                            (Node **)CONCAT22(unaff_SS,&local_a),-0x7fed);
      }
      else {
        pNVar7 = gen_word_operand(pNVar6,-0x7fed);
        local_a._0_2_ = (Node *)pNVar7;
        local_a._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        pNVar7 = gen_simple_operand((Node *)CONCAT22(local_6._2_2_,(Node *)local_6),-0x7fed);
        local_6._0_2_ = (Node *)pNVar7;
        local_6._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        gen_binary_operands((Node **)CONCAT22(unaff_SS,&local_a),-0x7fed,
                            (Node **)CONCAT22(unaff_SS,&local_6),-0x7fed);
        uVar5 = local_a._2_2_;
        pNVar4 = (Node *)local_a;
        local_a._0_2_ = (Node *)local_6;
        local_a._2_2_ = local_6._2_2_;
        local_6._2_2_ = uVar5;
        local_6._0_2_ = pNVar4;
      }
      gen_op_n_n(I_TEST,(Node *)CONCAT22(local_a._2_2_,(Node *)local_a),
                 (Node *)CONCAT22(local_6._2_2_,(Node *)local_6));
LAB_2b7c_047a:
      release_operand((Node *)CONCAT22(local_a._2_2_,(Node *)local_a));
      release_operand((Node *)CONCAT22(local_6._2_2_,(Node *)local_6));
      return;
    }
    iVar3 = flags_set_by_value(n);
    if (iVar3 == 0) {
      n = gen_simple_operand(n,-0x7fed);
      gen_op_n_i(I_CMP,n,0);
LAB_2b7c_04d1:
      release_operand(n);
      return;
    }
    goto LAB_2b7c_04df;
  case 0x2bb54:
    if (n->op == OP_AND) {
      pNVar7 = pNVar4->right;
      local_6._0_2_ = (Node *)pNVar7;
      local_6._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
      pNVar6 = pNVar4->left;
      local_a._0_2_ = (Node *)pNVar6;
      local_a._2_2_ = (undefined2)((ulong)pNVar6 >> 0x10);
      if (*(char *)&pNVar4->type < '\0') {
        pNVar7 = gen_word_operand(pNVar7,-0x7ffe);
        local_6._0_2_ = (Node *)pNVar7;
        local_6._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        pNVar7 = gen_simple_operand((Node *)CONCAT22(local_a._2_2_,(Node *)local_a),-0x7ffe);
        local_a._0_2_ = (Node *)pNVar7;
        local_a._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        gen_binary_operands((Node **)CONCAT22(unaff_SS,&local_6),-0x7ffe,
                            (Node **)CONCAT22(unaff_SS,&local_a),-0x7ffe);
      }
      else {
        pNVar7 = gen_word_operand(pNVar6,-0x7ffe);
        local_a._0_2_ = (Node *)pNVar7;
        local_a._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        pNVar7 = gen_simple_operand((Node *)CONCAT22(local_6._2_2_,(Node *)local_6),-0x7ffe);
        local_6._0_2_ = (Node *)pNVar7;
        local_6._2_2_ = (undefined2)((ulong)pNVar7 >> 0x10);
        gen_binary_operands((Node **)CONCAT22(unaff_SS,&local_a),-0x7ffe,
                            (Node **)CONCAT22(unaff_SS,&local_6),-0x7ffe);
        uVar5 = local_a._2_2_;
        pNVar4 = (Node *)local_a;
        local_a._2_2_ = local_6._2_2_;
        local_a._0_2_ = (Node *)local_6;
        local_6._2_2_ = uVar5;
        local_6._0_2_ = pNVar4;
      }
      gen_op_nlo_nlo(I_LEA|I_FISTP_15,(Node *)CONCAT22(local_a._2_2_,(Node *)local_a),
                     (Node *)CONCAT22(local_6._2_2_,(Node *)local_6));
      goto LAB_2b7c_047a;
    }
    iVar3 = flags_set_by_value(n);
    if (iVar3 == 0) {
      n = gen_simple_operand(n,-0x7ffe);
      gen_insn(0xd4,0x50,(long)n,0);
      goto LAB_2b7c_04d1;
    }
LAB_2b7c_04df:
    if ((iVar3 == 1) || (iVar3 == 3)) {
      gen_expr_root(n);
    }
    else {
      gen_expr_discard(n);
    }
    break;
  case 0x2bcb9:
    pNVar7 = gen_value(n,-0x7f80);
    release_operand(pNVar7);
    gen_op(I_FTST);
    pNVar7 = ref_flags8087();
    uVar5 = (undefined2)((ulong)pNVar7 >> 0x10);
    gen_op_n(I_FSTSW,pNVar7);
    gen_op(I_FSTP_13);
    ((Node *)pNVar7)->kind = TK_CHAR;
    ppNVar1 = &((Node *)pNVar7)->right;
    *(int *)ppNVar1 = *(int *)ppNVar1 + 1;
    gen_op_r_n(I_LEA|I_FISTP,0x12,pNVar7);
    gen_op(I_SAHF);
  }
  return;
}


/* ---- gen_long_compare_branch @ 2b7c:0566  [inferred] ---- */
/* 32-bit compare: high words then low words with an extra label. */

/* 32-bit compare: high words then low words with an extra label. */

void gen_long_compare_branch(int a1,Node *n1,Node *n2,int a2,int a3)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  Label *label;
  
  iVar1 = a1;
  iVar2 = (int)(char)((Node *)n1)->kind;
  uVar3 = (undefined2)((ulong)n2 >> 0x10);
  if (n2->op == OP_ICONST) {
    if ((*(int *)&((Node *)n2)->left == 0 && *(int *)((int)&((Node *)n2)->left + 2) == 0) &&
       ((a1 == 0x22 || (a1 == 0x23)))) {
      gen_test_zero(n1);
      (*(void *)backend.emit_cond_jump)
                ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x55e,a3,a2,9,iVar1);
      return;
    }
    n1 = gen_simple_operand(n1,-0x7ff8);
  }
  else {
    n1 = gen_value(n1,-0x7ff8);
    n2 = gen_simple_operand(n2,-0x7ff8);
    gen_binary_operands((Node **)CONCAT22(unaff_SS,&n1),-0x7ff8,(Node **)CONCAT22(unaff_SS,&n2),
                        -0x7ff8);
  }
  label = new_label_with_buf();
  release_operand(n1);
  release_operand(n2);
  gen_op_nhi_nhi(I_CMP,n1,n2);
  if (iVar1 - 0x22U < 6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((iVar1 - 0x22U) * 2 + 0x657)) {
    case 0x2be23:
      (*(void *)backend.emit_cond_jump)(0x2000,a3,a2,iVar2,iVar1);
    case 0x2be2f:
      (*(void *)backend.emit_cond_jump)(0x2000,label,iVar2,0x23);
      break;
    case 0x2be40:
      (*(void *)backend.emit_cond_jump)(0x2000,a3,a2,iVar2,iVar1);
      break;
    case 0x2be4e:
      (*(void *)backend.emit_cond_jump)(0x2000,a3,a2,iVar2,0x25);
      (*(void *)backend.emit_cond_jump)(0x2000,label,iVar2,0x24);
      break;
    case 0x2be6e:
      (*(void *)backend.emit_cond_jump)(0x2000,a3,a2,iVar2,0x24);
      (*(void *)backend.emit_cond_jump)(0x2000,label,iVar2,0x25);
    }
  }
  gen_op_nlo_nlo(I_CMP,n1,n2);
  (*(void *)backend.emit_cond_jump)(0x104e,a3,a2,9,iVar1);
  code_label(label);
  return;
}


/* ---- gen_compare @ 2b7c:0703  [verified] ---- */
/* Emits cmp / fcomp(p)+fstsw+sahf for a relational node; returns the condition to branch on. */

/* Emits cmp / fcomp(p)+fstsw+sahf for a relational node; returns the condition to branch on. */

int gen_compare(int a1,Node *n1,Node *n2)

{
  Node **ppNVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 uVar7;
  undefined2 unaff_SS;
  Node *pNVar8;
  
  iVar4 = a1;
  uVar7 = (undefined2)((ulong)n1 >> 0x10);
  uVar2 = (int)(char)((Node *)n1)->kind - 1;
  if (0xd < uVar2) {
    return a1;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x727)) {
  case 0x2bf03:
    iVar3 = const_operand_class(n2);
    if (iVar3 == 0) {
      n1 = gen_force_word_reg(n1,-0x7fed);
      n2 = gen_simple_operand(n2,-0x7fed);
      gen_binary_operands((Node **)CONCAT22(unaff_SS,&n1),-0x7fed,(Node **)CONCAT22(unaff_SS,&n2),
                          -0x7fed);
    }
    else {
      uVar7 = (undefined2)((ulong)n2 >> 0x10);
      if ((n2->op == OP_ICONST) &&
         (*(int *)&((Node *)n2)->left == 0 && *(int *)((int)&((Node *)n2)->left + 2) == 0)) {
        if ((n1->op == OP_AND) &&
           ((((Node *)n1)->left->op == OP_REGVAR &&
            (*(int *)&((Node *)((Node *)n1)->left)->right == 0x1a)))) {
          iVar4 = simplify_bit_test(iVar4,n1);
          return iVar4;
        }
LAB_2b7c_0846:
        gen_test_zero(n1);
        return iVar4;
      }
      n1 = gen_simple_operand(n1,-0x7fed);
    }
    gen_op_n_n(I_CMP,n1,n2);
    release_operand(n1);
    release_operand(n2);
    break;
  case 0x2bfe4:
    iVar3 = const_operand_class(n2);
    if (iVar3 == 0) {
      n1 = gen_value(n1,-0x7ffe);
      n2 = gen_simple_operand(n2,-0x7ffe);
      gen_binary_operands((Node **)CONCAT22(unaff_SS,&n1),-0x7ffe,(Node **)CONCAT22(unaff_SS,&n2),
                          -0x7ffe);
    }
    else {
      uVar7 = (undefined2)((ulong)n2 >> 0x10);
      if ((n2->op == OP_ICONST) &&
         (*(int *)&((Node *)n2)->left == 0 && *(int *)((int)&((Node *)n2)->left + 2) == 0))
      goto LAB_2b7c_0846;
      n1 = gen_simple_operand(n1,-0x7ffe);
    }
    gen_op_nlo_nlo(I_LEA|I_FILD,n1,n2);
    release_operand(n2);
    release_operand(n1);
    break;
  case 0x2c098:
    iVar3 = is_simple_operand(n2);
    if (iVar3 == 0) goto override_jmp_2b7c_0722_case_13;
    n1 = gen_value(n1,-0x7f80);
    n2 = gen_operand(n2);
    release_operand(n2);
    if (n1->op == OP_REGVAR) {
      release_operand(n1);
    }
    else {
      gen_fpu_load_ldouble();
    }
    gen_op_n(I_FCOMP,n2);
    goto LAB_2b7c_0997;
  case 0x2c100:
override_jmp_2b7c_0722_case_13:
    n2 = gen_value(n2,-0x7f80);
    pNVar8 = gen_value(n1,-0x7f80);
    release_operand(pNVar8);
    if (n2->op == OP_REGVAR) {
      release_operand(n2);
    }
    else {
      gen_fpu_load_ldouble();
      iVar4 = swap_relop(iVar4);
    }
    gen_op(I_FCOMPP);
LAB_2b7c_0997:
    pNVar8 = ref_flags8087();
    uVar7 = (undefined2)((ulong)pNVar8 >> 0x10);
    gen_op_n(I_FSTSW,pNVar8);
    gen_op(I_FWAIT);
    ((Node *)pNVar8)->kind = TK_CHAR;
    ppNVar1 = &((Node *)pNVar8)->right;
    *(int *)ppNVar1 = *(int *)ppNVar1 + 1;
    gen_op_r_n(I_LEA|I_FISTP,0x12,pNVar8);
    gen_op(I_SAHF);
    break;
  case 0x2c1a1:
    uVar2 = (uint)*(char *)&((Node *)n1)->type;
    uVar5 = (int)uVar2 >> 0xf;
    uVar6 = (int)*(char *)&((Node *)n2)->type >> 0xf;
    if ((int)(((int)*(char *)&((Node *)n2)->type ^ uVar6) - uVar6) < (int)((uVar2 ^ uVar5) - uVar5))
    {
      n1 = gen_value(n1,0x16);
      n2 = gen_value(n2,0x17);
      gen_binary_operands((Node **)CONCAT22(unaff_SS,&n1),0x16,(Node **)CONCAT22(unaff_SS,&n2),0x17)
      ;
    }
    else {
      n2 = gen_value(n2,0x17);
      n1 = gen_value(n1,0x16);
      gen_binary_operands((Node **)CONCAT22(unaff_SS,&n2),0x17,(Node **)CONCAT22(unaff_SS,&n1),0x16)
      ;
    }
    release_operand(n1);
    release_operand(n2);
    (*(void *)backend.emit_call)(0x21ab,0x499a,0x3420);
  }
  return iVar4;
}


/* ---- simplify_bit_test @ 2b7c:0aad  [inferred] ---- */
/* (x & 2^n) ==/!= 0 -> a single-byte test; returns a new condition code. */

/* (x & 2^n) ==/!= 0 -> a single-byte test; returns a new condition code. */

int simplify_bit_test(int a1,Node *n)

{
  Node *pNVar1;
  uint uVar2;
  undefined2 uVar3;
  
  if ((a1 == 0x22) || (a1 == 0x23)) {
    pNVar1 = ((Node *)n)->right;
    uVar3 = (undefined2)((ulong)pNVar1 >> 0x10);
    if ((pNVar1->op == OP_ICONST) &&
       ((uVar2 = log2_exact(CONCAT22(*(undefined2 *)((int)&((Node *)pNVar1)->left + 2),
                                     *(undefined2 *)&((Node *)pNVar1)->left)), -1 < (int)uVar2 &&
        (uVar2 < 0xc)))) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0xb04)) {
      case 0x2c2dc:
        if (a1 == 0x22) {
          return 0x26;
        }
        return 0x25;
      case 0x2c2eb:
        if (a1 == 0x22) {
          return 0x2d;
        }
        return 0x2c;
      case 0x2c2fa:
        if (a1 == 0x22) {
          return 0x23;
        }
        return 0x22;
      case 0x2c309:
        if (a1 == 0x22) {
          return 0x2b;
        }
        return 0x2a;
      case 0x2c318:
        if (a1 == 0x22) {
          return 0x29;
        }
        return 0x28;
      }
    }
  }
  gen_test_zero(n);
  return a1;
}

