/* strlit.c - module in code segment 207b of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- merge_string_literal @ 207b:000d  [inferred] ---- */
/* Looks for an earlier identical byte run in the string-literal pool (1K chunks at 3420:7462/7476) and reuses its offset. */

/* Looks for an earlier identical byte run in the string-literal pool (1K chunks at 3420:7462/7476)
   and reuses its offset. */

int __stdcall16far merge_string_literal(int a1)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  undefined2 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  char *pcVar9;
  char *pcVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  uint local_10;
  char *local_e;
  undefined2 uStack_c;
  char *local_a;
  undefined2 uStack_8;
  
  uVar6 = string_pool_size - a1;
  uVar5 = (undefined2)((ulong)string_pool_cur >> 0x10);
  if ((uVar6 <= (uint)a1) && ((string_pool_size - 1 & 0xfc00) == (a1 & 0xfc00U))) {
    local_10 = 0;
    pcVar4 = string_pool_first;
    while( true ) {
      uStack_c = (undefined2)((ulong)pcVar4 >> 0x10);
      local_e = (char *)pcVar4;
      if (a1 - uVar6 < local_10) break;
      uVar7 = local_10 & 0x3ff;
      pcVar9 = local_e + uVar7 + 0xc;
      uVar8 = uVar6;
      pcVar10 = (char *)string_pool_cur + (a1 & 0x3ffU) + 0xc;
      uVar11 = uVar5;
      uVar12 = uStack_c;
      pcVar3 = pcVar4;
      while( true ) {
        uStack_8 = (undefined2)((ulong)pcVar3 >> 0x10);
        local_a = (char *)pcVar3;
        pcVar2 = pcVar10;
        pcVar10 = pcVar10 + 1;
        pcVar1 = pcVar9;
        pcVar9 = pcVar9 + 1;
        if (*pcVar1 != *pcVar2) break;
        uVar8 = uVar8 - 1;
        if (uVar8 == 0) {
          string_pool_size = a1;
          *(uint *)((char *)string_pool_cur + 2) = a1 & 0x3ff;
          return local_10;
        }
        uVar7 = uVar7 + 1;
        if (0x3ff < uVar7) {
          uVar7 = 0;
          pcVar3 = *(char **)(local_a + 8);
          uVar11 = (undefined2)((ulong)pcVar3 >> 0x10);
          pcVar9 = (char *)pcVar3 + 0xc;
          uVar12 = uVar11;
        }
      }
      local_10 = local_10 + 1;
      if ((local_10 & 0x3ff) == 0) {
        pcVar4 = *(char **)(local_e + 8);
      }
    }
  }
  return a1;
}

