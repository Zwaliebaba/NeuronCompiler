/* structgen.c - module in code segment 26f0 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_push_struct @ 26f0:0007  [inferred] ---- */
/* Pushes a struct argument: sizes 1/2/4 are retyped to scalars, others copied onto the stack. */

/* Pushes a struct argument: sizes 1/2/4 are retyped to scalars, others copied onto the stack. */

long __stdcall16far gen_push_struct(Node *n,int a1)

{
  char cVar1;
  int imm;
  Node *n_00;
  Type *pTVar2;
  void *pvVar3;
  Node *pNVar4;
  undefined2 uVar5;
  Node *pNVar6;
  int local_c;
  
  uVar5 = (undefined2)((ulong)n >> 0x10);
  pNVar6 = ((Node *)n)->left;
  n_00 = ((Node *)n)->right;
  pTVar2 = ((Node *)pNVar6)->type;
  pvVar3 = ((Type *)pTVar2)->tag;
  imm = *(int *)((int)(void *)pvVar3 + 0x10);
  if (((imm == 1) || (imm == 2)) || (imm == 4)) {
    retype_struct_tree(n,*(int *)((imm + -1) * 2 + 0x2fde));
  }
  else {
    spill_all_registers();
    pNVar6 = gen_value(pNVar6,-0x7fe5);
    pNVar4 = (Node *)pNVar6;
    uVar5 = (undefined2)((ulong)pNVar6 >> 0x10);
    if (a1 != -1) {
      cVar1 = *(char *)((int)&pNVar4->type + 2);
      local_c = (int)cVar1;
      if (local_c == 10) {
        gen_op_r(I_PUSH,10);
      }
      *(undefined1 *)((int)&pNVar4->type + 2) = 0;
      gen_op_n(I_PUSH,pNVar6);
      *(char *)((int)&pNVar4->type + 2) = cVar1;
    }
    if (*(char *)((int)&pNVar4->type + 2) == '\0') {
      gen_op_r(I_PUSH,0xb);
    }
    else {
      gen_op_r(I_PUSH,(int)*(char *)((int)&pNVar4->type + 2));
    }
    *(undefined1 *)((int)&pNVar4->type + 2) = 0;
    gen_op_n(I_PUSH,pNVar6);
    release_operand(pNVar6);
    pNVar6 = gen_value(n_00,-0x7fe5);
    pNVar4 = (Node *)pNVar6;
    uVar5 = (undefined2)((ulong)pNVar6 >> 0x10);
    if (*(int *)&pNVar4->right == 0x16) {
      gen_op_r(I_PUSH,2);
      gen_op_r(I_PUSH,1);
    }
    else {
      if (*(char *)((int)&pNVar4->type + 2) == '\0') {
        gen_op_r(I_PUSH,0xb);
      }
      else {
        gen_op_r(I_PUSH,(int)*(char *)((int)&pNVar4->type + 2));
      }
      *(undefined1 *)((int)&pNVar4->type + 2) = 0;
      gen_op_n(I_PUSH,pNVar6);
    }
    gen_op_r_i(I_MOV,4,imm);
    release_operand(pNVar6);
    (*(void *)backend.emit_call)(0x21ab,0x2fe6,0x3420);
    sp_offset = sp_offset + 8;
    if (a1 == -1) {
      n._2_2_ = 0;
      n._0_2_ = (Node *)0x0;
      goto LAB_26f0_01f4;
    }
    n = get_reg(a1,-0x7fef,'\v');
    gen_op_n(I_POP,n);
    if (local_c == 10) {
      gen_op_r(I_POP,10);
    }
    *(undefined1 *)((int)&((Node *)n)->type + 2) = (undefined1)local_c;
  }
LAB_26f0_01f4:
  return CONCAT22(n._2_2_,(Node *)n);
}


/* ---- retype_struct_tree @ 26f0:01fc  [verified] ---- */
/* Gives struct-typed nodes in a tree a scalar kind (for 1/2/4-byte structs). */

/* Gives struct-typed nodes in a tree a scalar kind (for 1/2/4-byte structs). */

void retype_struct_tree(Node *n,int a1)

{
  int iVar1;
  
  if (n != (Node *)0x0) {
    if (((Node *)n)->kind == TK_STRUCT) {
      ((Node *)n)->kind = (TypeKind)a1;
      *(undefined1 *)&((Node *)n)->type = 0;
      *(undefined1 *)((int)&((Node *)n)->type + 2) = 0;
      *(undefined1 *)((int)&((Node *)n)->type + 1) = 0;
      iVar1 = is_simple_operand(n);
      if (iVar1 == 0) {
        if (n->op != OP_CALL) {
          if (n->op != OP_COMMA) {
                    /* WARNING: Load size is inaccurate */
            retype_struct_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                                ((Node *)n)->left),a1);
          }
          if (n->op != OP_37) {
                    /* WARNING: Load size is inaccurate */
            retype_struct_tree((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                                ((Node *)n)->right),a1);
          }
        }
      }
    }
  }
  return;
}


/* ---- gen_struct_copy @ 26f0:026c  [inferred] ---- */
/* Block copy for struct assignment (mov cx / rep movsw, setting up DS/ES). */

/* Block copy for struct assignment (mov cx / rep movsw, setting up DS/ES). */

Node * __stdcall16far gen_struct_copy(Node *n1,Node *n2,int a1)

{
  undefined2 uVar1;
  uint uVar2;
  Node *pNVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  Node *pNVar6;
  Node *local_6;
  
  pNVar6 = gen_call(n2);
  uVar1 = (undefined2)((ulong)pNVar6 >> 0x10);
                    /* WARNING: Load size is inaccurate */
  uVar2 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&((Node *)n2)->type + 2),
                                       ((Node *)n2)->type));
  pNVar3 = (Node *)n1;
  uVar4 = (undefined2)((ulong)n1 >> 0x10);
  if ((uVar2 == 3) || (4 < uVar2)) {
    release_operand(pNVar6);
    gen_op_r_r(I_MOV,3,1);
    if ((*(byte *)((int)&((Node *)((Node *)n2)->left)->type + 1) & 8) == 0) {
      pNVar6 = get_reg(3,3,'\a');
      local_6 = (Node *)pNVar6;
      uVar1 = (undefined2)((ulong)pNVar6 >> 0x10);
      *(undefined1 *)((int)&pNVar3->type + 2) = 0;
    }
    else {
      pNVar6 = get_reg(7,7,'\v');
      local_6 = (Node *)pNVar6;
      uVar1 = (undefined2)((ulong)pNVar6 >> 0x10);
      gen_op_r_r(I_MOV,10,2);
      *(undefined1 *)((int)&pNVar3->type + 2) = 10;
    }
    if (a1 == 0) {
      *(undefined2 *)((int)&pNVar3->left + 2) = uVar1;
      *(Node **)&pNVar3->left = local_6;
    }
    else {
      uVar5 = (undefined2)((ulong)pNVar3->left >> 0x10);
      pNVar3 = (Node *)pNVar3->left;
      *(undefined2 *)((int)&pNVar3->left + 2) = uVar1;
      *(Node **)&pNVar3->left = local_6;
    }
    return n1;
  }
  uVar2 = (int)(char)pNVar3->kind - 1;
  if (10 < uVar2) goto override_jmp_26f0_0363_case_4;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x368)) {
  case 0x2727e:
    *(undefined1 *)((int)&((Node *)pNVar6)->type + 1) = *(undefined1 *)((int)&pNVar3->type + 1);
  case 0x2728c:
override_jmp_26f0_0363_case_4:
    ((Node *)pNVar6)->kind = pNVar3->kind;
    break;
  case 0x272a2:
    release_operand(pNVar6);
    if (a1 == 1) {
      gen_op_r_r(I_MOV,0xe,0x12);
      gen_op_r_r(I_MOV,0x12,0x11);
    }
    else if (a1 == 2) {
      pNVar6 = get_reg(2,2,pNVar3->kind);
      return pNVar6;
    }
    pNVar6 = get_reg(1,1,pNVar3->kind);
    break;
  case 0x27308:
    release_operand(pNVar6);
    if (a1 == 1) {
      pNVar6 = get_reg(0x12,0x12,pNVar3->kind);
    }
    else if (a1 == 2) {
      pNVar6 = get_reg(0x11,0x11,pNVar3->kind);
    }
    else if (a1 == 3) {
      pNVar6 = get_reg(0x15,0x15,pNVar3->kind);
    }
    else {
      pNVar6 = get_reg(0xe,0xe,pNVar3->kind);
    }
  }
  return pNVar6;
}


/* ---- gen_struct_arg_copy @ 26f0:0480  [inferred] ---- */
/* Struct copy used when pushing call arguments. */

/* Struct copy used when pushing call arguments. */

int __stdcall16far gen_struct_arg_copy(Node *n)

{
  Type *pTVar1;
  void *pvVar2;
  Node *pNVar3;
  int iVar4;
  undefined2 uVar5;
  uint imm;
  Node *n_00;
  
  pTVar1 = ((Node *)n)->type;
  pvVar2 = ((Type *)pTVar1)->tag;
  imm = *(uint *)((int)(void *)pvVar2 + 0x10);
  if (((imm == 1) || (imm == 2)) || (imm == 4)) {
    retype_struct_tree(n,*(int *)((imm - 1) * 2 + 0x2fde));
    iVar4 = 1;
  }
  else {
    n_00 = gen_value(n,-0x7fe5);
    uVar5 = (undefined2)((ulong)n_00 >> 0x10);
    pNVar3 = (Node *)n_00;
    release_operand(n_00);
    if (*(int *)&pNVar3->right != 0x16) {
      if (*(char *)((int)&pNVar3->type + 2) == '\0') {
        gen_op_r_r(I_MOV,2,0xb);
      }
      else {
        gen_op_r_r(I_MOV,2,(int)*(char *)((int)&pNVar3->type + 2));
      }
      *(undefined1 *)((int)&pNVar3->type + 2) = 0;
      gen_op_r_n(I_MOV,1,n_00);
    }
    if ((imm & 1) != 0) {
      imm = imm + 1;
    }
    gen_op_r_i(I_MOV,4,imm);
    (*(void *)backend.emit_call)();
    sp_offset = sp_offset - imm;
    iVar4 = 0;
  }
  return iVar4;
}


/* ---- retype_small_struct @ 26f0:0553  [verified] ---- */
/* retype_struct_tree with the kind for size 1/2/4 (table 3420:2FDE). */

/* retype_struct_tree with the kind for size 1/2/4 (table 3420:2FDE). */

void __stdcall16far retype_small_struct(Node *n,int a1)

{
  retype_struct_tree(n,*(int *)((a1 + -1) * 2 + 0x2fde));
  return;
}

