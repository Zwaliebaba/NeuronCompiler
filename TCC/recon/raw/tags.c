/* tags.c - module in code segment 2369 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- lookup_tag @ 2369:0005  [verified] ---- */
/* Looks up a struct/union/enum tag through the scope chain. */

/* Looks up a struct/union/enum tag through the scope chain. */

Tag * __stdcall16far lookup_tag(char *name)

{
  undefined2 *puVar1;
  char **ppcVar2;
  Tag *pTVar3;
  Scope *pSVar4;
  Scope *local_a;
  int iStack_8;
  undefined4 local_6;
  
  pSVar4 = cur_scope;
  while( true ) {
    local_a = (Scope *)pSVar4;
    iStack_8 = (int)((ulong)pSVar4 >> 0x10);
    pTVar3 = file_scope.tags;
    if (local_a == (Scope *)0x0 && iStack_8 == 0) break;
    pTVar3 = local_a->tags;
    while( true ) {
      local_6._0_2_ = (Tag *)pTVar3;
      local_6._2_2_ = (int)((ulong)pTVar3 >> 0x10);
      if ((Tag *)local_6 == (Tag *)0x0 && local_6._2_2_ == 0) break;
      puVar1 = (undefined2 *)((int)&((Tag *)local_6)->name + 2);
                    /* WARNING: Load size is inaccurate */
      ppcVar2 = &((Tag *)local_6)->name;
      local_6 = pTVar3;
      if (name == (char *)CONCAT22(*puVar1,*ppcVar2)) goto LAB_2369_0084;
      pTVar3 = pTVar3->next;
    }
    pSVar4 = pSVar4->outer;
  }
  while( true ) {
    local_6._0_2_ = (Tag *)pTVar3;
    local_6._2_2_ = (int)((ulong)pTVar3 >> 0x10);
    if ((Tag *)local_6 == (Tag *)0x0 && local_6._2_2_ == 0) break;
    puVar1 = (undefined2 *)((int)&((Tag *)local_6)->name + 2);
                    /* WARNING: Load size is inaccurate */
    ppcVar2 = &((Tag *)local_6)->name;
    local_6 = pTVar3;
    if (name == (char *)CONCAT22(*puVar1,*ppcVar2)) goto LAB_2369_0084;
    pTVar3 = pTVar3->next;
  }
  local_6._2_2_ = 0;
  local_6._0_2_ = (Tag *)0x0;
LAB_2369_00a4:
  return (Tag *)CONCAT22(local_6._2_2_,(Tag *)local_6);
LAB_2369_0084:
  goto LAB_2369_00a4;
}


/* ---- declare_tag @ 2369:00aa  [verified] ---- */
/* Declares a tag in the current scope; E70 Redeclaration. */

/* Declares a tag in the current scope; E70 Redeclaration. */

Tag * __stdcall16far declare_tag(char *name,int kind)

{
  undefined2 uVar1;
  Tag *pTVar2;
  undefined2 uVar3;
  Tag *pTVar4;
  Scope *local_a;
  undefined2 uStack_8;
  Tag *local_6;
  int iStack_4;
  
  if (cur_scope == (Scope *)0x0) {
    local_a = (Scope *)&file_scope;
    uStack_8 = 0x3420;
  }
  else {
    uStack_8 = (undefined2)((ulong)cur_scope >> 0x10);
    local_a = (Scope *)cur_scope;
  }
  if (name != (char *)0x0) {
    pTVar4 = local_a->tags;
    while( true ) {
      local_6 = (Tag *)pTVar4;
      iStack_4 = (int)((ulong)pTVar4 >> 0x10);
      if (local_6 == (Tag *)0x0 && iStack_4 == 0) break;
                    /* WARNING: Load size is inaccurate */
      if (name == (char *)CONCAT22(*(undefined2 *)((int)&local_6->name + 2),local_6->name)) {
        if (((char)local_6->kind == kind) && (local_6->size == 0)) {
          return pTVar4;
        }
        error(0x46,(char *)name,name._2_2_);
        return pTVar4;
      }
      pTVar4 = pTVar4->next;
    }
  }
  pTVar4 = xalloc(0x1a);
  uVar3 = (undefined2)((ulong)pTVar4 >> 0x10);
  pTVar2 = (Tag *)pTVar4;
  setmem(pTVar4,0x1a,'\0');
  uVar1 = *(undefined2 *)&local_a->tags;
  *(undefined2 *)((int)&pTVar2->next + 2) = *(undefined2 *)((int)&local_a->tags + 2);
  *(undefined2 *)&pTVar4->next = uVar1;
  *(undefined2 *)((int)&pTVar2->name + 2) = name._2_2_;
  *(char **)&pTVar2->name = (char *)name;
  *(undefined2 *)((int)&local_a->tags + 2) = uVar3;
  *(Tag **)&local_a->tags = pTVar2;
  pTVar2->kind = (byte)kind;
  return pTVar4;
}


/* ---- lookup_struct_member @ 2369:019e  [inferred] ---- */
/* Name inferred from: W162 '%s' not part of structure */

/* Name inferred from: W162 '%s' not part of structure */

Member * __stdcall16far lookup_struct_member(char *name,Tag *tag,int quiet)

{
  Member *pMVar1;
  Scope *a1;
  int iVar2;
  undefined2 unaff_SS;
  Scope *local_e;
  int iStack_c;
  Member *local_a;
  int iStack_8;
  Member *local_6;
  int local_4;
  
  if (tag != (Tag *)0x0) {
    pMVar1 = ((Tag *)tag)->members;
    while( true ) {
      local_a = (Member *)pMVar1;
      iStack_8 = (int)((ulong)pMVar1 >> 0x10);
      if (local_a == (Member *)0x0 && iStack_8 == 0) break;
                    /* WARNING: Load size is inaccurate */
      if (name == (char *)CONCAT22(*(undefined2 *)((int)&local_a->name + 2),pMVar1->name)) {
        local_6 = local_a;
        local_4 = iStack_8;
        goto LAB_2369_026c;
      }
      pMVar1 = local_a->next;
    }
  }
  local_4 = 0;
  local_6 = (Member *)0x0;
  a1 = cur_scope;
  while( true ) {
    local_e = (Scope *)a1;
    iStack_c = (int)((ulong)a1 >> 0x10);
    if (local_e == (Scope *)0x0 && iStack_c == 0) break;
    iVar2 = find_member_in_struct
                      ((long)a1,name._2_2_,(int)(char *)name,(Member **)CONCAT22(unaff_SS,&local_6))
    ;
    if (iVar2 == 0) goto LAB_2369_026c;
    a1 = a1->outer;
  }
  iVar2 = find_member_in_struct
                    (0x3420741a,name._2_2_,(int)(char *)name,(Member **)CONCAT22(unaff_SS,&local_6))
  ;
  if (((iVar2 != 0) && (local_6 != (Member *)0x0 || local_4 != 0)) && (quiet == 0)) {
    warning(0xa2,(char *)name,name._2_2_);
  }
LAB_2369_026c:
  return (Member *)CONCAT22(local_4,local_6);
}


/* ---- find_member_in_struct @ 2369:0272  [inferred] ---- */
/* Searches a struct's members (and nested ones) for a name; E68 Ambiguous symbol. */

/* Searches a struct's members (and nested ones) for a name; E68 Ambiguous symbol. */

int find_member_in_struct(long a1,int a2,int a3,void *a4)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  undefined2 uVar4;
  undefined4 *local_a;
  int iStack_8;
  int *local_6;
  int iStack_4;
  
  puVar1 = (undefined4 *)*(undefined4 *)((int)a1 + 8);
  do {
    local_a = (undefined4 *)puVar1;
    iStack_8 = (int)((ulong)puVar1 >> 0x10);
    if (local_a == (undefined4 *)0x0 && iStack_8 == 0) {
      return 1;
    }
    piVar2 = (int *)local_a[1];
    while( true ) {
      local_6 = (int *)piVar2;
      iStack_4 = (int)((ulong)piVar2 >> 0x10);
      if (local_6 == (int *)0x0 && iStack_4 == 0) break;
      if ((local_6[1] == a2) && (*piVar2 == a3)) {
        uVar4 = (undefined2)((ulong)a4 >> 0x10);
        if (*(int *)a4 == 0 && *(int *)((int)(void *)a4 + 2) == 0) {
          *(int *)((int)(void *)a4 + 2) = iStack_4;
          *(int **)a4 = local_6;
        }
        else if ((*(int *)((int)*(undefined4 *)a4 + 10) != local_6[5]) ||
                (uVar4 = (undefined2)((ulong)*(undefined4 *)a4 >> 0x10),
                iVar3 = (int)*(undefined4 *)a4,
                iVar3 = types_compatible((Type *)CONCAT22(*(undefined2 *)(iVar3 + 0xe),
                                                          (Type *)*(undefined2 *)(iVar3 + 0xc)),
                                         (Type *)CONCAT22(local_6[7],(Type *)local_6[6]),0),
                iVar3 == 0)) {
          error(0x44,a3,a2);
          return 0;
        }
      }
      piVar2 = *(int **)(local_6 + 2);
    }
    puVar1 = (undefined4 *)*puVar1;
  } while( true );
}


/* ---- declare_struct_member @ 2369:034d  [inferred] ---- */
/* Name inferred from: E70, E94 size not known, E152 Bit field too large, E100 Structure size too large */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Name inferred from: E70, E94 size not known, E152 Bit field too large, E100 Structure size too
   large */

Member * __stdcall16far declare_struct_member(char *name,Tag *tag,Type *type,int bits)

{
  undefined2 uVar1;
  Member *pMVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  Tag *pTVar6;
  Member *pMVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  Member *pMVar10;
  Type *pTVar11;
  uint uVar12;
  Member *local_6;
  int iStack_4;
  
  uVar8 = (undefined2)((ulong)tag >> 0x10);
  pTVar6 = (Tag *)tag;
  pMVar10 = pTVar6->members;
  while( true ) {
    local_6 = (Member *)pMVar10;
    iStack_4 = (int)((ulong)pMVar10 >> 0x10);
    if (local_6 == (Member *)0x0 && iStack_4 == 0) break;
                    /* WARNING: Load size is inaccurate */
    if (name == (char *)CONCAT22(*(undefined2 *)((int)&local_6->name + 2),pMVar10->name)) {
      error(0x46,(char *)name,name._2_2_);
      return pMVar10;
    }
    pMVar10 = local_6->next;
  }
  pMVar10 = xalloc(0x10);
  pMVar2 = (Member *)pMVar10;
  uVar1 = (undefined2)((ulong)pMVar10 >> 0x10);
  if (*(int *)&pTVar6->last == 0 && *(int *)((int)&pTVar6->last + 2) == 0) {
    *(undefined2 *)((int)&pTVar6->members + 2) = uVar1;
    *(Member **)&pTVar6->members = pMVar2;
  }
  else {
    pTVar11 = ((Member *)pTVar6->last)->type;
                    /* WARNING: Load size is inaccurate */
    if ((((Type *)pTVar11)->kind == TK_ARRAY) &&
       (uVar9 = (undefined2)((ulong)pTVar6->last >> 0x10), pMVar7 = (Member *)pTVar6->last,
       iVar3 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&pMVar7->type + 2),pMVar7->type)),
       iVar3 == 0)) {
      error(0x5e);
    }
    uVar9 = (undefined2)((ulong)pTVar6->last >> 0x10);
    pMVar7 = (Member *)pTVar6->last;
    *(undefined2 *)((int)&pMVar7->next + 2) = uVar1;
    *(Member **)&pMVar7->next = pMVar2;
  }
  *(undefined2 *)((int)&pTVar6->last + 2) = uVar1;
  *(Member **)&pTVar6->last = pMVar2;
  *(undefined2 *)((int)&pMVar2->next + 2) = 0;
  *(undefined2 *)&pMVar2->next = 0;
  *(undefined2 *)((int)&pMVar2->name + 2) = name._2_2_;
  *(char **)&pMVar10->name = (char *)name;
  *(undefined2 *)((int)&pMVar2->type + 2) = type._2_2_;
  *(Type **)&pMVar2->type = (Type *)type;
  if (pTVar6->kind != 1) {
    pMVar2->offset = 0;
    if (bits == 0) {
      uVar5 = type_sizeof(type);
      if (uVar5 <= *(uint *)&pTVar6->field_0x12) {
        return pMVar10;
      }
    }
    else {
      type = make_bitfield_type(bits,CONCAT11((char)((ulong)type >> 8),pTVar6->field_0x18),type,0);
      *(undefined2 *)((int)&pMVar2->type + 2) = (int)((ulong)type >> 0x10);
      *(Type **)&pMVar2->type = (Type *)type;
      if (_LAB_3420_02ad_1 <= *(uint *)&pTVar6->field_0x12) {
        return pMVar10;
      }
    }
    iVar3 = type_sizeof(type);
    *(int *)&pTVar6->field_0x12 = iVar3;
    return pMVar10;
  }
  uVar5 = *(uint *)&pTVar6->field_0x12;
  if (opt_word_align != 0) {
    uVar12 = *(uint *)&pTVar6->field_0x12;
    uVar4 = type_alignment(type);
    *(uint *)&pTVar6->field_0x12 = *(int *)&pTVar6->field_0x12 + uVar12 % uVar4;
  }
  if (bits != 0x10) {
    if (bits < 0x11) goto LAB_2369_04a2;
    error(0x98);
  }
  bits = 0;
LAB_2369_04a2:
  if (bits == 0) {
    if (pTVar6->field_0x18 != '\0') {
      if (opt_word_align == 0) {
        *(int *)&pTVar6->field_0x12 = *(int *)&pTVar6->field_0x12 + 1;
      }
      else {
        *(uint *)&pTVar6->field_0x12 = *(int *)&pTVar6->field_0x12 + _LAB_3420_02ad_1;
      }
    }
    pMVar2->offset = *(int *)&pTVar6->field_0x12;
    iVar3 = type_sizeof(type);
    *(int *)&pTVar6->field_0x12 = *(int *)&pTVar6->field_0x12 + iVar3;
    pTVar6->field_0x18 = 0;
  }
  else {
    if (0x10 < (char)pTVar6->field_0x18 + bits) {
      if (opt_word_align == 0) {
        *(int *)&pTVar6->field_0x12 = *(int *)&pTVar6->field_0x12 + 1;
      }
      else {
        *(uint *)&pTVar6->field_0x12 = *(int *)&pTVar6->field_0x12 + _LAB_3420_02ad_1;
      }
      pTVar6->field_0x18 = 0;
    }
    iVar3 = *(int *)&pTVar6->field_0x12;
    pMVar2->offset = iVar3;
    pTVar11 = make_bitfield_type(bits,CONCAT11((char)((uint)iVar3 >> 8),pTVar6->field_0x18),type,0);
    *(undefined2 *)((int)&pMVar2->type + 2) = (int)((ulong)pTVar11 >> 0x10);
    *(Type **)&pMVar2->type = (Type *)pTVar11;
    pTVar6->field_0x18 = pTVar6->field_0x18 + (char)bits;
    if ((opt_word_align == 0) && ('\a' < (char)pTVar6->field_0x18)) {
      *(uint *)&pTVar6->field_0x12 =
           *(int *)&pTVar6->field_0x12 + ((uint)(int)(char)pTVar6->field_0x18 >> 3);
      pTVar6->field_0x18 = (char)pTVar6->field_0x18 % '\b';
    }
  }
  if (*(uint *)&pTVar6->field_0x12 < uVar5) {
    error(100);
  }
  return pMVar10;
}


/* ---- layout_bitfield @ 2369:0627  [verified] ---- */
/* Places a bit-field in the current word; E152 Bit field too large. */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Places a bit-field in the current word; E152 Bit field too large. */

int __stdcall16far layout_bitfield(Tag *tag,int a1)

{
  int in_AX;
  int iVar1;
  undefined2 uVar2;
  
  if (0x10 < a1) {
    in_AX = 0;
    error(0x98);
    a1 = 0;
  }
  iVar1 = _LAB_3420_02ad_1;
  uVar2 = (undefined2)((ulong)tag >> 0x10);
  if (a1 == 0) {
    if (((Tag *)tag)->field_0x18 == '\0') goto LAB_2369_0689;
    if (opt_word_align != 0) goto LAB_2369_0657;
LAB_2369_067a:
    iVar1 = in_AX;
    *(int *)&((Tag *)tag)->field_0x12 = *(int *)&((Tag *)tag)->field_0x12 + 1;
  }
  else {
    in_AX = (char)((Tag *)tag)->field_0x18 + a1;
    if (in_AX < 0x11) goto LAB_2369_0689;
    if (opt_word_align == 0) goto LAB_2369_067a;
LAB_2369_0657:
    *(int *)&((Tag *)tag)->field_0x12 = *(int *)&((Tag *)tag)->field_0x12 + _LAB_3420_02ad_1;
  }
  ((Tag *)tag)->field_0x18 = 0;
  in_AX = iVar1;
LAB_2369_0689:
  iVar1 = CONCAT11((char)((uint)in_AX >> 8),(char)a1);
  ((Tag *)tag)->field_0x18 = ((Tag *)tag)->field_0x18 + (char)a1;
  if ((opt_word_align == 0) && ('\b' < (char)((Tag *)tag)->field_0x18)) {
    *(uint *)&((Tag *)tag)->field_0x12 =
         *(int *)&((Tag *)tag)->field_0x12 + ((uint)(int)(char)((Tag *)tag)->field_0x18 >> 3);
    iVar1 = (int)(char)((Tag *)tag)->field_0x18 / 8;
    ((Tag *)tag)->field_0x18 = (char)((Tag *)tag)->field_0x18 % '\b';
  }
  return iVar1;
}


/* ---- end_struct_declaration @ 2369:06c6  [inferred] ---- */
/* Name inferred from: W168 Zero length structure */

/* Name inferred from: W168 Zero length structure */

void __stdcall16far end_struct_declaration(Tag *tag)

{
  Tag *pTVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)tag >> 0x10);
  pTVar1 = (Tag *)tag;
  if ('\0' < (char)pTVar1->field_0x18) {
    layout_bitfield(tag,0);
  }
  if (*(int *)&pTVar1->field_0x12 == 0) {
    warning(0xa8);
    *(undefined2 *)&pTVar1->field_0x12 = 1;
  }
  if (opt_word_align != 0) {
    *(int *)&pTVar1->field_0x12 = *(int *)&pTVar1->field_0x12 + 1;
    *(uint *)&pTVar1->field_0x12 = *(uint *)&pTVar1->field_0x12 & 0xfffe;
  }
  pTVar1->size = *(int *)&pTVar1->field_0x12;
  return;
}

