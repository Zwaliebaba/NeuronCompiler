/* symbol.c - module in code segment 1153 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- lookup_symbol @ 1153:0005  [verified] ---- */
/* Looks a name up through the block-scope chain (3420:4CF4), then its global hash entry. */

/* Looks a name up through the block-scope chain (3420:4CF4), then its global hash entry. */

Symbol * __stdcall16far lookup_symbol(char *name)

{
  Symbol *pSVar1;
  Scope *pSVar2;
  undefined2 uVar3;
  Symbol *pSVar4;
  int iVar5;
  undefined4 local_e;
  Scope *local_a;
  int iStack_8;
  
  pSVar2 = cur_scope;
  do {
    local_a = (Scope *)pSVar2;
    iStack_8 = (int)((ulong)pSVar2 >> 0x10);
    if (local_a == (Scope *)0x0 && iStack_8 == 0) {
      local_e = *(Symbol **)((char *)name + -6);
      iVar5 = (int)((ulong)local_e >> 0x10);
      pSVar4 = (Symbol *)local_e;
      if ((pSVar4 != (Symbol *)0x0 || iVar5 != 0) && (pSVar4->sclass == 0xc)) {
        local_e = pSVar4->next;
      }
      if (((Symbol *)local_e == (Symbol *)0x0 && local_e._2_2_ == 0) ||
         (pSVar1 = local_e, (((Symbol *)local_e)->flags & 0x20) == 0)) {
        uVar3 = 0;
        local_e._0_2_ = (Symbol *)0x0;
      }
      else {
LAB_1153_00bb:
        local_e = pSVar1;
        uVar3 = local_e._2_2_;
      }
LAB_1153_00c7:
      return (Symbol *)CONCAT22(uVar3,(Symbol *)local_e);
    }
    pSVar1 = local_a->symbols;
    while( true ) {
      local_e._0_2_ = (Symbol *)pSVar1;
      local_e._2_2_ = (int)((ulong)pSVar1 >> 0x10);
      if ((Symbol *)local_e == (Symbol *)0x0 && local_e._2_2_ == 0) break;
                    /* WARNING: Load size is inaccurate */
      if (name == (char *)CONCAT22(*(undefined2 *)((int)&((Symbol *)local_e)->name + 2),pSVar1->name
                                  )) {
        if (((Symbol *)local_e)->sclass != 2) goto LAB_1153_00bb;
        uVar3 = *(undefined2 *)((int)&((Symbol *)local_e)->type + 2);
        local_e._0_2_ = *(Symbol **)&((Symbol *)local_e)->type;
        goto LAB_1153_00c7;
      }
      pSVar1 = ((Symbol *)local_e)->next;
    }
    pSVar2 = pSVar2->outer;
  } while( true );
}


/* ---- merge_incomplete_type @ 1153:00cd  [inferred] ---- */
/* On redeclaration, keeps the more complete of two array/function types. */

/* On redeclaration, keeps the more complete of two array/function types. */

Type * __stdcall16far merge_incomplete_type(Type *t,int a1,int a2)

{
  Type *pTVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)t >> 0x10);
  pTVar1 = (Type *)t;
  if (pTVar1->kind == TK_KIND_11) {
    if (*(int *)&pTVar1->tag != 0 || *(int *)((int)&pTVar1->tag + 2) != 0) {
      return t;
    }
  }
  else {
    if (pTVar1->kind != TK_ARRAY) {
      return t;
    }
    if (pTVar1->dim != 0) {
      return t;
    }
  }
  return (Type *)CONCAT22(a1,a2);
}


/* ---- check_redeclaration @ 1153:0109  [inferred] ---- */
/* Name inferred from: E65 Type mismatch in redeclaration of '%s' */

/* Name inferred from: E65 Type mismatch in redeclaration of '%s' */

Symbol * __stdcall16far check_redeclaration(char *name,int sclass,Type *type,int flags)

{
  byte bVar1;
  undefined2 uVar2;
  Symbol *pSVar3;
  int iVar4;
  undefined2 uVar5;
  Type *pTVar6;
  undefined4 local_a;
  
  if (name == (char *)0x0) {
    static_label_count = static_label_count + 1;
    local_a._2_2_ = 0;
    local_a._0_2_ = (Symbol *)0x0;
    goto LAB_1153_0390;
  }
  local_a = *(Symbol **)((char *)name + -6);
  iVar4 = (int)((ulong)local_a >> 0x10);
  pSVar3 = (Symbol *)local_a;
  if ((pSVar3 != (Symbol *)0x0 || iVar4 != 0) && (pSVar3->sclass == 0xc)) {
    local_a = pSVar3->next;
  }
  if ((Symbol *)local_a != (Symbol *)0x0 || local_a._2_2_ != 0) {
    if (((((Symbol *)local_a)->flags & 0x10) == 0) || ((flags & 0x10U) == 0)) {
      if (sclass == 1) {
LAB_1153_01f1:
        if (((((Symbol *)local_a)->sclass == 2) || (((Symbol *)local_a)->sclass == 3)) ||
           (((Symbol *)local_a)->sclass == 1)) {
          if (((Symbol *)local_a)->sclass != 3) {
            ((Symbol *)local_a)->sclass = (byte)sclass;
          }
        }
        else {
LAB_1153_021c:
          declare_symbol(name._2_2_,(int)(char *)name);
        }
      }
      else {
        if (sclass != 2) {
          if (sclass == 3) goto LAB_1153_01f1;
          goto LAB_1153_021c;
        }
        if (((Symbol *)local_a)->sclass == 0xd) {
          if (*(int *)&((Symbol *)local_a)->type == 0 &&
              *(int *)((int)&((Symbol *)local_a)->type + 2) == 0) {
            *(undefined2 *)((int)&((Symbol *)local_a)->type + 2) = type._2_2_;
            *(Type **)&((Symbol *)local_a)->type = (Type *)type;
            goto override_jmp_1153_0333_case_2;
          }
        }
        else if ((((((Symbol *)local_a)->sclass != 2) && (((Symbol *)local_a)->sclass != 3)) &&
                 (((Symbol *)local_a)->sclass != 1)) ||
                ((((flags & 0x100U) != 0 && (((Symbol *)local_a)->sclass == 2)) &&
                 (((Symbol *)local_a)->segkind != 5)))) goto LAB_1153_021c;
      }
      ((Symbol *)local_a)->flags = ((Symbol *)local_a)->flags | (byte)flags | 0x20;
                    /* WARNING: Load size is inaccurate */
      iVar4 = types_compatible((Type *)CONCAT22(*(undefined2 *)((int)&((Symbol *)local_a)->type + 2)
                                                ,((Symbol *)local_a)->type),type,0);
      if (iVar4 == 0) {
        error(0x41,(char *)name,name._2_2_);
      }
      else {
        pTVar6 = merge_incomplete_type
                           (type,*(int *)((int)&((Symbol *)local_a)->type + 2),
                            *(int *)&((Symbol *)local_a)->type);
        *(undefined2 *)((int)&((Symbol *)local_a)->type + 2) = (int)((ulong)pTVar6 >> 0x10);
        *(Type **)&((Symbol *)local_a)->type = (Type *)pTVar6;
      }
    }
    else {
      declare_symbol(name._2_2_,(int)(char *)name);
    }
    goto override_jmp_1153_0333_case_2;
  }
  local_a = xalloc(0x14);
  uVar2 = (undefined2)((ulong)local_a >> 0x10);
  pSVar3 = (Symbol *)local_a;
  if (*(int *)((char *)name + -6) == 0 && *(int *)((char *)name + -4) == 0) {
    *(undefined2 *)((char *)name + -4) = uVar2;
    *(Symbol **)((char *)name + -6) = pSVar3;
  }
  else {
    uVar5 = (undefined2)((ulong)*(undefined4 *)((char *)name + -6) >> 0x10);
    iVar4 = (int)*(undefined4 *)((char *)name + -6);
    *(undefined2 *)(iVar4 + 6) = uVar2;
    *(int *)(iVar4 + 4) = (int)pSVar3;
  }
  pSVar3->sclass = (byte)sclass;
  if (separate_bss == 0) {
    bVar1 = 2;
  }
  else {
    bVar1 = 4;
  }
  pSVar3->segkind = bVar1;
  if (((Type *)type)->kind == TK_KIND_11) {
    pSVar3->segkind = 1;
  }
  *(undefined2 *)((int)&pSVar3->type + 2) = type._2_2_;
  *(Type **)&pSVar3->type = (Type *)type;
  *(int *)((int)&pSVar3->name + 2) = name._2_2_;
  *(char **)&local_a->name = (char *)name;
  pSVar3->flags = (byte)flags | 0x22;
  pSVar3->uses = 0;
  pSVar3->offset = 0;
  if (0xc < sclass - 1U) goto override_jmp_1153_0333_case_2;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((sclass - 1U) * 2 + 0x338)) {
  case 0x11882:
    pSVar3->offset = (uint)DAT_3420_74a3;
    DAT_3420_74a3 = DAT_3420_74a3 + 1;
    break;
  case 0x11894:
    static_label_count = static_label_count + 1;
    pSVar3->offset = static_label_count;
    break;
  case 0x118a4:
    if ((flags & 0x100U) != 0) {
      pSVar3->segkind = 5;
    }
  case 0x118ba:
    goto override_jmp_1153_0333_case_2;
  }
  pSVar3->flags = pSVar3->flags | 1;
override_jmp_1153_0333_case_2:
LAB_1153_0390:
  return (Symbol *)CONCAT22(local_a._2_2_,(Symbol *)local_a);
}


/* ---- new_symbol @ 1153:0398  [inferred] ---- */
/* Creates a 20-byte symbol (name, type, storage class) in the current scope, after check_redeclaration. */

/* Creates a 20-byte symbol (name, type, storage class) in the current scope, after
   check_redeclaration. */

Symbol * __stdcall16far new_symbol(char *name,int sclass,Type *type,int flags)

{
  undefined2 uVar1;
  byte bVar2;
  undefined2 *puVar3;
  Symbol *pSVar4;
  Scope *pSVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  Symbol *pSVar8;
  undefined2 *puVar9;
  undefined4 local_a;
  
  if (name == (char *)0x0) {
LAB_1153_049e:
    local_a = arena_alloc(0x14);
    pSVar4 = (Symbol *)local_a;
    uVar1 = (undefined2)((ulong)local_a >> 0x10);
    uVar6 = (undefined2)((ulong)cur_scope >> 0x10);
    uVar7 = *(undefined2 *)&((Scope *)cur_scope)->symbols;
    *(undefined2 *)((int)&pSVar4->next + 2) =
         *(undefined2 *)((int)&((Scope *)cur_scope)->symbols + 2);
    *(undefined2 *)&pSVar4->next = uVar7;
    uVar7 = (undefined2)((ulong)cur_scope >> 0x10);
    pSVar5 = (Scope *)cur_scope;
    *(undefined2 *)((int)&pSVar5->symbols + 2) = uVar1;
    *(Symbol **)&pSVar5->symbols = pSVar4;
    pSVar4->sclass = (byte)sclass;
    if (separate_bss == 0) {
      bVar2 = 2;
    }
    else {
      bVar2 = 4;
    }
    pSVar4->segkind = bVar2;
    *(undefined2 *)((int)&pSVar4->type + 2) = type._2_2_;
    *(Type **)&pSVar4->type = (Type *)type;
    *(int *)((int)&pSVar4->name + 2) = name._2_2_;
    *(char **)&local_a->name = (char *)name;
    pSVar4->flags = (byte)flags & 0x7f;
    pSVar4->uses = 0;
    pSVar4->offset = 0;
    if (sclass != 4) {
      if ((sclass != 8) && (sclass != 9)) {
        return local_a;
      }
      pSVar4->flags = pSVar4->flags | 1;
    }
    pSVar4->flags = pSVar4->flags | 2;
  }
  else {
    pSVar8 = ((Scope *)cur_scope)->symbols;
    while( true ) {
      local_a._0_2_ = (Symbol *)pSVar8;
      local_a._2_2_ = (int)((ulong)pSVar8 >> 0x10);
                    /* WARNING: Load size is inaccurate */
      if (((Symbol *)local_a == (Symbol *)0x0 && local_a._2_2_ == 0) ||
         (name == (char *)CONCAT22(*(undefined2 *)((int)&((Symbol *)local_a)->name + 2),pSVar8->name
                                  ))) break;
      pSVar8 = ((Symbol *)local_a)->next;
    }
    if (sclass == 2) {
      if ((Symbol *)local_a == (Symbol *)0x0 && local_a._2_2_ == 0) {
        pSVar8 = check_redeclaration(name,2,type,flags);
        uVar7 = (undefined2)((ulong)pSVar8 >> 0x10);
        puVar9 = arena_alloc(0x14);
        puVar3 = (undefined2 *)puVar9;
        uVar1 = (undefined2)((ulong)puVar9 >> 0x10);
        puVar3[7] = uVar7;
        puVar3[6] = (Symbol *)pSVar8;
        *(undefined1 *)(puVar3 + 4) = 2;
        puVar3[1] = name._2_2_;
        *puVar9 = (char *)name;
        *(byte *)((int)puVar3 + 9) = ((Symbol *)pSVar8)->flags;
        uVar6 = (undefined2)((ulong)cur_scope >> 0x10);
        uVar7 = *(undefined2 *)&((Scope *)cur_scope)->symbols;
        puVar3[3] = *(undefined2 *)((int)&((Scope *)cur_scope)->symbols + 2);
        puVar3[2] = uVar7;
        uVar7 = (undefined2)((ulong)cur_scope >> 0x10);
        pSVar5 = (Scope *)cur_scope;
        *(undefined2 *)((int)&pSVar5->symbols + 2) = uVar1;
        *(undefined2 **)&pSVar5->symbols = puVar3;
        return pSVar8;
      }
      if (((Symbol *)local_a)->sclass == 2) {
        return pSVar8;
      }
    }
    else if ((Symbol *)local_a == (Symbol *)0x0 && local_a._2_2_ == 0) goto LAB_1153_049e;
    declare_symbol(name._2_2_,(int)(char *)name);
    local_a = pSVar8;
  }
  return local_a;
}


/* ---- declare_parameter @ 1153:0553  [inferred] ---- */
/* Name inferred from: E67 '%s' not an argument */

/* Name inferred from: E67 '%s' not an argument */

void __stdcall16far declare_parameter(long a1,int a2,int a3,int a4,Type *t)

{
  int *piVar1;
  undefined1 uVar2;
  int *local_6;
  int iStack_4;
  
  piVar1 = (int *)*(undefined4 *)((int)a1 + 4);
  while( true ) {
    local_6 = (int *)piVar1;
    iStack_4 = (int)((ulong)piVar1 >> 0x10);
    if (local_6 == (int *)0x0 && iStack_4 == 0) {
      error(0x43,a3,a2);
      return;
    }
    if ((local_6[1] == a2) && (*piVar1 == a3)) break;
    piVar1 = *(int **)(local_6 + 2);
  }
  if ((char)local_6[4] != '\a') {
    declare_symbol(a2,a3);
    return;
  }
  if (t != (Type *)0x0) {
    if (((Type *)t)->kind == TK_ARRAY) {
                    /* WARNING: Load size is inaccurate */
      t = make_pointer_type((Type *)CONCAT22(*(undefined2 *)((int)&((Type *)t)->base + 2),t->base),
                            (uint)((Type *)t)->flags);
    }
    else if (((Type *)t)->kind == TK_KIND_11) {
      t = make_pointer_type(t,0);
    }
  }
  local_6[7] = t._2_2_;
  local_6[6] = (int)(Type *)t;
  *(undefined1 *)(local_6 + 4) = 6;
  if (a4 == 10) {
    uVar2 = 0x40;
  }
  else {
    uVar2 = 0;
  }
  *(undefined1 *)((int)local_6 + 9) = uVar2;
  return;
}


/* ---- finalize_param_symbols @ 1153:0641  [inferred] ---- */
/* At a function definition, turns prototype-parameter symbols (kind 7) into parameters (kind 6). */

/* At a function definition, turns prototype-parameter symbols (kind 7) into parameters (kind 6). */

void __stdcall16far finalize_param_symbols(long a1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  Type *pTVar4;
  int local_6;
  
  uVar2 = *(undefined4 *)((int)a1 + 4);
  iVar3 = (int)((ulong)uVar2 >> 0x10);
  local_6 = (int)uVar2;
  while (local_6 != 0 || iVar3 != 0) {
    if (*(char *)(local_6 + 8) == '\a') {
      *(undefined1 *)(local_6 + 9) = 0;
      *(undefined1 *)(local_6 + 8) = 6;
      pTVar4 = (Type *)type_int;
      *(undefined2 *)(local_6 + 0xe) = type_int._2_2_;
      *(undefined2 *)(local_6 + 0xc) = pTVar4;
    }
    puVar1 = (undefined4 *)(local_6 + 4);
    iVar3 = (int)((ulong)*puVar1 >> 0x10);
    local_6 = (int)*puVar1;
  }
  return;
}


/* ---- declare_prototype_param @ 1153:0694  [inferred] ---- */
/* Declares one prototype parameter (array/function params adjusted to pointers). */

/* Declares one prototype parameter (array/function params adjusted to pointers). */

long __stdcall16far declare_prototype_param(long a1,int a2,int a3,Type *t,int a4,uchar a5)

{
  undefined1 uVar1;
  int *piVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  int *piVar8;
  int *local_6;
  int iStack_4;
  
  iVar4 = (int)a1;
  uVar6 = (undefined2)((ulong)a1 >> 0x10);
  if (a3 != 0 || a2 != 0) {
    piVar8 = (int *)*(undefined4 *)(iVar4 + 4);
    while( true ) {
      local_6 = (int *)piVar8;
      iStack_4 = (int)((ulong)piVar8 >> 0x10);
      if (local_6 == (int *)0x0 && iStack_4 == 0) break;
      if ((local_6[1] == a2) && (*piVar8 == a3)) {
        declare_symbol(a2,a3);
        return (long)piVar8;
      }
      piVar8 = *(int **)(local_6 + 2);
    }
  }
  piVar8 = xalloc(0x14);
  uVar3 = (undefined2)((ulong)piVar8 >> 0x10);
  piVar2 = (int *)piVar8;
  if (*(int *)(iVar4 + 0x14) == 0 && *(int *)(iVar4 + 0x16) == 0) {
    *(undefined2 *)(iVar4 + 6) = uVar3;
    *(int *)(iVar4 + 4) = (int)piVar2;
  }
  else {
    uVar7 = (undefined2)((ulong)*(undefined4 *)(iVar4 + 0x14) >> 0x10);
    iVar5 = (int)*(undefined4 *)(iVar4 + 0x14);
    *(undefined2 *)(iVar5 + 6) = uVar3;
    *(int *)(iVar5 + 4) = (int)piVar2;
  }
  *(undefined2 *)(iVar4 + 0x16) = uVar3;
  *(int *)(iVar4 + 0x14) = (int)piVar2;
  piVar2[3] = 0;
  piVar2[2] = 0;
  piVar2[1] = a2;
  *piVar8 = a3;
  *(uchar *)(piVar2 + 4) = a5;
  if (t != (Type *)0x0) {
    if (((Type *)t)->kind == TK_ARRAY) {
                    /* WARNING: Load size is inaccurate */
      t = make_pointer_type((Type *)CONCAT22(*(undefined2 *)((int)&((Type *)t)->base + 2),t->base),
                            (uint)((Type *)t)->flags);
    }
    else if (((Type *)t)->kind == TK_KIND_11) {
      t = make_pointer_type(t,0);
    }
  }
  piVar2[7] = t._2_2_;
  piVar2[6] = (int)(Type *)t;
  piVar2[8] = 0;
  if (a4 == 10) {
    uVar1 = 0x40;
  }
  else {
    uVar1 = 0;
  }
  *(undefined1 *)((int)piVar2 + 9) = uVar1;
  if ((Type *)t != (Type *)0x0 || t._2_2_ != 0) {
    iVar5 = *(int *)((char)((Type *)t)->kind * 2 + 0x268);
    if (iVar5 != 0) {
      t = basic_type(iVar5,(uint)((Type *)t)->flags);
    }
    iVar5 = type_sizeof(t);
    *(int *)(iVar4 + 0x12) = *(int *)(iVar4 + 0x12) + iVar5;
  }
  return (long)piVar8;
}


/* ---- check_param_names @ 1153:081d  [inferred] ---- */
/* Name inferred from: E134 Argument %d missing name */

/* Name inferred from: E134 Argument %d missing name */

void __stdcall16far check_param_names(long a1)

{
  int *src;
  int iVar1;
  void *pvVar2;
  int iVar3;
  Scope *pSVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  Type *t;
  void *dest;
  int *local_10;
  int iStack_e;
  undefined2 uStack_a;
  int local_4;
  
  local_4 = 0;
  uVar5 = (undefined2)((ulong)a1 >> 0x10);
  iVar3 = (int)a1;
  *(undefined2 *)(iVar3 + 0x12) = 0;
  src = (int *)*(undefined4 *)(iVar3 + 4);
  while (local_10 = (int *)src, iStack_e = (int)((ulong)src >> 0x10),
        local_10 != (int *)0x0 || iStack_e != 0) {
    if (*src == 0 && local_10[1] == 0) {
      error(0x86);
    }
    t = *(Type **)(local_10 + 6);
    iVar1 = *(int *)((char)((Type *)t)->kind * 2 + 0x268);
    if (iVar1 != 0) {
      t = basic_type(iVar1,0);
    }
    iVar1 = type_sizeof(t);
    *(int *)(iVar3 + 0x12) = *(int *)(iVar3 + 0x12) + iVar1;
    dest = arena_alloc(0x14);
    pvVar2 = (void *)dest;
    uStack_a = (undefined2)((ulong)dest >> 0x10);
    F_SCOPY_(dest,src);
    *(int *)((int)pvVar2 + 10) = local_4;
    local_4 = local_4 + 1;
    uVar6 = (undefined2)((ulong)cur_scope >> 0x10);
    uVar7 = *(undefined2 *)&((Scope *)cur_scope)->symbols;
    *(undefined2 *)((int)pvVar2 + 6) = *(undefined2 *)((int)&((Scope *)cur_scope)->symbols + 2);
    *(undefined2 *)((int)pvVar2 + 4) = uVar7;
    uVar7 = (undefined2)((ulong)cur_scope >> 0x10);
    pSVar4 = (Scope *)cur_scope;
    *(undefined2 *)((int)&pSVar4->symbols + 2) = uStack_a;
    *(void **)&pSVar4->symbols = pvVar2;
    *(byte *)((int)pvVar2 + 9) = *(byte *)((int)pvVar2 + 9) | 0x22;
    src = *(int **)(local_10 + 2);
  }
  return;
}


/* ---- declare_symbol @ 1153:091a  [inferred] ---- */
/* Name inferred from: E70 Redeclaration of '%s' */

/* Name inferred from: E70 Redeclaration of '%s' */

uchar declare_symbol(int a1,int a2)

{
  uchar uVar1;
  
  uVar1 = 'F';
  error(0x46,a2,a1);
  return uVar1;
}


/* ---- check_file_scope_symbols @ 1153:0932  [inferred] ---- */
/* Name inferred from: Called at end of compile_file: E72 Undefined symbol, W184, W172 declared but never used */

/* Name inferred from: Called at end of compile_file: E72 Undefined symbol, W184, W172 declared but
   never used */

void __cdecl16far check_file_scope_symbols(void)

{
  Tag *pTVar1;
  Ident *pIVar2;
  Symbol *pSVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 local_e;
  Tag *local_a;
  int iStack_8;
  Ident *local_6;
  int iStack_4;
  
  pTVar1 = file_scope.tags;
  while( true ) {
    local_a = (Tag *)pTVar1;
    iStack_8 = (int)((ulong)pTVar1 >> 0x10);
    if (local_a == (Tag *)0x0 && iStack_8 == 0) break;
    if ((*(int *)&local_a->field_0x12 == 0) && (local_a->kind != 3)) {
      warning(0xb8,*(undefined2 *)&local_a->name);
      local_a->size = 1;
    }
    pTVar1 = pTVar1->next;
  }
  file_scope.symbols._2_2_ = 0;
  file_scope.symbols._0_2_ = (Symbol *)0x0;
  iVar4 = 0;
  do {
    if (0x3ff < iVar4) {
      DAT_3420_2f94 = data_size;
      DAT_3420_2f9c = 2;
      return;
    }
    pIVar2 = ((Ident **)ident_hash)[iVar4];
    while( true ) {
      local_6 = (Ident *)pIVar2;
      iStack_4 = (int)((ulong)pIVar2 >> 0x10);
      if (local_6 == (Ident *)0x0 && iStack_4 == 0) break;
      local_e = local_6->binding;
      iVar5 = (int)((ulong)local_e >> 0x10);
      pSVar3 = (Symbol *)local_e;
      if ((pSVar3 != (Symbol *)0x0 || iVar5 != 0) && (pSVar3->sclass == 0xc)) {
        local_e = pSVar3->next;
      }
      if ((Symbol *)local_e != (Symbol *)0x0 || local_e._2_2_ != 0) {
        *(int *)((int)&((Symbol *)local_e)->next + 2) = file_scope.symbols._2_2_;
        *(Symbol **)&((Symbol *)local_e)->next = (Symbol *)file_scope.symbols;
        file_scope.symbols._2_2_ = local_e._2_2_;
        file_scope.symbols._0_2_ = (Symbol *)local_e;
        if (((Symbol *)local_e)->sclass != 1) {
          if (((Symbol *)local_e)->sclass != 3) goto LAB_1153_0a90;
          if ((((Symbol *)local_e)->flags & 1) == 0) {
            warning(0xac,*(undefined2 *)&local_e->name);
          }
        }
        if ((((Symbol *)local_e)->flags & 0x10) == 0) {
          if (((Type *)((Symbol *)local_e)->type)->kind == TK_KIND_11) {
            if ((((Symbol *)local_e)->flags & 1) != 0) {
              error(0x48,*(undefined2 *)&local_e->name);
            }
          }
          else {
            (*(void *)backend.begin_bss_segment)();
                    /* WARNING: Load size is inaccurate */
            iVar5 = type_alignment((Type *)CONCAT22(*(undefined2 *)
                                                     ((int)&((Symbol *)local_e)->type + 2),
                                                    ((Symbol *)local_e)->type));
            (*(void *)backend.align)((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a);
            uVar6 = CONCAT22(iVar5,local_e._2_2_);
            pSVar3 = (Symbol *)local_e;
            (*(void *)backend.emit_label)();
                    /* WARNING: Load size is inaccurate */
            iVar5 = type_sizeof((Type *)CONCAT22(*(undefined2 *)
                                                  ((int)&((Symbol *)local_e)->type + 2),
                                                 ((Symbol *)local_e)->type));
            (*(void *)backend.define_symbol)
                      ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,iVar5,pSVar3,
                       uVar6);
          }
        }
      }
LAB_1153_0a90:
      pIVar2 = pIVar2->next;
    }
    iVar4 = iVar4 + 1;
  } while( true );
}


/* ---- check_block_scope_symbols @ 1153:0ac1  [inferred] ---- */
/* Name inferred from: W171 assigned a value which is never used, W172 declared but never used */

/* Name inferred from: W171 assigned a value which is never used, W172 declared but never used */

void __stdcall16far check_block_scope_symbols(long a1)

{
  undefined4 *puVar1;
  int *piVar2;
  int msgno;
  undefined2 uVar3;
  int *local_a;
  int iStack_8;
  undefined4 *local_6;
  int iStack_4;
  
  uVar3 = (undefined2)((ulong)a1 >> 0x10);
  for (puVar1 = (undefined4 *)*(undefined4 *)((int)a1 + 8); local_6 = (undefined4 *)puVar1,
      iStack_4 = (int)((ulong)puVar1 >> 0x10), local_6 != (undefined4 *)0x0 || iStack_4 != 0;
      puVar1 = (undefined4 *)*puVar1) {
    if ((*(int *)((int)local_6 + 0x12) == 0) && (*(char *)((int)local_6 + 0x19) != '\x03')) {
      warning(0xb8,*(undefined2 *)(local_6 + 3),*(undefined2 *)((int)local_6 + 0xe));
      *(undefined2 *)(local_6 + 4) = 1;
    }
  }
  piVar2 = (int *)*(undefined4 *)((int)a1 + 4);
  while (local_a = (int *)piVar2, iStack_8 = (int)((ulong)piVar2 >> 0x10),
        local_a != (int *)0x0 || iStack_8 != 0) {
    if (((char)local_a[4] != '\x02') && (*piVar2 != 0 || local_a[1] != 0)) {
      if ((*(byte *)((int)local_a + 9) & 3) == 2) {
        if ((char)local_a[4] == '\x06') {
          msgno = 0xb4;
        }
        else {
          msgno = 0xab;
        }
        warning(msgno,*piVar2,local_a[1]);
      }
      else if ((*(byte *)((int)local_a + 9) & 3) == 0) {
        warning(0xac,*piVar2,local_a[1]);
      }
    }
    piVar2 = *(int **)(local_a + 2);
  }
  return;
}

