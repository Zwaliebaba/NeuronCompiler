/* predef.c - module in code segment 1e2b of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- init_predefined_symbols @ 1e2b:000b  [] ---- */
/* Per-file setup of built-in names: segment/group names (_TEXT, _DATA, DGROUP...), memory-model macros (__SMALL__...), __TURBOC__, __MSDOS__, __PASCAL__/__CDECL__. */

/* Per-file setup of built-in names: segment/group names (_TEXT, _DATA, DGROUP...), memory-model
   macros (__SMALL__...), __TURBOC__, __MSDOS__, __PASCAL__/__CDECL__. */

void __stdcall16far init_predefined_symbols(void *a1,int a2,int a3)

{
  char *pcVar1;
  char *pcVar2;
  Symbol *pSVar3;
  Type *pTVar4;
  char *pcVar5;
  byte bVar6;
  char *pcVar7;
  int iVar8;
  int flags;
  uint uVar9;
  uint uVar10;
  Intrinsic *pIVar11;
  PseudoReg *pPVar12;
  undefined2 uVar13;
  Ident *pIVar14;
  Type *pTVar15;
  char *local_e;
  undefined2 local_c;
  undefined4 local_6;
  
  type_short = basic_type(3,0);
  code_seg_name._2_2_ = 0x3420;
  code_seg_name._0_2_ = (char *)0x2388;
  code_seg_name = (char *)0x34202388;
  code_class._2_2_ = 0x3420;
  code_class._0_2_ = (char *)0x238e;
  code_group_name._2_2_ = 0;
  code_group_name._0_2_ = (char *)0x0;
  data_seg_name._2_2_ = 0x3420;
  data_seg_name._0_2_ = (char *)s__data_3420_2393;
  pcVar2 = s__data_3420_2393;
  data_group_name._2_2_ = 0x3420;
  data_group_name._0_2_ = (char *)0x2399;
  data_class._2_2_ = 0x3420;
  data_class._0_2_ = (char *)s__data_3420_2393 + 1;
  bss_group_name._2_2_ = 0x3420;
  bss_group_name._0_2_ = (char *)0x2399;
  bss_seg_name._2_2_ = 0x3420;
  bss_seg_name._0_2_ = (char *)0x23a0;
  bss_class = &DAT_3420_23a1;
  separate_bss = 1;
  pcVar1 = s__data_3420_2393;
  if ((opt_model == 2) || (pcVar1 = pcVar2, opt_model == 4)) {
LAB_1e2b_00ff:
    data_seg_name = pcVar1;
    uVar9 = strlen(a1);
    code_seg_name = xalloc(uVar9 + 6);
    strcpy(code_seg_name,a1);
    strcat(code_seg_name,(char *)0x34202388);
    pcVar2 = data_seg_name;
  }
  else if (opt_model == 5) {
    uVar9 = strlen(a1);
    data_seg_name = xalloc(uVar9 + 6);
    strcpy(data_seg_name,a1);
    strcat(data_seg_name,s__data_3420_2393);
    separate_bss = 0;
    bss_group_name._2_2_ = 0;
    bss_group_name._0_2_ = (char *)0x0;
    bss_class = s___TINY___3420_22f4 + 8;
    data_group_name._2_2_ = 0;
    data_group_name._0_2_ = (char *)0x0;
    pcVar1 = data_seg_name;
    goto LAB_1e2b_00ff;
  }
                    /* WARNING: Load size is inaccurate */
  data_seg_name = pcVar2;
  define_macro((char *)CONCAT22(*(undefined2 *)
                                 ((int)&model_table[0].macro + 2 + (char)opt_model * 6),
                                ((ModelEntry *)model_table + (char)opt_model)->macro),
               (char *)0x342023a5,-1);
  model_far_data = *(byte *)((int)&model_table[0].far_data + (char)opt_model * 6);
  model_far_code = *(byte *)((int)&model_table[0].far_code + (char)opt_model * 6);
  type_int_func = make_function_type((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0,0,0);
  define_macro(s___TURBOC___3420_23a8,(char *)0x342023b3,-1);
  define_macro(s___MSDOS___3420_23bb,(char *)0x342023a5,-1);
  if (opt_pascal == 0) {
    pcVar7 = (char *)s___CDECL___3420_23d0;
  }
  else {
    pcVar7 = (char *)s___PASCAL___3420_23c5;
  }
  define_macro((char *)CONCAT22(0x3420,pcVar7),(char *)0x342023a5,-1);
  if (*opt_zC_code_seg != '*') {
    code_seg_name = opt_zC_code_seg;
  }
  if (*opt_zP_code_group != '*') {
    if (*opt_zP_code_group == '\0') {
      code_group_name._2_2_ = 0;
      code_group_name._0_2_ = (char *)0x0;
    }
    else {
      code_group_name._2_2_ = (undefined2)((ulong)opt_zP_code_group >> 0x10);
      code_group_name._0_2_ = (char *)opt_zP_code_group;
    }
  }
  if (*opt_zA_code_class != '*') {
    code_class._0_2_ = (char *)opt_zA_code_class;
    code_class._2_2_ = (int)((ulong)opt_zA_code_class >> 0x10);
  }
  if (*opt_zD_bss_seg != '*') {
    bss_seg_name._0_2_ = (char *)opt_zD_bss_seg;
    bss_seg_name._2_2_ = (int)((ulong)opt_zD_bss_seg >> 0x10);
  }
  if (*opt_zG_bss_group != '*') {
    if (*opt_zG_bss_group == '\0') {
      bss_group_name._2_2_ = 0;
      bss_group_name._0_2_ = (char *)0x0;
    }
    else {
      bss_group_name._2_2_ = (int)((ulong)opt_zG_bss_group >> 0x10);
      bss_group_name._0_2_ = (char *)opt_zG_bss_group;
    }
  }
  if (*opt_zB_bss_class != '*') {
    bss_class = opt_zB_bss_class;
  }
  if (*opt_zR_data_seg != '*') {
    data_seg_name = opt_zR_data_seg;
  }
  if (*opt_zS_data_group != '*') {
    if (*opt_zS_data_group == '\0') {
      data_group_name._2_2_ = 0;
      data_group_name._0_2_ = (char *)0x0;
    }
    else {
      data_group_name._2_2_ = (int)((ulong)opt_zS_data_group >> 0x10);
      data_group_name._0_2_ = (char *)opt_zS_data_group;
    }
  }
  if (*opt_zT_data_class != '*') {
    data_class._0_2_ = (char *)opt_zT_data_class;
    data_class._2_2_ = (int)((ulong)opt_zT_data_class >> 0x10);
  }
  if (*bss_class != '\0') {
    separate_bss = 1;
  }
  if (((char *)data_group_name != (char *)0x0 || data_group_name._2_2_ != 0) &&
     ((char *)bss_group_name != (char *)0x0 || bss_group_name._2_2_ != 0)) {
    iVar8 = stricmp((char *)CONCAT22(data_group_name._2_2_,(char *)data_group_name),
                    (char *)CONCAT22(bss_group_name._2_2_,(char *)bss_group_name));
    if (iVar8 == 0) {
      ds_not_dgroup = 0;
      goto LAB_1e2b_0323;
    }
  }
  ds_not_dgroup = 1;
LAB_1e2b_0323:
  if (opt_stack_check != 0) {
    if (model_far_data == 0) {
      pcVar7 = (char *)0x23e2;
    }
    else {
      pcVar7 = (char *)0x23da;
    }
    pIVar14 = intern_name((char *)CONCAT22(0x3420,pcVar7),0);
    uVar13 = (undefined2)((ulong)pIVar14 >> 0x10);
    pcVar7 = &((Ident *)pIVar14)->name;
    iVar8 = 2;
    pTVar15 = basic_type(6,0);
    if (ds_not_dgroup == 0) {
      flags = 0;
    }
    else {
      flags = 0x100;
    }
    stklen_sym = check_redeclaration((char *)CONCAT22(uVar13,pcVar7),iVar8,pTVar15,flags);
  }
  uVar9 = strlen((char *)CONCAT22(opt_output_dir._2_2_,(char *)opt_output_dir));
  uVar10 = strlen(a1);
  out_file_name = xalloc(uVar9 + uVar10 + 6);
  strcpy(out_file_name,(char *)CONCAT22(opt_output_dir._2_2_,(char *)opt_output_dir));
  path_add_backslash(out_file_name);
  strcat(out_file_name,a1);
  strupr(code_seg_name);
  strupr((char *)CONCAT22(code_class._2_2_,(char *)code_class));
  strupr((char *)CONCAT22(code_group_name._2_2_,(char *)code_group_name));
  strupr(data_seg_name);
  strupr((char *)CONCAT22(data_class._2_2_,(char *)data_class));
  strupr((char *)CONCAT22(data_group_name._2_2_,(char *)data_group_name));
  strupr((char *)CONCAT22(bss_seg_name._2_2_,(char *)bss_seg_name));
  strupr(bss_class);
  strupr((char *)CONCAT22(bss_group_name._2_2_,(char *)bss_group_name));
  code_ptr = (char *)work_buf;
  if (opt_asm_output == 0) {
    obj_begin_file(a2,a3);
  }
  else {
    asm_begin_file(a1._2_2_,(int)(void *)a1);
  }
  label_counter = 1;
  if (opt_keywords == 0) {
    for (pPVar12 = (PseudoReg *)pseudo_regs; pPVar12 < (PseudoReg *)s___TINY___3420_22f4;
        pPVar12 = pPVar12 + 1) {
      local_c = 0;
      local_e = (char *)0x0;
      if (pPVar12->name != (char *)0x0) {
        pIVar14 = intern_name((char *)CONCAT22(0x3420,pPVar12->name),0);
        local_c = (undefined2)((ulong)pIVar14 >> 0x10);
        local_e = &((Ident *)pIVar14)->name;
      }
      iVar8 = 0xb;
      pTVar15 = basic_type((int)(char)pPVar12->kind,0);
      check_redeclaration((char *)CONCAT22(local_c,local_e),iVar8,pTVar15,0);
    }
  }
  code_flush_all_thunk();
  local_6 = intrinsics;
  pcVar1 = code_seg_name;
  pcVar2 = data_seg_name;
  pTVar15 = type_short;
  pSVar3 = stklen_sym;
  pTVar4 = type_int_func;
  pcVar5 = out_file_name;
  while( true ) {
    out_file_name._2_2_ = (undefined2)((ulong)pcVar5 >> 0x10);
    out_file_name._0_2_ = (char *)pcVar5;
    type_int_func._2_2_ = (undefined2)((ulong)pTVar4 >> 0x10);
    type_int_func._0_2_ = (Type *)pTVar4;
    stklen_sym._2_2_ = (undefined2)((ulong)pSVar3 >> 0x10);
    stklen_sym._0_2_ = (Symbol *)pSVar3;
    type_short._2_2_ = (undefined2)((ulong)pTVar15 >> 0x10);
    type_short._0_2_ = (Type *)pTVar15;
    data_seg_name._2_2_ = (undefined2)((ulong)pcVar2 >> 0x10);
    data_seg_name._0_2_ = (char *)pcVar2;
    code_seg_name._2_2_ = (undefined2)((ulong)pcVar1 >> 0x10);
    code_seg_name._0_2_ = (char *)pcVar1;
    if (local_6->name == (char *)0x0) break;
    code_seg_name = pcVar1;
    data_seg_name = pcVar2;
    type_short = pTVar15;
    stklen_sym = pSVar3;
    type_int_func = pTVar4;
    out_file_name = pcVar5;
    pIVar14 = intern_name((char *)CONCAT22(0x3420,local_6->name),0);
    check_redeclaration((char *)CONCAT22((int)((ulong)pIVar14 >> 0x10),&((Ident *)pIVar14)->name),
                        0xd,(Type *)0x0,0);
    uVar13 = (undefined2)((ulong)local_6 >> 0x10);
    pIVar11 = (Intrinsic *)local_6;
    pcVar1 = code_seg_name;
    pcVar2 = data_seg_name;
    pTVar15 = type_short;
    pSVar3 = stklen_sym;
    pTVar4 = type_int_func;
    pcVar5 = out_file_name;
    if ((*(byte *)((char)pIVar11->ret_kind + 0x2fb1) & 0x14) != 0) {
      if (model_far_data == 0) {
        bVar6 = 7;
      }
      else {
        bVar6 = 0xb;
      }
      pIVar11->ret_kind = bVar6;
      pcVar1 = code_seg_name;
      pcVar2 = data_seg_name;
      pTVar15 = type_short;
      pSVar3 = stklen_sym;
      pTVar4 = type_int_func;
      pcVar5 = out_file_name;
    }
    local_6 = (Intrinsic *)CONCAT22(uVar13,pIVar11 + 1);
  }
  return;
}

