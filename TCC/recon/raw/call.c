/* call.c - module in code segment 2d2e of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_call @ 2d2e:0005  [verified] ---- */
/* Function call: inline intrinsics first (gen_inline_function); otherwise push args, call, and put the result in a register by return kind. */

/* Function call: inline intrinsics first (gen_inline_function); otherwise push args, call, and put
   the result in a register by return kind. */

Node * __stdcall16far gen_call(Node *n)

{
  undefined2 uVar1;
  undefined2 uVar2;
  Node *pNVar3;
  uint uVar4;
  uint uVar5;
  int a1;
  Node *pNVar6;
  int local_8;
  Node *pNStack_6;
  
  pNVar6 = gen_inline_function(n);
  pNVar3 = (Node *)pNVar6;
  uVar1 = (undefined2)((ulong)pNVar6 >> 0x10);
  if (pNVar6->op != OP_CALL) {
    return pNVar6;
  }
  spill_all_registers();
  uVar4 = (uint)*(char *)((int)&((Node *)pNVar3->left)->type + 1);
  if (*(int *)&pNVar3->right == 0 && *(int *)((int)&pNVar3->right + 2) == 0) {
    local_8 = 0;
  }
  else {
                    /* WARNING: Load size is inaccurate */
    local_8 = gen_push_args((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->right + 2),pNVar3->right)
                            ,uVar4 & 7);
  }
                    /* WARNING: Load size is inaccurate */
  gen_call_insn((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->left + 2),pNVar3->left),local_8,
                (int)(char)pNVar3->kind);
  uVar5 = (int)(char)pNVar3->kind - 7;
  if (0xb < uVar5) {
override_jmp_2d2e_0095_case_8:
    pNVar6 = get_reg(1,1,pNVar3->kind);
    return pNVar6;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar5 * 2 + 0x9a)) {
  case 0x2d392:
    goto override_jmp_2d2e_0095_case_8;
  case 0x2d3a8:
    pNVar6 = get_reg(-0x7f80,-0x7f80,'\r');
    break;
  case 0x2d3b9:
    if ((uVar4 & 8) == 0) {
      a1 = 1;
    }
    else {
      a1 = 0x16;
    }
    pNVar6 = get_reg(a1,a1,pNVar3->kind);
    break;
  case 0x2d3d9:
    pNVar6 = get_reg(0x16,0x16,pNVar3->kind);
    break;
  case 0x2d3ee:
    pNVar6 = get_reg(0x16,0x16,pNVar3->kind);
    pNStack_6 = (Node *)pNVar6;
    uVar2 = (undefined2)((ulong)pNVar6 >> 0x10);
    goto LAB_2d2e_0142;
  case 0x2d409:
    pNVar6 = get_reg(1,1,pNVar3->kind);
    pNStack_6 = (Node *)pNVar6;
    uVar2 = (undefined2)((ulong)pNVar6 >> 0x10);
LAB_2d2e_0142:
    *(undefined1 *)((int)&pNStack_6->type + 1) = *(undefined1 *)((int)&pNVar3->type + 1);
    pNVar6 = (Node *)CONCAT22(uVar2,pNStack_6);
  }
  return pNVar6;
}


/* ---- gen_push_args @ 2d2e:015d  [verified] ---- */
/* Walks the OP_ARGLIST chain, pushing right-to-left for C or left-to-right for Pascal; returns bytes pushed. */

/* Walks the OP_ARGLIST chain, pushing right-to-left for C or left-to-right for Pascal; returns
   bytes pushed. */

int gen_push_args(Node *n,int a1)

{
  int iVar1;
  int iVar2;
  Node *pNVar3;
  uint uVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  if (n->op == OP_ARGLIST) {
                    /* WARNING: Load size is inaccurate */
    iVar1 = arg_stack_size((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->right + 2),pNVar3->right))
    ;
    if (a1 != 1) {
                    /* WARNING: Load size is inaccurate */
      gen_push_arg((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->right + 2),pNVar3->right));
    }
                    /* WARNING: Load size is inaccurate */
    iVar2 = gen_push_args((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->left + 2),pNVar3->left),a1)
    ;
    uVar4 = iVar1 + iVar2;
    if (a1 == 1) {
                    /* WARNING: Load size is inaccurate */
      gen_push_arg((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->right + 2),pNVar3->right));
    }
    *(undefined2 *)((int)&pNVar3->right + 2) = 0;
    *(undefined2 *)&pNVar3->right = 0;
    *(undefined2 *)((int)&pNVar3->left + 2) = 0;
    *(undefined2 *)&pNVar3->left = 0;
  }
  else {
    uVar4 = arg_stack_size(n);
    gen_push_arg(n);
  }
  if ((uVar4 & 1) != 0) {
    uVar4 = uVar4 + 1;
  }
  return uVar4;
}


/* ---- gen_call_insn @ 2d2e:01f2  [inferred] ---- */
/* Emits the call (near/far, through a pointer, interrupt -> pushf) and the stack cleanup. */

/* Emits the call (near/far, through a pointer, interrupt -> pushf) and the stack cleanup. */

void gen_call_insn(Node *n,int a1,int a2)

{
  word wVar1;
  byte bVar2;
  int mask;
  undefined2 uVar3;
  Node *pNVar4;
  Label *label;
  
  uVar3 = (undefined2)((ulong)n >> 0x10);
  bVar2 = *(byte *)((int)&((Node *)n)->type + 1);
  if (n->op == OP_DEREF) {
    if ((bVar2 & 7) == 3) {
      gen_op(I_PUSHF);
    }
    pNVar4 = ((Node *)n)->left;
    if (((Node *)pNVar4)->kind == TK_PTR_FAR_B) {
      mask = -0x7ef8;
    }
    else {
      mask = -0x7fed;
    }
    pNVar4 = gen_simple_operand(pNVar4,mask);
    uVar3 = (undefined2)((ulong)pNVar4 >> 0x10);
    release_operand(pNVar4);
    if (((bVar2 & 8) != 0) && (((Node *)pNVar4)->kind != TK_PTR_FAR_B)) {
      gen_op_r(I_PUSH,0xc);
    }
    wVar1 = sp_offset;
    if ((((Node *)pNVar4)->kind == TK_PTR_FAR_B) && (pNVar4->op == OP_REGVAR)) {
      label = new_label_with_buf();
      gen_op_r(I_PUSH,0xc);
      (*(void *)backend.emit_mov_reg_offset)(0x104e,label,4);
      gen_op_r(I_PUSH,4);
      gen_op_nhi(I_PUSH,pNVar4);
      gen_op_nlo(I_PUSH,pNVar4);
      gen_op(I_RET_3D);
      code_label(label);
      sp_offset = wVar1;
    }
    else {
      gen_op_n(I_CALL_44,pNVar4);
    }
  }
  else {
    if ((bVar2 & 7) == 3) {
      gen_op(I_PUSHF);
    }
    gen_op_n(I_CALL,n);
  }
  wVar1 = sp_offset + a1;
  if ((bVar2 & 7) == 1) {
    sp_offset = wVar1;
    return;
  }
  sp_offset = wVar1;
  if ((wVar1 == 0) && ((frame_size != 0 || (param_bytes != 0)))) {
    if (((opt_speed != 0) || (2 < a1)) || (a2 == 0xd)) {
      gen_op_r_r(I_MOV,0x19,0x18);
      sp_offset = wVar1;
      return;
    }
    if (a1 == 0) {
      return;
    }
LAB_2d2e_03f5:
    gen_op_r(I_POP,4);
  }
  else {
    if ((opt_speed == 0) && (a2 != 0xd)) {
      if (a1 < 5) {
        if (a1 < 3) {
          if (a1 < 1) {
            return;
          }
        }
        else {
          gen_op_r(I_POP,4);
        }
        goto LAB_2d2e_03f5;
      }
    }
    else if (a1 < 3) {
      if (a1 < 1) {
        return;
      }
      gen_op_r(I_INC,0x19);
      gen_op_r(I_INC,0x19);
      sp_offset = wVar1;
      return;
    }
    gen_op_r_i(I_ADD,0x19,a1);
  }
  sp_offset = wVar1;
  return;
}


/* ---- arg_stack_size @ 2d2e:0410  [verified] ---- */
/* Stack bytes for one argument: struct size, or type size rounded up to 2. */

/* Stack bytes for one argument: struct size, or type size rounded up to 2. */

int arg_stack_size(Node *n)

{
  void *pvVar1;
  Node *pNVar2;
  int iVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)n >> 0x10);
  pNVar2 = (Node *)n;
  if (pNVar2->kind == TK_STRUCT) {
    pvVar1 = ((Type *)pNVar2->type)->tag;
    iVar3 = *(int *)((int)(void *)pvVar1 + 0x10);
  }
  else {
    iVar3 = *(int *)((char)pNVar2->kind * 2 + 0x2a8);
    if (iVar3 == 1) {
      iVar3 = 2;
    }
  }
  return iVar3;
}


/* ---- gen_push_arg_int @ 2d2e:044b  [inferred] ---- */
/* Pushes an argument; constants become int. */

/* Pushes an argument; constants become int. */

void __stdcall16far gen_push_arg_int(Node *n)

{
  if (n->op == OP_ICONST) {
    ((Node *)n)->kind = TK_LONG;
  }
  gen_push_arg(n);
  return;
}


/* ---- gen_push_arg @ 2d2e:0469  [verified] ---- */
/* Pushes one argument, dispatching on its kind. */

/* Pushes one argument, dispatching on its kind. */

void gen_push_arg(Node *n)

{
  uint uVar1;
  int iVar2;
  Node *pNVar3;
  undefined2 uVar4;
  Node *pNVar5;
  
LAB_2d2e_046d:
  uVar4 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  uVar1 = (int)(char)pNVar3->kind - 1;
  if (0x11 < uVar1) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0x487)) {
  case 0x2d78b:
    if (n->op == OP_ADDR) {
                    /* WARNING: Load size is inaccurate */
      gen_push_address((Node *)CONCAT22(*(undefined2 *)((int)&pNVar3->left + 2),pNVar3->left));
      return;
    }
    break;
  case 0x2d89d:
    goto override_jmp_2d2e_0482_case_2;
  case 0x2d8cf:
    if ((n->op == OP_DEREF) && (((Node *)pNVar3->left)->kind == TK_PTR_FAR_B)) {
      n = gen_value(n,-0x7ffa);
    }
    else if ((opt_186 == 0) || (n->op != OP_ICONST)) {
      n = gen_simple_operand(n,-0x7ffa);
    }
    release_operand(n);
    ((Node *)n)->kind = TK_SHORT;
    goto LAB_2d2e_0652;
  case 0x2d944:
    n = gen_value(n,-0x7f78);
    iVar2 = node_in_reg_class(n,-0x7f80);
    if (iVar2 != 0) {
      release_operand(n);
      gen_fpu_stack_transfer(0x17,0xc,-4);
      return;
    }
    ((Node *)n)->kind = TK_LONG;
    goto LAB_2d2e_0591;
  case 0x2d991:
    pNVar5 = gen_value(n,-0x7f80);
    release_operand(pNVar5);
    fpu_discard(0);
    return;
  case 0x2d9b1:
    if (((char)n->op < '\x01') || ('\t' < (char)n->op)) {
      pNVar5 = gen_value(n,-0x7f80);
      release_operand(pNVar5);
      gen_fpu_push_double();
      return;
    }
    gen_push_float_const(n);
    return;
  case 0x2d9e8:
    goto override_jmp_2d2e_0482_case_17;
  case 0x2d9fa:
    return;
  }
  if ((n->op == OP_ICONST) && (*(int *)&pNVar3->left == 0 && *(int *)((int)&pNVar3->left + 2) == 0))
  {
    iVar2 = regtrack_forget_flags();
    if (iVar2 != 0) {
LAB_2d2e_051b:
      gen_op_r(I_PUSH,iVar2);
      gen_op_r(I_PUSH,iVar2);
      return;
    }
    if (opt_186 == 0) {
      pNVar5 = get_reg(-0x7ffe,-0x7ffe,'\x03');
      release_operand(pNVar5);
      iVar2 = *(int *)&((Node *)pNVar5)->right;
      gen_op_r_i(I_MOV,iVar2,0);
      goto LAB_2d2e_051b;
    }
  }
  else if ((n->op == OP_35) && (((Node *)pNVar3->left)->kind == TK_KIND7_SIZE2)) {
    n = pNVar3->left;
    iVar2 = segreg_for_modifier((int)*(char *)((int)&((Node *)n)->type + 1));
    gen_op_r(I_PUSH,iVar2);
override_jmp_2d2e_0482_case_2:
    if ((opt_186 == 0) || (n->op != OP_ICONST)) {
      n = gen_simple_operand(n,-0x7fed);
    }
    release_operand(n);
LAB_2d2e_0652:
    gen_op_n(I_PUSH,n);
    return;
  }
  if ((opt_186 == 0) || (n->op != OP_ICONST)) {
    n = gen_simple_operand(n,-0x7ff8);
  }
LAB_2d2e_0591:
  release_operand(n);
  gen_op_nhi(I_PUSH,n);
  gen_op_nlo(I_PUSH,n);
  return;
override_jmp_2d2e_0482_case_17:
  iVar2 = gen_struct_arg_copy(n);
  if (iVar2 == 0) {
    return;
  }
  goto LAB_2d2e_046d;
}

