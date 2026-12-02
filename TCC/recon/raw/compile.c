/* compile.c - module in code segment 2b4b of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- compile_file @ 2b4b:0000  [] ---- */
/* MODULE compile (2b4b)
Per-file compile driver: compile_file, state reset, input open */

/* MODULE compile (2b4b)
   Per-file compile driver: compile_file, state reset, input open */

int __stdcall16far compile_file(char *filename)

{
  int iVar1;
  int iVar2;
  
  heap_mark();
  F_SCOPY_(saved_options,&debug_gen_trace);
  iVar1 = setjmp(&top_level_jmpbuf);
  if (iVar1 != 0) {
    if ((Source *)cur_file_source != (Source *)0x0 || cur_file_source._2_2_ != 0) {
      do {
        iVar2 = close_source_file(1);
      } while (iVar2 != 0);
    }
    if ((iVar1 == 1) || (iVar1 == 4)) {
      out_abort();
      heap_reset_to_mark();
      if (iVar1 == 1) {
        iVar1 = 2;
      }
      else {
        iVar1 = 3;
      }
      goto LAB_2b4b_00c5;
    }
    out_abort();
    opt_via_asm = 1;
    opt_asm_output = 1;
  }
  begin_compile(filename);
  parse_translation_unit();
  check_file_scope_symbols();
  (*(void *)backend.end_module)();
  if (error_count == 0) {
    out_close();
    iVar1 = 0;
    heap_reset_to_mark();
    if (opt_via_asm != 0) {
      run_assembler((char *)CONCAT22(out_file_name._2_2_,(char *)out_file_name),1,0);
    }
  }
  else {
    out_abort();
    iVar1 = 2;
    heap_reset_to_mark();
  }
LAB_2b4b_00c5:
  F_SCOPY_(&debug_gen_trace,saved_options);
  cur_file_name._2_2_ = 0;
  cur_file_name._0_2_ = 0;
  src_line = 0;
  return iVar1;
}


/* ---- begin_compile @ 2b4b:00f0  [] ---- */

void begin_compile(char *filename)

{
  int unaff_SS;
  char local_22 [10];
  char local_18 [6];
  char local_12 [16];
  
  mem_at_start = mem_available();
  reset_compiler_state();
  DAT_3420_748b = 1;
  omf_next_type_index = 0x18;
  cur_file_name = filename;
  fnsplit(filename,(char *)0x0,(char *)0x0,(char *)CONCAT22(unaff_SS,local_22),
          (char *)CONCAT22(unaff_SS,local_18));
  fnmerge((char *)CONCAT22(unaff_SS,local_12),(char *)0x0,(char *)0x0,
          (char *)CONCAT22(unaff_SS,local_22),(char *)CONCAT22(unaff_SS,local_18));
  cur_source._2_2_ = 0;
  cur_source._0_2_ = (Source *)0x0;
  lex_init();
  open_source_file(filename);
  if ((Source *)cur_source == (Source *)0x0 && cur_source._2_2_ == 0) {
    fatal(4,(char *)filename);
  }
  init_predefined_symbols((char *)CONCAT22(unaff_SS,local_22),unaff_SS,(int)local_12);
  (*(void *)backend.write_file_record)();
  define_cmdline_macros();
  return;
}


/* ---- reset_compiler_state @ 2b4b:01a3  [] ---- */

void __cdecl16near reset_compiler_state(void)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  undefined4 local_6;
  
  cur_func_name._2_2_ = 0;
  cur_func_name._0_2_ = (char *)0x0;
  error_count = 0;
  message_count = 0;
  for (iVar2 = 0; iVar2 < 0x22; iVar2 = iVar2 + 1) {
    ((byte *)warning_flags)[iVar2] = *(byte *)((int)&warning_table[0].default_on + iVar2 * 4);
  }
  setmem(ident_hash,0x1000,'\0');
  setmem(work_buf,0x23b2,'\0');
  cur_scope._2_2_ = 0;
  cur_scope._0_2_ = (Scope *)0x0;
  loop_weight = 1;
  DAT_3420_743c = 1;
  for (iVar2 = (int)(char)opt_keywords; iVar2 < 4; iVar2 = iVar2 + 1) {
    local_6 = (int *)*(undefined4 *)(iVar2 * 6 + 0x4882);
    for (iVar1 = *(int *)(iVar2 * 6 + 0x4886); iVar1 != 0; iVar1 = iVar1 + -1) {
      uVar3 = (undefined2)((ulong)local_6 >> 0x10);
      intern_name((char *)CONCAT22(0x3420,(char *)((int *)local_6)[1]),*local_6);
      local_6 = (int *)CONCAT22(uVar3,(int *)local_6 + 2);
    }
  }
  type_chunks = xalloc(0x288);
  type_free._0_2_ = (Type *)type_chunks;
  type_free._2_2_ = (undefined2)((ulong)type_chunks >> 0x10);
  type_chunk_cur = type_chunks;
  ((Type *)type_free)[0x2d].dim = 0;
  *(undefined2 *)((int)&((Type *)type_free)[0x2d].tag + 2) = 0;
  *(undefined2 *)((int)&((Type *)type_free)[0x2e].base + 2) = 0;
  *(undefined2 *)&((Type *)type_free + 0x2e)->base = 0;
  type_int = basic_type(5,0);
  if (opt_unsigned_char == 0) {
    iVar2 = 1;
  }
  else {
    iVar2 = 2;
  }
  type_char = basic_type(iVar2,0);
  return;
}


/* ---- strupr @ 2b4b:02eb  [] ---- */

void __stdcall16far strupr(char *s)

{
  int iVar1;
  
  if (s != (char *)0x0) {
    while (*s != '\0') {
      iVar1 = toupper((int)*s);
      *s = (char)iVar1;
      s = (char *)CONCAT22(s._2_2_,(char *)s + 1);
    }
  }
  return;
}

