/* tree.c - module in code segment 2746 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- new_null_node @ 2746:000d  [verified] ---- */
/* Zeroed 16-byte node (OP_NULL): result after Undefined symbol / bad typedef use. */

/* Zeroed 16-byte node (OP_NULL): result after Undefined symbol / bad typedef use. */

Node * __cdecl16far new_null_node(void)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(0x10);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  pNVar2->kind = TK_NONE;
  *(undefined2 *)((int)&pNVar2->type + 2) = 0;
  *(undefined2 *)&pNVar2->type = 0;
  pNVar3->op = OP_NULL;
  *(undefined2 *)((int)&pNVar2->left + 2) = 0;
  *(undefined2 *)&pNVar2->left = 0;
  *(undefined2 *)((int)&pNVar2->right + 2) = 0;
  *(undefined2 *)&pNVar2->right = 0;
  return pNVar3;
}


/* ---- make_node @ 2746:005e  [verified] ---- */
/* Generic binary node (14 bytes). */

/* Generic binary node (14 bytes). */

Node * __stdcall16far make_node(uchar op,Type *type,Node *left,Node *right)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(0xe);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  *(undefined2 *)((int)&pNVar2->type + 2) = type._2_2_;
  *(Type **)&pNVar2->type = (Type *)type;
  pNVar3->op = op;
  if (type == (Type *)0x0) {
    pNVar2->kind = TK_NONE;
  }
  else {
    pNVar2->kind = ((Type *)type)->kind;
  }
  *(undefined2 *)((int)&pNVar2->left + 2) = left._2_2_;
  *(Node **)&pNVar2->left = (Node *)left;
  *(undefined2 *)((int)&pNVar2->right + 2) = right._2_2_;
  *(Node **)&pNVar2->right = (Node *)right;
  return pNVar3;
}


/* ---- make_int_leaf @ 2746:00d3  [verified] ---- */
/* Leaf with an int at +10 (OP_VARARGS, OP_08). */

/* Leaf with an int at +10 (OP_VARARGS, OP_08). */

Node * __stdcall16far make_int_leaf(uchar op,Type *type,int value)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(0xc);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  *(undefined2 *)((int)&pNVar2->type + 2) = type._2_2_;
  *(Type **)&pNVar2->type = (Type *)type;
  pNVar3->op = op;
  if (type == (Type *)0x0) {
    pNVar2->kind = TK_NONE;
  }
  else {
    pNVar2->kind = ((Type *)type)->kind;
  }
  *(int *)&pNVar2->right = value;
  *(undefined2 *)((int)&pNVar2->left + 2) = 0;
  *(undefined2 *)&pNVar2->left = 0;
  return pNVar3;
}


/* ---- make_sym_leaf @ 2746:013f  [verified] ---- */
/* Leaf referencing a symbol: OP_AUTO (7), OP_REGVAR (4). */

/* Leaf referencing a symbol: OP_AUTO (7), OP_REGVAR (4). */

Node * __stdcall16far make_sym_leaf(uchar op,Type *type,Symbol *sym)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(0xc);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  *(undefined2 *)((int)&pNVar2->type + 2) = type._2_2_;
  *(Type **)&pNVar2->type = (Type *)type;
  pNVar3->op = op;
  if (type == (Type *)0x0) {
    pNVar2->kind = TK_NONE;
  }
  else {
    pNVar2->kind = ((Type *)type)->kind;
  }
  *(undefined2 *)((int)&pNVar2->left + 2) = sym._2_2_;
  *(Symbol **)&pNVar2->left = (Symbol *)sym;
  *(undefined2 *)&pNVar2->right = 0;
  return pNVar3;
}


/* ---- make_global_ref @ 2746:01ac  [verified] ---- */
/* OP_GLOBAL: static/extern object or string literal. */

/* OP_GLOBAL: static/extern object or string literal. */

Node * __stdcall16far make_global_ref(Type *type,char *sym)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(0xc);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  *(undefined2 *)((int)&pNVar2->type + 2) = type._2_2_;
  *(Type **)&pNVar2->type = (Type *)type;
  pNVar3->op = OP_GLOBAL;
  if (type == (Type *)0x0) {
    pNVar2->kind = TK_NONE;
  }
  else {
    pNVar2->kind = ((Type *)type)->kind;
  }
  *(undefined2 *)&pNVar2->right = 0;
  *(undefined2 *)((int)&pNVar2->left + 2) = sym._2_2_;
  *(char **)&pNVar2->left = (char *)sym;
  return pNVar3;
}


/* ---- make_bitfield_node @ 2746:0214  [verified] ---- */
/* OP_BITFIELD over a struct member; the two bytes come from the bitfield type at +0xC and +6. */

/* OP_BITFIELD over a struct member; the two bytes come from the bitfield type at +0xC and +6. */

Node * __stdcall16far make_bitfield_node(Type *type,Node *object,uchar bits_c,uchar bits_6)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(0xc);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  *(undefined2 *)((int)&pNVar2->type + 2) = type._2_2_;
  *(Type **)&pNVar2->type = (Type *)type;
  pNVar3->op = OP_BITFIELD;
  if (type == (Type *)0x0) {
    pNVar2->kind = TK_NONE;
  }
  else {
    pNVar2->kind = ((Type *)type)->kind;
  }
  *(undefined2 *)((int)&pNVar2->left + 2) = object._2_2_;
  *(Node **)&pNVar2->left = (Node *)object;
  *(uchar *)&pNVar2->right = bits_c;
  *(uchar *)((int)&pNVar2->right + 1) = bits_6;
  return pNVar3;
}


/* ---- make_int_const @ 2746:0284  [verified] ---- */
/* OP_ICONST. */

/* OP_ICONST. */

Node * __stdcall16far make_int_const(Type *type,long value)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  
  pNVar3 = arena_alloc(10);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  *(undefined2 *)((int)&pNVar2->type + 2) = type._2_2_;
  *(Type **)&pNVar2->type = (Type *)type;
  pNVar3->op = OP_ICONST;
  if (type == (Type *)0x0) {
    pNVar2->kind = TK_NONE;
  }
  else {
    pNVar2->kind = ((Type *)type)->kind;
  }
  *(undefined2 *)((int)&pNVar2->left + 2) = value._2_2_;
  *(undefined2 *)&pNVar2->left = (undefined2)value;
  return pNVar3;
}


/* ---- make_float_const @ 2746:02e6  [verified] ---- */
/* OP_FCONST: copies a 10-byte long double. */

/* OP_FCONST: copies a 10-byte long double. */

Node * __stdcall16far make_float_const(char *value,int kind)

{
  Node *pNVar1;
  Node *pNVar2;
  Type *pTVar3;
  undefined2 uStack_4;
  
  pNVar2 = arena_alloc(0x10);
  pNVar1 = (Node *)pNVar2;
  uStack_4 = (undefined2)((ulong)pNVar2 >> 0x10);
  pTVar3 = basic_type(kind,0);
  *(undefined2 *)((int)&pNVar1->type + 2) = (int)((ulong)pTVar3 >> 0x10);
  *(Type **)&pNVar1->type = (Type *)pTVar3;
  pNVar2->op = OP_FCONST;
  pNVar1->kind = (TypeKind)kind;
  movmem(value,(Node **)CONCAT22(uStack_4,&pNVar1->left),10);
  return pNVar2;
}


/* ---- new_label @ 2746:0341  [verified] ---- */
/* 22-byte OP_LABEL node, number from counter 3420:7418, empty circular list at +10/+14. */

/* 22-byte OP_LABEL node, number from counter 3420:7418, empty circular list at +10/+14. */

Label * __cdecl16far new_label(void)

{
  Label *pLVar1;
  undefined2 uVar2;
  Label *dest;
  
  dest = arena_alloc(0x16);
  uVar2 = (undefined2)((ulong)dest >> 0x10);
  pLVar1 = (Label *)dest;
  setmem(dest,0x16,'\0');
  dest->op = OP_LABEL;
  pLVar1->id = label_counter;
  label_counter = label_counter + 1;
  *(undefined2 *)((int)&pLVar1->user_prev + 2) = uVar2;
  *(Label **)&pLVar1->user_prev = pLVar1;
  *(undefined2 *)((int)&pLVar1->user_next + 2) = uVar2;
  *(Label **)&pLVar1->user_next = pLVar1;
  return dest;
}


/* ---- new_label_with_buf @ 2746:0393  [inferred] ---- */
/* new_label() whose +10 field is replaced by a 2-byte xalloc buffer (used by stmtgen for switch). */

/* new_label() whose +10 field is replaced by a 2-byte xalloc buffer (used by stmtgen for switch).
    */

Label * __cdecl16far new_label_with_buf(void)

{
  undefined2 uVar1;
  Label *pLVar2;
  void *pvVar3;
  
  pLVar2 = new_label();
  uVar1 = (undefined2)((ulong)pLVar2 >> 0x10);
  pvVar3 = xalloc(2);
  *(undefined2 *)((int)&((Label *)pLVar2)->user_next + 2) = (int)((ulong)pvVar3 >> 0x10);
  *(void **)&((Label *)pLVar2)->user_next = (void *)pvVar3;
  return pLVar2;
}


/* ---- rewrite_compound_assign @ 2746:03c0  [inferred] ---- */
/* x op= y -> x = x op y (via a temp if x contains a call). */

/* x op= y -> x = x op y (via a temp if x contains a call). */

Node * __stdcall16far rewrite_compound_assign(int op,Node *lhs,Node *rhs)

{
  int iVar1;
  Node *pNVar2;
  undefined2 uVar3;
  Symbol *sym;
  Node *pNVar4;
  Node *pNVar5;
  Node *pNVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  Node *local_12;
  undefined2 uStack_10;
  
  iVar1 = tree_has_call(lhs);
  if (iVar1 == 0) {
    uVar7 = 0x17;
    uVar8 = 0;
    pNVar5 = copy_tree_strip_assign(lhs);
    iVar1 = op + -0xb;
    pNVar6 = copy_tree_strip_postincdec(lhs);
    pNVar6 = build_expr(iVar1,pNVar6,rhs);
    pNVar5 = build_expr(CONCAT11(uVar8,uVar7),pNVar5,pNVar6);
  }
  else {
    pNVar5 = lhs;
    if (lhs->op == OP_BITFIELD) {
      pNVar5 = ((Node *)lhs)->left;
    }
    uStack_10 = (undefined2)((ulong)pNVar5 >> 0x10);
    local_12 = (Node *)pNVar5;
    pNVar5 = local_12->left;
    uVar3 = (undefined2)((ulong)pNVar5 >> 0x10);
    pNVar2 = (Node *)pNVar5;
                    /* WARNING: Load size is inaccurate */
    sym = new_symbol((char *)0x0,5,
                     (Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),pNVar2->type),1);
                    /* WARNING: Load size is inaccurate */
    pNVar6 = make_sym_leaf('\a',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),
                                                 pNVar2->type),sym);
                    /* WARNING: Load size is inaccurate */
    pNVar4 = make_sym_leaf('\a',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),
                                                 pNVar2->type),sym);
    *(undefined2 *)((int)&local_12->left + 2) = (int)((ulong)pNVar4 >> 0x10);
    *(Node **)&local_12->left = (Node *)pNVar4;
    pNVar5 = build_expr(0x17,pNVar6,pNVar5);
    iVar1 = op + -0xb;
    pNVar6 = copy_tree_strip_postincdec(lhs);
    pNVar6 = build_expr(iVar1,pNVar6,rhs);
    pNVar6 = build_expr(0x17,lhs,pNVar6);
    uVar3 = (undefined2)((ulong)pNVar6 >> 0x10);
                    /* WARNING: Load size is inaccurate */
    pNVar5 = make_node('8',(Type *)CONCAT22(*(undefined2 *)((int)&((Node *)pNVar6)->type + 2),
                                            ((Node *)pNVar6)->type),pNVar5,pNVar6);
  }
  return pNVar5;
}


/* ---- rewrite_float_postincdec @ 2746:050b  [inferred] ---- */
/* Float x++/x--: uses the 1.0L constant at 3420:2FF4 and OP_37. */

/* Float x++/x--: uses the 1.0L constant at 3420:2FF4 and OP_37. */

Node * __stdcall16far rewrite_float_postincdec(int op,Node *n)

{
  int iVar1;
  Node *pNVar2;
  undefined2 uVar3;
  Node *pNVar4;
  Symbol *sym;
  Node *pNVar5;
  Node *pNVar6;
  Node *pNVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  
  pNVar4 = make_float_const((char *)0x34202ff4,0xc);
  iVar1 = tree_has_call(n);
  if (iVar1 == 0) {
    pNVar5 = copy_tree_strip_postincdec(n);
    uVar3 = (undefined2)((ulong)pNVar5 >> 0x10);
    pNVar6 = copy_tree_strip_assign(n);
    if (op == 0x2e) {
      iVar1 = 0xd;
    }
    else {
      iVar1 = 0xe;
    }
    uVar8 = 0x17;
    uVar9 = 0;
    pNVar7 = copy_tree_strip_assign(pNVar6);
    pNVar6 = copy_tree_strip_postincdec(pNVar6);
    pNVar4 = build_expr(iVar1,pNVar6,pNVar4);
    pNVar4 = build_expr(CONCAT11(uVar9,uVar8),pNVar7,pNVar4);
                    /* WARNING: Load size is inaccurate */
    pNVar4 = make_node('7',(Type *)CONCAT22(*(undefined2 *)((int)&((Node *)pNVar5)->type + 2),
                                            ((Node *)pNVar5)->type),pNVar5,pNVar4);
  }
  else {
    if (op == 0x2e) {
      uVar8 = 0xd;
    }
    else {
      uVar8 = 0xe;
    }
    pNVar5 = ((Node *)n)->left;
    uVar3 = (undefined2)((ulong)pNVar5 >> 0x10);
    pNVar2 = (Node *)pNVar5;
                    /* WARNING: Load size is inaccurate */
    sym = new_symbol((char *)0x0,5,
                     (Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),pNVar2->type),1);
                    /* WARNING: Load size is inaccurate */
    pNVar6 = make_sym_leaf('\a',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),
                                                 pNVar2->type),sym);
                    /* WARNING: Load size is inaccurate */
    pNVar7 = make_sym_leaf('\a',(Type *)CONCAT22(*(undefined2 *)((int)&pNVar2->type + 2),
                                                 pNVar2->type),sym);
    *(undefined2 *)((int)&((Node *)n)->left + 2) = (int)((ulong)pNVar7 >> 0x10);
    *(Node **)&((Node *)n)->left = (Node *)pNVar7;
    pNVar5 = build_expr(0x17,pNVar6,pNVar5);
    pNVar5 = build_expr(0x2b,pNVar5,(Node *)0x0);
    uVar3 = (undefined2)((ulong)pNVar5 >> 0x10);
    uVar9 = 0;
    pNVar6 = copy_tree_strip_postincdec(n);
    pNVar4 = build_expr(CONCAT11(uVar9,uVar8),pNVar6,pNVar4);
    pNVar4 = build_expr(0x17,n,pNVar4);
                    /* WARNING: Load size is inaccurate */
    pNVar4 = make_node('7',(Type *)CONCAT22(*(undefined2 *)((int)&((Node *)pNVar5)->type + 2),
                                            ((Node *)pNVar5)->type),pNVar5,pNVar4);
  }
  return pNVar4;
}


/* ---- tree_has_call @ 2746:06b3  [verified] ---- */
/* 1 if the tree contains OP_CALL. */

/* WARNING: Switch with 1 destination removed at 0x00027b36 */
/* 1 if the tree contains OP_CALL. */

int tree_has_call(Node *n)

{
  int iVar1;
  
  if ((n == (Node *)0x0) || (iVar1 = (int)(char)n->op, iVar1 == 5)) {
override_jmp_2746_06d6_case_0:
    iVar1 = 0;
  }
  else {
    if (iVar1 < 6) {
      if (iVar1 - 1U < 4) goto override_jmp_2746_06d6_case_0;
    }
    else {
      if (iVar1 == 0x2d) {
                    /* WARNING: Load size is inaccurate */
        iVar1 = tree_has_call((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                               ((Node *)n)->left));
        return iVar1;
      }
      if (iVar1 < 0x2e) {
        if ((iVar1 == 7) || (iVar1 == 8)) goto override_jmp_2746_06d6_case_0;
      }
      else if (iVar1 == 0x36) {
        return 1;
      }
    }
                    /* WARNING: Load size is inaccurate */
    iVar1 = tree_has_call((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->left + 2),
                                           ((Node *)n)->left));
                    /* WARNING: Load size is inaccurate */
    if ((iVar1 == 0) &&
       (iVar1 = tree_has_call((Node *)CONCAT22(*(undefined2 *)((int)&((Node *)n)->right + 2),
                                               ((Node *)n)->right)), iVar1 == 0)) {
      iVar1 = 0;
    }
    else {
      iVar1 = 1;
    }
  }
  return iVar1;
}


/* ---- copy_node @ 2746:0745  [verified] ---- */

Node * copy_node(Node *n)

{
  Node *dest;
  
  dest = arena_alloc(0x10);
  F_SCOPY_(dest,n);
  return dest;
}


/* ---- copy_tree_strip_postincdec @ 2746:0778  [verified] ---- */
/* Deep copy; POSTINC/POSTDEC are replaced by their operand. */

/* Deep copy; POSTINC/POSTDEC are replaced by their operand. */

Node * copy_tree_strip_postincdec(Node *n)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  Node *pNVar4;
  
  if (n == (Node *)0x0) {
    pNVar3 = (Node *)0x0;
  }
  else {
    pNVar3 = copy_node(n);
    pNVar2 = (Node *)pNVar3;
    uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
    if (((char)pNVar3->op < '\x01') || ('\t' < (char)pNVar3->op)) {
      if (pNVar3->op != OP_BITFIELD) {
        if ((pNVar3->op == OP_POSTINC) || (pNVar3->op == OP_POSTDEC)) {
                    /* WARNING: Load size is inaccurate */
          pNVar3 = copy_tree_strip_postincdec
                             ((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->left + 2),pNVar2->left)
                             );
          return pNVar3;
        }
                    /* WARNING: Load size is inaccurate */
        pNVar4 = copy_tree_strip_postincdec
                           ((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->right + 2),pNVar2->right)
                           );
        *(undefined2 *)((int)&pNVar2->right + 2) = (int)((ulong)pNVar4 >> 0x10);
        *(Node **)&pNVar2->right = (Node *)pNVar4;
      }
                    /* WARNING: Load size is inaccurate */
      pNVar4 = copy_tree_strip_postincdec
                         ((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->left + 2),pNVar2->left));
      *(undefined2 *)((int)&pNVar2->left + 2) = (int)((ulong)pNVar4 >> 0x10);
      *(Node **)&pNVar2->left = (Node *)pNVar4;
    }
  }
  return pNVar3;
}


/* ---- copy_tree_strip_assign @ 2746:080b  [verified] ---- */
/* Deep copy; assignment ops are replaced by their left side. */

/* Deep copy; assignment ops are replaced by their left side. */

Node * copy_tree_strip_assign(Node *n)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  Node *pNVar4;
  
  if (n == (Node *)0x0) {
    pNVar3 = (Node *)0x0;
  }
  else {
    pNVar3 = copy_node(n);
    pNVar2 = (Node *)pNVar3;
    uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
    if (((char)pNVar3->op < '\x01') || ('\t' < (char)pNVar3->op)) {
      if (pNVar3->op != OP_BITFIELD) {
        if (('\x16' < (char)pNVar3->op) && ((char)pNVar3->op < '\"')) {
                    /* WARNING: Load size is inaccurate */
          pNVar3 = copy_tree_strip_assign
                             ((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->left + 2),pNVar2->left)
                             );
          return pNVar3;
        }
                    /* WARNING: Load size is inaccurate */
        pNVar4 = copy_tree_strip_assign
                           ((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->right + 2),pNVar2->right)
                           );
        *(undefined2 *)((int)&pNVar2->right + 2) = (int)((ulong)pNVar4 >> 0x10);
        *(Node **)&pNVar2->right = (Node *)pNVar4;
      }
                    /* WARNING: Load size is inaccurate */
      pNVar4 = copy_tree_strip_assign
                         ((Node *)CONCAT22(*(undefined2 *)((int)&pNVar2->left + 2),pNVar2->left));
      *(undefined2 *)((int)&pNVar2->left + 2) = (int)((ulong)pNVar4 >> 0x10);
      *(Node **)&pNVar2->left = (Node *)pNVar4;
    }
  }
  return pNVar3;
}

