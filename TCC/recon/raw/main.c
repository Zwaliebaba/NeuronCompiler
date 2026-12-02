/* main.c - module in code segment 1f7a of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- main @ 1f7a:002d  [] ---- */

int __cdecl16far main(int argc,char **argv)

{
  char **files;
  int iVar1;
  char *pcVar2;
  undefined2 uVar3;
  
  saved_int18 = getvect(0x18);
  setvect(0x18,__int18_dispatch);
  getdate(&compile_date);
  gettime(&compile_time);
  print_string(s_Turbo_C_Version_2_0_Copyright__c_3420_25bb);
  if (argc == 1) {
                    /* WARNING: Subroutine does not return */
    usage();
  }
  saved_int23 = getvect(0x23);
  setvect(0x23,getvect + 1);
  iVar1 = setjmp(&top_level_jmpbuf);
  if (iVar1 != 0) {
                    /* WARNING: Subroutine does not return */
    exit(0x3380);
  }
  parse_options(argc,argv);
  if ((char *)opt_object_name != (char *)0x0 || opt_object_name._2_2_ != 0) {
    if ((opt_via_asm == 0) && (opt_asm_output != 0)) {
      pcVar2 = (char *)0x2d19;
    }
    else {
      pcVar2 = (char *)0x2c8e;
    }
    opt_object_name =
         add_default_ext((char *)CONCAT22(opt_object_name._2_2_,(char *)opt_object_name),
                         (char *)CONCAT22(0x3420,pcVar2));
  }
  reverse_search_paths();
  argv = (char **)CONCAT22(argv._2_2_,(char **)argv + 1);
  while( true ) {
    files = argv;
    argc = argc + -1;
    if ((argc < 1) || (**argv != '-')) break;
    argv = (char **)CONCAT22(argv._2_2_,(char **)argv + 1);
  }
  iVar1 = argc;
  if (argc == 0) {
                    /* WARNING: Subroutine does not return */
    error_exit(0x1d);
  }
  for (; 0 < iVar1; iVar1 = iVar1 + -1) {
    uVar3 = (undefined2)((ulong)argv >> 0x10);
                    /* WARNING: Load size is inaccurate */
    add_command_line_file((char *)CONCAT22(*(undefined2 *)((int)(char **)argv + 2),*argv));
    argv = (char **)CONCAT22(uVar3,(char **)argv + 1);
  }
  link_program(argc,files);
  arena_release_all();
  printf(s_Available_memory__ld_3420_2602,(undefined2)mem_low_water,mem_low_water._2_2_);
                    /* WARNING: Subroutine does not return */
  exit(0x33e9);
}


/* ---- print_string @ 1f7a:0186  [] ---- */
/* _write(1, s, strlen(s)) */

/* _write(1, s, strlen(s)) */

void print_string(char *s)

{
  uint len;
  int handle;
  
  handle = 1;
  len = strlen(s);
  _write(handle,s,len);
  return;
}


/* ---- compile_source_cb @ 1f7a:01a8  [] ---- */
/* for_each_file callback: .obj -> remember as first object/exe name; .asm -> run_assembler; otherwise compile as C. */

/* for_each_file callback: .obj -> remember as first object/exe name; .asm -> run_assembler;
   otherwise compile as C. */

int compile_source_cb(char *filename)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  undefined2 unaff_SS;
  char local_12 [6];
  char local_c [10];
  
  fnsplit(filename,(char *)0x0,(char *)0x0,(char *)CONCAT22(unaff_SS,local_c),
          (char *)CONCAT22(unaff_SS,local_12));
  iVar2 = stricmp((char *)CONCAT22(unaff_SS,local_12),(char *)0x34202c8e);
  if (iVar2 == 0) {
    strip_extension(filename);
    pcVar1 = (char *)CONCAT22(opt_exe_name._2_2_,(char *)opt_exe_name);
    if ((char *)opt_exe_name == (char *)0x0 && opt_exe_name._2_2_ == 0) {
      uVar3 = strlen(filename);
      opt_exe_name = xalloc(uVar3 + 1);
      strcpy(opt_exe_name,filename);
      pcVar1 = opt_exe_name;
    }
  }
  else {
    print_string(filename);
    print_string((char *)0x34202d1e);
    iVar2 = stricmp((char *)CONCAT22(unaff_SS,local_12),(char *)0x34202d19);
    if (iVar2 == 0) {
      run_assembler(filename,0,1);
    }
    else {
      compile_file_and_report(filename);
    }
    strip_extension(filename);
    pcVar1 = (char *)CONCAT22(opt_exe_name._2_2_,(char *)opt_exe_name);
    if ((char *)opt_exe_name == (char *)0x0 && opt_exe_name._2_2_ == 0) {
      uVar3 = strlen((char *)CONCAT22(unaff_SS,local_c));
      opt_exe_name = xalloc(uVar3 + 1);
      strcpy(opt_exe_name,(char *)CONCAT22(unaff_SS,local_c));
      pcVar1 = opt_exe_name;
    }
  }
  opt_exe_name._2_2_ = (int)((ulong)pcVar1 >> 0x10);
  opt_exe_name._0_2_ = (char *)pcVar1;
  return 1;
}


/* ---- add_default_ext @ 1f7a:0299  [] ---- */
/* Returns name, or a newly allocated name+ext if name has no extension. */

/* Returns name, or a newly allocated name+ext if name has no extension. */

char * add_default_ext(char *name,char *ext)

{
  uint uVar1;
  uint uVar2;
  char *dest;
  
  uVar1 = fnsplit(name,(char *)0x0,(char *)0x0,(char *)0x0,(char *)0x0);
  if ((uVar1 & 2) == 0) {
    uVar1 = strlen(name);
    uVar2 = strlen(ext);
    dest = xalloc(uVar1 + uVar2 + 1);
    strcpy(dest,name);
    strcat(dest,ext);
    name = dest;
  }
  return name;
}


/* ---- add_command_line_file @ 1f7a:0313  [] ---- */
/* Non-.lib argument: add_default_ext(arg, ".c") and expand wildcards with compile_source_cb; E157 'Could not find file'. */

/* Non-.lib argument: add_default_ext(arg, ".c") and expand wildcards with compile_source_cb; E157
   'Could not find file'. */

void add_command_line_file(char *arg)

{
  byte bVar1;
  int iVar2;
  char *pattern;
  
  iVar2 = is_lib_file(arg);
  if (iVar2 == 0) {
    pattern = add_default_ext(arg,(char *)0x34202d22);
    iVar2 = for_each_file(pattern,(void *)0x1a8);
    bVar1 = max_errors;
    max_errors = bVar1;
    if (iVar2 < 0) {
      max_errors = 0;
      error(0x9d,(char *)pattern,(int)((ulong)pattern >> 0x10));
      have_source_files = 1;
      max_errors = bVar1;
    }
  }
  return;
}


/* ---- run_assembler @ 1f7a:0378  [] ---- */
/* Builds the TASM command line: /D__<MODEL>__, /D__CDECL__ or /D__PASCAL__, /e or /r (float emulation), then runs it. */

/* Builds the TASM command line: /D__<MODEL>__, /D__CDECL__ or /D__PASCAL__, /e or /r (float
   emulation), then runs it. */

void __stdcall16far run_assembler(char *file,int flag2,int flag1)

{
  char *pcVar1;
  uint uVar2;
  char *unaff_DI;
  undefined2 unaff_SS;
  char local_e4;
  char local_e3 [129];
  char local_62 [82];
  char local_10 [10];
  char *local_6;
  uint local_4;
  
  strncpy((char *)CONCAT22(unaff_SS,local_62),file,0x50);
  fnsplit(file,(char *)0x0,(char *)0x0,(char *)CONCAT22(unaff_SS,local_10),(char *)0x0);
  strip_extension(file);
  strcpy((char *)CONCAT22(0x3420,local_e3),file);
  if ((uint)(int)(char)opt_model < 6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((char)opt_model * 2 + 0x3db)) {
    case 0x1fb87:
      unaff_DI = (char *)s__D__TINY___3420_2d25;
      break;
    case 0x1fb8c:
      unaff_DI = (char *)s__D__SMALL___3420_2d31;
      break;
    case 0x1fb91:
      unaff_DI = (char *)s__D__MEDIUM___3420_2d3e;
      break;
    case 0x1fb96:
      unaff_DI = (char *)s__D__COMPACT___3420_2d4c;
      break;
    case 0x1fb9b:
      unaff_DI = (char *)s__D__LARGE___3420_2d5b;
      break;
    case 0x1fba0:
      unaff_DI = (char *)s__D__HUGE___3420_2d68;
    }
  }
  strcat((char *)CONCAT22(0x3420,local_e3),(char *)CONCAT22(0x3420,unaff_DI));
  if (opt_pascal == 0) {
    strcat((char *)CONCAT22(0x3420,local_e3),s__D__CDECL___3420_2d82);
  }
  else {
    strcat((char *)CONCAT22(0x3420,local_e3),s__D__PASCAL___3420_2d74);
  }
  if (opt_float == 1) {
    pcVar1 = (char *)0x2d8f;
  }
  else {
    pcVar1 = (char *)0x2d92;
  }
  strcat((char *)CONCAT22(0x3420,local_e3),(char *)CONCAT22(0x3420,pcVar1));
  strcat((char *)CONCAT22(0x3420,local_e3),(char *)0x34202d95);
  if ((flag1 == 0) && ((char *)opt_object_name != (char *)0x0 || opt_object_name._2_2_ != 0)) {
    strcat((char *)CONCAT22(0x3420,local_e3),
           (char *)CONCAT22(opt_object_name._2_2_,(char *)opt_object_name));
  }
  else {
    uVar2 = strlen((char *)CONCAT22(0x3420,local_e3));
    local_6 = local_e3 + uVar2;
    strcat((char *)CONCAT22(0x3420,local_e3),
           (char *)CONCAT22(opt_output_dir._2_2_,(char *)opt_output_dir));
    path_add_backslash((char *)CONCAT22(0x3420,local_6));
    strcat((char *)CONCAT22(0x3420,local_e3),(char *)CONCAT22(unaff_SS,local_10));
  }
  strcat((char *)CONCAT22(0x3420,local_e3),(char *)0x34202d9a);
  local_4 = run_program((char *)CONCAT22(opt_assembler_name._2_2_,(char *)opt_assembler_name),
                        (char *)CONCAT22(unaff_SS,&local_e4));
  if (local_4 == 0xb) {
                    /* WARNING: Subroutine does not return */
    exit(0x33bc);
  }
  if (local_4 == 0) {
    if (flag2 != 0) {
      unlink((char *)CONCAT22(unaff_SS,local_62));
    }
  }
  else {
    have_source_files = 1;
  }
  return;
}


/* ---- compile_file_and_report @ 1f7a:04f7  [] ---- */
/* Calls the compiler proper (2b4b:0000); prints '*** %d errors in Compile ***'. */

/* Calls the compiler proper (2b4b:0000); prints '*** %d errors in Compile ***'. */

void compile_file_and_report(char *filename)

{
  int iVar1;
  
  iVar1 = compile_file(filename);
  if ((iVar1 != 0) || (error_count != 0)) {
    printf(s______d_errors_in_Compile_____3420_33b4,error_count);
    have_source_files = 1;
  }
  return;
}


/* ---- resp_puts @ 1f7a:052f  [] ---- */
/* Writes a string to the TLINK response file turboc.$ln. */

/* Writes a string to the TLINK response file turboc.$ln. */

void resp_puts(char *s)

{
  char *pcVar1;
  
  while (pcVar1 = s, *s != '\0') {
    s = (char *)CONCAT22(s._2_2_,(char *)s + 1);
    out_putc(*pcVar1);
  }
  return;
}


/* ---- resp_put_path @ 1f7a:0550  [] ---- */
/* Converts '/' to '\\' and writes to the response file. */

/* Converts '/' to '\\' and writes to the response file. */

void resp_put_path(char *path)

{
  char *s;
  
  s = path;
  while (*path != '\0') {
    if (*path == '/') {
      *path = '\\';
    }
    path = (char *)CONCAT22(path._2_2_,(char *)path + 1);
  }
  resp_puts(s);
  return;
}


/* ---- resp_add_object_cb @ 1f7a:0589  [] ---- */

int resp_add_object_cb(char *filename)

{
  int iVar1;
  undefined2 unaff_SS;
  char local_12 [6];
  char local_c [10];
  
  fnsplit(filename,(char *)0x0,(char *)0x0,(char *)CONCAT22(unaff_SS,local_c),
          (char *)CONCAT22(unaff_SS,local_12));
  iVar1 = stricmp((char *)CONCAT22(unaff_SS,local_12),(char *)0x34202c8e);
  if (iVar1 == 0) {
    strip_extension(filename);
    resp_puts((char *)0x34202d9e);
    resp_put_path(filename);
  }
  else {
    resp_puts((char *)0x34202d9e);
    strcpy(work_buf,(char *)CONCAT22(opt_output_dir._2_2_,(char *)opt_output_dir));
    path_add_backslash(work_buf);
    resp_put_path(work_buf);
    resp_put_path((char *)CONCAT22(unaff_SS,local_c));
  }
  return 1;
}


/* ---- add_link_file @ 1f7a:0616  [] ---- */

void add_link_file(char *arg)

{
  int iVar1;
  char *pattern;
  
  iVar1 = is_lib_file(arg);
  if (iVar1 == 0) {
    pattern = add_default_ext(arg,(char *)0x34202d22);
    for_each_file(pattern,(void *)0x589);
  }
  else {
    link_needed = 1;
  }
  return;
}


/* ---- resp_add_library_cb @ 1f7a:064f  [] ---- */

int resp_add_library_cb(char *filename)

{
  resp_put_path(filename);
  resp_puts((char *)0x34202d9e);
  return 1;
}


/* ---- link_program @ 1f7a:066a  [] ---- */
/* Unless -c or errors: writes turboc.$ln (objects, exe name, map, libraries incl. math*.lib / emu) and runs tlink.exe. */

/* Unless -c or errors: writes turboc.$ln (objects, exe name, map, libraries incl. math*.lib / emu)
   and runs tlink.exe. */

void link_program(int nfiles,char **files)

{
  int iVar1;
  uint uVar2;
  char **ppcVar3;
  int iVar4;
  undefined2 uVar5;
  undefined4 local_6;
  
  iVar4 = nfiles;
  if ((opt_compile_only == 0) && ((int)have_source_files < 1)) {
    iVar1 = 0x2da2;
    out_create((char *)0x34202da2);
    if (iVar1 < 0) {
                    /* WARNING: Subroutine does not return */
      error_exit(0x1e);
    }
    find_library((char *)CONCAT22(0x3420,((ModelFiles *)model_files + (char)opt_model)->startup),0);
    resp_put_path(work_buf);
    local_6 = files;
    for (; 0 < nfiles; nfiles = nfiles + -1) {
      uVar5 = (undefined2)((ulong)files >> 0x10);
                    /* WARNING: Load size is inaccurate */
      add_link_file((char *)CONCAT22(*(undefined2 *)((int)(char **)files + 2),*files));
      files = (char **)CONCAT22(uVar5,(char **)files + 1);
    }
    resp_puts((char *)0x34202d1f);
    strcpy(work_buf,(char *)CONCAT22(opt_output_dir._2_2_,(char *)opt_output_dir));
    path_add_backslash(work_buf);
    resp_put_path(work_buf);
    resp_put_path((char *)CONCAT22(opt_exe_name._2_2_,(char *)opt_exe_name));
    resp_puts((char *)0x34202d1f);
    for (iVar1 = 0; iVar1 < 0x1a; iVar1 = iVar1 + 1) {
      if (((byte *)link_opts)[iVar1] != 0) {
        out_putc('/');
        out_putc((char)iVar1 + 'a');
      }
    }
    for (; iVar1 < 0x24; iVar1 = iVar1 + 1) {
      if (((byte *)link_opts)[iVar1] != 0) {
        out_putc('/');
        out_putc((char)iVar1 + '\x16');
      }
    }
    resp_puts((char *)0x34202d1f);
    if (link_needed != 0) {
      for (; 0 < iVar4; iVar4 = iVar4 + -1) {
        uVar5 = (undefined2)((ulong)local_6 >> 0x10);
        ppcVar3 = (char **)local_6;
                    /* WARNING: Load size is inaccurate */
        iVar1 = is_lib_file((char *)CONCAT22(*(undefined2 *)((int)ppcVar3 + 2),*local_6));
        if (iVar1 != 0) {
                    /* WARNING: Load size is inaccurate */
          find_library((char *)CONCAT22(*(undefined2 *)((int)ppcVar3 + 2),*local_6),1);
          for_each_file(work_buf,(void *)0x64f);
        }
        local_6 = (char **)CONCAT22(uVar5,ppcVar3 + 1);
      }
    }
    if (opt_float != 0) {
      if (opt_float == 1) {
        find_library((char *)0x34202dad,0);
      }
      else {
        find_library((char *)0x34202db5,0);
      }
      resp_put_path(work_buf);
      resp_puts((char *)0x34202d9e);
      find_library((char *)CONCAT22(0x3420,(char *)*(undefined2 *)
                                                    ((int)&model_files[0].mathlib +
                                                    (char)opt_model * 6)),0);
      resp_put_path(work_buf);
      resp_puts((char *)0x34202d9e);
    }
    find_library((char *)CONCAT22(0x3420,(char *)*(undefined2 *)
                                                  ((int)&model_files[0].clib + (char)opt_model * 6))
                 ,0);
    resp_put_path(work_buf);
    out_close();
    uVar2 = run_program(s_tlink_exe_3420_2dbe,(char *)0x34202dc8);
    unlink((char *)0x34202da2);
    if (0 < (int)uVar2) {
      have_source_files = 1;
    }
  }
  return;
}


/* ---- is_lib_file @ 1f7a:0870  [] ---- */
/* True if name has extension .lib */

/* True if name has extension .lib */

int is_lib_file(char *name)

{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  char local_8 [6];
  
  uVar1 = fnsplit(name,(char *)0x0,(char *)0x0,(char *)0x0,(char *)CONCAT22(unaff_SS,local_8));
  if (((uVar1 & 2) == 0) ||
     (iVar2 = stricmp((char *)CONCAT22(unaff_SS,local_8),(char *)0x34202c95), iVar2 != 0)) {
    return 0;
  }
  return 1;
}


/* ---- run_program @ 1f7a:08b8  [] ---- */
/* searchpath + INT 21h/4Bh exec; restores INT 18h/23h vectors around the child. E32 'Unable to execute command'. */

/* searchpath + INT 21h/4Bh exec; restores INT 18h/23h vectors around the child. E32 'Unable to
   execute command'. */

uint run_program(char *prog,char *cmdtail)

{
  uint uVar1;
  undefined2 unaff_SS;
  char *pcVar2;
  word local_10;
  char *local_e;
  
  release_memory_for_exec();
  uVar1 = strlen((char *)CONCAT22(cmdtail._2_2_,(char *)cmdtail + 1));
  *cmdtail = (char)uVar1;
  setmem((word *)CONCAT22(unaff_SS,&local_10),0xe,'\0');
  local_10 = _envseg;
  local_e = cmdtail;
  pcVar2 = searchpath(prog);
  if (pcVar2 == (char *)0x0) {
    max_errors = 0;
    error(0x20,(char *)prog,prog._2_2_);
                    /* WARNING: Subroutine does not return */
    exit(0x208b);
  }
  setvect(0x23,(void *)CONCAT22(saved_int23._2_2_,(void *)saved_int23));
  setvect(0x18,(void *)CONCAT22(saved_int18._2_2_,(void *)saved_int18));
  uVar1 = __dos_exec(&local_10,unaff_SS,0,pcVar2);
  setvect(0x18,__int18_dispatch);
  setvect(0x23,getvect + 1);
  reclaim_memory_after_exec();
  if (((uVar1 & 0xff00) == 0x100) || ((uVar1 & 0xff00) == 0x200)) {
                    /* WARNING: Subroutine does not return */
    exit(0x1e7f);
  }
  if ((int)uVar1 < 0) {
    max_errors = 0;
    error(0x20,(char *)prog,prog._2_2_);
                    /* WARNING: Subroutine does not return */
    exit(0x208b);
  }
  return uVar1;
}


/* ---- for_each_file @ 1f7a:09d8  [] ---- */
/* findfirst/findnext wildcard expansion; calls callback(lowercased path) for each match. -1 if none. */

/* findfirst/findnext wildcard expansion; calls callback(lowercased path) for each match. -1 if
   none. */

int for_each_file(char *pattern,void *callback)

{
  ulong uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 local_cc [30];
  char local_ae [14];
  char local_a0 [82];
  char local_4e [4];
  char local_4a [68];
  char *local_6;
  
  iVar2 = findfirst(pattern,(undefined1 *)CONCAT22(unaff_SS,local_cc),0);
  if (iVar2 < 0) {
    iVar2 = -1;
  }
  else {
    fnsplit(pattern,(char *)CONCAT22(unaff_SS,local_4e),(char *)CONCAT22(unaff_SS,local_4a),
            (char *)0x0,(char *)0x0);
    do {
      fnmerge((char *)CONCAT22(unaff_SS,local_a0),(char *)CONCAT22(unaff_SS,local_4e),
              (char *)CONCAT22(unaff_SS,local_4a),(char *)CONCAT22(unaff_SS,local_ae),(char *)0x0);
      _local_6 = (char *)CONCAT22(unaff_SS,local_a0);
      while (*_local_6 != '\0') {
        iVar2 = tolower((int)*_local_6);
        *_local_6 = (char)iVar2;
        uVar1 = (ulong)_local_6 >> 0x10;
        _local_6 = (char *)CONCAT22((int)uVar1,local_6 + 1);
      }
      iVar2 = (*callback)(local_a0);
      if (iVar2 == 0) {
        return 0;
      }
      iVar2 = findnext((undefined1 *)CONCAT22(unaff_SS,local_cc));
    } while (-1 < iVar2);
    iVar2 = 1;
  }
  return iVar2;
}


/* ---- strip_extension @ 1f7a:0a93  [] ---- */

void strip_extension(char *path)

{
  uint uVar1;
  char *pcVar2;
  
  uVar1 = fnsplit(path,(char *)0x0,(char *)0x0,(char *)0x0,(char *)0x0);
  if ((uVar1 & 2) != 0) {
    pcVar2 = strrchr(path,0x2e);
    *pcVar2 = '\0';
  }
  return;
}


/* ---- usage @ 1f7a:0acb  [] ---- */
/* Prints the 'Syntax is: TCC [ options ] file[s]' help text and exits. */

/* Prints the 'Syntax is: TCC [ options ] file[s]' help text and exits. */

void usage(void)

{
  print_string(s_Syntax_is__TCC___options___file__3420_261e);
                    /* WARNING: Subroutine does not return */
  exit(0x1f7a);
}


/* ---- error_exit @ 1f7a:0ade  [] ---- */
/* error(msgno) with limits disabled, then exit(1). */

/* error(msgno) with limits disabled, then exit(1). */

void error_exit(int msgno)

{
  max_errors = 0;
  error(msgno);
                    /* WARNING: Subroutine does not return */
  exit(0x208b);
}


/* ---- poll_ctrl_break @ 1f7a:0aff  [] ---- */
/* Every 200 calls does bdos(0x0B) so DOS can see Ctrl-Break. */

/* Every 200 calls does bdos(0x0B) so DOS can see Ctrl-Break. */

void __cdecl16far poll_ctrl_break(void)

{
  ctrl_break_count = ctrl_break_count + 1;
  if (200 < ctrl_break_count) {
    bdos(0xb,0,0);
    ctrl_break_count = 0;
  }
  return;
}


/* ---- add_cmdline_define @ 1f7a:0b1f  [verified] ---- */
/* -D name=value: adds a define; W Redefinition of '%s' is not identical. */

/* -D name=value: adds a define; W Redefinition of '%s' is not identical. */

void add_cmdline_define(undefined2 param_1,char *param_2,undefined2 param_3,char *param_4,
                       undefined2 param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  CmdlineDefine *pCVar4;
  char *pcVar5;
  CmdlineDefine *pCVar6;
  CmdlineDefine *pCStack_a;
  int iStack_8;
  
  pCVar6 = cmdline_defines;
  while( true ) {
    pCStack_a = (CmdlineDefine *)pCVar6;
    iStack_8 = (int)((ulong)pCVar6 >> 0x10);
    if (pCStack_a == (CmdlineDefine *)0x0 && iStack_8 == 0) {
      uVar2 = strlen((char *)CONCAT22(param_5,param_4));
      uVar3 = strlen((char *)CONCAT22(param_3,param_2));
      pCVar6 = xalloc(uVar2 + uVar3 + 7);
      pCVar4 = (CmdlineDefine *)pCVar6;
      iStack_8 = (int)((ulong)pCVar6 >> 0x10);
      pcVar5 = &pCVar4->text;
      strcpy((char *)CONCAT22(iStack_8,pcVar5),(char *)CONCAT22(param_5,param_4));
      uVar2 = strlen((char *)CONCAT22(iStack_8,pcVar5));
      strcpy((char *)CONCAT22(iStack_8,pcVar5 + uVar2 + 1),(char *)CONCAT22(param_3,param_2));
      strcat((char *)CONCAT22(iStack_8,pcVar5 + uVar2 + 1),s__D__TINY___3420_2d25 + 10);
      if ((CmdlineDefine *)cmdline_defines == (CmdlineDefine *)0x0 && cmdline_defines._2_2_ == 0) {
        cmdline_defines = pCVar6;
      }
      else {
        ((undefined2 *)pCRam000391e4)[1] = iStack_8;
        pCRam000391e4->next = pCVar4;
      }
      pCRam000391e4 = pCVar6;
      *(undefined2 *)((int)&pCVar4->next + 2) = 0;
      *(undefined2 *)&pCVar6->next = 0;
      return;
    }
    iVar1 = strcmp((char *)CONCAT22(param_5,param_4),(char *)CONCAT22(iStack_8,&pCStack_a->text));
    if (iVar1 == 0) break;
    pCVar6 = pCVar6->next;
  }
  warning(0xba,param_4,param_5);
  return;
}


/* ---- remove_cmdline_define @ 1f7a:0c2b  [] ---- */
/* -U: removes name from the -D list at 3420:4FF0. */

/* -U: removes name from the -D list at 3420:4FF0. */

void __stdcall16far remove_cmdline_define(char *name)

{
  undefined2 uVar1;
  CmdlineDefine *pCVar2;
  int iVar3;
  CmdlineDefine *local_a;
  int iStack_8;
  undefined4 local_6;
  
  local_6 = (CmdlineDefine *)0x0;
  pCVar2 = cmdline_defines;
  while( true ) {
    local_a = (CmdlineDefine *)pCVar2;
    iStack_8 = (int)((ulong)pCVar2 >> 0x10);
    if (local_a == (CmdlineDefine *)0x0 && iStack_8 == 0) {
      return;
    }
    iVar3 = strcmp(name,(char *)CONCAT22(iStack_8,&local_a->text));
    if (iVar3 == 0) break;
    local_6 = pCVar2;
    pCVar2 = pCVar2->next;
  }
  if ((CmdlineDefine *)local_6 == (CmdlineDefine *)0x0 && local_6._2_2_ == 0) {
    cmdline_defines = pCVar2->next;
    return;
  }
  uVar1 = *(undefined2 *)&pCVar2->next;
  *(undefined2 *)((int)&((CmdlineDefine *)local_6)->next + 2) =
       *(undefined2 *)((int)&local_a->next + 2);
  *(undefined2 *)&local_6->next = uVar1;
  return;
}


/* ---- reverse_search_paths @ 1f7a:0caf  [] ---- */
/* Reverses the include (4FDC) and library (4FE0) directory lists into command-line order. */

/* Reverses the include (4FDC) and library (4FE0) directory lists into command-line order. */

void __cdecl16far reverse_search_paths(void)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined2 uVar4;
  char *local_a;
  
  pcVar2 = include_paths;
  include_paths = (char *)0x0;
  while (uVar4 = (undefined2)((ulong)pcVar2 >> 0x10), local_a = (char *)pcVar2,
        pcVar2 != (char *)0x0) {
    pcVar1 = *(char **)(local_a + 2);
    *(undefined2 *)(local_a + 4) = include_paths._2_2_;
    *(char **)(local_a + 2) = (char *)include_paths;
    include_paths = pcVar2;
    pcVar2 = pcVar1;
  }
  local_a = (char *)library_paths;
  iVar3 = (int)((ulong)library_paths >> 0x10);
  library_paths = (char *)0x0;
  while (local_a != (char *)0x0 || iVar3 != 0) {
    pcVar2 = *(char **)(local_a + 2);
    *(undefined2 *)(local_a + 4) = library_paths._2_2_;
    *(char **)(local_a + 2) = (char *)library_paths;
    library_paths = (char *)CONCAT22(iVar3,local_a);
    iVar3 = (int)((ulong)pcVar2 >> 0x10);
    local_a = (char *)pcVar2;
  }
  return;
}


/* ---- add_include_paths @ 1f7a:0d59  [] ---- */

void __stdcall16far add_include_paths(char *list)

{
  add_search_paths(list,&include_paths);
  return;
}


/* ---- add_search_paths @ 1f7a:0d6e  [] ---- */
/* Splits a ';'-separated directory list and appends each entry to the given list. */

/* Splits a ';'-separated directory list and appends each entry to the given list. */

void add_search_paths(char *list,void *head)

{
  undefined2 uVar1;
  undefined2 uVar2;
  void *pvVar3;
  undefined2 uVar4;
  void *pvVar5;
  char *pcVar6;
  char *local_6;
  
  local_6 = list;
  while (pcVar6 = local_6, *local_6 != '\0') {
    while ((*local_6 != '\0' && (*local_6 != ';'))) {
      local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
    }
    if (*local_6 != '\0') {
      *local_6 = '\0';
      local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
    }
    pvVar5 = xalloc(10);
    pvVar3 = (void *)pvVar5;
    uVar2 = (undefined2)((ulong)pvVar5 >> 0x10);
    pcVar6 = dup_dir_with_slash(pcVar6);
    *(undefined2 *)((int)pvVar3 + 8) = (int)((ulong)pcVar6 >> 0x10);
    *(undefined2 *)((int)pvVar3 + 6) = (char *)pcVar6;
    uVar4 = (undefined2)((ulong)head >> 0x10);
    uVar1 = *(undefined2 *)head;
    *(undefined2 *)((int)pvVar3 + 4) = *(undefined2 *)((int)(void *)head + 2);
    *(undefined2 *)((int)pvVar3 + 2) = uVar1;
    *(undefined2 *)((int)(void *)head + 2) = uVar2;
    *(void **)head = pvVar3;
  }
  return;
}


/* ---- add_library_paths @ 1f7a:0e02  [] ---- */

void __stdcall16far add_library_paths(char *list)

{
  add_search_paths(list,&library_paths);
  return;
}


/* ---- find_library @ 1f7a:0e17  [] ---- */
/* Searches the -L directories for name; result in path buffer 3420:50FE. */

/* Searches the -L directories for name; result in path buffer 3420:50FE. */

char * find_library(char *name,int try_cwd)

{
  int iVar1;
  char *pcVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  char *pcVar4;
  char *local_32;
  int iStack_30;
  undefined1 local_2e [44];
  
  if ((((((char *)name)[1] != ':') && (*name != '\\')) && (*name != '/')) &&
     ((pcVar4 = library_paths, try_cwd == 0 ||
      (iVar1 = findfirst(name,(undefined1 *)CONCAT22(unaff_SS,local_2e),0), pcVar4 = library_paths,
      iVar1 < 0)))) {
    while( true ) {
      local_32 = (char *)pcVar4;
      iStack_30 = (int)((ulong)pcVar4 >> 0x10);
      if (local_32 == (char *)0x0 && iStack_30 == 0) break;
      strcpy(work_buf,(char *)CONCAT22(*(undefined2 *)(local_32 + 8),*(char **)(local_32 + 6)));
      pcVar4 = strcat(work_buf,name);
      uVar3 = (undefined2)((ulong)pcVar4 >> 0x10);
      pcVar2 = (char *)findfirst(work_buf,(undefined1 *)CONCAT22(unaff_SS,local_2e),0);
      if (-1 < (int)pcVar2) {
        return (char *)CONCAT22(uVar3,pcVar2);
      }
      pcVar4 = *(char **)(local_32 + 2);
    }
  }
  pcVar4 = strcpy(work_buf,name);
  return pcVar4;
}


/* ---- search_include_paths @ 1f7a:0ec9  [] ---- */
/* Tries each -I directory + file name (3420:72FE) with the include opener 25ce:00B4. */

/* Tries each -I directory + file name (3420:72FE) with the include opener 25ce:00B4. */

int __cdecl16far search_include_paths(void)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  char *local_6;
  
  pcVar1 = include_paths;
  while( true ) {
    uVar2 = (undefined2)((ulong)pcVar1 >> 0x10);
    local_6 = (char *)pcVar1;
    if (pcVar1 == (char *)0x0) {
      return 0;
    }
    strcpy(work_buf,(char *)CONCAT22(*(undefined2 *)(local_6 + 8),*(char **)(local_6 + 6)));
    strcat(work_buf,ident_buf);
    iVar3 = open_source_file(work_buf);
    if (iVar3 != 0) break;
    pcVar1 = *(char **)(local_6 + 2);
  }
  return 1;
}


/* ---- define_cmdline_macros @ 1f7a:0f2d  [] ---- */
/* Defines every -Dname[=value] from the list at 3420:4FF0. */

/* Defines every -Dname[=value] from the list at 3420:4FF0. */

void __cdecl16far define_cmdline_macros(void)

{
  CmdlineDefine *pCVar1;
  uint uVar2;
  char *pcVar3;
  char *name;
  CmdlineDefine *local_a;
  int iStack_8;
  
  for (pCVar1 = cmdline_defines; local_a = (CmdlineDefine *)pCVar1,
      iStack_8 = (int)((ulong)pCVar1 >> 0x10), local_a != (CmdlineDefine *)0x0 || iStack_8 != 0;
      pCVar1 = pCVar1->next) {
    pcVar3 = &local_a->text;
    name = (char *)CONCAT22(iStack_8,pcVar3);
    uVar2 = strlen((char *)CONCAT22(iStack_8,pcVar3));
    define_macro(name,(char *)CONCAT22(iStack_8,pcVar3 + uVar2 + 1),-1);
  }
  return;
}


/* ---- dup_dir_with_slash @ 1f7a:0f84  [] ---- */

char * __stdcall16far dup_dir_with_slash(char *dir)

{
  uint uVar1;
  char *pcVar2;
  int iVar3;
  char *dest;
  
  uVar1 = strlen(dir);
  pcVar2 = (char *)dir + uVar1;
  if ((((pcVar2 == (char *)dir) || (pcVar2[-1] == '/')) || (pcVar2[-1] == '\\')) ||
     (pcVar2[-1] == ':')) {
    iVar3 = 0;
  }
  else {
    iVar3 = 1;
  }
  uVar1 = strlen(dir);
  dest = xalloc(uVar1 + iVar3 + 1);
  strcpy(dest,dir);
  if (iVar3 != 0) {
    strcat(dest,(char *)0x34202dd5);
  }
  return dest;
}

