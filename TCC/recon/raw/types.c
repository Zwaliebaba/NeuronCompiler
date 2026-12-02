/* types.c - module in code segment 2668 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- intern_type @ 2668:0008  [verified] ---- */
/* Hash-consed type constructor: builds a 14-byte template (3420:5040) and returns the unique Type* for it (tables at 3420:7410, 0x280-byte chunks). */

/* Hash-consed type constructor: builds a 14-byte template (3420:5040) and returns the unique Type*
   for it (tables at 3420:7410, 0x280-byte chunks). */

Type * intern_type(uchar a1,int a2,Tag *tag,uchar a3,Type *t,uchar a4)

{
  Type *pTVar1;
  Type *pTVar2;
  char *pcVar3;
  int iVar4;
  Type *pTVar5;
  Type *pTVar6;
  bool bVar7;
  void *pvVar8;
  Type *local_a;
  undefined2 uStack_8;
  Type *local_6;
  
  type_key.kind = a1;
  type_key.dim = a2;
  type_key.flags = a4;
  type_key.pad6._0_1_ = a3;
  pTVar1 = (Type *)type_chunks;
  while( true ) {
    uStack_8 = (undefined2)((ulong)pTVar1 >> 0x10);
    local_6 = (Type *)pTVar1;
    local_a = local_6;
    pcVar3 = type_chunk_cur;
    if (pTVar1 == (Type *)type_chunk_cur) break;
    for (; bVar7 = local_a == (Type *)0x280, local_a < (Type *)0x280;
        local_a = (Type *)((int)&local_a[1].base + 2)) {
      pTVar5 = (Type *)&type_key;
      iVar4 = 7;
      pTVar6 = local_a;
      do {
        if (iVar4 == 0) break;
        iVar4 = iVar4 + -1;
        pTVar2 = pTVar6;
        pTVar6 = (Type *)((int)&pTVar6->base + 2);
        pTVar1 = pTVar5;
        pTVar5 = (Type *)((int)&pTVar5->base + 2);
        bVar7 = *(int *)&pTVar1->base == *(int *)&pTVar2->base;
      } while (bVar7);
      if (bVar7) goto LAB_2668_017c;
    }
    pTVar1 = (Type *)*(long *)((int)&local_6[0x2d].tag + 2);
  }
  while( true ) {
    bVar7 = local_a == (Type *)type_free;
    if ((Type *)type_free <= local_a) break;
    pTVar5 = (Type *)&type_key;
    iVar4 = 7;
    pTVar6 = local_a;
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pTVar2 = pTVar6;
      pTVar6 = (Type *)((int)&pTVar6->base + 2);
      pTVar1 = pTVar5;
      pTVar5 = (Type *)((int)&pTVar5->base + 2);
      bVar7 = *(int *)&pTVar1->base == *(int *)&pTVar2->base;
    } while (bVar7);
    if (bVar7) goto LAB_2668_017c;
    local_a = (Type *)((int)&local_a[1].base + 2);
  }
  if ((Type *)type_free < (Type *)((int)&local_6[0x2d].tag + 2)) {
    uStack_8 = (undefined2)((ulong)type_free >> 0x10);
    local_a = (Type *)type_free;
    type_free = (Type *)CONCAT22(uStack_8,(Type *)((int)&((Type *)type_free)[1].base + 2));
  }
  else {
    type_key.base = t;
    type_key.tag = tag;
    pvVar8 = xalloc(0x288);
    local_6[0x2d].dim = (int)((ulong)pvVar8 >> 0x10);
    *(undefined2 *)((int)&local_6[0x2d].tag + 2) = (void *)pvVar8;
    pTVar1 = (Type *)*(undefined4 *)((int)&local_6[0x2d].tag + 2);
    uStack_8 = (undefined2)((ulong)pTVar1 >> 0x10);
    local_a = (Type *)pTVar1;
    *(undefined2 *)((int)&local_a[0x2e].base + 2) = type_chunk_cur._2_2_;
    *(char **)&(local_a + 0x2e)->base = (char *)type_chunk_cur;
    type_chunk_cur._0_2_ = (char *)local_a;
    type_chunk_cur._2_2_ = uStack_8;
    local_a[0x2d].dim = 0;
    *(undefined2 *)((int)&local_a[0x2d].tag + 2) = 0;
    type_free = (Type *)CONCAT22(uStack_8,(Type *)((int)&local_a[1].base + 2));
    t = type_key.base;
    tag = type_key.tag;
  }
  if ((*(byte *)((char)type_key.kind + 0x2fb1) & 3) == 0) {
    if (type_key.kind == TK_KIND_F) {
      DAT_3420_504e = 1;
    }
    else {
      DAT_3420_504e = 0;
    }
  }
  else {
    DAT_3420_504e = (int)*(char *)((char)type_key.kind + 0x2fc5);
  }
  type_key.base = t;
  type_key.tag = tag;
  F_SCOPY_((Type *)CONCAT22(uStack_8,local_a),&type_key);
  t = type_key.base;
  tag = type_key.tag;
  pcVar3 = type_chunk_cur;
LAB_2668_017c:
  type_chunk_cur._2_2_ = (undefined2)((ulong)pcVar3 >> 0x10);
  type_chunk_cur._0_2_ = (char *)pcVar3;
  type_key.tag._2_2_ = (undefined2)((ulong)tag >> 0x10);
  type_key.tag._0_2_ = (void *)tag;
  type_key.base._2_2_ = (undefined2)((ulong)t >> 0x10);
  type_key.base._0_2_ = (Type *)t;
  return (Type *)CONCAT22(uStack_8,local_a);
}


/* ---- types_compatible @ 2668:018a  [verified] ---- */
/* Type compatibility: kinds, qualifiers, pointees, array sizes, prototypes. */

/* Type compatibility: kinds, qualifiers, pointees, array sizes, prototypes. */

int __stdcall16far types_compatible(Type *a,Type *b,int strict)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  TypeKind TVar3;
  undefined4 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  void *pvVar10;
  void *pvVar11;
  int local_a;
  int local_6;
  
  do {
    if ((a._2_2_ == b._2_2_) && ((Type *)a == (Type *)b)) {
      return 1;
    }
    if (((Type *)a)->kind != ((Type *)b)->kind) {
      return 0;
    }
    if ((char)((Type *)a)->pad6 != (char)((Type *)b)->pad6) {
      return 0;
    }
    if (((Type *)a)->kind != TK_KIND_11) {
      if (strict == 0) {
        if (((Type *)a)->flags != ((Type *)b)->flags) {
          return 0;
        }
      }
      else if (strict == 2) {
        if ((((Type *)b)->flags & 0x40) < (((Type *)a)->flags & 0x40)) {
          return 0;
        }
        if ((((Type *)b)->flags & 0x80) < (((Type *)a)->flags & 0x80)) {
          return 0;
        }
      }
    }
    TVar3 = ((Type *)a)->kind;
    if (TVar3 == TK_ARRAY) {
      if (((((Type *)a)->dim != ((Type *)b)->dim) && (((Type *)a)->dim != 0)) &&
         (((Type *)b)->dim != 0)) {
        return 0;
      }
    }
    else if (TVar3 == TK_KIND_11) {
      if ((((Type *)a)->flags & 0x7f) != (((Type *)b)->flags & 0x7f)) {
        return 0;
      }
      if ((*(int *)&((Type *)a)->tag != 0 || *(int *)((int)&((Type *)a)->tag + 2) != 0) &&
         (*(int *)&((Type *)b)->tag != 0 || *(int *)((int)&((Type *)b)->tag + 2) != 0)) {
        if (((Type *)a)->flags != ((Type *)b)->flags) {
          return 0;
        }
        pvVar10 = (void *)((Type *)a)->tag;
        uVar5 = (undefined2)((ulong)((Type *)a)->tag >> 0x10);
        pvVar11 = (void *)((Type *)b)->tag;
        uVar6 = (undefined2)((ulong)((Type *)b)->tag >> 0x10);
        if (*(char *)((int)pvVar10 + 0x18) != *(char *)((int)pvVar11 + 0x18)) {
          return 0;
        }
        uVar4 = *(undefined4 *)((int)pvVar10 + 4);
        local_a = (int)uVar4;
        iVar9 = (int)((ulong)uVar4 >> 0x10);
        uVar4 = *(undefined4 *)((int)pvVar11 + 4);
        iVar7 = (int)((ulong)uVar4 >> 0x10);
        local_6 = (int)uVar4;
        while ((local_a != 0 || iVar9 != 0 && (local_6 != 0 || iVar7 != 0))) {
          iVar8 = types_compatible((Type *)CONCAT22(*(undefined2 *)(local_a + 0xe),
                                                    (Type *)*(undefined2 *)(local_a + 0xc)),
                                   (Type *)CONCAT22(*(undefined2 *)(local_6 + 0xe),
                                                    (Type *)*(undefined2 *)(local_6 + 0xc)),0);
          if (iVar8 == 0) {
            return 0;
          }
          puVar1 = (undefined4 *)(local_a + 4);
          local_a = (int)*puVar1;
          iVar9 = (int)((ulong)*puVar1 >> 0x10);
          puVar2 = (undefined4 *)(local_6 + 4);
          iVar7 = (int)((ulong)*puVar2 >> 0x10);
          local_6 = (int)*puVar2;
        }
        if (iVar9 != iVar7) {
          return 0;
        }
        if (local_a != local_6) {
          return 0;
        }
      }
    }
    else if (TVar3 == TK_STRUCT) {
      if (*(int *)((int)&((Type *)a)->tag + 2) != *(int *)((int)&((Type *)b)->tag + 2)) {
        return 0;
      }
      if (*(int *)&((Type *)a)->tag != *(int *)&((Type *)b)->tag) {
        return 0;
      }
    }
    a = a->base;
    iVar9 = (int)((ulong)a >> 0x10);
    b = b->base;
    iVar7 = (int)((ulong)b >> 0x10);
    if (strict == 1) {
      strict = 2;
    }
    if (((Type *)a == (Type *)0x0 && iVar9 == 0) || ((Type *)b == (Type *)0x0 && iVar7 == 0)) {
      if ((iVar9 == iVar7) && ((Type *)a == (Type *)b)) {
        iVar9 = 1;
      }
      else {
        iVar9 = 0;
      }
      return iVar9;
    }
  } while( true );
}


/* ---- intern_type_from @ 2668:03e8  [verified] ---- */
/* intern_type with fields copied from an existing Type. */

/* intern_type with fields copied from an existing Type. */

Type * __stdcall16far intern_type_from(Type *key,uchar flag)

{
  Type *pTVar1;
  undefined2 uVar2;
  Type *pTVar3;
  
  uVar2 = (undefined2)((ulong)key >> 0x10);
  pTVar1 = (Type *)key;
                    /* WARNING: Load size is inaccurate */
                    /* WARNING: Load size is inaccurate */
  pTVar3 = intern_type(pTVar1->kind,pTVar1->dim,
                       (Tag *)CONCAT22(*(undefined2 *)((int)&pTVar1->tag + 2),pTVar1->tag),
                       (uchar)pTVar1->pad6,
                       (Type *)CONCAT22(*(undefined2 *)((int)&pTVar1->base + 2),key->base),flag);
  return pTVar3;
}


/* ---- basic_type @ 2668:0415  [verified] ---- */
/* intern_type for a scalar kind with flags. */

/* intern_type for a scalar kind with flags. */

Type * __stdcall16far basic_type(int kind,int flags)

{
  Type *pTVar1;
  
  pTVar1 = intern_type((uchar)kind,0,(Tag *)0x0,'\0',(Type *)0x0,(uchar)flags);
  return pTVar1;
}


/* ---- make_array_type @ 2668:0431  [inferred] ---- */
/* Name inferred from: E98 Array size too large */

/* Name inferred from: E98 Array size too large */

Type * __stdcall16far make_array_type(int a1,Type *t,int a2)

{
  int iVar1;
  int iVar2;
  Type *pTVar3;
  undefined2 uVar4;
  Type *pTVar5;
  
  uVar4 = (undefined2)((ulong)t >> 0x10);
  pTVar3 = (Type *)t;
  if (((pTVar3->kind == TK_KIND_11) || (pTVar3->kind == TK_BITFIELD)) || (pTVar3->kind == TK_KIND_F)
     ) {
    error_not_allowed_type();
  }
  iVar1 = type_sizeof(t);
  iVar2 = 0;
  F_LXMUL_(iVar1,0);
  if ((-1 < iVar2) && (0 < iVar2)) {
    error(0x62);
  }
  pTVar5 = intern_type('\x10',a1,(Tag *)0x0,'\0',t,(byte)a2 | pTVar3->flags & 0xe0);
  return pTVar5;
}


/* ---- make_function_type @ 2668:04b7  [inferred] ---- */
/* Function type with calling-convention flags and a prototype parameter list. */

/* Function type with calling-convention flags and a prototype parameter list. */

Type * __stdcall16far make_function_type(Type *t,int a1,int a2,int a3)

{
  TypeKind TVar1;
  undefined2 uVar2;
  Type *pTVar3;
  undefined2 uVar4;
  Type *pTVar5;
  
  uVar4 = (undefined2)((ulong)t >> 0x10);
  TVar1 = ((Type *)t)->kind;
  if (((TVar1 == TK_ARRAY) || (TVar1 == TK_KIND_11)) || (TVar1 == TK_BITFIELD)) {
    error_not_allowed_type();
  }
  if ((a3 & 7U) == 3) {
    a3._0_1_ = (byte)a3 & 199;
  }
  else {
    if ((a3 & 7U) == 0) {
      if (opt_pascal == 0) {
        a3 = a3 | 4;
      }
      else {
        a3 = a3 | 1;
      }
    }
    if ((a3 & 0x38U) != 0) goto LAB_2668_0525;
    if (opt_model == 5) {
      a3._0_1_ = (byte)a3 | 0x20;
    }
    if (model_far_code == 0) {
      a3._0_1_ = (byte)a3 | 0x10;
      goto LAB_2668_0525;
    }
  }
  a3._0_1_ = (byte)a3 | 8;
LAB_2668_0525:
  if (a2 == 0 && a1 == 0) {
    pTVar5 = intern_type('\x11',0,(Tag *)0x0,'\0',t,(byte)a3);
  }
  else {
    pTVar5 = xalloc(0x10);
    pTVar3 = (Type *)pTVar5;
    uVar2 = (undefined2)((ulong)pTVar5 >> 0x10);
    pTVar3->kind = TK_KIND_11;
    pTVar3->flags = (byte)a3;
    *(undefined2 *)((int)&pTVar3->base + 2) = uVar4;
    *(Type **)&pTVar5->base = (Type *)t;
    pTVar3->dim = 0;
    *(undefined2 *)&(pTVar3 + 1)->base = 0;
    *(undefined1 *)&pTVar3->pad6 = 0;
    *(int *)((int)&pTVar3->tag + 2) = a1;
    *(int *)&pTVar3->tag = a2;
  }
  return pTVar5;
}


/* ---- pointer_kind_for @ 2668:059b  [inferred] ---- */
/* Chooses near/far pointer kind from model and modifiers. */

/* Chooses near/far pointer kind from model and modifiers. */

int pointer_kind_for(Type *t,char *a1)

{
  uint uVar1;
  Type *pTVar2;
  int iVar3;
  undefined2 uVar4;
  
  uVar1 = *(uint *)a1 & 0xf;
  pTVar2 = (Type *)t;
  uVar4 = (undefined2)((ulong)t >> 0x10);
  if (uVar1 - 1 < 7) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uVar1 - 1) * 2 + 0x5c9)) {
    case 0x26c57:
      if (pTVar2->kind == TK_KIND_11) {
LAB_2668_0612:
        iVar3 = 7;
        uVar1 = 2;
        break;
      }
LAB_2668_0629:
      iVar3 = 7;
      uVar1 = 4;
      break;
    case 0x26c66:
      iVar3 = 0xb;
      break;
    case 0x26c6b:
      iVar3 = 7;
    }
  }
  else {
    if (pTVar2->kind == TK_KIND_11) {
      if ((model_far_code == 0) && ((pTVar2->flags & 8) == 0)) goto LAB_2668_0612;
    }
    else if (model_far_data == 0) goto LAB_2668_0629;
    iVar3 = 0xb;
    uVar1 = 5;
  }
  *(uint *)a1 = uVar1 | *(uint *)a1 & 0xc0;
  return iVar3;
}


/* ---- make_pointer_type @ 2668:0641  [verified] ---- */
/* Interned pointer-to-base type. */

/* Interned pointer-to-base type. */

Type * __stdcall16far make_pointer_type(Type *t,int a1)

{
  int iVar1;
  undefined2 unaff_SS;
  Type *pTVar2;
  
  iVar1 = pointer_kind_for(t,(char *)CONCAT22(unaff_SS,&a1));
  pTVar2 = intern_type((uchar)iVar1,0,(Tag *)0x0,'\0',t,(uchar)a1);
  return pTVar2;
}


/* ---- make_bitfield_type @ 2668:0673  [verified] ---- */
/* Bit-field type; only int/unsigned/short/enum bases allowed (E64 Not an allowed type). */

/* Bit-field type; only int/unsigned/short/enum bases allowed (E64 Not an allowed type). */

Type * __stdcall16far make_bitfield_type(int a1,int a2,Type *t,int a3)

{
  Type *pTVar1;
  undefined2 uVar2;
  Type *pTVar3;
  
  uVar2 = (undefined2)((ulong)t >> 0x10);
  pTVar1 = (Type *)t;
  if ((((pTVar1->kind != TK_INT) && (pTVar1->kind != TK_UINT)) && (pTVar1->kind != TK_SHORT)) &&
     ((pTVar1->kind != TK_USHORT && (pTVar1->kind != TK_ENUM)))) {
    error_not_allowed_type();
  }
  pTVar3 = intern_type('\x14',a1,(Tag *)0x0,(uchar)a2,t,(uchar)a3);
  return pTVar3;
}


/* ---- make_tagged_type @ 2668:06bc  [inferred] ---- */
/* Struct/union/enum type bound to a tag record. */

/* Struct/union/enum type bound to a tag record. */

Type * __stdcall16far make_tagged_type(int kind,Tag *tag,int flag)

{
  undefined2 uVar1;
  Type *pTVar2;
  Type *pTVar3;
  
  if (flag == 0) {
    if ((*(int *)&((Tag *)tag)->type == 0 && *(int *)((int)&((Tag *)tag)->type + 2) == 0) ||
       (((Type *)((Tag *)tag)->type)->flags != 0)) {
      pTVar3 = xalloc(0x10);
      pTVar2 = (Type *)pTVar3;
      uVar1 = (undefined2)((ulong)pTVar3 >> 0x10);
      pTVar2->kind = (TypeKind)kind;
      pTVar2->flags = 0;
      pTVar2->dim = 0;
      *(undefined2 *)((int)&pTVar2->base + 2) = 0;
      *(undefined2 *)&pTVar3->base = 0;
      *(undefined2 *)&(pTVar2 + 1)->base = 0;
      *(undefined1 *)&pTVar2->pad6 = 0;
      *(undefined2 *)((int)&pTVar2->tag + 2) = tag._2_2_;
      *(Tag **)&pTVar2->tag = (Tag *)tag;
      *(undefined2 *)((int)&((Tag *)tag)->type + 2) = uVar1;
      *(Type **)&((Tag *)tag)->type = pTVar2;
    }
    else {
                    /* WARNING: Load size is inaccurate */
      pTVar3 = (Type *)CONCAT22(*(undefined2 *)((int)&((Tag *)tag)->type + 2),((Tag *)tag)->type);
    }
  }
  else {
    pTVar3 = intern_type((TypeKind)kind,0,tag,'\0',(Type *)0x0,(uchar)flag);
  }
  return pTVar3;
}


/* ---- error_not_allowed_type @ 2668:076b  [verified] ---- */
/* error(E64 Not an allowed type). */

/* error(E64 Not an allowed type). */

void __cdecl16near error_not_allowed_type(void)

{
  error(0x40);
  return;
}


/* ---- type_sizeof @ 2668:0777  [verified] ---- */
/* sizeof: array dims times element size; structs from the tag (+0x10), E153 Undefined structure. */

/* sizeof: array dims times element size; structs from the tag (+0x10), E153 Undefined structure. */

int __stdcall16far type_sizeof(Type *t)

{
  int iVar1;
  Type *pTVar2;
  void *pvVar3;
  int iVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  if (t == (Type *)0x0) {
    iVar1 = 1;
  }
  else {
    iVar1 = 1;
    while( true ) {
      uVar5 = (undefined2)((ulong)t >> 0x10);
      pTVar2 = (Type *)t;
      if (pTVar2->kind != TK_ARRAY) break;
      iVar1 = pTVar2->dim * iVar1;
      t = t->base;
    }
    if (pTVar2->kind == TK_STRUCT) {
      iVar4 = *(int *)((int)(void *)pTVar2->tag + 0x10);
      if (iVar4 == 0) {
        uVar6 = (undefined2)((ulong)pTVar2->tag >> 0x10);
        pvVar3 = (void *)pTVar2->tag;
        error(0x99,*(undefined2 *)((int)pvVar3 + 0xc),*(undefined2 *)((int)pvVar3 + 0xe));
        *(undefined2 *)((int)(void *)pTVar2->tag + 0x12) = 1;
      }
    }
    else {
      iVar4 = *(int *)((char)pTVar2->kind * 2 + 0x2a8);
    }
    iVar1 = iVar1 * iVar4;
  }
  return iVar1;
}


/* ---- type_alignment @ 2668:080c  [verified] ---- */
/* Alignment of a type: strips arrays, table 3420:02D2 (1 for char kinds, 2 otherwise). */

/* Alignment of a type: strips arrays, table 3420:02D2 (1 for char kinds, 2 otherwise). */

int __stdcall16far type_alignment(Type *t)

{
  undefined2 uVar1;
  
  while( true ) {
    uVar1 = (undefined2)((ulong)t >> 0x10);
    if (((Type *)t)->kind != TK_ARRAY) break;
    t = t->base;
  }
  return *(int *)((char)((Type *)t)->kind * 2 + 0x2d2);
}


/* ---- make_pointer_type_temp @ 2668:0838  [verified] ---- */
/* Arena-allocated (not interned) pointer type. */

/* Arena-allocated (not interned) pointer type. */

Type * __stdcall16far make_pointer_type_temp(Type *t,uchar a1)

{
  undefined2 uVar1;
  int iVar2;
  Type *pTVar3;
  undefined2 unaff_SS;
  Type *pTVar4;
  TypeKind local_4;
  
  iVar2 = pointer_kind_for(t,(char *)CONCAT22(unaff_SS,&a1));
  pTVar4 = arena_alloc(6);
  pTVar3 = (Type *)pTVar4;
  uVar1 = (undefined2)((ulong)pTVar4 >> 0x10);
  local_4 = (TypeKind)iVar2;
  pTVar3->kind = local_4;
  pTVar3->flags = a1;
  *(undefined2 *)((int)&pTVar3->base + 2) = t._2_2_;
  *(Type **)&pTVar4->base = (Type *)t;
  return pTVar4;
}

