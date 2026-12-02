/* staticinit.c - module in code segment 102e of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- emit_static_initializer @ 102e:000d  [inferred] ---- */
/* MODULE initgen (102e)
Static initializer emission (E149 Illegal initialization) */

/* MODULE initgen (102e)
   Static initializer emission (E149 Illegal initialization) */

void __stdcall16far emit_static_initializer(Node *n)

{
  TypeKind TVar1;
  uint uVar2;
  Node *pNVar3;
  Node *pNVar4;
  int iVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 unaff_SS;
  undefined2 local_12 [6];
  Node *local_6;
  
  uVar6 = (undefined2)((ulong)n >> 0x10);
  pNVar3 = (Node *)n;
  if (n->op == OP_ICONST) {
    uVar2 = (int)(char)pNVar3->kind - 1;
    if (0x12 < uVar2) {
      return;
    }
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x34)) {
    case 0x1033a:
      data_emit_byte(*(uint *)&pNVar3->left & 0xff);
      return;
    case 0x1034d:
      (*(void *)backend.emit_word)(0x1000,*(undefined2 *)&pNVar3->left);
      return;
    case 0x1035b:
      (*(void *)backend.emit_word)(0x1000,*(undefined2 *)&pNVar3->left);
      (*(void *)backend.emit_word)(0x1000,*(undefined2 *)((int)&pNVar3->left + 2));
      return;
    case 0x104e1:
      return;
    }
  }
  if (n->op != OP_FCONST) {
    local_6 = n;
    while( true ) {
      uVar7 = (undefined2)((ulong)local_6 >> 0x10);
      if (local_6->op != OP_35) break;
      local_6 = ((Node *)local_6)->left;
    }
    if ((local_6->op == OP_ADDR) &&
       ((local_6->op != OP_ADDR || (((Node *)local_6)->left->op == OP_GLOBAL)))) {
      if (local_6->op != OP_ADDR) {
        return;
      }
      mark_expr_uses(local_6);
      lower_tree((Node **)CONCAT22(unaff_SS,&local_6));
      uVar7 = (undefined2)((ulong)local_6 >> 0x10);
      pNVar4 = (Node *)local_6;
      *(undefined1 *)((int)&((Node *)pNVar4->left)->type + 2) = 0;
      uVar2 = (int)(char)pNVar3->kind - 3;
      if (uVar2 < 0x11) {
                    /* WARNING: Switch is manually overridden */
        switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x1a8)) {
        case 0x104aa:
                    /* WARNING: Load size is inaccurate */
          gen_op_n(I_DW,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar4->left + 2),pNVar4->left));
          return;
        case 0x104c0:
                    /* WARNING: Load size is inaccurate */
          gen_op_n(I_DD,(Node *)CONCAT22(*(undefined2 *)((int)&pNVar4->left + 2),pNVar4->left));
          return;
        }
      }
    }
    error(0x95);
    return;
  }
  TVar1 = pNVar3->kind;
  if (TVar1 == TK_FLOAT) {
    __ld_to_float((Node **)CONCAT22(uVar6,&pNVar3->left),(undefined2 *)CONCAT22(unaff_SS,local_12));
    for (iVar5 = 0; iVar5 < 4; iVar5 = iVar5 + 1) {
      (*(void *)backend.emit_byte)(13000,*(undefined2 *)((int)local_12 + iVar5));
    }
    return;
  }
  if (TVar1 == TK_DOUBLE) {
    __ld_to_double((Node **)CONCAT22(uVar6,&pNVar3->left),
                   (undefined2 *)CONCAT22(unaff_SS,local_12 + 2));
    for (iVar5 = 0; iVar5 < 8; iVar5 = iVar5 + 1) {
      (*(void *)backend.emit_byte)(13000,*(undefined2 *)((int)local_12 + iVar5 + 4));
    }
    return;
  }
  if (TVar1 != TK_LDOUBLE) {
    return;
  }
  for (iVar5 = 0; iVar5 < 10; iVar5 = iVar5 + 1) {
    (*(void *)backend.emit_byte)(0x102e,*(undefined1 *)((int)&pNVar3->left + iVar5));
  }
  return;
}

