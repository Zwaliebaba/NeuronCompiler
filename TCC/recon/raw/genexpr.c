/* genexpr.c - module in code segment 1abb of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_expr_node @ 1abb:0006  [verified] ---- */
/* Main expression code generator: dispatch on (op, kind) via table 3420:1CA0 (19 kinds per op), 81 cases. E0 Irreducible expression tree. */

/* WARNING: Type propagation algorithm not settling */
/* Main expression code generator: dispatch on (op, kind) via table 3420:1CA0 (19 kinds per op), 81
   cases. E0 Irreducible expression tree. */

int __stdcall16far gen_expr_node(Node **pn,int mask)

{
  TypeKind TVar1;
  uint uVar2;
  Insn insn;
  int iVar3;
  undefined2 uVar4;
  Node *pNVar5;
  Node *pNVar6;
  Node *pNVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  undefined2 unaff_SS;
  Type *type;
  long lVar11;
  Node *pNVar12;
  int iVar13;
  undefined1 uVar14;
  undefined1 uVar15;
  undefined4 uStack_2a;
  undefined4 uStack_26;
  undefined4 uStack_22;
  undefined4 uStack_1e;
  undefined4 local_1a;
  undefined4 local_16;
  Insn IStack_12;
  uint uStack_10;
  Label *pLStack_e;
  Label *pLStack_a;
  undefined4 local_6;
  
  local_6 = *pn;
  uVar8 = (undefined2)((ulong)local_6 >> 0x10);
  pNVar5 = (Node *)local_6;
  local_1a = pNVar5->left;
  pNVar6 = (Node *)local_1a;
  uVar10 = (undefined2)((ulong)local_1a >> 0x10);
  local_16 = pNVar5->right;
  pNVar7 = (Node *)local_16;
  uVar9 = (undefined2)((ulong)local_16 >> 0x10);
  frame_reg_noted = 0;
  lVar11 = (ulong)(uint)(int)(char)local_6->op * 0x13;
  uVar4 = (undefined2)((ulong)lVar11 >> 0x10);
  uVar2 = *(byte *)((int)lVar11 + 0x1ca0 + (int)(char)pNVar5->kind) - 1;
  if (0x50 < uVar2) {
    frame_reg_noted = 0;
    return 1;
  }
                    /* WARNING: Switch is manually overridden */
  uVar14 = (undefined1)unaff_SS;
  uVar15 = (undefined1)((uint)unaff_SS >> 8);
  switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x75)) {
  case 0x1acc7:
    iVar3 = gen_convert(pn,mask);
    return iVar3;
  case 0x1acd4:
    __ld_to_float((void *)CONCAT13((char)((ulong)local_6 >> 0x18),
                                   CONCAT12((char)((ulong)local_6 >> 0x10),&pNVar5->left)),
                  (void *)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_26)));
    if ((mask & 8U) == 0) {
      (*(void *)backend.select_segment3)(200);
      IStack_12 = string_pool_size;
      for (iVar3 = 0; iVar3 < 4; iVar3 = iVar3 + 1) {
        omf_put_data_byte((uchar)*(undefined2 *)((int)&uStack_26 + iVar3));
      }
      uStack_2a = basic_type(0xc,0);
      local_6 = make_global_ref(uStack_2a,(char *)0x34202f8a);
      goto LAB_1abb_0288;
    }
    uStack_22._2_2_ = (undefined2)((ulong)local_6 >> 0x10);
    uStack_22._0_2_ = (Node *)local_6;
    local_6->op = OP_ICONST;
    ((Node *)uStack_22)->kind = TK_LONG;
    *(undefined2 *)((int)&((Node *)uStack_22)->left + 2) = uStack_26._2_2_;
    *(Type **)&((Node *)uStack_22)->left = (Type *)uStack_26;
    goto LAB_1abb_015f;
  case 0x1ad99:
    (*(void *)backend.select_segment3)(0);
    IStack_12 = string_pool_size;
    __ld_to_double((void *)CONCAT13((char)((ulong)local_6 >> 0x18),
                                    CONCAT12((char)((ulong)local_6 >> 0x10),&((Node *)local_6)->left
                                            )),(void *)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_2a)))
    ;
    for (iVar3 = 0; iVar3 < 8; iVar3 = iVar3 + 1) {
      omf_put_data_byte((uchar)*(undefined2 *)((int)&uStack_2a + iVar3));
    }
    type = basic_type(0xd,0);
    local_6 = make_global_ref(type,(char *)0x34202f8a);
    goto LAB_1abb_0288;
  case 0x1adf1:
    (*(void *)backend.select_segment3)(0);
    IStack_12 = string_pool_size;
    for (iVar3 = 0; iVar3 < 10; iVar3 = iVar3 + 1) {
      omf_put_data_byte(*(uchar *)((int)&((Node *)local_6)->left + iVar3));
    }
    uStack_26 = basic_type(0xe,0);
    local_6 = make_global_ref(uStack_26,(char *)0x34202f8a);
LAB_1abb_0288:
    iVar3 = merge_string_literal(IStack_12);
    uVar10 = (undefined2)((ulong)local_6 >> 0x10);
    *(int *)&((Node *)local_6)->right = iVar3;
    *(undefined1 *)((int)&((Node *)local_6)->type + 2) = 0;
    (*(void *)backend.begin_code_segment)(0x7b);
    goto LAB_1abb_27de;
  case 0x1ae53:
    if (local_1a->op == OP_CALL) {
      fatal(0);
    }
    uStack_1e = get_reg(mask,-0x7ef8,'\v');
    *(undefined1 *)((int)&((Node *)uStack_1e)->type + 1) = 5;
    iVar3 = node_in_reg_class(uStack_1e,-0x7f00);
    if (iVar3 == 0) {
      if (local_1a->op == OP_GLOBAL) {
        gen_insn(0xd6,0x24,(long)uStack_1e,(long)local_1a);
        gen_insn(0xdf,0x24,(long)uStack_1e,(long)local_1a);
        goto LAB_1abb_0453;
      }
      gen_insn(0xdd,0x24,(long)uStack_1e,0xd);
    }
    else {
      if (local_1a->op == OP_GLOBAL) {
        IStack_12 = *(Insn *)&((Node *)local_1a)->right;
        gen_insn(0xd7,0x24,(long)uStack_1e,(long)local_1a);
        *(Insn *)&((Node *)local_1a)->right = IStack_12;
      }
      else {
        gen_insn(0xd5,0x24,(long)uStack_1e,0xd);
      }
      gen_insn(0xda,0x24,(long)uStack_1e,(long)uStack_1e);
      if (local_1a->op == OP_GLOBAL) goto LAB_1abb_035a;
    }
    gen_insn(0xd1,0x40,(long)uStack_1e,(long)local_1a);
    goto LAB_1abb_0453;
  case 0x1afa7:
    if (local_1a->op == OP_CALL) {
      fatal(0);
    }
    local_1a = gen_operand(local_1a);
    release_operand(local_1a);
    uStack_1e = get_reg(mask,-0x7fed,'\a');
    if (local_1a->op == OP_GLOBAL) {
LAB_1abb_035a:
      gen_insn(0xce,0x24,(long)uStack_1e,(long)local_1a);
    }
    else {
      gen_op_n_n(I_LEA,uStack_1e,local_1a);
    }
LAB_1abb_0453:
    *(undefined2 *)((int)(Node **)pn + 2) = uStack_1e._2_2_;
    *(Node **)pn = (Node *)uStack_1e;
    break;
  case 0x1b016:
    release_operand(local_6);
    uStack_22 = get_reg(mask,-1,((Node *)local_6)->kind);
    uVar10 = (undefined2)((ulong)uStack_22 >> 0x10);
    *(undefined2 *)((int)(Node **)pn + 2) = uVar10;
    *(Node **)pn = (Node *)uStack_22;
    uVar9 = (undefined2)((ulong)local_6 >> 0x10);
    pNVar5 = (Node *)local_6;
    if (*(int *)&pNVar5->right == 0x1a) {
      gen_op(I_PUSHF);
      gen_op_n(I_POP,uStack_22);
      return 1;
    }
    iVar3 = *(int *)&((Node *)uStack_22)->right;
    if (iVar3 == 9) {
LAB_1abb_04e9:
      uVar14 = 0x24;
      uVar15 = 0;
      pNVar12 = reg_lo_half(uStack_22);
      pNVar5 = (Node *)pNVar12;
      pNVar12 = reg_lo_half(local_6);
      gen_op_r_r(CONCAT11(uVar15,uVar14),(int)pNVar5,(int)(Node *)pNVar12);
    }
    else {
      if (9 < iVar3) {
        if ((iVar3 != 0x16) && (iVar3 != 0x17)) {
LAB_1abb_053c:
          if ((char)pNVar5->kind < '\x03') {
            gen_op_nlo_nlo(I_LEA|I_FISTP,uStack_22,local_6);
            return 1;
          }
          gen_op_n_n(I_MOV,uStack_22,local_6);
          return 1;
        }
        goto LAB_1abb_04e9;
      }
      if (iVar3 != 7) {
        if (iVar3 != 8) goto LAB_1abb_053c;
        goto LAB_1abb_04e9;
      }
      if (*(int *)&pNVar5->right != 0x17) goto LAB_1abb_04e9;
    }
    uVar14 = 0x24;
    uVar15 = 0;
    pNVar12 = reg_hi_half(uStack_22);
    pNVar5 = (Node *)pNVar12;
    pNVar12 = reg_hi_half(local_6);
    gen_op_r_r(CONCAT11(uVar15,uVar14),(int)pNVar5,(int)(Node *)pNVar12);
    pNVar12 = uStack_22;
    goto LAB_1abb_052b;
  case 0x1b124:
    local_1a = gen_operand(local_1a);
    pNVar12 = get_reg(mask,-0x7ff8,((Node *)local_6)->kind);
    uStack_22._0_2_ = (Node *)pNVar12;
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    release_operand(local_1a);
    uVar14 = 0x24;
    uVar15 = 0;
    pNVar12 = reg_hi_half((Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22));
    gen_op_r_nhi(CONCAT11(uVar15,uVar14),(int)(Node *)pNVar12,local_1a);
    uVar14 = 0x24;
    uVar15 = 0;
    pNVar12 = reg_lo_half((Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22));
    gen_op_r_nlo(CONCAT11(uVar15,uVar14),(int)(Node *)pNVar12,local_1a);
    gen_insn(0x12,(long)local_6,(long)local_1a,(long)local_16);
    gen_insn(0x9b,(long)local_6,(long)local_1a,(long)local_16);
    pNVar12 = (Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22);
    goto LAB_1abb_1446;
  case 0x1b1c8:
    local_16 = gen_word_operand(local_16,-0x7ff8);
    local_1a = gen_operand(local_1a);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),-0x7ff8,
                        (Node **)CONCAT22(unaff_SS,&local_1a),0);
    release_operand(local_16);
    gen_insn(0x12,(long)local_6,(long)local_1a,(long)local_16);
    gen_insn(0x9b,(long)local_6,(long)local_1a,(long)local_16);
    goto gen_expr_store_result;
  case 0x1b248:
    if (local_1a->op == (OP_REGVAR|OP_ICONST)) {
      uStack_22 = gen_value(local_1a,-0x7fee);
      gen_op_n(I_PUSH,uStack_22);
      gen_arith(local_6,uStack_22,local_16);
      gen_op_n_n(I_MOV,local_1a,uStack_22);
      gen_op_n(I_POP,uStack_22);
      pNVar12 = uStack_22;
    }
    else {
      if (local_1a->op == OP_BITFIELD) goto LAB_1abb_13e9;
      if ((mask & 0x8000U) == 0) {
        IStack_12 = reg_is_free(mask);
      }
      local_1a = gen_operand(local_1a);
      if ((((mask & 0x8000U) == 0) && (IStack_12 != 0)) && (iVar3 = reg_is_free(mask), iVar3 == 0))
      {
        mask = -0x7f9e;
      }
      pNVar12 = get_reg(mask,-0x7f9e,((Node *)local_6)->kind);
      uStack_22._0_2_ = (Node *)pNVar12;
      uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      release_operand(local_1a);
      gen_op_n_n(I_MOV,(Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),local_1a);
LAB_1abb_077d:
      gen_arith(local_6,local_1a,local_16);
      pNVar12 = (Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22);
    }
    goto LAB_1abb_1446;
  case 0x1b347:
    local_1a = gen_operand(local_1a);
    pNVar12 = get_reg(mask,-0x7ffa,((Node *)local_6)->kind);
    uStack_22._0_2_ = (Node *)pNVar12;
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    release_operand(local_1a);
    gen_op_nlo_nlo(I_MOV,(Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),local_1a);
    gen_insn(0x52,(long)local_6,(long)local_1a,(long)local_16);
    pNVar12 = (Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22);
    goto LAB_1abb_1446;
  case 0x1b3af:
    pNVar12 = gen_call(local_6);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    if ((((Node *)local_6)->kind == TK_STRUCT) && (mask == 3)) {
      gen_op_r_r(I_MOV,10,2);
      gen_op_r_r(I_MOV,3,1);
      release_operand((Node *)CONCAT13((char)((uint)*(undefined2 *)((int)(Node **)pn + 2) >> 8),
                                       CONCAT12((char)*(undefined2 *)((int)(Node **)pn + 2),
                                                *(undefined2 *)pn)));
      pNVar12 = get_reg(3,3,'\a');
      uVar10 = (undefined2)((ulong)pNVar12 >> 0x10);
      *(undefined2 *)((int)(Node **)pn + 2) = uVar10;
      *(Node **)pn = (Node *)pNVar12;
      *(undefined1 *)((int)&((Node *)pNVar12)->type + 2) = 10;
    }
    break;
  case 0x1b433:
    uStack_22 = get_reg(mask,-0x7ef8,'\v');
    gen_op_nlo(I_POP,uStack_22);
    gen_op_nhi(I_POP,uStack_22);
    pNVar12 = uStack_22;
    goto LAB_1abb_08d6;
  case 0x1b465:
    uStack_22 = get_reg(mask,-0x7d8d,'\a');
    gen_op_n(I_POP,uStack_22);
    pNVar12 = uStack_22;
LAB_1abb_08d6:
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    uStack_22._0_2_ = (Node *)pNVar12;
    *(undefined2 *)((int)(Node **)pn + 2) = uStack_22._2_2_;
    *(Node **)pn = (Node *)uStack_22;
LAB_1abb_052b:
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    uStack_22._0_2_ = (Node *)pNVar12;
    *(undefined1 *)((int)&((Node *)uStack_22)->type + 1) =
         *(undefined1 *)((int)&((Node *)local_6)->type + 1);
    break;
  case 0x1b499:
    uStack_22 = gen_operand(local_6);
    release_operand(uStack_22);
    local_6 = get_reg(mask,-0x7ef8,'\v');
    *(undefined1 *)((int)&((Node *)local_6)->type + 1) =
         *(undefined1 *)((int)&((Node *)uStack_22)->type + 1);
    iVar3 = node_in_reg_class(local_6,-0x7f00);
    if (iVar3 != 0) {
      gen_op_n_n(I_LES,local_6,uStack_22);
      goto LAB_1abb_27de;
    }
    goto LAB_1abb_0178;
  case 0x1b4fd:
    uStack_22 = get_reg(mask,-0x7ef8,'\v');
    *(undefined1 *)((int)&((Node *)uStack_22)->type + 1) =
         *(undefined1 *)((int)&((Node *)local_6)->type + 1);
    iVar3 = node_in_reg_class(uStack_22,-0x7f00);
    if (iVar3 == 0) {
      gen_op_nhi_nhi(I_MOV,uStack_22,local_6);
    }
    else {
      gen_insn(0xd3,0x24,(long)uStack_22,(long)local_6);
      gen_insn(0xe2,0x24,10,(long)uStack_22);
    }
    gen_op_nlo_nlo(I_MOV,uStack_22,local_6);
    pNVar12 = uStack_22;
    goto LAB_1abb_1446;
  case 0x1b594:
    uStack_22 = pNVar7->left;
    uStack_1e = pNVar7->right;
    pLStack_e = new_label_with_buf();
    pLStack_a = new_label_with_buf();
    spill_all_registers();
    cond_jump_false_simple(local_1a,pLStack_a);
    pNVar12 = gen_cond_expr(uStack_22,uStack_1e,pLStack_e,pLStack_a,mask);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    goto LAB_1abb_0bb5;
  case 0x1b605:
    uStack_22 = pNVar7->left;
    uStack_1e = pNVar7->right;
    pLStack_e = new_label_with_buf();
    pLStack_a = new_label_with_buf();
    spill_all_registers();
    cond_jump_false_simple(local_1a,pLStack_a);
    if (((Node *)local_6)->kind == TK_KIND_F) {
      gen_expr_discard(uStack_22);
    }
    else {
      uStack_22 = gen_value(uStack_22,mask);
    }
    code_jump(pLStack_e);
    code_label(pLStack_a);
    if (((Node *)local_6)->kind == TK_KIND_F) {
      gen_expr_discard(uStack_1e);
      *(undefined2 *)((int)(Node **)pn + 2) = 0;
      *(undefined2 *)pn = 0;
    }
    else {
      release_operand(uStack_22);
      pNVar12 = gen_value(uStack_1e,*(int *)&((Node *)uStack_22)->right);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
    }
    goto LAB_1abb_0bb5;
  case 0x1b6da:
    uStack_22 = pNVar7->left;
    uStack_1e = pNVar7->right;
    pLStack_e = new_label_with_buf();
    pLStack_a = new_label_with_buf();
    spill_all_registers();
    cond_jump_false_simple(local_1a,pLStack_a);
    pNVar12 = gen_value(uStack_22,-0x7f80);
    release_operand(pNVar12);
    code_jump(pLStack_e);
    code_label(pLStack_a);
    pNVar12 = gen_value(uStack_1e,-0x7f80);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
LAB_1abb_0bb5:
    code_label(pLStack_e);
    break;
  case 0x1b773:
    uStack_22 = pNVar6->left;
    local_16 = pNVar6->right;
    uVar10 = (undefined2)((ulong)local_16 >> 0x10);
    TVar1 = ((Node *)uStack_22)->kind;
    if (((('\x06' < (char)TVar1) || (local_1a->op != OP_NE)) || (local_16->op != OP_ICONST)) ||
       (*(int *)&((Node *)local_16)->left != 0 || *(int *)((int)&((Node *)local_16)->left + 2) != 0)
       ) goto override_jmp_1abb_0070_case_21;
    if ((char)TVar1 < '\x03') {
      local_1a = gen_value(uStack_22,-0x7ffd);
      gen_op_nlo(I_NEG,local_1a);
      gen_op_nlo_nlo(I_SBB,local_1a,local_1a);
      gen_op_nlo(I_INC,local_1a);
      if ('\x02' < (char)((Node *)local_6)->kind) {
        gen_op(I_CBW);
      }
      ((Node *)local_1a)->kind = TK_SHORT;
    }
    else {
      local_1a = gen_value(uStack_22,-0x7fed);
      gen_op_n(I_NEG,local_1a);
      gen_op_n_n(I_SBB,local_1a,local_1a);
      gen_op_n(I_INC,local_1a);
    }
    goto gen_expr_store_result;
  case 0x1b885:
override_jmp_1abb_0070_case_21:
    pNVar12 = make_int_const((Type *)CONCAT13((char)((uint)type_short._2_2_ >> 8),
                                              CONCAT12((char)type_short._2_2_,(Type *)type_short)),0
                            );
    uStack_22._0_2_ = (Node *)pNVar12;
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    uStack_1e = make_int_const((Type *)CONCAT13((char)((uint)type_short._2_2_ >> 8),
                                                CONCAT12((char)type_short._2_2_,(Type *)type_short))
                               ,1);
    uStack_22 = make_node('1',(Type *)CONCAT22(type_short._2_2_,(Type *)type_short),uStack_1e,
                          (Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22));
    pNVar12 = make_node('0',(Type *)CONCAT22(type_short._2_2_,(Type *)type_short),local_6,uStack_22)
    ;
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    break;
  case 0x1b8fd:
    if (mask == -1) {
      gen_expr_root(local_1a);
      *(undefined2 *)((int)(Node **)pn + 2) = 0;
      *(undefined2 *)pn = 0;
    }
    else {
      pNVar12 = gen_value(local_1a,mask);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
    }
    gen_expr_root(local_16);
    break;
  case 0x1b941:
    gen_expr_root(local_1a);
    goto LAB_1abb_2345;
  case 0x1b94f:
    if ((char)pNVar5->kind < '\x03') {
      IStack_12 = -0x7ffa;
    }
    else {
      IStack_12 = -0x7fed;
    }
    uStack_22 = local_16;
    uStack_1e = local_1a;
    if (*(char *)&pNVar5->type < '\0') {
      uStack_22 = local_1a;
      uStack_1e = local_16;
    }
    pNVar12 = gen_value(uStack_22,mask);
    uStack_22._0_2_ = (Node *)pNVar12;
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    uStack_1e = gen_operand_or_value(uStack_1e,IStack_12);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_22)),mask,
                        (Node **)CONCAT22(unaff_SS,&uStack_1e),IStack_12);
    release_operand(uStack_1e);
    *(undefined2 *)((int)(Node **)pn + 2) = uStack_22._2_2_;
    *(Node **)pn = (Node *)uStack_22;
    if ((char)((Node *)local_6)->kind < '\x03') {
      IStack_12 = 0x52;
    }
    else {
      IStack_12 = 0x49;
    }
    gen_insn(IStack_12,(long)local_6,(long)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),
             (long)uStack_1e);
    break;
  case 0x1ba18:
    if ((char)pNVar5->kind < '\x03') {
      IStack_12 = 0x8006;
    }
    else {
      IStack_12 = 0x8013;
    }
    if (*(char *)&pNVar5->type < '\0') {
      local_1a = gen_value(local_1a,mask);
      local_16 = gen_operand_or_value(local_16,IStack_12);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),mask,
                          (Node **)CONCAT22(unaff_SS,&local_16),IStack_12);
    }
    else {
      local_16 = gen_operand_or_value(local_16,IStack_12);
      if ((local_16->op == OP_DEREF) && ((mask & 2U) == 0)) {
        local_16 = gen_value(local_16,IStack_12);
      }
      local_1a = gen_value(local_1a,mask);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),IStack_12,
                          (Node **)CONCAT22(unaff_SS,&local_1a),mask);
    }
    release_operand(local_16);
    *(undefined2 *)((int)(Node **)pn + 2) = local_1a._2_2_;
    *(Node **)pn = (Node *)local_1a;
    if ((char)((Node *)local_6)->kind < '\x03') {
      gen_op_nlo_nlo(I_SUB,local_1a,local_16);
      return 1;
    }
    goto LAB_1abb_1213;
  case 0x1bb08:
    if (pNVar6->kind == TK_PTR_FAR_B) {
      if (*(char *)&pNVar5->type < '\0') {
        local_1a = gen_value(local_1a,0x16);
        local_16 = gen_value(local_16,0x17);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),0x16,
                            (Node **)CONCAT22(unaff_SS,&local_16),0x17);
      }
      else {
        local_16 = gen_value(local_16,0x17);
        local_1a = gen_value(local_1a,0x16);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),0x17,
                            (Node **)CONCAT22(unaff_SS,&local_1a),0x16);
      }
      release_operand(local_1a);
      release_operand(local_16);
      (*(void *)backend.emit_call)(0xab,0x222e,0x20);
      pNVar12 = get_reg(0x16,0x16,'\b');
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
    }
    else {
      if (*(char *)&pNVar5->type < '\0') {
        local_1a = gen_value(local_1a,-0x7c00);
        local_16 = gen_operand_or_value(local_16,-0x7fed);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),-0x7c00,
                            (Node **)CONCAT22(unaff_SS,&local_16),-0x7fed);
      }
      else {
        local_16 = gen_operand_or_value(local_16,-0x7fed);
        local_1a = gen_value(local_1a,-0x7c00);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),-0x7fed,
                            (Node **)CONCAT22(unaff_SS,&local_1a),-0x7c00);
      }
      release_operand(local_16);
      release_operand(local_1a);
      if (*(int *)&((Node *)local_1a)->right == 1) {
        iVar3 = 0x16;
        IStack_12 = 2;
      }
      else {
        iVar3 = 0x17;
        IStack_12 = 4;
      }
      uStack_22 = get_reg(iVar3,iVar3,'\b');
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)uStack_22 >> 0x10);
      *(Node **)pn = (Node *)uStack_22;
      if ((local_16->op == OP_REGVAR) && (*(int *)&((Node *)local_16)->right == IStack_12)) {
        gen_op_n_n(I_SUB,local_1a,local_16);
        gen_op_r_i(I_MOV,IStack_12,0);
      }
      else {
        gen_op_r_r(I_XOR,IStack_12,IStack_12);
        gen_op_n_n(I_SUB,local_1a,local_16);
      }
      gen_op_r_i(I_SBB,IStack_12,0);
    }
    break;
  case 0x1bd26:
    if (*(char *)&pNVar5->type < '\0') {
      local_1a = gen_value(local_1a,mask);
      local_16 = gen_operand_or_value(local_16,-0x7fed);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),mask,
                          (Node **)CONCAT22(unaff_SS,&local_16),-0x7fed);
    }
    else {
      local_16 = gen_operand_or_value(local_16,-0x7fed);
      local_1a = gen_value(local_1a,mask);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),-0x7fed,
                          (Node **)CONCAT22(unaff_SS,&local_1a),mask);
    }
    release_operand(local_16);
    *(undefined2 *)((int)(Node **)pn + 2) = local_1a._2_2_;
    *(Node **)pn = (Node *)local_1a;
LAB_1abb_1213:
    gen_op_n_n(I_SUB,local_1a,local_16);
    break;
  case 0x1bddb:
    pNVar12 = gen_value(local_1a,-0x7f80);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    gen_op(I_FCHS);
    break;
  case 0x1be00:
    pNVar12 = gen_float_incdec(local_6,local_1a);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    break;
  case 0x1be1e:
    pNVar12 = gen_float_assign(local_6,local_1a,local_16);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    break;
  case 0x1be42:
    iVar3 = is_long_shl16(local_1a,local_16);
    if (iVar3 != 0) {
      gen_long_helper_op(local_1a,local_16,mask);
      *(undefined2 *)((int)(Node **)pn + 2) = uVar4;
      *(int *)pn = iVar3;
      return 1;
    }
LAB_1abb_12c6:
    uStack_22 = local_1a;
    uStack_1e = local_16;
    if (-1 < *(char *)&((Node *)local_6)->type) {
      uStack_22 = local_16;
      uStack_1e = local_1a;
    }
    goto LAB_1abb_1301;
  case 0x1be94:
    uStack_22 = local_1a;
    uStack_1e = local_16;
    if (local_6->op != OP_SUB) goto LAB_1abb_12c6;
LAB_1abb_1301:
    pNVar12 = gen_value(uStack_22,-0x7ff8);
    uStack_22._0_2_ = (Node *)pNVar12;
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    pNVar12 = gen_operand_or_value(uStack_1e,-0x7ff8);
    uStack_1e._0_2_ = (Node *)pNVar12;
    uStack_1e._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_22)),mask,
                        (Node **)CONCAT22(unaff_SS,&uStack_1e),-0x7ff8);
    gen_insn(0x12,(long)local_6,(long)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),
             (long)CONCAT22(uStack_1e._2_2_,(Node *)uStack_1e));
    gen_insn(0x9b,(long)local_6,(long)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),
             (long)CONCAT22(uStack_1e._2_2_,(Node *)uStack_1e));
    release_operand((Node *)CONCAT13((char)((uint)uStack_1e._2_2_ >> 8),
                                     CONCAT12((char)uStack_1e._2_2_,(Node *)uStack_1e)));
    pNVar12 = (Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22);
    goto LAB_1abb_1446;
  case 0x1bf33:
    local_1a = gen_value(local_1a,mask);
    gen_insn(0x48,(long)local_6,(long)local_1a,0);
    goto gen_expr_store_result;
  case 0x1bf5f:
    local_1a = gen_value(local_1a,mask);
    gen_op_nlo(I_NOT,local_1a);
    gen_op_nhi(I_NOT,local_1a);
    goto gen_expr_store_result;
  case 0x1bf90:
    if (local_1a->op == OP_BITFIELD) {
LAB_1abb_13e9:
      pNVar12 = gen_bitfield_op(local_6,mask);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
      return 1;
    }
    if (local_1a->op != (OP_REGVAR|OP_ICONST)) {
      if ((char)pNVar5->kind < '\x03') {
        IStack_12 = -0x7ffa;
      }
      else {
        IStack_12 = -0x7fed;
      }
      iVar3 = is_reg_or_label(local_1a);
      if (iVar3 == 0) {
        pNVar12 = gen_word_operand(local_16,IStack_12);
        local_16._0_2_ = (Node *)pNVar12;
        local_16._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      }
      else {
        pNVar12 = gen_operand_or_value(local_16,IStack_12);
        local_16._0_2_ = (Node *)pNVar12;
        local_16._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      }
      local_1a = gen_operand(local_1a);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),IStack_12,
                          (Node **)CONCAT22(unaff_SS,&local_1a),0);
      if ((char)((Node *)local_6)->kind < '\x03') {
        IStack_12 = 0x52;
      }
      else {
        IStack_12 = 0x49;
      }
      gen_insn(IStack_12,(long)local_6,(long)local_1a,
               (long)CONCAT22(local_16._2_2_,(Node *)local_16));
      goto gen_expr_free_and_retry;
    }
    uStack_22 = gen_value(local_1a,-0x7fee);
    gen_arith(local_6,uStack_22,local_16);
    gen_op_n_n(I_MOV,local_1a,uStack_22);
    pNVar12 = uStack_22;
    goto LAB_1abb_1446;
  case 0x1c0ad:
    if ((opt_186 == 0) || (local_16->op != OP_ICONST)) {
      if (((local_16->op == OP_ICONST) &&
          ((-1 < *(int *)((int)&pNVar7->left + 2) &&
           (iVar3 = *(int *)((int)&pNVar7->left + 2), iVar3 < 1)))) &&
         ((iVar3 < 0 || (*(uint *)&pNVar7->left < 4)))) {
        local_1a = gen_operand(local_1a);
        uVar10 = (undefined2)((ulong)local_6 >> 0x10);
        if ((((Node *)local_6)->kind == TK_USHORT) || (((Node *)local_6)->kind == TK_UCHAR)) {
          uStack_10 = 0x8c;
        }
        else {
          uStack_10 = 0x4c;
        }
        iVar3 = *(int *)&((Node *)local_16)->left;
        IStack_12 = 1;
      }
      else {
        uStack_1e = gen_value(local_16,4);
        local_1a = gen_operand(local_1a);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_1e)),4,
                            (Node **)CONCAT22(unaff_SS,&local_1a),0);
        uVar10 = (undefined2)((ulong)local_6 >> 0x10);
        if ((((Node *)local_6)->kind == TK_USHORT) || (((Node *)local_6)->kind == TK_UCHAR)) {
          uStack_10 = 0x8d;
        }
        else {
          uStack_10 = 0x4d;
        }
        release_operand(uStack_1e);
        iVar3 = 1;
        IStack_12 = 0x10;
      }
    }
    else {
      local_1a = gen_operand(local_1a);
      uVar10 = (undefined2)((ulong)local_6 >> 0x10);
      if ((((Node *)local_6)->kind == TK_USHORT) || (((Node *)local_6)->kind == TK_UCHAR)) {
        uStack_10 = 0x8c;
      }
      else {
        uStack_10 = 0x4c;
      }
      iVar3 = 1;
      IStack_12 = *(Insn *)&((Node *)local_16)->left;
      if (IStack_12 == 0) {
        iVar3 = 0;
      }
    }
    while (0 < iVar3) {
      gen_insn(uStack_10,(long)local_6,(long)local_1a,(long)(int)IStack_12);
      iVar3 = iVar3 + -1;
    }
    goto gen_expr_store_result;
  case 0x1c1ff:
    if ((opt_186 == 0) || (local_16->op != OP_ICONST)) {
      if (((local_16->op == OP_ICONST) &&
          ((-1 < *(int *)((int)&pNVar7->left + 2) &&
           (iVar3 = *(int *)((int)&pNVar7->left + 2), iVar3 < 1)))) &&
         ((iVar3 < 0 || (*(uint *)&pNVar7->left < 4)))) {
        local_1a = gen_value(local_1a,mask);
        uVar10 = (undefined2)((ulong)local_6 >> 0x10);
        if ((((Node *)local_6)->kind == TK_USHORT) || (((Node *)local_6)->kind == TK_UCHAR)) {
          uStack_10 = 0x8c;
        }
        else {
          uStack_10 = 0x4c;
        }
        iVar3 = *(int *)&((Node *)local_16)->left;
        IStack_12 = 1;
      }
      else {
        if (mask == 4) {
          mask = -0x7fed;
        }
        if (*(char *)&pNVar5->type < '\0') {
          local_1a = gen_value(local_1a,mask);
          uStack_1e = gen_value(local_16,0x10);
          gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),mask,
                              (Node **)CONCAT22(unaff_SS,&uStack_1e),0x10);
        }
        else {
          uStack_1e = gen_value(local_16,0x10);
          local_1a = gen_value(local_1a,mask);
          gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_1e)),0x10,
                              (Node **)CONCAT22(unaff_SS,&local_1a),mask);
        }
        uVar10 = (undefined2)((ulong)local_6 >> 0x10);
        if ((((Node *)local_6)->kind == TK_USHORT) || (((Node *)local_6)->kind == TK_UCHAR)) {
          uStack_10 = 0x8d;
        }
        else {
          uStack_10 = 0x4d;
        }
        release_operand(uStack_1e);
        iVar3 = 1;
        IStack_12 = 0x10;
      }
    }
    else {
      local_1a = gen_value(local_1a,mask);
      uVar10 = (undefined2)((ulong)local_6 >> 0x10);
      if ((((Node *)local_6)->kind == TK_USHORT) || (((Node *)local_6)->kind == TK_UCHAR)) {
        uStack_10 = 0x8c;
      }
      else {
        uStack_10 = 0x4c;
      }
      iVar3 = 1;
      IStack_12 = *(Insn *)&((Node *)local_16)->left;
      if (IStack_12 == 0) {
        iVar3 = 0;
      }
    }
    if ((char)((Node *)local_1a)->kind < '\x03') {
      uStack_10 = uStack_10 + 8;
    }
    while (0 < iVar3) {
      gen_insn(uStack_10,(long)local_6,(long)local_1a,(long)(int)IStack_12);
      iVar3 = iVar3 + -1;
    }
    goto gen_expr_store_result;
  case 0x1c3af:
    local_1a = gen_value(local_1a,-0x7ff8);
    gen_op_nhi(I_NEG,local_1a);
    gen_op_nlo(I_NEG,local_1a);
    gen_insn(0xdc,0x3a,(long)local_1a,0);
    goto gen_expr_store_result;
  case 0x1c3fb:
    uStack_22 = local_16;
    uStack_1e = local_1a;
    if (*(char *)&pNVar5->type < '\0') {
      uStack_22 = local_1a;
      uStack_1e = local_16;
    }
    uStack_22 = gen_value(uStack_22,-0x7ff8);
    uStack_1e = gen_value(uStack_1e,-0x7ff8);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_22)),-0x7ff8,
                        (Node **)CONCAT22(unaff_SS,&uStack_1e),-0x7ff8);
    release_operand(uStack_22);
    release_operand(uStack_1e);
    gen_runtime_helper_call(local_6);
    pNVar12 = get_reg(0x16,0x16,((Node *)local_6)->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    break;
  case 0x1c4ad:
    spill_all_registers();
    gen_push_arg_int(local_16);
    gen_push_arg_int(local_1a);
    gen_runtime_helper_call(local_6);
    sp_offset = sp_offset + 8;
    pNVar12 = get_reg(mask,0x16,((Node *)local_6)->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    break;
  case 0x1c4f8:
    if (-1 < *(char *)&pNVar5->type) {
      pNVar12 = gen_value(local_16,4);
      local_16._0_2_ = (Node *)pNVar12;
      local_16._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      local_1a = gen_value(local_1a,0x16);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),4,
                          (Node **)CONCAT22(unaff_SS,&local_1a),0x16);
LAB_1abb_1ba7:
      pNVar12 = get_reg(3,3,'\x05');
      release_operand(pNVar12);
      gen_runtime_helper_call(local_6);
      goto gen_expr_free_and_retry;
    }
    if (((local_16->op == OP_ICONST) && (*(int *)((int)&pNVar7->left + 2) == 0)) &&
       (*(int *)&pNVar7->left == 0x10)) {
      if (local_6->op == OP_SHL) {
        local_1a = gen_value(local_1a,-0x7ff8);
        gen_insn(0xda,0x24,(long)local_1a,(long)local_1a);
        gen_op_nlo_nlo(I_XOR,local_1a,local_1a);
      }
      else if (pNVar5->kind == TK_ULONG) {
        local_1a = gen_value(local_1a,-0x7ff8);
        gen_insn(0xd3,0x24,(long)local_1a,(long)local_1a);
        gen_op_nhi_nhi(I_XOR,local_1a,local_1a);
      }
      else {
        local_1a = gen_value(local_1a,0x16);
        gen_op_r_r(I_MOV,1,2);
        gen_op(I_CWD);
      }
    }
    else {
      if (((local_16->op != OP_ICONST) || (*(int *)((int)&pNVar7->left + 2) != 0)) ||
         (*(int *)&pNVar7->left != 1)) {
        local_1a = gen_value(local_1a,0x16);
        pNVar12 = gen_value(local_16,4);
        local_16._0_2_ = (Node *)pNVar12;
        local_16._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),0x16,
                            (Node **)CONCAT22(unaff_SS,&local_16),4);
        goto LAB_1abb_1ba7;
      }
      local_1a = gen_value(local_1a,-0x7ff8);
      if (local_6->op == OP_SHL) {
        gen_insn(0xd4,0x26,(long)local_1a,1);
        gen_insn(0xdc,0x29,(long)local_1a,1);
      }
      else {
        if (((Node *)local_6)->kind == TK_ULONG) {
          gen_insn(0xdc,0x27,(long)local_1a,1);
        }
        else {
          gen_insn(0xdc,0x28,(long)local_1a,1);
        }
        gen_insn(0xd4,0x2a,(long)local_1a,1);
      }
    }
    goto gen_expr_store_result;
  case 0x1c77a:
    pNVar12 = get_reg(mask,-0x7f9a,pNVar5->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
                    /* WARNING: Load size is inaccurate */
    gen_op_nlo_nlo(I_LEA|I_FISTP,(Node *)CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*pn),local_6
                  );
    break;
  case 0x1c7b0:
    pNVar12 = get_reg(mask,-0x7d8d,pNVar5->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    goto LAB_1abb_2563;
  case 0x1c7d0:
    uStack_22._0_2_ = pNVar5;
    uStack_22._2_2_ = uVar8;
LAB_1abb_015f:
    local_6 = get_reg(mask,-0x7ff8,((Node *)uStack_22)->kind);
LAB_1abb_0178:
    gen_op_nhi_nhi(I_MOV,local_6,uStack_22);
    gen_op_nlo_nlo(I_MOV,local_6,uStack_22);
LAB_1abb_27de:
    *(undefined2 *)((int)(Node **)pn + 2) = local_6._2_2_;
    *(Node **)pn = (Node *)local_6;
    break;
  case 0x1c7dc:
    uStack_22 = local_16;
    uStack_1e = local_1a;
    if (*(char *)&pNVar5->type < '\0') {
      uStack_22 = local_1a;
      uStack_1e = local_16;
    }
    uStack_22 = gen_value(uStack_22,1);
    if ((opt_186 == 0) || (uStack_1e->op != OP_ICONST)) {
      uStack_1e = gen_simple_operand(uStack_1e,-0x7fe0);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_22)),1,
                          (Node **)CONCAT22(unaff_SS,&uStack_1e),-0x7fe0);
    }
    release_operand(uStack_22);
    release_operand(uStack_1e);
    pNVar12 = get_reg(mask,0x16,'\x03');
    release_operand(pNVar12);
    gen_op_n(I_MUL,uStack_1e);
    pNVar12 = get_reg(mask,1,'\x04');
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    break;
  case 0x1c8b2:
    uStack_22 = gen_value(local_1a,1);
    uStack_1e = gen_simple_operand(local_16,-0x7fc0);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_22)),1,
                        (Node **)CONCAT22(unaff_SS,&uStack_1e),-0x7fc0);
    release_operand(uStack_22);
    release_operand(uStack_1e);
    pNVar12 = get_reg(2,2,'\x03');
    release_operand(pNVar12);
    uVar10 = (undefined2)((ulong)local_6 >> 0x10);
    if (local_6->op == OP_MOD) {
      pNVar12 = get_reg(mask,2,((Node *)local_6)->kind);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
    }
    else {
      pNVar12 = get_reg(mask,1,((Node *)local_6)->kind);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
    }
    if (((Node *)local_1a)->kind == TK_SHORT) {
      gen_op(I_CWD);
      IStack_12 = I_IDIV;
    }
    else {
      gen_op_r_r(I_XOR,2,2);
      IStack_12 = I_DIV;
    }
    gen_op_n(IStack_12,uStack_1e);
    break;
  case 0x1c99e:
    if (local_1a->op == OP_BITFIELD) {
      pNVar12 = gen_bitfield_assign((long)local_1a,local_16,mask);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
      return 1;
    }
    if (local_1a->op == (OP_REGVAR|OP_ICONST)) {
      if ((local_16->op == (OP_REGVAR|OP_ICONST)) && (opt_speed == 0)) {
        gen_op_n(I_PUSH,local_16);
        gen_op_n(I_POP,local_1a);
      }
      else {
        local_16 = gen_simple_operand(local_16,-0x7fee);
        gen_op_n_n(I_MOV,local_1a,local_16);
      }
    }
    else {
      if (local_1a->op == OP_LABEL) {
        iVar3 = is_simple_operand(local_16);
        if (iVar3 != 0) {
          local_16 = gen_operand(local_16);
          release_operand(local_16);
          gen_op_n_n(I_MOV,local_1a,local_16);
          goto gen_expr_store_result;
        }
        iVar3 = tree_uses_value(local_16,*(int *)&((Node *)local_1a)->right);
        if (iVar3 == 0) {
          free_reg(*(int *)&((Node *)local_1a)->right);
          local_6 = gen_value(local_16,*(int *)&((Node *)local_1a)->right);
          reg_reset(*(int *)&((Node *)local_1a)->right);
          local_6->op = OP_LABEL;
          goto LAB_1abb_27de;
        }
      }
      if (mask == -1) {
        iVar3 = node_in_reg_class(local_1a,-0x7e00);
        if ((iVar3 != 0) &&
           (iVar3 = tree_uses_value(local_16,*(int *)&((Node *)local_1a)->right), iVar3 == 0))
        goto LAB_1abb_22bc;
        iVar3 = node_in_reg_class(local_16,-0x7e00);
        if (iVar3 == 0) {
          local_16 = gen_word_operand(local_16,-0x7fed);
        }
      }
      else {
        local_16 = gen_value(local_16,mask);
      }
      if ((local_1a->op != OP_REGVAR) || (*(int *)&((Node *)local_1a)->right != 0x1a)) {
        pNVar12 = gen_operand(local_1a);
        local_1a._0_2_ = (Node *)pNVar12;
        local_1a._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),mask,
                            (Node **)CONCAT22(unaff_SS,&local_1a),0);
        gen_op_n_n(I_MOV,(Node *)CONCAT22(local_1a._2_2_,(Node *)local_1a),local_16);
        goto LAB_1abb_233a;
      }
      local_16 = gen_simple_operand(local_16,-0x7fed);
      gen_op_n(I_PUSH,local_16);
      gen_op(I_POPF);
    }
    goto LAB_1abb_2345;
  case 0x1cba9:
    if (mask == -1) {
      if (local_1a->op == OP_DEREF) {
LAB_1abb_2052:
        iVar3 = -0x7ff8;
      }
      else {
        iVar13 = symbol_is_near(local_1a);
        iVar3 = -1;
        if (iVar13 != 0) goto LAB_1abb_2052;
      }
      local_16 = gen_word_operand(local_16,iVar3);
      pNVar12 = gen_operand(local_1a);
      local_1a._0_2_ = (Node *)pNVar12;
      local_1a._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),iVar3,
                          (Node **)CONCAT22(unaff_SS,&local_1a),0);
    }
    else {
      local_16 = gen_value(local_16,-0x7ff8);
      pNVar12 = gen_operand(local_1a);
      local_1a._0_2_ = (Node *)pNVar12;
      local_1a._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),-0x7ff8,
                          (Node **)CONCAT22(unaff_SS,&local_1a),0);
    }
    gen_op_nhi_nhi(I_MOV,(Node *)CONCAT22(local_1a._2_2_,(Node *)local_1a),local_16);
    gen_op_nlo_nlo(I_MOV,(Node *)CONCAT22(local_1a._2_2_,(Node *)local_1a),local_16);
    goto LAB_1abb_233a;
  case 0x1cc68:
    if (((mask & 8U) != 0) &&
       ((local_16->op == OP_FCONST || (iVar3 = is_simple_operand(local_16), iVar3 != 0)))) {
      ((Node *)local_6)->kind = TK_LONG;
      ((Node *)local_1a)->kind = TK_LONG;
      return 1;
    }
    local_16 = gen_value(local_16,-0x7f80);
    local_1a = gen_operand(local_1a);
    release_operand(local_1a);
    if (local_16->op != OP_REGVAR) {
      gen_fpu_load_ldouble();
      local_16 = get_reg(-0x7f80,-0x7f80,'\r');
    }
    if (mask == -1) {
      gen_op_n(I_FSTP_17,local_1a);
    }
    else {
      gen_op_n(I_FST_18,local_1a);
    }
LAB_1abb_215b:
    gen_op(I_FWAIT);
    goto LAB_1abb_2345;
  case 0x1cd17:
    local_16 = gen_value(local_16,-0x7f80);
    local_1a = gen_operand(local_1a);
    if (local_16->op == OP_REGVAR) {
      release_operand(local_16);
    }
    else {
      gen_fpu_load_ldouble();
    }
    gen_op_n(I_FSTP_1A,local_1a);
    gen_op(I_FWAIT);
    goto gen_expr_store_result;
  case 0x1cd73:
    if ((((mask != -1) || ((char)local_1a->op < '\x01')) ||
        (('\t' < (char)local_1a->op ||
         (((char)local_16->op < '\x01' || ('\t' < (char)local_16->op)))))) ||
       ((iVar3 = symbol_is_near(local_1a), iVar3 != 0 &&
        (iVar3 = symbol_is_near(local_16), iVar3 != 0)))) {
      local_16 = gen_value(local_16,-0x7f80);
      local_1a = gen_operand(local_1a);
      release_operand(local_1a);
      if (local_16->op != OP_REGVAR) {
        gen_fpu_load_ldouble();
        local_16 = get_reg(-0x7f80,-0x7f80,'\r');
      }
      if (mask == -1) {
        gen_op_n(I_FSTP,local_1a);
      }
      else {
        gen_op_n(I_FST,local_1a);
      }
      goto LAB_1abb_215b;
    }
    gen_store_float_const(local_1a,local_16);
    goto LAB_1abb_2345;
  case 0x1ce40:
    if (mask == -1) {
      iVar3 = node_in_reg_class(local_1a,-0x7ffc);
      if (iVar3 != 0) {
LAB_1abb_22bc:
        local_16 = gen_value(local_16,*(int *)&((Node *)local_1a)->right);
        goto LAB_1abb_2345;
      }
      iVar3 = node_in_reg_class(local_16,-0x7ffc);
      if (iVar3 == 0) {
        local_16 = gen_word_operand(local_16,-0x7ffe);
      }
    }
    else {
      local_16 = gen_value(local_16,mask);
    }
    pNVar12 = gen_operand(local_1a);
    local_1a._0_2_ = (Node *)pNVar12;
    local_1a._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),-0x7ffe,
                        (Node **)CONCAT22(unaff_SS,&local_1a),0);
    gen_op_nlo_nlo(I_LEA|I_FISTP,(Node *)CONCAT22(local_1a._2_2_,(Node *)local_1a),local_16);
LAB_1abb_233a:
    release_operand((Node *)CONCAT13((char)((uint)local_1a._2_2_ >> 8),
                                     CONCAT12((char)local_1a._2_2_,(Node *)local_1a)));
LAB_1abb_2345:
    *(undefined2 *)((int)(Node **)pn + 2) = local_16._2_2_;
    *(Node **)pn = (Node *)local_16;
    break;
  case 0x1cf08:
    if (local_1a->op == OP_ASSIGN) {
      gen_op_r(I_PUSH,0xd);
      uVar9 = (undefined2)((ulong)local_1a >> 0x10);
      uVar10 = *(undefined2 *)((int)&((Node *)local_1a)->left + 2);
      gen_op_r_n(I_LEA,1,(Node *)CONCAT13((char)((uint)uVar10 >> 8),
                                          CONCAT12((char)uVar10,
                                                   *(undefined2 *)&((Node *)local_1a)->left)));
      gen_op_r(I_PUSH,1);
      pNVar12 = ((Node *)local_1a)->right;
      uStack_22._0_2_ = (Node *)pNVar12;
      uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      gen_op_r(I_PUSH,0xb);
      gen_insn(0xe6,0x24,1,(long)CONCAT22(uStack_22._2_2_,(Node *)uStack_22));
      gen_op_r(I_PUSH,1);
      gen_op_r_n(I_MOV,4,local_16);
      (*(void *)backend.emit_call)(0x4e,0x2234,0x20);
      sp_offset = sp_offset + 8;
    }
    *(undefined2 *)((int)(Node **)pn + 2) = 0;
    *(undefined2 *)pn = 0;
    break;
  case 0x1cfba:
    lVar11 = gen_push_struct(local_6,mask);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)lVar11 >> 0x10);
    *(int *)pn = (int)lVar11;
    break;
  case 0x1cfd3:
    pNVar12 = gen_operand(local_6);
    local_6._0_2_ = (Node *)pNVar12;
    local_6._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    pNVar12 = get_reg(mask,-0x7fef,'\a');
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    gen_insn(0xce,0x24,CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*(undefined2 *)pn),
             (long)CONCAT22(local_6._2_2_,(Node *)local_6));
    *(undefined1 *)((int)&((Node *)*pn)->type + 2) =
         *(undefined1 *)((int)&((Node *)local_6)->type + 2);
    break;
  case 0x1d02d:
    pNVar12 = get_reg(mask,-0x7fef,'\a');
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
                    /* WARNING: Load size is inaccurate */
    gen_op_n_n(I_LEA,(Node *)CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*pn),local_6);
    *(undefined1 *)((int)&((Node *)*pn)->type + 2) = 0xd;
    break;
  case 0x1d069:
    if (pNVar6->kind == TK_PTR_FAR_B) {
      pNVar12 = gen_value(local_1a,-0x7f00);
      pNVar12 = take_lo_half(pNVar12);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
      ((Node *)*pn)->kind = TK_INT;
      *(undefined1 *)((int)&((Node *)*pn)->type + 2) = 10;
    }
    else {
      IStack_12 = segreg_for_modifier((int)*(char *)((int)&pNVar6->type + 1));
      pNVar12 = gen_value(local_1a,-0x7fef);
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
      *(undefined1 *)((int)&((Node *)*pn)->type + 2) = (undefined1)IStack_12;
    }
    break;
  case 0x1d0de:
    local_6 = gen_operand(local_6);
    release_operand(local_6);
    pNVar12 = get_reg(mask,-0x758d,((Node *)local_6)->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
LAB_1abb_2563:
                    /* WARNING: Load size is inaccurate */
    gen_op_n_n(I_MOV,(Node *)CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*pn),local_6);
    break;
  case 0x1d12f:
    IStack_12 = (Insn)(char)pNVar5->kind;
    pNVar12 = get_reg(mask,-0x7ffe,'\x03');
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    ((Node *)local_6)->kind = TK_SHORT;
                    /* WARNING: Load size is inaccurate */
    gen_op_n_n(I_MOV,(Node *)CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*pn),local_6);
    ((Node *)*pn)->kind = (undefined1)IStack_12;
    break;
  case 0x1d183:
    local_6 = gen_operand(local_6);
    release_operand(local_6);
    pNVar12 = get_reg(mask,-0x7ffa,((Node *)local_6)->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    gen_insn(0xd1,0x51,CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*(undefined2 *)pn),
             (long)local_6);
    break;
  case 0x1d1d8:
    goto joined_r0x0001d1e4;
  case 0x1d1e0:
joined_r0x0001d1e4:
    if ((mask & 8U) == 0) {
      local_6 = gen_operand(local_6);
      release_operand(local_6);
      pNVar12 = get_reg(-0x7f80,-0x7f80,'\r');
      *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
      *(Node **)pn = (Node *)pNVar12;
      gen_op_n(I_FLD_16,local_6);
    }
    else {
      pNVar5->kind = TK_LONG;
    }
    break;
  case 0x1d233:
    local_6 = gen_operand(local_6);
    release_operand(local_6);
    pNVar12 = get_reg(mask,-0x7ff8,((Node *)local_6)->kind);
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
                    /* WARNING: Load size is inaccurate */
    gen_op_nhi_nhi(I_MOV,(Node *)CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*pn),local_6);
                    /* WARNING: Load size is inaccurate */
    gen_op_nlo_nlo(I_MOV,(Node *)CONCAT22(*(undefined2 *)((int)(Node **)pn + 2),*pn),local_6);
    break;
  case 0x1d29a:
    local_6 = gen_operand(local_6);
    release_operand(local_6);
    pNVar12 = get_reg(-0x7f80,-0x7f80,'\r');
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    if (((Node *)local_6)->kind == TK_LDOUBLE) {
      insn = I_FLD_19;
    }
    else {
      insn = I_FLD;
    }
    gen_op_n(insn,local_6);
    break;
  case 0x1d2ea:
    local_6 = get_reg(mask,-0x7d8d,pNVar5->kind);
    goto LAB_1abb_2798;
  case 0x1d305:
    uStack_22 = get_reg(mask,-0x7fed,'\x04');
    gen_op_n_n(I_MOV,uStack_22,local_6);
    pNVar12 = uStack_22;
    goto LAB_1abb_1446;
  case 0x1d32f:
    local_6 = get_reg(mask,-0x7ffe,pNVar5->kind);
LAB_1abb_2798:
    gen_op_n(I_POP,local_6);
    goto LAB_1abb_27de;
  case 0x1d359:
    local_6 = get_reg(mask,-0x7ff8,pNVar5->kind);
    gen_op_nlo(I_POP,local_6);
    gen_op_nhi(I_POP,local_6);
    goto LAB_1abb_27de;
  case 0x1d3a1:
    if ((*(byte *)((int)&pNVar5->type + 1) & 0xf) == 6) {
      if ((*(byte *)((char)pNVar6->kind + 0x2fb1) & 0x14) == 0) {
        uStack_26._0_2_ = (Type *)0x17;
        uStack_26._2_2_ = 0x16;
      }
      else {
        uStack_26._0_2_ = (Type *)0x16;
        uStack_26._2_2_ = 0x17;
      }
      if (*(char *)&pNVar5->type < '\0') {
        local_1a = gen_value(local_1a,(int)(Type *)uStack_26);
        local_16 = gen_value(local_16,uStack_26._2_2_);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),
                            (int)(Type *)uStack_26,(Node **)CONCAT22(unaff_SS,&local_16),
                            uStack_26._2_2_);
      }
      else {
        local_16 = gen_value(local_16,uStack_26._2_2_);
        local_1a = gen_value(local_1a,(int)(Type *)uStack_26);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),uStack_26._2_2_,
                            (Node **)CONCAT22(unaff_SS,&local_1a),(int)(Type *)uStack_26);
      }
      if (local_6->op == OP_ADD) {
        (*(void *)backend.emit_call)(0xf5,0x223b,0x20);
      }
      else {
        (*(void *)backend.emit_call)(0xf5,0x2241,0x20);
      }
      release_operand(local_16);
      *(undefined2 *)((int)(Node **)pn + 2) = local_1a._2_2_;
      *(Node **)pn = (Node *)local_1a;
      *(undefined1 *)((int)&((Node *)*pn)->type + 1) = 6;
      return 1;
    }
    uStack_22 = local_16;
    uStack_1e = local_1a;
    if (((local_6->op != OP_SUB) && (-1 < *(char *)&pNVar5->type)) &&
       (iVar3 = const_operand_class(local_16), uStack_22 = local_16, uStack_1e = local_1a,
       iVar3 == 0)) {
      uStack_22 = local_1a;
      uStack_1e = local_16;
    }
    if (((Node *)uStack_1e)->kind == TK_PTR_FAR_B) {
      local_1a = gen_value(uStack_1e,mask);
      if (uStack_22->op != OP_ICONST) {
        uStack_22 = gen_simple_operand(uStack_22,-0x7fee);
        gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),mask,
                            (Node **)CONCAT22(unaff_SS,&uStack_22),-0x7fee);
      }
      gen_insn(0x51,(long)local_6,(long)local_1a,(long)uStack_22);
      release_operand(uStack_22);
      *(undefined2 *)((int)(Node **)pn + 2) = local_1a._2_2_;
      *(Node **)pn = (Node *)local_1a;
    }
    else {
      if (uStack_1e->op != OP_ICONST) {
        if ((uStack_1e->op == OP_DEREF) || (iVar3 = symbol_is_near(uStack_1e), iVar3 != 0)) {
          uStack_1e = gen_value(uStack_1e,-0x7fee);
        }
        else {
          uStack_1e = gen_simple_operand(uStack_1e,-0x7fee);
        }
      }
      local_1a = gen_value(uStack_22,mask);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&uStack_1e)),-0x7fee,
                          (Node **)CONCAT22(unaff_SS,&local_1a),mask);
      gen_insn(0x51,(long)local_6,(long)local_1a,(long)uStack_1e);
      release_operand(uStack_1e);
    }
    goto gen_expr_store_result;
  case 0x1d603:
    local_1a = gen_operand(local_1a);
    if ((local_1a->op == OP_DEREF) || (*(char *)((int)&((Node *)local_1a)->type + 2) == '\n')) {
      IStack_12 = -0x7ffe;
    }
    else {
      IStack_12 = -0x7fed;
    }
    uStack_22 = get_reg(mask,IStack_12,((Node *)local_6)->kind);
    gen_op_n_n(I_MOV,uStack_22,local_1a);
    gen_arith(local_6,local_1a,local_16);
    release_operand(local_1a);
    pNVar12 = uStack_22;
LAB_1abb_1446:
    uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    uStack_22._0_2_ = (Node *)pNVar12;
    *(undefined2 *)((int)(Node **)pn + 2) = uStack_22._2_2_;
    *(Node **)pn = (Node *)uStack_22;
    break;
  case 0x1d682:
    if ((*(byte *)((int)&pNVar5->type + 1) & 0xf) != 6) {
      local_1a = gen_operand(local_1a);
      if ((*(char *)((int)&((Node *)local_1a)->type + 2) == '\n') || (local_1a->op == OP_DEREF)) {
        IStack_12 = 0x8008;
      }
      else {
        IStack_12 = 0x8108;
      }
      pNVar12 = get_reg(mask,IStack_12,'\v');
      uStack_22._0_2_ = (Node *)pNVar12;
      uStack_22._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      *(undefined1 *)((int)&((Node *)uStack_22)->type + 1) =
           *(undefined1 *)((int)&((Node *)local_6)->type + 1);
      release_operand(local_1a);
      iVar3 = node_in_reg_class((Node *)CONCAT13((char)((uint)uStack_22._2_2_ >> 8),
                                                 CONCAT12((char)uStack_22._2_2_,(Node *)uStack_22)),
                                -0x7f00);
      if (iVar3 == 0) {
        gen_op_nhi_nhi(I_MOV,(Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),local_1a);
        gen_op_nlo_nlo(I_MOV,(Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),local_1a);
      }
      else {
        gen_op_n_n(I_LES,(Node *)CONCAT22(uStack_22._2_2_,(Node *)uStack_22),local_1a);
      }
      goto LAB_1abb_077d;
    }
    if (local_1a->op == OP_DEREF) {
      local_1a = pNVar6->left;
    }
    else {
      local_1a = make_node(',',(Type *)0x0,local_1a,(Node *)0x0);
      uVar10 = (undefined2)((ulong)local_1a >> 0x10);
      ((Node *)local_1a)->kind = TK_PTR_FAR_B;
      *(undefined1 *)((int)&((Node *)local_1a)->type + 1) = 5;
    }
    ((Node *)local_16)->kind = TK_SHORT;
    pNVar12 = get_reg(0x16,0x16,'\v');
    release_operand(pNVar12);
    pNVar12 = get_reg(0x10,0x10,'\x05');
    release_operand(pNVar12);
    pNVar12 = gen_value(local_1a,7);
    release_operand(pNVar12);
    pNVar12 = gen_value(local_16,1);
    release_operand(pNVar12);
    if (local_6->op == OP_POSTDEC) {
      (*(void *)backend.emit_call)(0xab,0x2247,0x20);
    }
    else {
      (*(void *)backend.emit_call)(0xab,0x224d,0x20);
    }
    pNVar12 = get_reg(0x16,0x16,'\v');
    *(undefined2 *)((int)(Node **)pn + 2) = (int)((ulong)pNVar12 >> 0x10);
    *(Node **)pn = (Node *)pNVar12;
    goto LAB_1abb_2e42;
  case 0x1d81d:
    iVar3 = is_reg_or_label(local_1a);
    if (iVar3 == 0) {
LAB_1abb_2e50:
      pNVar12 = gen_word_operand(local_16,-0x7fed);
      local_16._0_2_ = (Node *)pNVar12;
      local_16._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    }
    else {
      pNVar12 = gen_operand_or_value(local_16,-0x7fed);
      local_16._0_2_ = (Node *)pNVar12;
      local_16._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
    }
    local_1a = gen_operand(local_1a);
    gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),-0x7fed,
                        (Node **)CONCAT22(unaff_SS,&local_1a),0);
    gen_arith(local_6,local_1a,
              (Node *)CONCAT13((char)((uint)local_16._2_2_ >> 8),
                               CONCAT12((char)local_16._2_2_,(Node *)local_16)));
gen_expr_free_and_retry:
                    /* gen_expr_node: free the temporary and continue */
    release_operand((Node *)CONCAT13((char)((uint)local_16._2_2_ >> 8),
                                     CONCAT12((char)local_16._2_2_,(Node *)local_16)));
    goto gen_expr_store_result;
  case 0x1d847:
    if ((*(byte *)((int)&pNVar5->type + 1) & 0xf) != 6) goto LAB_1abb_2e50;
    if (local_1a->op == OP_DEREF) {
      local_1a._0_2_ = (Node *)pNVar6->left;
      local_1a._2_2_ = (undefined2)((ulong)pNVar6->left >> 0x10);
    }
    else {
      pNVar12 = make_node(',',(Type *)0x0,local_1a,(Node *)0x0);
      local_1a._0_2_ = (Node *)pNVar12;
      local_1a._2_2_ = (undefined2)((ulong)pNVar12 >> 0x10);
      ((Node *)local_1a)->kind = TK_PTR_FAR_B;
      *(undefined1 *)((int)&((Node *)local_1a)->type + 1) = 5;
    }
    pNVar12 = get_reg(10,10,'\x03');
    release_operand(pNVar12);
    if (((Node *)local_1a)->kind == TK_PTR_FAR_B) {
      IStack_12 = 0x16;
    }
    else {
      IStack_12 = 1;
    }
    if (*(char *)&((Node *)local_6)->type < '\0') {
      local_1a = gen_value((Node *)CONCAT13((char)((uint)local_1a._2_2_ >> 8),
                                            CONCAT12((char)local_1a._2_2_,(Node *)local_1a)),
                           IStack_12);
      local_16 = gen_value(local_16,0x17);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_1a)),IStack_12,
                          (Node **)CONCAT22(unaff_SS,&local_16),0x17);
    }
    else {
      local_16 = gen_value(local_16,0x17);
      local_1a = gen_value((Node *)CONCAT13((char)((uint)local_1a._2_2_ >> 8),
                                            CONCAT12((char)local_1a._2_2_,(Node *)local_1a)),
                           IStack_12);
      gen_binary_operands((Node **)CONCAT13(uVar15,CONCAT12(uVar14,&local_16)),0x17,
                          (Node **)CONCAT22(unaff_SS,&local_1a),IStack_12);
    }
    uVar14 = 0xf5;
    if (IStack_12 == 1) {
      pNVar12 = get_reg(2,2,'\x05');
      release_operand(pNVar12);
      IStack_12 = (Insn)*(char *)((int)&((Node *)local_1a)->type + 1);
      if (IStack_12 == 0) {
        IStack_12 = 4;
      }
      uVar14 = 0x24;
      uVar15 = 0;
      iVar13 = 2;
      iVar3 = segreg_for_modifier(IStack_12);
      gen_op_r_r(CONCAT11(uVar15,uVar14),iVar13,iVar3);
      release_operand(local_1a);
      uVar14 = 0xab;
      local_1a = get_reg(0x16,0x16,'\v');
      *(undefined1 *)((int)&((Node *)local_1a)->type + 1) = 5;
    }
    if (local_6->op == OP_SUB_ASG) {
      (*(void *)backend.emit_call)(uVar14,0x2253,0x20);
    }
    else {
      (*(void *)backend.emit_call)(uVar14,0x2259,0x20);
    }
    release_operand(local_16);
    *(undefined2 *)((int)(Node **)pn + 2) = local_1a._2_2_;
    *(Node **)pn = (Node *)local_1a;
LAB_1abb_2e42:
    *(undefined1 *)((int)&((Node *)*pn)->type + 1) = 5;
    break;
  case 0x1da61:
    local_1a = pNVar5->left;
    IStack_12 = 0x10 - ((int)*(char *)((int)&pNVar5->right + 1) + (int)*(char *)&pNVar5->right);
    ((Node *)local_1a)->kind = TK_SHORT;
    local_1a = gen_value(local_1a,mask);
    if (IStack_12 != 0) {
      gen_shift_const(local_1a,0x26,IStack_12);
    }
    IStack_12 = 0x10 - *(char *)&((Node *)local_6)->right;
    if (IStack_12 != 0) {
      gen_shift_const(local_1a,0x28,IStack_12);
    }
    goto gen_expr_store_result;
  case 0x1dadd:
    local_1a = pNVar5->left;
    IStack_12 = (1 << (*(byte *)&pNVar5->right & 0x1f)) + -1;
    ((Node *)local_1a)->kind = TK_USHORT;
    local_1a = gen_value(local_1a,mask);
    uVar10 = (undefined2)((ulong)local_6 >> 0x10);
    if (*(char *)((int)&((Node *)local_6)->right + 1) != '\0') {
      gen_shift_const(local_1a,0x27,(int)*(char *)((int)&((Node *)local_6)->right + 1));
    }
    gen_op_n_i(I_AND,local_1a,IStack_12);
gen_expr_store_result:
                    /* gen_expr_node: store the result node through *pn, then return */
    *(undefined2 *)((int)(Node **)pn + 2) = local_1a._2_2_;
    *(Node **)pn = (Node *)local_1a;
    break;
  case 0x1db42:
    fatal(0);
  }
                    /* gen_expr_node common exit: return 1 (RETF 6) */
  return 1;
}


/* ---- gen_convert @ 1abb:2fa7  [verified] ---- */
/* Type conversion code: dispatch on (from kind, to kind) via table 3420:214D. */

/* Type conversion code: dispatch on (from kind, to kind) via table 3420:214D. */

int gen_convert(Node **pn,int mask)

{
  undefined1 uVar1;
  TypeKind TVar2;
  uint uVar3;
  int iVar4;
  Node *pNVar5;
  Node **ppNVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  Node *dst;
  Type *pTVar9;
  Node *pNVar10;
  uchar uVar11;
  int iStack_12;
  int iStack_10;
  undefined4 local_a;
  Node *local_6;
  undefined2 uStack_4;
  
  pNVar10 = *pn;
  uVar7 = (undefined2)((ulong)pNVar10 >> 0x10);
  pNVar5 = (Node *)pNVar10;
  local_a = pNVar5->left;
  uVar3 = *(byte *)((char)((Node *)pNVar5->left)->kind * 0xf + 0x214d + (int)(char)pNVar5->kind) - 1
  ;
  if (0x19 < uVar3) {
    return 1;
  }
                    /* WARNING: Switch is manually overridden */
  ppNVar6 = (Node **)pn;
  uVar8 = (undefined2)((ulong)pn >> 0x10);
  switch((undefined4)
         *(undefined2 *)((char *)s__JanFebMarAprMayJunJulAugSepOctN_3420_2ffd + 0xc + uVar3 * 2)) {
  case 0x1dbed:
    pNVar10 = gen_simple_operand(local_a,mask);
    local_a._0_2_ = (Node *)pNVar10;
    local_a._2_2_ = (undefined2)((ulong)pNVar10 >> 0x10);
    goto LAB_1abb_3265;
  case 0x1dc02:
    uVar1 = *(undefined1 *)((int)&pNVar5->type + 1);
    TVar2 = pNVar5->kind;
    pNVar5->kind = TK_ULONG;
    pNVar10 = gen_value(pNVar10,mask);
    local_6 = (Node *)pNVar10;
    uStack_4 = (undefined2)((ulong)pNVar10 >> 0x10);
    local_6->kind = TVar2;
    *(undefined1 *)((int)&local_6->type + 1) = uVar1;
    goto LAB_1abb_34ad;
  case 0x1dc3e:
    iVar4 = segreg_for_modifier((int)*(char *)((int)&((Node *)local_a)->type + 1));
    if (((mask & 0x100U) == 0) && (mask != 7)) {
      pNVar10 = gen_value(local_a,1);
      release_operand(pNVar10);
      gen_op_r_r(I_MOV,2,iVar4);
      local_a = get_reg(mask,0x16,'\t');
    }
    else {
      pNVar10 = gen_value(local_a,3);
      release_operand(pNVar10);
      if (iVar4 != 10) {
        pNVar10 = get_reg(1,1,'\x03');
        release_operand(pNVar10);
        gen_move_reg(iVar4,10,1);
      }
      local_a = get_reg(mask,7,'\t');
    }
    goto LAB_1abb_3174;
  case 0x1dcf9:
    iVar4 = is_simple_operand(local_a);
    if (iVar4 == 0) {
      pNVar10 = gen_value(local_a,-0x7ff8);
      local_a = take_lo_half(pNVar10);
    }
LAB_1abb_3174:
    *(undefined2 *)((int)ppNVar6 + 2) = local_a._2_2_;
    *(Node **)pn = (Node *)local_a;
    ((Node *)local_a)->kind = pNVar5->kind;
    *(undefined1 *)((int)&((Node *)local_a)->type + 1) = *(undefined1 *)((int)&pNVar5->type + 1);
    break;
  case 0x1dd53:
    dst = gen_value(local_a,-0x7ff8);
    ((Node *)dst)->kind = TK_LONG;
    goto LAB_1abb_3477;
  case 0x1dd73:
    dst = gen_value(local_a,-0x7ffe);
    ((Node *)dst)->kind = TK_CHAR;
    goto LAB_1abb_3477;
  case 0x1dd93:
    if (local_a->op == OP_LABEL) {
      pNVar10 = gen_value(local_a,-0x7ffe);
      local_a._0_2_ = (Node *)pNVar10;
      local_a._2_2_ = (undefined2)((ulong)pNVar10 >> 0x10);
    }
    else {
      pNVar10 = gen_simple_operand(local_a,-0x7ffe);
      local_a._0_2_ = (Node *)pNVar10;
      local_a._2_2_ = (undefined2)((ulong)pNVar10 >> 0x10);
    }
    goto LAB_1abb_3265;
  case 0x1ddc8:
    pNVar10 = gen_value(local_a,1);
    local_a._0_2_ = (Node *)pNVar10;
    local_a._2_2_ = (undefined2)((ulong)pNVar10 >> 0x10);
    gen_op(I_CBW);
    goto LAB_1abb_3265;
  case 0x1dde8:
    pNVar10 = gen_value(local_a,-0x7ffe);
    local_a._0_2_ = (Node *)pNVar10;
    local_a._2_2_ = (undefined2)((ulong)pNVar10 >> 0x10);
    gen_insn(0xdc,0x51,(long)pNVar10,0);
LAB_1abb_3265:
    dst = (Node *)CONCAT22(local_a._2_2_,(Node *)local_a);
    ((Node *)local_a)->kind = pNVar5->kind;
LAB_1abb_3477:
    local_a._2_2_ = (undefined2)((ulong)dst >> 0x10);
    local_a._0_2_ = (Node *)dst;
    *(undefined2 *)((int)ppNVar6 + 2) = local_a._2_2_;
    *(Node **)pn = (Node *)local_a;
    break;
  case 0x1de26:
    pNVar10 = gen_value(local_a,1);
    release_operand(pNVar10);
    pNVar10 = get_reg(mask,0x16,pNVar5->kind);
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    goto LAB_1abb_3383;
  case 0x1de5c:
    if (mask == 0x17) {
      iStack_12 = 3;
    }
    else if (mask == 0x16) {
      iStack_12 = 1;
    }
    else {
      iStack_12 = -0x7c00;
    }
    pNVar10 = gen_value(local_a,iStack_12);
    release_operand(pNVar10);
    if (*(int *)&((Node *)pNVar10)->right == 1) {
      iStack_12 = 0x16;
      iStack_10 = 2;
    }
    else {
      iStack_12 = 0x17;
      iStack_10 = 4;
    }
    pNVar10 = get_reg(iStack_12,iStack_12,'\0');
    release_operand(pNVar10);
    gen_op_r_r(I_XOR,iStack_10,iStack_10);
    pNVar10 = get_reg(mask,iStack_12,pNVar5->kind);
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    break;
  case 0x1def7:
    pNVar10 = gen_value(local_a,1);
    release_operand(pNVar10);
    pNVar10 = get_reg(mask,0x16,pNVar5->kind);
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    gen_op(I_CBW);
LAB_1abb_3383:
    gen_op(I_CWD);
    break;
  case 0x1df3f:
    pNVar10 = gen_value(local_a,1);
    release_operand(pNVar10);
    pNVar10 = get_reg(mask,0x16,pNVar5->kind);
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    gen_op_r_r(I_LEA|I_FSTSW,0x12,0x12);
    gen_op_r_r(I_XOR,2,2);
    break;
  case 0x1df91:
    iVar4 = is_long_shr16(local_a);
    if (iVar4 != 0) {
      pNVar10 = gen_long_to_int(pNVar10,mask);
      *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
      *(Node **)pn = (Node *)pNVar10;
      return 1;
    }
    pNVar10 = gen_simple_operand(local_a,-0x7ff8);
    if (pNVar10->op == OP_REGVAR) {
      pNVar10 = take_lo_half(pNVar10);
      local_a._0_2_ = (Node *)pNVar10;
      local_a._2_2_ = (undefined2)((ulong)pNVar10 >> 0x10);
      goto LAB_1abb_3265;
    }
    release_operand(pNVar10);
    dst = get_reg(mask,-0x7f8d,pNVar5->kind);
    gen_op_n_n(I_MOV,dst,pNVar10);
    goto LAB_1abb_3477;
  case 0x1e03a:
    pNVar5->kind = TK_DOUBLE;
    pNVar10 = gen_value(pNVar10,-0x7f80);
    local_6 = (Node *)pNVar10;
    uStack_4 = (undefined2)((ulong)pNVar10 >> 0x10);
    local_6->kind = TK_FLOAT;
LAB_1abb_34ad:
    *(undefined2 *)((int)ppNVar6 + 2) = uStack_4;
    *(Node **)pn = local_6;
    break;
  case 0x1e070:
    pNVar10 = gen_value(local_a,-0x7f80);
    *(undefined2 *)((int)&pNVar5->left + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)&pNVar5->left = (Node *)pNVar10;
    ((Node *)pNVar5->left)->kind = TK_DOUBLE;
    break;
  case 0x1e096:
    pNVar10 = gen_value(local_a,-0x7f80);
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    ((Node *)*pn)->kind = pNVar5->kind;
    break;
  case 0x1e0c3:
    uVar11 = '5';
    pTVar9 = basic_type(8,0);
    pNVar10 = make_node(uVar11,pTVar9,local_a,(Node *)0x0);
    *(undefined2 *)((int)&pNVar5->left + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)&pNVar5->left = (Node *)pNVar10;
    break;
  case 0x1e0f1:
    uVar11 = '5';
    pTVar9 = basic_type(9,0);
    pNVar10 = make_node(uVar11,pTVar9,local_a,(Node *)0x0);
    *(undefined2 *)((int)&pNVar5->left + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)&pNVar5->left = (Node *)pNVar10;
    break;
  case 0x1e11f:
    pNVar10 = get_reg(-0x7f80,-0x7f80,'\r');
    release_operand(pNVar10);
    pNVar10 = gen_value(local_a,0x16);
    release_operand(pNVar10);
    gen_op_r(I_PUSH,2);
    gen_op_r(I_PUSH,1);
    gen_fpu_stack_transfer(0x10,8,4);
    pNVar10 = get_reg(-0x7f80,-0x7f80,'\r');
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    break;
  case 0x1e190:
    pNVar10 = get_reg(-0x7f80,-0x7f80,'\r');
    release_operand(pNVar10);
    pNVar10 = gen_value(local_a,0x16);
    release_operand(pNVar10);
    pNVar10 = get_reg(-0x7f80,-0x7f80,'\r');
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    pNVar10 = get_reg(4,4,'\x03');
    release_operand(pNVar10);
    gen_op_r_r(I_XOR,4,4);
    gen_op_r(I_PUSH,4);
    gen_op_r(I_PUSH,4);
    gen_op_r(I_PUSH,2);
    gen_op_r(I_PUSH,1);
    gen_fpu_stack_transfer(0x14,0xd,8);
    break;
  case 0x1e23d:
    pNVar10 = gen_value(local_a,-0x7f80);
    release_operand(pNVar10);
    pNVar10 = get_reg(0x16,0x16,'\b');
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
    goto LAB_1abb_36eb;
  case 0x1e26d:
    pNVar10 = gen_value(local_a,-0x7f80);
    release_operand(pNVar10);
    pNVar10 = get_reg(mask,0x16,'\t');
    *(undefined2 *)((int)ppNVar6 + 2) = (int)((ulong)pNVar10 >> 0x10);
    *(Node **)pn = (Node *)pNVar10;
LAB_1abb_36eb:
    (*(void *)backend.emit_call)(0xab,0x225f,0x20);
    break;
  case 0x1e2a6:
    fatal(0);
  }
  return 1;
}

