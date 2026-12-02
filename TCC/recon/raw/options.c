/* options.c - module in code segment 1edd of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- parse_options @ 1edd:0000  [] ---- */
/* MODULE opt (1edd)
Option parsing: TURBOC.CFG then command line (E34 Incorrect %s option) */

/* MODULE opt (1edd)
   Option parsing: TURBOC.CFG then command line (E34 Incorrect %s option) */

void __stdcall16far parse_options(int argc,char **argv)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 unaff_SS;
  long lVar6;
  undefined4 local_12a;
  int local_126;
  undefined4 local_124;
  char local_120;
  undefined1 local_11f [129];
  char local_9e [4];
  char local_9a [68];
  char local_56 [82];
  uint local_4;
  
  uVar4 = (undefined2)((ulong)argv >> 0x10);
  iVar3 = argc;
  for (local_124 = (char **)CONCAT22(uVar4,(char **)argv + 1);
      (iVar3 = iVar3 + -1, 0 < iVar3 && (**local_124 == '-'));
      local_124 = (char **)CONCAT22(uVar5,(char **)local_124 + 1)) {
    uVar5 = (undefined2)((ulong)local_124 >> 0x10);
    apply_option((void *)CONCAT22(*(int *)((int)(char **)local_124 + 2),
                                  (void *)(*(int *)local_124 + 1)),s_command_line_3420_2536,-1);
  }
  local_126 = _open(s_turboc_cfg_3420_2543,0);
  if ((local_126 < 0) && (uVar2 = bdos(0x30,0,0), 2 < (uVar2 & 0xff))) {
    local_12a = (char *)((ulong)_envseg << 0x10);
    while (*local_12a != '\0') {
      do {
        pcVar1 = (char *)local_12a;
        local_12a = (char *)CONCAT22(local_12a._2_2_,(char *)local_12a + 1);
      } while (*local_12a != '\0');
      local_12a = (char *)CONCAT22(local_12a._2_2_,pcVar1 + 2);
    }
    fnsplit((char *)CONCAT22(local_12a._2_2_,(char *)local_12a + 3),
            (char *)CONCAT22(unaff_SS,local_9e),(char *)CONCAT22(unaff_SS,local_9a),(char *)0x0,
            (char *)0x0);
    fnmerge((char *)CONCAT22(unaff_SS,local_56),(char *)CONCAT22(unaff_SS,local_9e),
            (char *)CONCAT22(unaff_SS,local_9a),s_turboc_cfg_3420_2543,(char *)0x0);
    local_126 = _open((char *)CONCAT22(unaff_SS,local_56),0);
  }
  if (-1 < local_126) {
    lVar6 = lseek(local_126,0,2);
    local_4 = (uint)lVar6;
    lseek(local_126,0,0);
    config_text = arena_alloc(local_4 + 1);
    _read(local_126,config_text,local_4);
    _close(local_126);
    ((char *)config_text)[local_4] = '\x1a';
    while (iVar3 = next_config_token((char *)CONCAT22(unaff_SS,&local_120)), iVar3 != -1) {
      if (local_120 != '-') {
        max_errors = 0;
        error(0x22,(char *)s_configuration_file_3420_254e,0x3420,&local_120);
                    /* WARNING: Subroutine does not return */
        exit(0x208b);
      }
      apply_option((undefined1 *)CONCAT22(unaff_SS,local_11f),s_configuration_file_3420_254e,1);
    }
  }
  for (argv = (char **)CONCAT22(uVar4,(char **)argv + 1);
      (argc = argc + -1, 0 < argc && (**argv == '-'));
      argv = (char **)CONCAT22(uVar4,(char **)argv + 1)) {
    uVar4 = (undefined2)((ulong)argv >> 0x10);
    apply_option((void *)CONCAT22(*(undefined2 *)((int)(char **)argv + 2),(void *)(*(int *)argv + 1)
                                 ),s_command_line_3420_2536,0);
  }
  opt_compile_only = opt_compile_only | opt_asm_output;
  opt_asm_output = opt_asm_output | opt_via_asm;
  return;
}


/* ---- next_config_token @ 1edd:020a  [inferred] ---- */
/* Next option word from a configuration/environment string (3420:4FC4). */

/* Next option word from a configuration/environment string (3420:4FC4). */

int next_config_token(void *a1)

{
  char cVar1;
  int local_4;
  
  while( true ) {
    do {
      do {
        local_4 = (int)*config_text;
        config_text = (char *)CONCAT22(config_text._2_2_,(char *)config_text + 1);
      } while ((((undefined *)&_ctype_plus1)[local_4] & 1) != 0);
    } while (local_4 == 0xd);
    if ((local_4 == 0) || (local_4 == 0x1a)) {
      return -1;
    }
    if (local_4 != 0x3b) break;
    cVar1 = ';';
    while ((cVar1 != '\0' && (cVar1 != '\n'))) {
      cVar1 = *config_text;
      config_text = (char *)CONCAT22(config_text._2_2_,(char *)config_text + 1);
    }
  }
  do {
    *(undefined1 *)a1 = (undefined1)local_4;
    a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
    local_4 = (int)*config_text;
    config_text = (char *)CONCAT22(config_text._2_2_,(char *)config_text + 1);
    if ((((((undefined *)&_ctype_plus1)[local_4] & 1) != 0) || (local_4 == 0)) || (local_4 == 0xd))
    break;
  } while (local_4 != 0x1a);
  *(undefined1 *)a1 = 0;
  return 1;
}


/* ---- option_name_cmp @ 1edd:02a2  [verified] ---- */
/* bsearch comparator for the option table. */

/* bsearch comparator for the option table. */

int __stdcall16far option_name_cmp(void *a1,void *a2)

{
  int iVar1;
  
  if (*(char *)a1 < *(char *)a2) {
    iVar1 = -1;
  }
  else if (*(char *)a2 < *(char *)a1) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* ---- apply_option @ 1edd:02d1  [verified] ---- */
/* Looks one command-line option up in the option table (bsearch) and applies it; E34 Incorrect %s option. */

/* Looks one command-line option up in the option table (bsearch) and applies it; E34 Incorrect %s
   option. */

void apply_option(void *a1,void *a2,int a3)

{
  char cVar1;
  undefined2 uVar2;
  void *pvVar3;
  void *pvVar4;
  
  if ((*(char *)a1 == 'I') || (*(char *)a1 == 'L')) {
    if (a3 == 0) {
      return;
    }
  }
  else if (a3 == -1) {
    return;
  }
  pvVar4 = bsearch(a1,option_table,0x25,6,option_name_cmp);
  pvVar3 = (void *)pvVar4;
  uVar2 = (undefined2)((ulong)pvVar4 >> 0x10);
  if (pvVar4 == (void *)0x0) {
    max_errors = 0;
    error(0x22,(void *)a2,a2._2_2_,(int)(void *)a1 + -1);
                    /* WARNING: Subroutine does not return */
    exit(0x208b);
  }
  if (*(int *)((int)pvVar3 + 2) == 0) {
    if (*(char *)((int)(void *)a1 + 1) == '-') {
      *(undefined1 *)*(undefined2 *)((int)pvVar3 + 4) = 0;
    }
    else {
      *(undefined1 *)*(undefined2 *)((int)pvVar3 + 4) = 1;
    }
    if (*(char *)((int)pvVar3 + 1) != '\0') {
      cVar1 = *(char *)a1;
      if (cVar1 == 'M') {
        if (*(char *)((int)(void *)a1 + 1) == '-') {
          link_opts[0xc] = 0;
          link_opts[0x17] = 1;
        }
        else {
          link_opts[0xc] = 1;
          link_opts[0x17] = 0;
        }
      }
      else if (cVar1 == 'v') {
        if (*(char *)((int)(void *)a1 + 1) == '-') {
          link_opts[0x15] = 0;
        }
        else {
          link_opts[0x15] = 1;
        }
      }
      else if (cVar1 == 'y') {
        if (*(char *)((int)(void *)a1 + 1) == '-') {
          link_opts[0xb] = 0;
        }
        else {
          link_opts[0xb] = 1;
        }
      }
    }
  }
  else if (*(int *)((int)pvVar3 + 2) == 1) {
    process_option(a1,a2);
  }
  return;
}


/* ---- process_option @ 1edd:040e  [inferred] ---- */
/* Options that take a value (kind 1 in option_table): -A, -D, -E, -I, -L, -U, -e, -f, -g, -i, -j, -l, -m, -n, -o, -r, -w, -z. 'where' names the source (command line / configuration file) for error E34. */

/* Options that take a value (kind 1 in option_table): -A, -D, -E, -I, -L, -U, -e, -f, -g, -i, -j,
   -l, -m, -n, -o, -r, -w, -z. 'where' names the source (command line / configuration file) for
   error E34. */

void process_option(char *opt,char *where)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  ulong uVar13;
  int iVar14;
  uint uVar15;
  char *pcVar16;
  char *pcVar17;
  undefined2 uVar18;
  undefined2 uVar19;
  char *pcVar20;
  long lVar21;
  char *pcVar22;
  char *pcStack_1a;
  undefined2 uStack_18;
  undefined4 uStack_16;
  int local_a;
  int iStack_8;
  undefined4 uStack_6;
  
  pcVar22 = opt;
  uVar18 = (undefined2)((ulong)opt >> 0x10);
  pcVar16 = (char *)opt;
  pcVar17 = pcVar16 + 1;
  opt = (char *)CONCAT22(uVar18,pcVar17);
  iVar14 = (int)*pcVar22;
  if (iVar14 == 0x69) {
                    /* process_option case: -iN: significant identifier length (1..32, default 32).
                        */
    lVar21 = atol((char *)CONCAT22(uVar18,pcVar17));
    local_a = (int)lVar21;
    if ((local_a == 0) || (0x20 < local_a)) {
      local_a = 0x20;
    }
    opt_ident_length = (byte)local_a;
    pcVar22 = opt_output_dir;
    pcVar2 = opt_object_name;
    pcVar3 = opt_exe_name;
    pcVar4 = opt_assembler_name;
    pcVar5 = opt_zD_bss_seg;
    pcVar6 = opt_zC_code_seg;
    pcVar7 = opt_zG_bss_group;
    pcVar8 = opt_zA_code_class;
    pcVar9 = opt_zB_bss_class;
    pcVar10 = opt_zP_code_group;
    pcVar11 = opt_zR_data_seg;
    pcVar12 = opt_zS_data_group;
    pcVar20 = opt_zT_data_class;
    goto opt_exit;
  }
  pcVar22 = opt_output_dir;
  pcVar2 = opt_object_name;
  pcVar3 = opt_exe_name;
  pcVar4 = opt_assembler_name;
  pcVar5 = opt_zD_bss_seg;
  pcVar6 = opt_zC_code_seg;
  pcVar7 = opt_zG_bss_group;
  pcVar8 = opt_zA_code_class;
  pcVar9 = opt_zB_bss_class;
  pcVar10 = opt_zP_code_group;
  pcVar11 = opt_zR_data_seg;
  pcVar12 = opt_zS_data_group;
  pcVar20 = opt_zT_data_class;
  if (iVar14 < 0x6a) {
    if (iVar14 == 0x4c) {
                    /* process_option case: -L: library directories. */
      add_library_paths((char *)CONCAT22(uVar18,pcVar17));
      pcVar22 = opt_output_dir;
      pcVar2 = opt_object_name;
      pcVar3 = opt_exe_name;
      pcVar4 = opt_assembler_name;
      pcVar5 = opt_zD_bss_seg;
      pcVar6 = opt_zC_code_seg;
      pcVar7 = opt_zG_bss_group;
      pcVar8 = opt_zA_code_class;
      pcVar9 = opt_zB_bss_class;
      pcVar10 = opt_zP_code_group;
      pcVar11 = opt_zR_data_seg;
      pcVar12 = opt_zS_data_group;
      pcVar20 = opt_zT_data_class;
      goto opt_exit;
    }
    if (0x4c < iVar14) {
      if (iVar14 == 0x66) {
                    /* process_option case: -f87 / -f- / -f: floating-point mode (3420:23FF). */
        if (*opt == '8') {
          opt_float = 2;
        }
        else if (*opt == '-') {
          opt_float = 0;
        }
        else {
          opt_float = 1;
        }
      }
      else if (iVar14 < 0x67) {
        if (iVar14 == 0x55) {
                    /* process_option case: -U: removes a command-line define. */
          remove_cmdline_define((char *)CONCAT22(uVar18,pcVar17));
          pcVar22 = opt_output_dir;
          pcVar2 = opt_object_name;
          pcVar3 = opt_exe_name;
          pcVar4 = opt_assembler_name;
          pcVar5 = opt_zD_bss_seg;
          pcVar6 = opt_zC_code_seg;
          pcVar7 = opt_zG_bss_group;
          pcVar8 = opt_zA_code_class;
          pcVar9 = opt_zB_bss_class;
          pcVar10 = opt_zP_code_group;
          pcVar11 = opt_zR_data_seg;
          pcVar12 = opt_zS_data_group;
          pcVar20 = opt_zT_data_class;
        }
        else if (iVar14 == 0x65) {
                    /* process_option case: Saves a file-name argument (3420:2452). */
          uVar15 = strlen((char *)CONCAT22(uVar18,pcVar17));
          pcVar22 = xalloc(uVar15 + 1);
          opt_exe_name = pcVar22;
          strcpy(pcVar22,(char *)CONCAT22(uVar18,pcVar17));
          pcVar22 = opt_output_dir;
          pcVar2 = opt_object_name;
          pcVar3 = opt_exe_name;
          pcVar4 = opt_assembler_name;
          pcVar5 = opt_zD_bss_seg;
          pcVar6 = opt_zC_code_seg;
          pcVar7 = opt_zG_bss_group;
          pcVar8 = opt_zA_code_class;
          pcVar9 = opt_zB_bss_class;
          pcVar10 = opt_zP_code_group;
          pcVar11 = opt_zR_data_seg;
          pcVar12 = opt_zS_data_group;
          pcVar20 = opt_zT_data_class;
        }
      }
      else if (iVar14 == 0x67) {
                    /* process_option case: -gN: stop after N warnings. */
        lVar21 = atol((char *)CONCAT22(uVar18,pcVar17));
        max_warnings = (byte)lVar21;
        pcVar22 = opt_output_dir;
        pcVar2 = opt_object_name;
        pcVar3 = opt_exe_name;
        pcVar4 = opt_assembler_name;
        pcVar5 = opt_zD_bss_seg;
        pcVar6 = opt_zC_code_seg;
        pcVar7 = opt_zG_bss_group;
        pcVar8 = opt_zA_code_class;
        pcVar9 = opt_zB_bss_class;
        pcVar10 = opt_zP_code_group;
        pcVar11 = opt_zR_data_seg;
        pcVar12 = opt_zS_data_group;
        pcVar20 = opt_zT_data_class;
      }
      goto opt_exit;
    }
    if (8 < iVar14 - 0x41U) goto opt_exit;
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((iVar14 - 0x41U) * 2 + 0x44c)) {
    case 0x1f28c:
      if (*opt == '\0') {
        opt_keywords = 1;
        break;
      }
      if (*opt == 'K') {
        opt_keywords = 3;
LAB_1edd_04eb:
        opt = (char *)CONCAT22(uVar18,pcVar16 + 2);
LAB_1edd_0501:
        if (*opt != '-') break;
      }
      else {
        if (*opt == 'U') {
          opt_keywords = 2;
          goto LAB_1edd_04eb;
        }
        if (*opt != 'T') goto LAB_1edd_0501;
      }
      opt_keywords = 0;
      break;
    case 0x1f52c:
      uVar18 = 0x1000;
      while (pcVar22 = opt_output_dir, pcVar2 = opt_object_name, pcVar3 = opt_exe_name,
            pcVar4 = opt_assembler_name, pcVar5 = opt_zD_bss_seg, pcVar6 = opt_zC_code_seg,
            pcVar7 = opt_zG_bss_group, pcVar8 = opt_zA_code_class, pcVar9 = opt_zB_bss_class,
            pcVar10 = opt_zP_code_group, pcVar11 = opt_zR_data_seg, pcVar12 = opt_zS_data_group,
            pcVar20 = opt_zT_data_class, *opt != '\0') {
        uVar13 = (ulong)opt >> 0x10;
        pcVar17 = (char *)opt;
        uStack_16 = opt;
        while( true ) {
          if ((*uStack_16 == '\0') || (*uStack_16 == ';')) break;
          if ((*uStack_16 == '\\') && (((char *)uStack_16)[1] != '\0')) {
            uStack_16 = (char *)CONCAT22(uStack_16._2_2_,(char *)uStack_16 + 2);
          }
          uStack_16 = (char *)CONCAT22(uStack_16._2_2_,(char *)uStack_16 + 1);
        }
        if (*uStack_16 != '\0') {
          *uStack_16 = '\0';
          uStack_16 = (char *)CONCAT22(uStack_16._2_2_,(char *)uStack_16 + 1);
        }
        uStack_18 = 0x3420;
        pcStack_1a = (char *)&DAT_3420_2535;
        while (*opt != '\0') {
          uVar19 = (undefined2)((ulong)opt >> 0x10);
          if (*opt == '=') {
            *opt = '\0';
            pcStack_1a = (char *)opt + 1;
            uStack_18 = uVar19;
            break;
          }
          opt = (char *)CONCAT22(uVar19,(char *)opt + 1);
        }
        add_cmdline_define(uVar18,pcStack_1a,uStack_18,pcVar17,(int)uVar13);
        uVar18 = 0x1f7a;
        opt = uStack_16;
      }
      break;
    case 0x1f5ea:
      add_include_paths((char *)CONCAT22(uVar18,pcVar17));
      opt_include_dir._2_2_ = 0x3420;
      opt_include_dir._0_2_ = (char *)s_turboc_cfg_3420_2543 + 9;
      pcVar22 = opt_output_dir;
      pcVar2 = opt_object_name;
      pcVar3 = opt_exe_name;
      pcVar4 = opt_assembler_name;
      pcVar5 = opt_zD_bss_seg;
      pcVar6 = opt_zC_code_seg;
      pcVar7 = opt_zG_bss_group;
      pcVar8 = opt_zA_code_class;
      pcVar9 = opt_zB_bss_class;
      pcVar10 = opt_zP_code_group;
      pcVar11 = opt_zR_data_seg;
      pcVar12 = opt_zS_data_group;
      pcVar20 = opt_zT_data_class;
      break;
    case 0x1f6c3:
      uVar15 = strlen((char *)CONCAT22(uVar18,pcVar17));
      pcVar22 = xalloc(uVar15 + 1);
      opt_assembler_name = pcVar22;
      strcpy(pcVar22,(char *)CONCAT22(uVar18,pcVar17));
      pcVar22 = opt_output_dir;
      pcVar2 = opt_object_name;
      pcVar3 = opt_exe_name;
      pcVar4 = opt_assembler_name;
      pcVar5 = opt_zD_bss_seg;
      pcVar6 = opt_zC_code_seg;
      pcVar7 = opt_zG_bss_group;
      pcVar8 = opt_zA_code_class;
      pcVar9 = opt_zB_bss_class;
      pcVar10 = opt_zP_code_group;
      pcVar11 = opt_zR_data_seg;
      pcVar12 = opt_zS_data_group;
      pcVar20 = opt_zT_data_class;
    }
    goto opt_exit;
  }
  if (0x10 < iVar14 - 0x6aU) goto opt_exit;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((iVar14 - 0x6aU) * 2 + 0x49a)) {
  case 0x1f2df:
    if (*opt == '-') {
      iStack_8._0_1_ = 0;
      opt = (char *)CONCAT22(uVar18,pcVar16 + 2);
    }
    else {
      if (*opt == '+') {
        opt = (char *)CONCAT22(uVar18,pcVar16 + 2);
      }
      iStack_8._0_1_ = 1;
    }
    if (*opt == '\0') {
      for (uStack_6 = warning_table; uStack_6->code[0] != '\0';
          uStack_6 = (WarningEntry *)CONCAT22(uVar18,(WarningEntry *)uStack_6 + 1)) {
        uVar18 = (undefined2)((ulong)uStack_6 >> 0x10);
        opt_output_dir = pcVar22;
        opt_object_name = pcVar2;
        opt_exe_name = pcVar3;
        opt_assembler_name = pcVar4;
        opt_zD_bss_seg = pcVar5;
        opt_zC_code_seg = pcVar6;
        opt_zG_bss_group = pcVar7;
        opt_zA_code_class = pcVar8;
        opt_zB_bss_class = pcVar9;
        opt_zP_code_group = pcVar10;
        opt_zR_data_seg = pcVar11;
        opt_zS_data_group = pcVar12;
        opt_zT_data_class = pcVar20;
        ((WarningEntry *)uStack_6)->default_on = (byte)iStack_8;
        pcVar22 = opt_output_dir;
        pcVar2 = opt_object_name;
        pcVar3 = opt_exe_name;
        pcVar4 = opt_assembler_name;
        pcVar5 = opt_zD_bss_seg;
        pcVar6 = opt_zC_code_seg;
        pcVar7 = opt_zG_bss_group;
        pcVar8 = opt_zA_code_class;
        pcVar9 = opt_zB_bss_class;
        pcVar10 = opt_zP_code_group;
        pcVar11 = opt_zR_data_seg;
        pcVar12 = opt_zS_data_group;
        pcVar20 = opt_zT_data_class;
      }
    }
    else {
      uStack_6 = warning_table;
      while (uStack_6->code[0] != '\0') {
        if (*opt == uStack_6->code[0]) {
          uVar18 = (undefined2)((ulong)opt >> 0x10);
          if ((((char *)opt)[1] == ((WarningEntry *)uStack_6)->code[1]) &&
             (((char *)opt)[2] == ((WarningEntry *)uStack_6)->code[2])) {
            opt_output_dir = pcVar22;
            opt_object_name = pcVar2;
            opt_exe_name = pcVar3;
            opt_assembler_name = pcVar4;
            opt_zD_bss_seg = pcVar5;
            opt_zC_code_seg = pcVar6;
            opt_zG_bss_group = pcVar7;
            opt_zA_code_class = pcVar8;
            opt_zB_bss_class = pcVar9;
            opt_zP_code_group = pcVar10;
            opt_zR_data_seg = pcVar11;
            opt_zS_data_group = pcVar12;
            opt_zT_data_class = pcVar20;
            ((WarningEntry *)uStack_6)->default_on = (byte)iStack_8;
            pcVar22 = opt_output_dir;
            pcVar2 = opt_object_name;
            pcVar3 = opt_exe_name;
            pcVar4 = opt_assembler_name;
            pcVar5 = opt_zD_bss_seg;
            pcVar6 = opt_zC_code_seg;
            pcVar7 = opt_zG_bss_group;
            pcVar8 = opt_zA_code_class;
            pcVar9 = opt_zB_bss_class;
            pcVar10 = opt_zP_code_group;
            pcVar11 = opt_zR_data_seg;
            pcVar12 = opt_zS_data_group;
            pcVar20 = opt_zT_data_class;
          }
        }
        uStack_6 = (WarningEntry *)CONCAT22(uStack_6._2_2_,(WarningEntry *)uStack_6 + 1);
      }
    }
    break;
  case 0x1f37f:
    uVar15 = strlen((char *)CONCAT22(uVar18,pcVar17));
    pcVar22 = xalloc(uVar15 + 1);
    opt_output_dir = pcVar22;
    strcpy(pcVar22,(char *)CONCAT22(uVar18,pcVar17));
    pcVar22 = opt_output_dir;
    pcVar2 = opt_object_name;
    pcVar3 = opt_exe_name;
    pcVar4 = opt_assembler_name;
    pcVar5 = opt_zD_bss_seg;
    pcVar6 = opt_zC_code_seg;
    pcVar7 = opt_zG_bss_group;
    pcVar8 = opt_zA_code_class;
    pcVar9 = opt_zB_bss_class;
    pcVar10 = opt_zP_code_group;
    pcVar11 = opt_zR_data_seg;
    pcVar12 = opt_zS_data_group;
    pcVar20 = opt_zT_data_class;
    break;
  case 0x1f3a8:
    uVar15 = strlen((char *)CONCAT22(uVar18,pcVar17));
    pcVar22 = xalloc(uVar15 + 1);
    opt_object_name = pcVar22;
    strcpy(pcVar22,(char *)CONCAT22(uVar18,pcVar17));
    pcVar22 = opt_output_dir;
    pcVar2 = opt_object_name;
    pcVar3 = opt_exe_name;
    pcVar4 = opt_assembler_name;
    pcVar5 = opt_zD_bss_seg;
    pcVar6 = opt_zC_code_seg;
    pcVar7 = opt_zG_bss_group;
    pcVar8 = opt_zA_code_class;
    pcVar9 = opt_zB_bss_class;
    pcVar10 = opt_zP_code_group;
    pcVar11 = opt_zR_data_seg;
    pcVar12 = opt_zS_data_group;
    pcVar20 = opt_zT_data_class;
    break;
  case 0x1f3d1:
    if ((int)*opt - 99U < 0x12) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)(((int)*opt - 99U) * 2 + 0x61c)) {
      case 0x1f410:
        opt_model = 3;
        break;
      case 0x1f418:
        opt_model = 5;
        break;
      case 0x1f420:
        opt_model = 4;
        break;
      case 0x1f428:
        opt_model = 2;
        break;
      case 0x1f430:
        opt_model = 1;
        break;
      case 0x1f438:
        opt_model = 0;
        break;
      case 0x1f73c:
        goto opt_bad_option;
      }
      break;
    }
    goto opt_bad_option;
  case 0x1f440:
    uVar15 = strlen((char *)CONCAT22(uVar18,pcVar16 + 2));
    pcVar20 = xalloc(uVar15 + 1);
    strcpy(pcVar20,(char *)CONCAT22(uVar18,pcVar16 + 2));
                    /* process_option case: -z option handler inside process_option:
                       -zA/B/C/D/G/P/R/S/T store a segment, group or class name (jump table
                       1EDD:06B6). */
    if ((int)*opt - 0x41U < 0x14) {
                    /* WARNING: Switch is manually overridden */
      pcVar22 = opt_output_dir;
      pcVar2 = opt_object_name;
      pcVar3 = opt_exe_name;
      pcVar4 = opt_assembler_name;
      pcVar5 = opt_zD_bss_seg;
      pcVar6 = opt_zC_code_seg;
      pcVar7 = opt_zG_bss_group;
      pcVar8 = opt_zA_code_class;
      pcVar9 = opt_zB_bss_class;
      pcVar10 = opt_zP_code_group;
      pcVar11 = opt_zR_data_seg;
      pcVar12 = opt_zS_data_group;
      switch((undefined4)*(undefined2 *)(((int)*opt - 0x41U) * 2 + 0x6b6)) {
      case 0x1f4ae:
        pcVar5 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f4bc:
        pcVar6 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f4ca:
        pcVar7 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f4d8:
        pcVar8 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f4e6:
        pcVar9 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f4f4:
        pcVar10 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f502:
        pcVar11 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f510:
        pcVar12 = pcVar20;
        pcVar20 = opt_zT_data_class;
        break;
      case 0x1f51e:
        break;
      case 0x1f73c:
        goto opt_bad_option;
      }
      break;
    }
opt_bad_option:
                    /* process_option case: error(E34 Incorrect %s option: %s). */
    error(0x22,(char *)where,(int)((ulong)where >> 0x10),pcVar16 + -1,uVar18);
    pcVar22 = opt_output_dir;
    pcVar2 = opt_object_name;
    pcVar3 = opt_exe_name;
    pcVar4 = opt_assembler_name;
    pcVar5 = opt_zD_bss_seg;
    pcVar6 = opt_zC_code_seg;
    pcVar7 = opt_zG_bss_group;
    pcVar8 = opt_zA_code_class;
    pcVar9 = opt_zB_bss_class;
    pcVar10 = opt_zP_code_group;
    pcVar11 = opt_zR_data_seg;
    pcVar12 = opt_zS_data_group;
    pcVar20 = opt_zT_data_class;
    break;
  case 0x1f646:
    lVar21 = atol((char *)CONCAT22(uVar18,pcVar17));
    max_errors = (byte)lVar21;
    pcVar22 = opt_output_dir;
    pcVar2 = opt_object_name;
    pcVar3 = opt_exe_name;
    pcVar4 = opt_assembler_name;
    pcVar5 = opt_zD_bss_seg;
    pcVar6 = opt_zC_code_seg;
    pcVar7 = opt_zG_bss_group;
    pcVar8 = opt_zA_code_class;
    pcVar9 = opt_zB_bss_class;
    pcVar10 = opt_zP_code_group;
    pcVar11 = opt_zR_data_seg;
    pcVar12 = opt_zS_data_group;
    pcVar20 = opt_zT_data_class;
    break;
  case 0x1f6aa:
    if (*opt == '-') {
      opt_register_vars = 0;
    }
    else {
      opt_register_vars = 1;
    }
    break;
  case 0x1f6ec:
    if ((*opt == '-') && (pcVar16[2] == '\0')) {
      setmem(link_opts,0x24,'\0');
      pcVar22 = opt_output_dir;
      pcVar2 = opt_object_name;
      pcVar3 = opt_exe_name;
      pcVar4 = opt_assembler_name;
      pcVar5 = opt_zD_bss_seg;
      pcVar6 = opt_zC_code_seg;
      pcVar7 = opt_zG_bss_group;
      pcVar8 = opt_zA_code_class;
      pcVar9 = opt_zB_bss_class;
      pcVar10 = opt_zP_code_group;
      pcVar11 = opt_zR_data_seg;
      pcVar12 = opt_zS_data_group;
      pcVar20 = opt_zT_data_class;
    }
    else {
      for (; pcVar22 = opt_output_dir, pcVar2 = opt_object_name, pcVar3 = opt_exe_name,
          pcVar4 = opt_assembler_name, pcVar5 = opt_zD_bss_seg, pcVar6 = opt_zC_code_seg,
          pcVar7 = opt_zG_bss_group, pcVar8 = opt_zA_code_class, pcVar9 = opt_zB_bss_class,
          pcVar10 = opt_zP_code_group, pcVar11 = opt_zR_data_seg, pcVar12 = opt_zS_data_group,
          pcVar20 = opt_zT_data_class, *opt != '\0';
          opt = (char *)CONCAT22((int)((ulong)opt >> 0x10),(char *)opt + 1)) {
        cVar1 = *opt;
        if (cVar1 == '-') {
          opt = (char *)CONCAT22(opt._2_2_,(char *)opt + 1);
        }
        if ((((undefined *)&_ctype_plus1)[*opt] & 0xe) == 0) goto opt_bad_option;
        if ((((undefined *)&_ctype_plus1)[*opt] & 0xc) == 0) {
          iStack_8 = *opt + -0x16;
        }
        else {
          iStack_8 = tolower((int)*opt);
          iStack_8 = iStack_8 + -0x61;
        }
        ((byte *)link_opts)[iStack_8] = cVar1 != '-';
      }
    }
  }
opt_exit:
                    /* process_option common exit (MOV SP,BP / POP BP / RET 8) */
  opt_zT_data_class._2_2_ = (undefined2)((ulong)pcVar20 >> 0x10);
  opt_zT_data_class._0_2_ = (char *)pcVar20;
  opt_zS_data_group._2_2_ = (undefined2)((ulong)pcVar12 >> 0x10);
  opt_zS_data_group._0_2_ = (char *)pcVar12;
  opt_zR_data_seg._2_2_ = (undefined2)((ulong)pcVar11 >> 0x10);
  opt_zR_data_seg._0_2_ = (char *)pcVar11;
  opt_zP_code_group._2_2_ = (undefined2)((ulong)pcVar10 >> 0x10);
  opt_zP_code_group._0_2_ = (char *)pcVar10;
  opt_zB_bss_class._2_2_ = (undefined2)((ulong)pcVar9 >> 0x10);
  opt_zB_bss_class._0_2_ = (char *)pcVar9;
  opt_zA_code_class._2_2_ = (undefined2)((ulong)pcVar8 >> 0x10);
  opt_zA_code_class._0_2_ = (char *)pcVar8;
  opt_zG_bss_group._2_2_ = (undefined2)((ulong)pcVar7 >> 0x10);
  opt_zG_bss_group._0_2_ = (char *)pcVar7;
  opt_zC_code_seg._2_2_ = (undefined2)((ulong)pcVar6 >> 0x10);
  opt_zC_code_seg._0_2_ = (char *)pcVar6;
  opt_zD_bss_seg._2_2_ = (undefined2)((ulong)pcVar5 >> 0x10);
  opt_zD_bss_seg._0_2_ = (char *)pcVar5;
  opt_assembler_name._2_2_ = (undefined2)((ulong)pcVar4 >> 0x10);
  opt_assembler_name._0_2_ = (char *)pcVar4;
  opt_exe_name._2_2_ = (undefined2)((ulong)pcVar3 >> 0x10);
  opt_exe_name._0_2_ = (char *)pcVar3;
  opt_object_name._2_2_ = (undefined2)((ulong)pcVar2 >> 0x10);
  opt_object_name._0_2_ = (char *)pcVar2;
  opt_output_dir._2_2_ = (undefined2)((ulong)pcVar22 >> 0x10);
  opt_output_dir._0_2_ = (char *)pcVar22;
  return;
}

