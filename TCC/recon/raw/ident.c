/* ident.c - module in code segment 2652 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- intern_name @ 2652:000b  [verified] ---- */
/* Hash table at 3420:60FE (1024 far buckets, hash = len*32 + first + last*4); entries {next, ?, ?, value, name[]}. Returns existing or new entry. */

/* Hash table at 3420:60FE (1024 far buckets, hash = len*32 + first + last*4); entries {next, ?, ?,
   value, name[]}. Returns existing or new entry. */

Ident * __stdcall16far intern_name(char *name,int value)

{
  uint uVar1;
  uint uVar2;
  Ident *pIVar3;
  int iVar4;
  undefined2 uVar5;
  Ident *pIVar6;
  undefined4 local_a;
  
  uVar1 = strlen(name);
  uVar1 = uVar1 * 0x20 + (uint)(byte)*name + (uint)(byte)((char *)name)[uVar1 - 1] * 4 & 0x3ff;
  if (*(int *)((Ident **)ident_hash + uVar1) == 0 &&
      *(int *)((int)(Ident **)ident_hash + uVar1 * 4 + 2) == 0) {
    uVar2 = strlen(name);
    local_a = xalloc(uVar2 + 0xb);
    uVar5 = (undefined2)((ulong)local_a >> 0x10);
    pIVar3 = (Ident *)local_a;
    *(undefined2 *)((int)(Ident **)ident_hash + uVar1 * 4 + 2) = uVar5;
    *(Ident **)((Ident **)ident_hash + uVar1) = pIVar3;
    *(undefined2 *)((int)&pIVar3->next + 2) = 0;
    *(undefined2 *)&local_a->next = 0;
    *(undefined2 *)((int)&pIVar3->binding + 2) = 0;
    *(undefined2 *)&pIVar3->binding = 0;
    pIVar3->value = value;
    strcpy((char *)CONCAT22(uVar5,&pIVar3->name),name);
  }
  else {
    local_a = ((Ident **)ident_hash)[uVar1];
    while( true ) {
      iVar4 = strcmp((char *)CONCAT22(local_a._2_2_,&((Ident *)local_a)->name),name);
      if (iVar4 == 0) break;
      if (*(int *)&local_a->next == 0 && *(int *)((int)&((Ident *)local_a)->next + 2) == 0) {
        uVar1 = strlen(name);
        pIVar6 = xalloc(uVar1 + 0xb);
        uVar5 = (undefined2)((ulong)pIVar6 >> 0x10);
        pIVar3 = (Ident *)pIVar6;
        *(undefined2 *)((int)&((Ident *)local_a)->next + 2) = uVar5;
        *(Ident **)&local_a->next = pIVar3;
        *(undefined2 *)((int)&pIVar3->next + 2) = 0;
        *(undefined2 *)&pIVar6->next = 0;
        *(undefined2 *)((int)&pIVar3->binding + 2) = 0;
        *(undefined2 *)&pIVar3->binding = 0;
        pIVar3->value = value;
        strcpy((char *)CONCAT22(uVar5,&pIVar3->name),name);
        return pIVar6;
      }
      local_a = local_a->next;
    }
  }
  return local_a;
}

