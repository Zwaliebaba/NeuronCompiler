/* ftime.c - module in code segment 1eda of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- get_file_timestamp @ 1eda:0001  [verified] ---- */
/* findfirst() -> DOS ftime/fdate packed as long, 0 if missing (used for OMF/asm dependency records). */

/* findfirst() -> DOS ftime/fdate packed as long, 0 if missing (used for OMF/asm dependency
   records). */

long __stdcall16far get_file_timestamp(char *path)

{
  int iVar1;
  undefined2 unaff_SS;
  undefined1 local_2e [22];
  undefined2 local_18;
  undefined2 local_16;
  
  iVar1 = findfirst(path,(undefined1 *)CONCAT22(unaff_SS,local_2e),0);
  if (iVar1 != 0) {
    local_16 = 0;
    local_18 = 0;
  }
  return CONCAT22(local_16,local_18);
}

