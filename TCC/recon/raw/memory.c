/* memory.c - module in code segment 1e7f of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- mem_available @ 1e7f:0007  [] ---- */
/* Bytes left between heap top and end of the DOS block (DX:AX). */

/* Bytes left between heap top and end of the DOS block (DX:AX). */

long __cdecl16far mem_available(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar2 = _heaptop._2_2_;
  uVar1 = F_PSBP_();
  return CONCAT22(uVar2,uVar1);
}


/* ---- dos_resize_block @ 1e7f:001c  [] ---- */
/* INT 21h/4Ah on the program's memory block. */

/* INT 21h/4Ah on the program's memory block. */

int dos_resize_block(int a1)

{
  code *pcVar1;
  int iVar2;
  bool bVar3;
  
  bVar3 = (uint)a1 < DAT_3420_001c;
  iVar2 = a1 - DAT_3420_001c;
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if (bVar3) {
    iVar2 = iVar2 + DAT_3420_001c;
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}


/* ---- alloc_far_block @ 1e7f:003e  [] ---- */

long alloc_far_block(int a1)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  
  uVar3 = _brklvl._2_2_;
  pvVar2 = (void *)__huge_offset_add();
  if ((uVar3 <= _heapbase._2_2_) && ((uVar3 < _heapbase._2_2_ || (pvVar2 < (void *)_heapbase)))) {
    fatal(6);
  }
  if ((_heaptop._2_2_ <= uVar3) && ((_heaptop._2_2_ < uVar3 || ((void *)_heaptop < pvVar2)))) {
    fatal(6);
  }
  pvVar1 = _brklvl;
  _brklvl = (void *)CONCAT22(uVar3,pvVar2);
  return (long)pvVar1;
}


/* ---- freelist_alloc @ 1e7f:00b4  [] ---- */

uint * freelist_alloc(uint size)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  undefined2 uVar5;
  undefined4 local_a;
  uint *local_6;
  undefined2 uStack_4;
  
  puVar3 = (uint *)*(undefined4 *)((int)(void *)freelist_rover + 2);
  puVar2 = freelist_rover;
  do {
    local_a = puVar3;
    uStack_4 = (undefined2)((ulong)puVar2 >> 0x10);
    local_6 = (uint *)puVar2;
    uVar5 = (undefined2)((ulong)local_a >> 0x10);
    puVar4 = (uint *)local_a;
    if (size <= *local_a) {
      if (size + 6 < *local_a) {
        *local_a = *local_a - size;
        uVar1 = *local_a;
        local_a = (uint *)CONCAT22(uVar5,(uint *)((int)puVar4 + uVar1));
        *(uint *)((int)puVar4 + uVar1) = size;
      }
      else {
        uVar1 = puVar4[1];
        local_6[2] = puVar4[2];
        local_6[1] = uVar1;
      }
      local_a._0_2_ = (uint *)local_a + 1;
      freelist_rover = puVar2;
LAB_1e7f_0150:
      return (uint *)CONCAT22(local_a._2_2_,(uint *)local_a);
    }
    if (freelist_rover == local_a) {
      local_a._2_2_ = 0;
      local_a._0_2_ = (uint *)0x0;
      goto LAB_1e7f_0150;
    }
    puVar3 = *(uint **)(puVar4 + 1);
    puVar2 = local_a;
  } while( true );
}


/* ---- release_memory_for_exec @ 1e7f:0157  [] ---- */
/* Shrinks the DOS block to the heap top before spawning TASM/TLINK. */

/* Shrinks the DOS block to the heap top before spawning TASM/TLINK. */

void __cdecl16far release_memory_for_exec(void)

{
  dos_resize_block(_brklvl._2_2_ + 1);
  return;
}


/* ---- reclaim_memory_after_exec @ 1e7f:0160  [] ---- */

void __cdecl16far reclaim_memory_after_exec(void)

{
  int iVar1;
  
  while( true ) {
    iVar1 = dos_resize_block(_heaptop._2_2_);
    if (iVar1 == 0) break;
    _heaptop._0_2_ = (void *)0x0;
    _heaptop._2_2_ = iVar1;
  }
  return;
}


/* ---- heap_mark @ 1e7f:017f  [] ---- */
/* Saves the heap top (3420:4FC0) at the start of a compile. */

/* Saves the heap top (3420:4FC0) at the start of a compile. */

void __cdecl16far heap_mark(void)

{
  heap_mark_saved = _brklvl;
  return;
}


/* ---- heap_reset_to_mark @ 1e7f:018c  [] ---- */
/* Returns the heap to heap_mark and empties the free lists (used after an aborted compile). */

/* Returns the heap to heap_mark and empties the free lists (used after an aborted compile). */

void __cdecl16far heap_reset_to_mark(void)

{
  _brklvl = heap_mark_saved;
  freelist_rover._2_2_ = 0x3420;
  freelist_rover._0_2_ = (void *)&freelist_base;
  PTR_freelist_base_3420_23ee._2_2_ = 0x3420;
  PTR_freelist_base_3420_23ee._0_2_ = (void *)&freelist_base;
  arena_chunk._2_2_ = 0;
  arena_chunk._0_2_ = (char *)0x0;
  arena_cur._2_2_ = 0;
  arena_cur._0_2_ = (char *)0x0;
  arena_left = 0;
  return;
}


/* ---- arena_release_all @ 1e7f:01cb  [] ---- */
/* Called by parse_translation_unit after each top-level declaration (and by main): returns every 1 KB arena chunk to the arena free list, so trees, statements and code items live for one external declaration (one function). Also records the free-memory low-water mark printed as 'Available memory'. */

/* Called by parse_translation_unit after each top-level declaration (and by main): returns every 1
   KB arena chunk to the arena free list, so trees, statements and code items live for one external
   declaration (one function). Also records the free-memory low-water mark printed as 'Available
   memory'. */

void __cdecl16far arena_release_all(void)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  undefined4 local_e;
  
  iVar3 = _heaptop._2_2_;
  uVar2 = F_PSBP_();
  if ((iVar3 <= mem_low_water._2_2_) &&
     ((iVar3 < mem_low_water._2_2_ || (uVar2 < (uint)mem_low_water)))) {
    mem_low_water._0_2_ = uVar2;
    mem_low_water._2_2_ = iVar3;
  }
  if ((char *)arena_cur == (char *)0x0 && arena_cur._2_2_ == 0) {
    arena_cur._0_2_ = (char *)arena_chunk;
    arena_cur._2_2_ = (int)((ulong)arena_chunk >> 0x10);
  }
  else {
    local_e = arena_chunk;
    while ((char *)local_e != (char *)0x0 || local_e._2_2_ != 0) {
      pcVar1 = *(char **)local_e;
      *(int *)((char *)local_e + 2) = arena_cur._2_2_;
      *(char **)local_e = (char *)arena_cur;
      arena_cur._2_2_ = local_e._2_2_;
      arena_cur._0_2_ = (char *)local_e;
      local_e = pcVar1;
    }
  }
  arena_chunk = (char *)0x0;
  arena_left = 0;
  return;
}


/* ---- arena_alloc @ 1e7f:0275  [] ---- */
/* Bump allocator in 1 KB pages (list at 3420:4FB6); pages are recycled wholesale, never freed one by one. */

/* Bump allocator in 1 KB pages (list at 3420:4FB6); pages are recycled wholesale, never freed one
   by one. */

void * __stdcall16far arena_alloc(int size)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  char *pcVar4;
  
  uVar3 = size + 1U & 0xfffe;
  if (arena_left < uVar3) {
    if (arena_cur == (char *)0x0) {
      pcVar4 = xalloc(0x400);
      pcVar2 = arena_cur;
    }
    else {
      pcVar2 = *(char **)arena_cur;
      pcVar4 = arena_cur;
    }
    arena_cur = pcVar2;
    *(undefined2 *)((char *)pcVar4 + 2) = arena_chunk._2_2_;
    *(char **)pcVar4 = (char *)arena_chunk;
    arena_left = 0x3fc;
    arena_chunk = pcVar4;
  }
  iVar1 = 0x400 - arena_left;
  arena_left = arena_left - uVar3;
  return (void *)CONCAT22((int)((ulong)arena_chunk >> 0x10),(char *)arena_chunk + iVar1);
}


/* ---- xalloc @ 1e7f:02fd  [] ---- */
/* Permanent allocation from the heap top; fatal(6) 'Out of memory' when exhausted. */

/* Permanent allocation from the heap top; fatal(6) 'Out of memory' when exhausted. */

void * __stdcall16far xalloc(int size)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  undefined2 uVar5;
  uint *puVar6;
  uint size_00;
  uint *puVar7;
  
  size_00 = size + 1U & 0xfffe;
  while( true ) {
    iVar4 = _heaptop._2_2_;
    uVar3 = F_PSBP_();
    if ((-1 < iVar4) && ((iVar4 != 0 || (size_00 <= uVar3)))) break;
    puVar7 = freelist_alloc(size_00);
    uVar5 = (undefined2)((ulong)puVar7 >> 0x10);
    if (puVar7 != (uint *)0x0) {
      puVar6 = (uint *)puVar7 + -1;
LAB_1e7f_03a8:
      return (void *)CONCAT22(uVar5,puVar6);
    }
    pcVar2 = (char *)arena_cur;
    iVar4 = arena_cur._2_2_;
    if ((char *)arena_cur == (char *)0x0 && arena_cur._2_2_ == 0) {
      fatal(6);
    }
    else {
      pcVar1 = arena_cur;
      arena_cur = *(char **)arena_cur;
      pcVar1[0] = '\0';
      pcVar1[1] = '\x04';
      mem_free((char *)CONCAT22(iVar4,pcVar2 + 2));
    }
  }
  puVar6 = (uint *)_brklvl;
  uVar5 = (undefined2)((ulong)_brklvl >> 0x10);
  F_PADA_();
  goto LAB_1e7f_03a8;
}


/* ---- mem_alloc @ 1e7f:03af  [] ---- */
/* Allocation with a size header; may be released with mem_free. */

/* Allocation with a size header; may be released with mem_free. */

void * __stdcall16far mem_alloc(uint size)

{
  uint size_00;
  uint *puVar1;
  
  if (size < 4) {
    size = 4;
  }
  size_00 = size + 3 & 0xfffe;
  puVar1 = freelist_alloc(size_00);
  if (puVar1 == (uint *)0x0) {
    puVar1 = xalloc(size_00);
    *puVar1 = size_00;
    puVar1 = (uint *)CONCAT22((int)((ulong)puVar1 >> 0x10),(uint *)puVar1 + 1);
  }
  return puVar1;
}


/* ---- mem_free @ 1e7f:03f4  [] ---- */
/* Returns a mem_alloc block to the address-ordered free list, coalescing neighbours. */

/* Returns a mem_alloc block to the address-ordered free list, coalescing neighbours. */

void __stdcall16far mem_free(void *p)

{
  uint uVar1;
  void *pvVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined4 local_a;
  undefined4 local_6;
  
  pvVar2 = (void *)p;
  piVar3 = (int *)((int)pvVar2 + -2);
  uVar1 = (uint)((ulong)p >> 0x10);
  local_a = (int *)CONCAT22(uVar1,piVar3);
  do {
    local_6._2_2_ = (uint)((ulong)freelist_rover >> 0x10);
    local_6._0_2_ = (int *)freelist_rover;
    if ((local_6._2_2_ <= uVar1) && ((local_6._2_2_ < uVar1 || ((int *)local_6 < piVar3)))) {
      if ((uVar1 <= (uint)((int *)local_6)[2]) &&
         ((uVar1 < (uint)((int *)local_6)[2] || (piVar3 < (int *)((int *)local_6)[1]))))
      goto LAB_1e7f_048b;
    }
    if (((uint)((int *)local_6)[2] <= local_6._2_2_) &&
       ((((int *)local_6)[2] != local_6._2_2_ || ((int *)((int *)local_6)[1] <= (int *)local_6)))) {
      if ((local_6._2_2_ < uVar1) || ((uVar1 == local_6._2_2_ && ((int *)local_6 < piVar3)))) {
LAB_1e7f_048b:
        if ((uVar1 == ((int *)local_6)[2]) && ((int)piVar3 + *local_a == ((int *)local_6)[1])) {
          *local_a = *local_a + **(int **)((int *)local_6 + 1);
          uVar6 = (undefined2)((ulong)*(undefined4 *)((int *)local_6 + 1) >> 0x10);
          iVar4 = (int)*(undefined4 *)((int *)local_6 + 1);
          uVar7 = *(undefined2 *)(iVar4 + 2);
          *(undefined2 *)((int)pvVar2 + 2) = *(undefined2 *)(iVar4 + 4);
          *(undefined2 *)p = uVar7;
        }
        else {
          iVar4 = ((int *)local_6)[1];
          *(int *)((int)pvVar2 + 2) = ((int *)local_6)[2];
          *(int *)p = iVar4;
        }
        if ((local_6._2_2_ == uVar1) &&
           ((int *)((int)(int *)local_6 + *(int *)freelist_rover) == piVar3)) {
          *(int *)freelist_rover = *(int *)freelist_rover + *local_a;
          iVar4 = *(int *)p;
          ((int *)local_6)[2] = *(int *)((int)pvVar2 + 2);
          ((int *)local_6)[1] = iVar4;
          local_a = freelist_rover;
        }
        else {
          ((int *)local_6)[2] = uVar1;
          ((int *)local_6)[1] = (int)piVar3;
        }
        piVar3 = (int *)local_a;
        local_6 = freelist_rover;
        if ((local_a._2_2_ == _brklvl._2_2_) &&
           ((void *)((int)piVar3 + *local_a) == (void *)_brklvl)) {
          local_6 = local_a;
          while( true ) {
            uVar7 = (undefined2)((ulong)local_6 >> 0x10);
            piVar5 = (int *)local_6;
            if ((piVar5[2] == local_a._2_2_) && ((int *)piVar5[1] == piVar3)) break;
            local_6 = *(int **)(piVar5 + 1);
          }
          iVar4 = piVar3[1];
          piVar5[2] = piVar3[2];
          piVar5[1] = iVar4;
          _brklvl._2_2_ = local_a._2_2_;
          _brklvl._0_2_ = piVar3;
        }
        freelist_rover = local_6;
        return;
      }
      if ((uVar1 < (uint)((int *)local_6)[2]) ||
         ((((int *)local_6)[2] == uVar1 && (piVar3 < (int *)((int *)local_6)[1]))))
      goto LAB_1e7f_048b;
    }
    freelist_rover = *(void **)((int *)local_6 + 1);
  } while( true );
}

