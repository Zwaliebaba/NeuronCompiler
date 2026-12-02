/* intrin.c - module in code segment 171d of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_inline_function @ 171d:0006  [inferred] ---- */
/* MODULE intrin (171d)
In-line intrinsics: __emit__, __inportb__, __outportb__, __int__, __abs__... */

/* MODULE intrin (171d)
   In-line intrinsics: __emit__, __inportb__, __outportb__, __int__, __abs__... */

Node * __stdcall16far gen_inline_function(Node *n)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  Node *pNVar6;
  Node *pNVar7;
  int iVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  undefined2 unaff_SS;
  Label *label;
  Node *pNVar11;
  Label *pLStack_26;
  Node *local_1e;
  undefined4 local_1a;
  Node *pNStack_16;
  Node *local_a;
  undefined2 uStack_8;
  Intrinsic *local_6;
  undefined2 uStack_4;
  
  uVar9 = (undefined2)((ulong)n >> 0x10);
  pNVar6 = (Node *)n;
  if (pNVar6->left->op == OP_GLOBAL) {
    uVar10 = (undefined2)((ulong)pNVar6->left >> 0x10);
    pNVar7 = (Node *)pNVar6->left;
    uStack_8 = (undefined2)((ulong)pNVar7->left >> 0x10);
    local_a = (Node *)pNVar7->left;
    if (*(char *)((int)&local_a->left + 2) == '\r') {
      iVar8 = *(int *)&local_a->right * 8;
      local_6 = (Intrinsic *)intrinsics + *(int *)&local_a->right;
      uStack_4 = 0x3420;
      local_1e = pNVar6->right;
      iVar2 = (int)*(char *)((int)&intrinsics[0].nparams + iVar8);
      if (pNVar6->kind == *(TypeKind *)((int)&intrinsics[0].ret_kind + iVar8)) {
        if (((Node *)local_1e == (Node *)0x0 && (int)((ulong)local_1e >> 0x10) == 0) || (iVar2 < 0))
        {
          if (iVar2 < 1) goto LAB_171d_0115;
        }
        else {
          while( true ) {
            uVar9 = (undefined2)((ulong)local_1e >> 0x10);
            pNVar6 = (Node *)local_1e;
            if (local_1e->op != OP_ARGLIST) break;
            if ((iVar2 < 1) || (((Node *)pNVar6->right)->kind != (&local_6->nparams)[iVar2]))
            goto switchD_1000_72f8_default;
            uVar1 = *(undefined2 *)&pNVar6->right;
            *(undefined2 *)((int)&local_1a + (iVar2 + -1) * 4 + 2) =
                 *(undefined2 *)((int)&pNVar6->right + 2);
            *(undefined2 *)(&local_1a + iVar2 + -1) = uVar1;
            iVar2 = iVar2 + -1;
            local_1e = pNVar6->left;
          }
          if ((0 < iVar2) && (pNVar6->kind == *(TypeKind *)&local_6->param_kinds)) {
            local_1a = local_1e;
LAB_171d_0115:
            if (*(uint *)&local_a->right < 7) {
                    /* WARNING: Switch is manually overridden */
              switch((undefined4)*(undefined2 *)(*(uint *)&local_a->right * 2 + 0x12d)) {
              case 0x1730b:
                pNVar11 = gen_value(local_1a,-0x7fed);
                pNVar7 = (Node *)pNVar11;
                uVar10 = (undefined2)((ulong)pNVar11 >> 0x10);
                if ((*(int *)&pNVar7->right == 1) && (iVar2 = reg_is_free(2), iVar2 != 0)) {
                  gen_op(I_CWD);
                  gen_op_r_r(I_XOR,1,2);
                  gen_op_r_r(I_SUB,1,2);
                }
                else {
                  label = new_label_with_buf();
                  gen_op_n_n(I_OR,pNVar11,pNVar11);
                  pLStack_26 = (Label *)label;
                  (*(void *)backend.emit_cond_jump)
                            (0x104e,pLStack_26,(char)((ulong)label >> 0x10),5,0x26);
                  gen_op_n(I_NEG,pNVar11);
                  code_label(label);
                }
                break;
              case 0x173b9:
                gen_op(I_CLI);
                break;
              case 0x173c5:
                gen_op(I_STI);
                break;
              case 0x173d1:
                uVar4 = (int)*(char *)&((Node *)local_1a)->type >> 0xf;
                uVar3 = (uint)*(char *)&((Node *)pNStack_16)->type;
                uVar5 = (int)uVar3 >> 0xf;
                if ((int)((uVar3 ^ uVar5) - uVar5) <
                    (int)(((int)*(char *)&((Node *)local_1a)->type ^ uVar4) - uVar4)) {
                  if ((local_1a->op != OP_ICONST) || (0xff < *(uint *)&((Node *)local_1a)->left)) {
                    local_1a = gen_value(local_1a,2);
                  }
                  pNVar11 = gen_value(pNStack_16,1);
                  release_operand(pNVar11);
                  if (local_1a->op == (OP_COMMA|OP_REGVAR)) {
                    gen_op_r(I_POP,2);
                  }
                }
                else {
                  pNStack_16 = gen_value(pNStack_16,1);
                  if (((local_1a->op != OP_ICONST) || (0xff < *(uint *)&((Node *)local_1a)->left))
                     && (local_1a = gen_value(local_1a,2), pNStack_16->op == (OP_COMMA|OP_REGVAR)))
                  {
                    gen_op_r(I_POP,1);
                  }
                }
                release_operand(local_1a);
                release_operand(pNStack_16);
                gen_op_n_r(I_OUT,local_1a,0xe);
                break;
              case 0x174c2:
                if (((local_1a->op != OP_ICONST) ||
                    (*(int *)((int)&((Node *)local_1a)->left + 2) != 0)) ||
                   (0xff < *(uint *)&((Node *)local_1a)->left)) {
                  local_1a = gen_value(local_1a,2);
                  release_operand(local_1a);
                }
                n = get_reg(1,1,'\x01');
                gen_insn(0xd1,0x1f,(long)n,(long)local_1a);
                goto LAB_171d_0478;
              case 0x17528:
                spill_all_registers();
                if (local_1a->op == OP_ICONST) {
                  if (0xff < *(uint *)&((Node *)local_1a)->left) goto switchD_1000_72f8_default;
                  gen_op_n(I_INT,local_1a);
                }
                else {
                  pNVar11 = gen_value(local_1a,3);
                  release_operand(pNVar11);
                  pNVar11 = get_reg(4,4,'\x05');
                  release_operand(pNVar11);
                  pNVar11 = get_reg(7,7,'\v');
                  *(undefined1 *)((int)&((Node *)pNVar11)->type + 1) = 5;
                  gen_op_r_i(I_SHL,3,1);
                  gen_op_r_i(I_SHL,3,1);
                  gen_op_r_r(I_XOR,4,4);
                  gen_op_r_r(I_MOV,10,4);
                  gen_op(I_PUSHF);
                  pNVar11 = make_node('+',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),pNVar11,
                                      (Node *)0x0);
                  uVar9 = (undefined2)((ulong)pNVar11 >> 0x10);
                  pNVar6 = (Node *)pNVar11;
                  pNVar6->kind = TK_PTR_FAR_B;
                  *(undefined1 *)((int)&pNVar6->type + 1) = 5;
                  *(undefined1 *)((int)&pNVar6->type + 2) = 10;
                  gen_op_n(I_CALL_44,pNVar11);
                }
                regtrack_reset();
                break;
              case 0x1762c:
                intrin_emit_args(local_1e);
              }
              goto LAB_171d_047e;
            }
          }
        }
      }
switchD_1000_72f8_default:
      fatal(2);
    }
  }
LAB_171d_0478:
  pNVar7 = (Node *)n;
  uVar10 = n._2_2_;
LAB_171d_047e:
  return (Node *)CONCAT22(uVar10,pNVar7);
}


/* ---- intrin_emit_args @ 171d:0486  [inferred] ---- */
/* Walks an OP_ARGLIST emitting each argument as inline data (intrinsics such as __emit__). */

/* Walks an OP_ARGLIST emitting each argument as inline data (intrinsics such as __emit__). */

void intrin_emit_args(Node *n)

{
  int iVar1;
  Node *pNVar2;
  undefined2 in_AX;
  undefined1 uVar3;
  Node *pNVar4;
  undefined2 uVar5;
  
  uVar3 = (undefined1)((uint)in_AX >> 8);
  uVar5 = (undefined2)((ulong)n >> 0x10);
  pNVar4 = (Node *)n;
  if (n->op == OP_ARGLIST) {
                    /* WARNING: Load size is inaccurate */
    intrin_emit_args((Node *)CONCAT22(*(undefined2 *)((int)&pNVar4->left + 2),pNVar4->left));
    n = pNVar4->right;
  }
  uVar5 = (undefined2)((ulong)n >> 0x10);
  pNVar4 = (Node *)n;
  if (((((pNVar4->kind == TK_SHORT) && (n->op == OP_ICONST)) &&
       (-1 < *(int *)((int)&pNVar4->left + 2))) &&
      (iVar1 = *(int *)((int)&pNVar4->left + 2), iVar1 < 1)) &&
     ((iVar1 != 0 || (*(uint *)&pNVar4->left < 0x100)))) {
    pNVar4->kind = TK_CHAR;
  }
  if (n->op == OP_ADDR) {
    pNVar2 = pNVar4->left;
    pNVar4 = (Node *)pNVar2;
    uVar5 = (undefined2)((ulong)pNVar2 >> 0x10);
    if ((pNVar2->op == OP_AUTO) || (pNVar2->op == OP_08)) {
      if ((*(int *)&pNVar4->right < -0x80) || (0x7f < *(int *)&pNVar4->right)) {
        (*(void *)backend.emit_word)(0x171d,*(undefined2 *)&pNVar4->right);
        return;
      }
      (*(void *)backend.emit_byte)(0x171d,CONCAT11(uVar3,*(undefined1 *)&pNVar4->right));
      return;
    }
  }
  emit_static_initializer(n);
  return;
}


/* ---- expand_intrinsic_call @ 171d:0545  [inferred] ---- */
/* Name inferred from: E81 Too few parameters in call to '%s' (intrinsics __emit__, __inportb__...) */

/* Name inferred from: E81 Too few parameters in call to '%s' (intrinsics __emit__, __inportb__...)
    */

void __stdcall16far expand_intrinsic_call(int a1,Node *n)

{
  if (a1 == 6) {
    if (n == (Node *)0x0) {
      error(0x51,(char *)s___emit___3420_1a6f);
    }
    gen_emit_intrinsic(n);
  }
  return;
}


/* ---- gen_emit_intrinsic @ 171d:0573  [inferred] ---- */
/* Name inferred from: E141 Illegal parameter to '__emit__' */

/* Name inferred from: E141 Illegal parameter to '__emit__' */

void gen_emit_intrinsic(Node *n)

{
  NodeOp NVar1;
  Node *pNVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)n >> 0x10);
  pNVar2 = (Node *)n;
  if (n->op == OP_ARGLIST) {
                    /* WARNING: Load size is inaccurate */
    gen_emit_intrinsic((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->left + 2),pNVar2->left));
    n = pNVar2->right;
  }
  do {
    while( true ) {
      NVar1 = n->op;
      if (NVar1 == OP_ADDR) {
        return;
      }
      if (',' < (char)NVar1) break;
      if (NVar1 == OP_ICONST) {
        return;
      }
      if (NVar1 == OP_FCONST) {
        return;
      }
LAB_171d_05c7:
      error(0x8d);
    }
    if (NVar1 != OP_35) goto LAB_171d_05c7;
    n = ((Node *)n)->left;
  } while( true );
}

