/* outfile.c - module in code segment 2c33 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- out_create @ 2c33:000a  [] ---- */
/* _creat + reset the 512-byte output buffer at 3420:70FE. */

/* _creat + reset the 512-byte output buffer at 3420:70FE. */

void __stdcall16far out_create(char *path)

{
  out_handle = _creat(path,0);
  out_ptr = (char *)&out_buf;
  return;
}


/* ---- out_putc @ 2c33:0028  [] ---- */
/* Buffered byte output; fatal(7) 'Error writing output file'. */

/* Buffered byte output; fatal(7) 'Error writing output file'. */

void __stdcall16far out_putc(char c)

{
  int iVar1;
  
  *out_ptr = c;
  out_ptr = out_ptr + 1;
  if ((char *)0x72fd < out_ptr) {
    iVar1 = _write(out_handle,&out_buf,0x200);
    if (iVar1 != 0x200) {
      fatal(7);
    }
    out_ptr = (char *)&out_buf;
  }
  return;
}


/* ---- out_close @ 2c33:006c  [] ---- */

void __cdecl16far out_close(void)

{
  char *pcVar1;
  
  pcVar1 = (char *)_write(out_handle,&out_buf,(uint)(out_ptr + -0x70fe));
  if (pcVar1 != out_ptr + -0x70fe) {
    fatal(7);
  }
  _close(out_handle);
  out_handle = 0xffff;
  return;
}


/* ---- out_abort @ 2c33:00a8  [] ---- */
/* Closes and unlinks the partial output file after a fatal error. */

/* Closes and unlinks the partial output file after a fatal error. */

void __cdecl16far out_abort(void)

{
  if (-1 < (int)out_handle) {
    _close(out_handle);
    out_handle = 0xffff;
    unlink((char *)CONCAT22(out_file_name._2_2_,(char *)out_file_name));
  }
  return;
}

