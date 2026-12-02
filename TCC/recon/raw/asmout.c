/* asmout.c - module in code segment 136b of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- asm_put_hex_byte @ 136b:0002  [verified] ---- */
/* Writes a byte as two hex digits. */

/* Writes a byte as two hex digits. */

void asm_put_hex_byte(int a1)

{
  char cVar1;
  uchar uVar2;
  uint uVar3;
  
  uVar3 = a1 >> 4 & 0xf;
  cVar1 = (char)uVar3;
  if (uVar3 < 10) {
    uVar2 = cVar1 + '0';
  }
  else {
    uVar2 = cVar1 + '7';
  }
  asm_putc(uVar2);
  cVar1 = (char)(a1 & 0xfU);
  if ((a1 & 0xfU) < 10) {
    uVar2 = cVar1 + '0';
  }
  else {
    uVar2 = cVar1 + '7';
  }
  asm_putc(uVar2);
  return;
}


/* ---- asm_puts @ 136b:0043  [verified] ---- */
/* Writes a string through asm_putc. */

/* Writes a string through asm_putc. */

void asm_puts(void *a1)

{
  void *pvVar1;
  
  while (pvVar1 = a1, *(char *)a1 != '\0') {
    a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
    asm_putc(*(uchar *)pvVar1);
  }
  return;
}


/* ---- asm_debug_record @ 136b:0062  [inferred] ---- */
/* Writes a debug/line record as a 'db' hex line (OMF passthrough in .asm output). */

/* Writes a debug/line record as a 'db' hex line (OMF passthrough in .asm output). */

void __stdcall16far asm_debug_record(int a1)

{
  word wVar1;
  int iVar2;
  char *pcVar3;
  
  wVar1 = asm_open_segment;
  asm_open_segment = 0xffff;
  pcVar3 = (char *)work_buf + 1;
  asm_puts((void *)0x34200e98);
  do {
    iVar2 = 0;
    do {
      asm_put_hex_byte((int)*pcVar3);
      iVar2 = iVar2 + 1;
      pcVar3 = pcVar3 + 1;
      a1 = a1 + -1;
      if (a1 < 2) {
        asm_puts((void *)0x34200eb0);
        asm_open_segment = wVar1;
        return;
      }
    } while (iVar2 < 0x14);
    asm_puts((void *)0x34200ea3);
  } while( true );
}


/* ---- asm_emit_code_item @ 136b:00ba  [backend] ---- */
/* Backend slot 8: writes one finished code-queue item (bytes / label / jump / marker). */

/* Backend slot 8: writes one finished code-queue item (bytes / label / jump / marker). */

void __stdcall16far asm_emit_code_item(long a1)

{
  char cVar1;
  word wVar2;
  word a1_00;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int iVar7;
  undefined2 uVar8;
  OmfSource *os;
  int iStack_6;
  
  wVar2 = asm_open_segment;
  asm_open_segment = 0xffff;
  uVar8 = (undefined2)((ulong)a1 >> 0x10);
  iVar4 = (int)a1;
  uVar3 = *(byte *)(iVar4 + 8) - 1;
  if (8 < uVar3) {
    asm_open_segment = wVar2;
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar3 * 2 + 0xe9)) {
  case 0x137ab:
    cVar1 = *(char *)(iVar4 + 9);
    if (cVar1 == '\f') {
      os = omf_find_source(*(int *)(iVar4 + 0x12));
      iStack_6 = (int)((ulong)os >> 0x10);
      if ((opt_debug_info != 0) &&
         ((asm_code_offset._2_2_ != iStack_6 || ((OmfSource *)asm_code_offset != (OmfSource *)os))))
      {
        omf_write_file_info(os);
        asm_code_offset._2_2_ = iStack_6;
        asm_code_offset._0_2_ = (OmfSource *)os;
      }
      if ((opt_line_numbers == 0) && (opt_debug_info == 0)) {
        asm_putc(';');
      }
      asm_puts((void *)0x34200f30);
      asm_put_int(*(int *)(iVar4 + 0x10));
      asm_putc('\n');
      asm_open_segment = wVar2;
      return;
    }
    if (cVar1 == '\r') {
      asm_puts((void *)0x34200f1a);
      asm_open_segment = wVar2;
      return;
    }
    if (cVar1 == '\x0e') {
      omf_write_scope_debug(CONCAT22(*(undefined2 *)(iVar4 + 0x12),*(undefined2 *)(iVar4 + 0x10)));
      asm_puts((void *)0x34200f25);
      asm_open_segment = wVar2;
      return;
    }
    asm_open_segment = wVar2;
    return;
  case 0x1385b:
    pcVar6 = (char *)*(undefined2 *)(iVar4 + 0x10);
    for (iVar7 = *(int *)(iVar4 + 0xe); 0 < iVar7; iVar7 = iVar7 + -1) {
      if (*pcVar6 == '\n') {
        out_putc('\r');
      }
      pcVar5 = pcVar6 + 1;
      out_putc((char)*(undefined2 *)pcVar6);
      if ((char *)work_buf + 0xfff < pcVar5) {
        pcVar5 = (char *)work_buf;
      }
      pcVar6 = pcVar5;
    }
    asm_open_segment = wVar2;
    return;
  case 0x13897:
    asm_write_text((void *)0x34200f3b);
    break;
  case 0x138a2:
    out_putc('@');
    asm_write_int(*(int *)((int)*(undefined4 *)(iVar4 + 0x10) + 0x12));
    goto LAB_136b_026a;
  case 0x138ba:
    asm_write_text((void *)CONCAT22(0x3420,(void *)*(undefined2 *)
                                                    (((*(byte *)(iVar4 + 9) - 0x70 & 0xfffe) +
                                                     (int)(char)('\x01' - ((*(byte *)(iVar4 + 9) & 1
                                                                           ) != 0))) * 2 + 0xcbc)));
    asm_write_int(label_counter);
    asm_write_text((void *)0x34200f45);
    asm_write_int(*(int *)((int)*(undefined4 *)(iVar4 + 0x10) + 0x12));
    asm_write_text((void *)0x34200f4d);
    a1_00 = label_counter;
    label_counter = label_counter + 1;
    asm_write_int(a1_00);
LAB_136b_026a:
    asm_write_text((void *)0x34200f42);
    asm_open_segment = wVar2;
    return;
  case 0x13924:
    asm_write_text((void *)CONCAT22(0x3420,(void *)*(undefined2 *)
                                                    ((*(byte *)(iVar4 + 9) - 0x70) * 2 + 0xcbc)));
    break;
  case 0x1393e:
    asm_write_text(s_jmp_short___3420_0f50);
  }
  asm_write_int(*(int *)((int)*(undefined4 *)(iVar4 + 0x10) + 0x12));
  asm_write_text((void *)0x34200eb0);
  asm_open_segment = wVar2;
  return;
}


/* ---- asm_putc @ 136b:02ba  [verified] ---- */
/* Writes one character of assembler text (or to the code queue in mode 1); handles newline. */

/* Writes one character of assembler text (or to the code queue in mode 1); handles newline. */

void asm_putc(uchar a1)

{
  if (asm_open_segment == 1) {
    code_byte(a1);
  }
  else {
    if (a1 == '\n') {
      out_putc('\r');
    }
    out_putc(a1);
  }
  return;
}


/* ---- asm_put_signed_offset @ 136b:02e8  [verified] ---- */
/* Writes '+n' for positive n, else n. */

/* Writes '+n' for positive n, else n. */

int asm_put_signed_offset(int a1)

{
  int iVar1;
  
  if (0 < a1) {
    asm_putc('+');
  }
  iVar1 = asm_put_int(a1);
  return iVar1;
}


/* ---- asm_put_int @ 136b:0301  [verified] ---- */
/* Writes a decimal integer. */

/* Writes a decimal integer. */

int asm_put_int(int a1)

{
  undefined1 *puVar1;
  undefined2 unaff_SS;
  undefined1 local_a [8];
  
  __itoa10_far(local_a,unaff_SS,a1);
  puVar1 = local_a;
  asm_puts((undefined1 *)CONCAT22(unaff_SS,puVar1));
  return (int)puVar1;
}


/* ---- asm_slot13_end_function @ 136b:0322  [backend,inferred] ---- */
/* Forwards to obj_slot13_end_function. */

/* Forwards to obj_slot13_end_function. */

void __stdcall16far asm_slot13_end_function(Scope *scope,char *a1)

{
  obj_slot13_end_function(scope,a1);
  return;
}


/* ---- asm_begin_file @ 136b:033a  [verified] ---- */
/* Selects the ASM back end (copies asm_backend_table -> backend), writes the ?debug / group / assume header. Verified. */

/* Selects the ASM back end (copies asm_backend_table -> backend), writes the ?debug / group /
   assume header. Verified. */

void __stdcall16far asm_begin_file(int a1,int a2)

{
  int *piVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  bool bVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char *pcVar9;
  
  F_SCOPY_(&backend,&asm_backend);
  pcVar5 = (char *)((uint)(char *)opt_object_name | opt_object_name._2_2_);
  if ((pcVar5 == (char *)0x0) || (opt_via_asm != 0)) {
    pcVar9 = strcat((char *)CONCAT22(out_file_name._2_2_,(char *)out_file_name),(char *)0x34200f5d);
    pcVar5 = (char *)pcVar9;
  }
  else {
    if (*opt_object_name == ' ') {
      error(0x21);
                    /* WARNING: Subroutine does not return */
      exit(0x208b);
    }
    out_file_name._2_2_ = opt_object_name._2_2_;
    out_file_name._0_2_ = (char *)opt_object_name;
    opt_object_name = (char *)0x34200ea1;
  }
  out_create((char *)CONCAT22(out_file_name._2_2_,(char *)out_file_name));
  if ((int)pcVar5 < 0) {
    fatal(5,(char *)out_file_name);
  }
  if (opt_186 == 1) {
    asm_write_text((void *)0x34200f62);
  }
  asm_write_text(s_ifndef___version__debug_macro_en_3420_0f69);
  asm_write_text((void *)CONCAT22(cur_file_name._2_2_,(void *)cur_file_name));
  asm_write_text((void *)0x34200fa1);
  asm_open_segment = 0;
  asm_begin_segment();
  if (separate_bss == 0) {
    bss_group_name._2_2_ = 0;
    bss_group_name._0_2_ = (char *)0x0;
    bss_seg_name._2_2_ = (undefined2)((ulong)data_seg_name >> 0x10);
    bss_seg_name._0_2_ = (char *)data_seg_name;
    asm_seg_groups[3].segdef = 0;
    asm_seg_groups[3].in_group = 0;
  }
  else {
    asm_seg_groups[3].segdef = 3;
    asm_seg_groups[3].in_group = 0;
  }
  asm_seg_groups[0].segdef = 1;
  asm_seg_groups[0].in_group = 0;
  asm_seg_groups[1].segdef = 2;
  asm_seg_groups[1].in_group = 0;
  for (iVar8 = 1; iVar8 < 5; iVar8 = iVar8 + 1) {
    if ((*(int *)(iVar8 * 10 + 0xce0) != 0) &&
       (piVar1 = (int *)*(undefined4 *)(iVar8 * 10 + 0xcdc), *piVar1 != 0 || ((int *)piVar1)[1] != 0
       )) {
      puVar2 = (undefined2 *)*(undefined4 *)(iVar8 * 10 + 0xcdc);
      asm_write_text((void *)CONCAT22(((undefined2 *)puVar2)[1],(void *)*puVar2));
      asm_write_text(s_group_3420_0fa4);
      bVar4 = false;
      for (iVar7 = iVar8; iVar7 < 5; iVar7 = iVar7 + 1) {
        if (*(int *)(iVar7 * 10 + 0xce0) != 0) {
          puVar2 = (undefined2 *)*(undefined4 *)(iVar8 * 10 + 0xcdc);
          puVar3 = (undefined2 *)*(undefined4 *)(iVar7 * 10 + 0xcdc);
          iVar6 = strcmp((char *)CONCAT22(((undefined2 *)puVar2)[1],(char *)*puVar2),
                         (char *)CONCAT22(((undefined2 *)puVar3)[1],(char *)*puVar3));
          if (iVar6 == 0) {
            if (bVar4) {
              asm_write_text((void *)0x34200fac);
            }
            puVar2 = (undefined2 *)*(undefined4 *)(iVar7 * 10 + 0xce2);
            asm_write_text((void *)CONCAT22(((undefined2 *)puVar2)[1],(void *)*puVar2));
            bVar4 = true;
            *(undefined2 *)(iVar7 * 10 + 0xce0) = 0;
          }
        }
      }
      asm_write_text((void *)0x34200eb0);
    }
  }
  asm_write_text(s_assume_cs__3420_0fae);
  if ((char *)code_group_name == (char *)0x0 && code_group_name._2_2_ == 0) {
    pcVar5 = (char *)code_seg_name;
    iVar8 = code_seg_name._2_2_;
  }
  else {
    pcVar5 = (char *)code_group_name;
    iVar8 = code_group_name._2_2_;
  }
  asm_write_text((char *)CONCAT22(iVar8,pcVar5));
  asm_write_text((void *)0x34200fba);
  if ((char *)data_group_name == (char *)0x0 && data_group_name._2_2_ == 0) {
    pcVar5 = (char *)data_seg_name;
    iVar8 = data_seg_name._2_2_;
  }
  else {
    pcVar5 = (char *)data_group_name;
    iVar8 = data_group_name._2_2_;
  }
  asm_write_text((char *)CONCAT22(iVar8,pcVar5));
  if (model_far_data == 0) {
    asm_write_text((void *)0x34200fbf);
    if ((char *)data_group_name == (char *)0x0 && data_group_name._2_2_ == 0) {
      pcVar5 = (char *)data_seg_name;
      iVar8 = data_seg_name._2_2_;
    }
    else {
      pcVar5 = (char *)data_group_name;
      iVar8 = data_group_name._2_2_;
    }
    asm_write_text((char *)CONCAT22(iVar8,pcVar5));
  }
  asm_write_text((void *)0x34200eb0);
  asm_begin_data_segment();
  asm_write_text(s_d__label_byte_3420_0fc4);
  asm_write_text((void *)0x34200fd3);
  asm_begin_bss_segment();
  asm_write_text(s_b__label_byte_3420_0fe3);
  asm_write_text((void *)0x34200ff2);
  asm_code_offset._2_2_ = 0;
  asm_code_offset._0_2_ = 0;
  return;
}


/* ---- asm_begin_data_segment @ 136b:062e  [] ---- */
/* Slot 23: switches to _DATA segment word public 'DATA'. */

/* Slot 23: switches to _DATA segment word public 'DATA'. */

void __cdecl16far asm_begin_data_segment(void)

{
  cur_segment = 2;
  if (asm_open_segment != 2) {
    asm_close_segment();
    asm_write_text((char *)CONCAT22(data_seg_name._2_2_,(char *)data_seg_name));
    asm_write_text(s_segment_word_public_3420_1002);
    if (*data_class != '\0') {
      out_putc('\'');
      asm_write_text(data_class);
      out_putc('\'');
    }
    asm_write_text((void *)0x34200eb0);
    asm_open_segment = 2;
  }
  return;
}


/* ---- asm_select_segment3 @ 136b:0685  [] ---- */
/* Back-end slot 22: cur_segment = 3, nothing written. */

/* Back-end slot 22: cur_segment = 3, nothing written. */

void __cdecl16far asm_select_segment3(void)

{
  cur_segment = 3;
  return;
}


/* ---- asm_begin_bss_segment @ 136b:068c  [inferred] ---- */
/* Back-end slot 21: switch to the BSS segment, or to _DATA when there is no separate BSS (3420:4FA6 == 0). */

/* Back-end slot 21: switch to the BSS segment, or to _DATA when there is no separate BSS (3420:4FA6
   == 0). */

void __cdecl16far asm_begin_bss_segment(void)

{
  if (separate_bss == 0) {
    asm_begin_data_segment();
  }
  else {
    cur_segment = 4;
    if (asm_open_segment != 4) {
      asm_close_segment();
      asm_write_text((char *)CONCAT22(bss_seg_name._2_2_,(char *)bss_seg_name));
      asm_write_text(s_segment_word_public_3420_1002);
      if (*bss_class != '\0') {
        out_putc('\'');
        asm_write_text(bss_class);
        out_putc('\'');
      }
      asm_write_text((void *)0x34200eb0);
      asm_open_segment = 4;
    }
  }
  return;
}


/* ---- asm_begin_segment @ 136b:06f0  [backend] ---- */
/* Back-end slot 15 (called through backend+60 = 3420:4F6A). */

/* Back-end slot 15 (called through backend+60 = 3420:4F6A). */

void __cdecl16far asm_begin_segment(void)

{
  cur_segment = 1;
  if (asm_open_segment != 1) {
    asm_close_segment();
    asm_write_text((char *)CONCAT22(code_seg_name._2_2_,(char *)code_seg_name));
    asm_write_text(s_segment_byte_public_3420_1018);
    if (*code_class != '\0') {
      out_putc('\'');
      asm_write_text(code_class);
      out_putc('\'');
    }
    asm_write_text((void *)0x34200eb0);
    asm_open_segment = 1;
  }
  return;
}


/* ---- asm_close_segment @ 136b:0747  [inferred] ---- */
/* Writes the ENDS for the currently open segment. */

/* Writes the ENDS for the currently open segment. */

void __cdecl16near asm_close_segment(void)

{
  if (asm_open_segment == 1) {
    asm_write_text((char *)CONCAT22(code_seg_name._2_2_,(char *)code_seg_name));
  }
  else if (asm_open_segment == 2) {
    asm_write_text((char *)CONCAT22(data_seg_name._2_2_,(char *)data_seg_name));
  }
  else {
    if (asm_open_segment != 4) {
      asm_open_segment = 0;
      return;
    }
    asm_write_text((char *)CONCAT22(bss_seg_name._2_2_,(char *)bss_seg_name));
  }
  asm_write_text((void *)0x3420102e);
  asm_open_segment = 0;
  return;
}


/* ---- asm_slot05_inline_text @ 136b:078f  [backend,inferred] ---- */
/* Copies inline asm text into the output, applying segment/offset fixups. */

/* Copies inline asm text into the output, applying segment/offset fixups. */

void __stdcall16far asm_slot05_inline_text(void *a1,uchar a2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  undefined4 local_e;
  int local_6;
  int iStack_4;
  
  for (local_e = a1; ((((undefined *)&_ctype_plus1)[*local_e] & 1) != 0 && (*local_e != '\0'));
      local_e = (char *)CONCAT22((int)((ulong)local_e >> 0x10),(char *)local_e + 1)) {
  }
  if ((*local_e != '\0') && (*local_e != '\r')) {
    regtrack_reset();
    while (*(char *)a1 != '\0') {
      if (*(char *)a1 == '\x1a') {
        a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
        local_6 = 0;
        iStack_4 = 0;
        for (iVar3 = 0; iVar3 < 8; iVar3 = iVar3 + 1) {
          uVar1 = F_LXLSH_();
          uVar2 = (uint)*(char *)a1;
          local_6 = (uVar1 + uVar2) - 0x61;
          iStack_4 = iStack_4 + ((int)uVar2 >> 0xf) + (uint)CARRY2(uVar1,uVar2) + -1 +
                     (uint)(0x60 < uVar1 + uVar2);
          a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
        }
        if ((*(byte *)(local_6 + 9) & 0x80) == 0) {
          iVar3 = *(int *)(local_6 + 10);
          asm_puts((void *)0x34201035);
          if (iVar3 == 0) {
            asm_putc('+');
          }
          asm_put_signed_offset(iVar3);
          asm_putc(']');
        }
        else {
          uVar4 = 0x3420;
          iVar3 = reg_var_register(*(int *)(local_6 + 0x10));
          asm_puts((char *)CONCAT22(uVar4,((RegDesc *)reg_desc + iVar3)->name));
        }
      }
      else {
        asm_putc(*(uchar *)a1);
        a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
      }
    }
    asm_putc('\n');
    if (a2 == '\0') {
      pending_code_size = 0x101;
    }
    else {
      pending_code_size = pending_code_size + 6;
    }
  }
  return;
}


/* ---- label_target_kind @ 136b:08b7  [inferred] ---- */
/* Follows a label's alias chain to its target. */

/* Follows a label's alias chain to its target. */

int label_target_kind(long a1)

{
  undefined4 *puVar1;
  undefined2 uVar2;
  
  puVar1 = (undefined4 *)*(undefined4 *)((int)a1 + 0xc);
  while( true ) {
    uVar2 = (undefined2)((ulong)puVar1 >> 0x10);
    if (*(char *)((undefined4 *)puVar1 + 1) != '\x10') break;
    puVar1 = (undefined4 *)*puVar1;
  }
  return (int)*(char *)((undefined4 *)puVar1 + 1);
}


/* ---- asm_end_module @ 136b:08ed  [backend] ---- */
/* Back-end slot 4 (called through backend+16 = 3420:4F3E). */

/* Back-end slot 4 (called through backend+16 = 3420:4F3E). */

void __cdecl16far asm_end_module(void)

{
  Symbol *pSVar1;
  byte bVar2;
  int iVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  byte *local_a;
  Symbol *local_6;
  int iStack_4;
  
  asm_close_segment();
  asm_puts((void *)0x34201053);
  asm_begin_data_segment();
  asm_write_text(s_s__label_byte_3420_1061);
  omf_dump_blocks_as_db();
  asm_close_segment();
  pSVar1 = file_scope.symbols;
  while( true ) {
    local_6 = (Symbol *)pSVar1;
    iStack_4 = (int)((ulong)pSVar1 >> 0x10);
    if (local_6 == (Symbol *)0x0 && iStack_4 == 0) break;
    if (((local_6->sclass == 2) && (local_6->segkind != 1)) && (local_6->uses != 0)) {
      asm_write_text((void *)0x34201070);
      asm_put_symbol_name(pSVar1);
      out_putc(':');
      uVar4 = 0x20;
      uVar5 = 0x34;
      iVar3 = label_target_kind((long)pSVar1);
      asm_write_text((void *)CONCAT13(uVar5,CONCAT12(uVar4,*(undefined2 *)((iVar3 + -1) * 2 + 0xd0e)
                                                    )));
      asm_write_text((void *)0x34200eb0);
    }
    pSVar1 = local_6->next;
  }
  asm_begin_segment();
  pSVar1 = file_scope.symbols;
  if (need_dgroup_ref != 0) {
    asm_puts(s_extrn_DGROUP__word_3420_1078);
    pSVar1 = file_scope.symbols;
  }
  while( true ) {
    local_6 = (Symbol *)pSVar1;
    iStack_4 = (int)((ulong)pSVar1 >> 0x10);
    if (local_6 == (Symbol *)0x0 && iStack_4 == 0) break;
    if (((local_6->segkind == 1) && (local_6->sclass == 2)) && (local_6->uses != 0)) {
      asm_puts((void *)0x34201070);
      asm_put_symbol_name(pSVar1);
      asm_puts((void *)0x3420108d);
    }
    pSVar1 = local_6->next;
  }
  code_flush_bytes();
  code_flush_all_thunk();
  asm_close_segment();
  pSVar1 = file_scope.symbols;
  if (float_used != 0) {
    asm_write_text(s_extrn___turboFloat_word_3420_1094);
    pSVar1 = file_scope.symbols;
  }
  while( true ) {
    local_6 = (Symbol *)pSVar1;
    iStack_4 = (int)((ulong)pSVar1 >> 0x10);
    if (local_6 == (Symbol *)0x0 && iStack_4 == 0) break;
    if (local_6->sclass == 1) {
      asm_write_text(s_public_3420_10ae);
      asm_put_symbol_name(pSVar1);
      asm_write_text((void *)0x34200eb0);
    }
    if (local_6->segkind == 3) {
      asm_put_symbol_name(pSVar1);
      asm_write_text((void *)0x342010b7);
      asm_write_int(local_6->offset);
      asm_write_text((void *)0x34200eb0);
    }
    if (local_6->sclass == 3) {
      bVar2 = opt_underscores;
      if ((local_6->flags & 0x80) != 0) {
        local_a = (byte *)pSVar1->name;
        while ((*local_a != 0 && ((((undefined *)&_ctype_plus1)[(char)*local_a] & 8) == 0))) {
          local_a = (byte *)CONCAT22(local_a._2_2_,(byte *)local_a + 1);
        }
        bVar2 = *local_a;
      }
      if (bVar2 != 0) {
        local_6->sclass = 1;
        asm_put_symbol_name(pSVar1);
        asm_write_text((void *)0x342010c0);
        local_6->sclass = 3;
        asm_put_symbol_name(pSVar1);
        asm_write_text((void *)0x34200eb0);
      }
    }
    pSVar1 = local_6->next;
  }
  if (opt_debug_info != 0) {
    asm_write_header_record();
  }
  asm_write_text((void *)0x342010c6);
  return;
}


/* ---- asm_write_header_record @ 136b:0b07  [inferred] ---- */
/* Writes the compiler/model header record as 'db' bytes. */

/* Writes the compiler/model header record as 'db' bytes. */

void __cdecl16near asm_write_header_record(void)

{
  Symbol *pSVar1;
  Symbol *local_8;
  int iStack_6;
  byte local_3;
  
  asm_puts((void *)0x34200e98);
  asm_put_hex_byte(0xea);
  asm_puts((void *)0x342010cd);
  asm_put_hex_byte((int)(char)opt_underscores << 3 | (int)(char)opt_model);
  asm_puts((void *)0x34200eb0);
  omf_write_global_debug();
  pSVar1 = file_scope.symbols;
  while( true ) {
    local_8 = (Symbol *)pSVar1;
    iStack_6 = (int)((ulong)pSVar1 >> 0x10);
    if (!(local_8 != (Symbol *)0x0 || iStack_6 != 0)) break;
    if ((local_8->sclass == 3) && (((Type *)local_8->type)->kind == TK_KIND_11)) {
      local_3 = 0;
      if ((local_8->flags & 0x40) != 0) {
        if ((((Type *)local_8->type)->flags & 7) == 3) {
          local_3 = 0x98;
        }
        else {
          local_3 = 0x18;
        }
      }
      asm_puts((void *)0x342010d0);
                    /* WARNING: Load size is inaccurate */
      asm_puts((void *)CONCAT22(*(undefined2 *)((int)&local_8->name + 2),pSVar1->name));
      asm_putc(' ');
      asm_put_int(*(int *)&((Type *)local_8->type + 1)->base);
      asm_putc(' ');
      asm_put_int((uint)local_3);
      asm_puts((void *)0x34200eb0);
    }
    pSVar1 = local_8->next;
  }
  return;
}


/* ---- asm_emit_byte @ 136b:0bee  [backend] ---- */
/* Slot 12: emits a data byte (db). */

/* Slot 12: emits a data byte (db). */

void __stdcall16far asm_emit_byte(uchar a1)

{
  int *piVar1;
  
  asm_puts((void *)0x342010db);
  asm_put_int((uint)a1);
  asm_putc('\n');
  if (cur_segment == 1) {
    pending_code_size = pending_code_size + 1;
  }
  else {
    if (*(int *)(cur_segment * 2 + 0x744c) == -1) {
      fatal(0x1f);
    }
    piVar1 = (int *)(cur_segment * 2 + 0x744c);
    *piVar1 = *piVar1 + 1;
  }
  return;
}


/* ---- asm_slot10_emit_word @ 136b:0c3d  [backend,verified] ---- */
/* 'dw n' line. */

/* 'dw n' line. */

void __stdcall16far asm_slot10_emit_word(int a1)

{
  int *piVar1;
  
  asm_puts((void *)0x342010e0);
  asm_put_int(a1);
  asm_putc('\n');
  pending_code_size = pending_code_size + 2;
  piVar1 = (int *)(cur_segment * 2 + 0x744c);
  *piVar1 = *piVar1 + 2;
  return;
}


/* ---- asm_slot01_define_symbol @ 136b:0c68  [backend,verified] ---- */
/* Reserves n bytes of data ('db n dup(?)' or zero bytes). */

/* Reserves n bytes of data ('db n dup(?)' or zero bytes). */

void __stdcall16far asm_slot01_define_symbol(int a1)

{
  int *piVar1;
  void *pvVar2;
  
  if (cur_segment == 3) {
    for (; a1 != 0; a1 = a1 + -1) {
      data_emit_byte(0);
    }
  }
  else {
    asm_write_text((void *)0x342010db);
    asm_write_uint_rec(a1);
    if (cur_segment == 4) {
      pvVar2 = (void *)0x10e5;
    }
    else {
      pvVar2 = (void *)0x10ef;
    }
    asm_write_text((void *)CONCAT22(0x3420,pvVar2));
    piVar1 = (int *)(cur_segment * 2 + 0x744c);
    *piVar1 = *piVar1 + a1;
  }
  return;
}


/* ---- asm_slot19_align @ 136b:0cba  [backend,verified] ---- */
/* Writes 'even' when word alignment is on. */

/* Writes 'even' when word alignment is on. */

void __stdcall16far asm_slot19_align(int a1)

{
  int *piVar1;
  
  if ((opt_word_align != 0) && ((*(uint *)(cur_segment * 2 + 0x744c) & 1) != 0)) {
    asm_write_text((void *)0x342010f9);
    piVar1 = (int *)(cur_segment * 2 + 0x744c);
    *piVar1 = *piVar1 + 1;
  }
  return;
}


/* ---- asm_emit_label @ 136b:0ce8  [backend] ---- */
/* Back-end slot 18 (called through backend+72 = 3420:4F76). */

/* Back-end slot 18 (called through backend+72 = 3420:4F76). */

void __stdcall16far asm_emit_label(long a1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)a1 >> 0x10);
  iVar1 = (int)a1;
  *(undefined1 *)(iVar1 + 0x12) = (undefined1)cur_segment;
  if (*(char *)(iVar1 + 8) == '\x04') {
    *(undefined2 *)(iVar1 + 10) = *(undefined2 *)(cur_segment * 2 + 0x744c);
  }
  else if (*(char *)(iVar1 + 0x12) != '\x03') {
    asm_put_symbol_name((void *)a1);
    asm_write_text(s_label_3420_1108);
    uVar2 = 0x3420;
    iVar1 = label_target_kind(a1);
    asm_write_text((void *)CONCAT22(uVar2,(void *)*(undefined2 *)((iVar1 + -1) * 2 + 0xd0e)));
    asm_write_text((void *)0x34200eb0);
  }
  return;
}


/* ---- asm_begin_proc @ 136b:0d47  [backend] ---- */
/* Back-end slot 3 (called through backend+12 = 3420:4F3A). */

/* Back-end slot 3 (called through backend+12 = 3420:4F3A). */

void __stdcall16far asm_begin_proc(int a1,int a2)

{
  code_flush_bytes();
  code_flush_all_thunk();
  asm_put_symbol_name((void *)CONCAT22(a1,a2));
  if ((func_type_flags & 8) == 0) {
    asm_puts(s_proc_near_3420_111b);
  }
  else {
    asm_puts((void *)0x34201110);
  }
  if (opt_debug_info != 0) {
    code_marker_d(&func_scope);
  }
  return;
}


/* ---- asm_slot00_begin_proc @ 136b:0d8b  [backend,inferred] ---- */
/* PROC header. */

/* PROC header. */

void asm_slot00_begin_proc(void)

{
  if (opt_debug_info != 0) {
    asm_puts((void *)0x34200f25);
  }
  asm_put_symbol_name((Symbol *)CONCAT22(cur_func._2_2_,(Symbol *)cur_func));
  asm_puts((void *)0x34201127);
  code_flush_bytes();
  code_flush_all_thunk();
  return;
}


/* ---- asm_emit_cond_jump @ 136b:0db8  [backend] ---- */
/* Backend slot 20: conditional jump to a label (called by gen_branch_true/false). Inferred. */

/* Backend slot 20: conditional jump to a label (called by gen_branch_true/false). Inferred. */

void __stdcall16far asm_emit_cond_jump(int relop,int kind,Label *label)

{
  undefined4 uStack_6;
  
  if (kind - 2U < 0xd) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((kind - 2U) * 2 + 0xdd1)) {
    case 0x1449b:
      uStack_6 = 0x34200d42;
      goto LAB_136b_0dfd;
    }
  }
  uStack_6 = 0x34200d36;
LAB_136b_0dfd:
  code_flush_bytes();
  code_cond_jump(label,*(uchar *)((int)uStack_6 + relop + -0x22));
  code_resolve_and_emit();
  return;
}


/* ---- asm_emit_switch_jump @ 136b:0e26  [backend] ---- */
/* Back-end slot 6 (called through backend+24 = 3420:4F46). */

/* Back-end slot 6 (called through backend+24 = 3420:4F46). */

void __stdcall16far asm_emit_switch_jump(long a1)

{
  undefined2 uVar1;
  
  asm_puts(s_jmp_word_ptr_cs___3420_112e);
  uVar1 = (undefined2)((ulong)a1 >> 0x10);
  asm_put_int(*(int *)((int)a1 + 0x12));
  asm_puts((void *)0x34201141);
  asm_put_int(*(int *)((int)a1 + 0x12));
  asm_puts(s_label_word_3420_1148);
  pending_code_size = pending_code_size + 4;
  return;
}


/* ---- asm_slot02_emit_code @ 136b:0e5e  [backend,inferred] ---- */
/* 'dw label' with an optional segment. */

/* 'dw label' with an optional segment. */

void __stdcall16far asm_slot02_emit_code(long a1)

{
  asm_puts((void *)0x342010e0);
  if ((char *)code_group_name != (char *)0x0 || code_group_name._2_2_ != 0) {
    asm_puts((char *)CONCAT22(code_group_name._2_2_,(char *)code_group_name));
    asm_putc(':');
  }
  asm_putc('@');
  asm_put_int(*(int *)((int)a1 + 0x12));
  asm_putc('\n');
  pending_code_size = pending_code_size + 2;
  return;
}


/* ---- asm_emit_switch_lookup @ 136b:0ea2  [backend] ---- */
/* Back-end slot 7 (called through backend+28 = 3420:4F4A). */

/* Back-end slot 7 (called through backend+28 = 3420:4F4A). */

void __stdcall16far asm_emit_switch_lookup(long a1)

{
  asm_puts(s_mov_bx_offset_3420_1155);
  if ((char *)code_group_name != (char *)0x0 || code_group_name._2_2_ != 0) {
    asm_puts((char *)CONCAT22(code_group_name._2_2_,(char *)code_group_name));
  }
  asm_putc('@');
  asm_put_int(*(int *)((int)a1 + 0x12));
  asm_putc('\n');
  pending_code_size = pending_code_size + 4;
  return;
}


/* ---- asm_slot14_loop @ 136b:0ee0  [backend,inferred] ---- */
/* Loop instruction to a label. */

/* Loop instruction to a label. */

void __stdcall16far asm_slot14_loop(long a1)

{
  asm_puts((void *)0x34201165);
  asm_put_int(*(int *)((int)a1 + 0x12));
  asm_putc('\n');
  pending_code_size = pending_code_size + 2;
  return;
}


/* ---- asm_slot09_emit_nop_seq @ 136b:0f04  [backend,inferred] ---- */
/* Fixed text sequence (4 bytes). */

/* Fixed text sequence (4 bytes). */

void asm_slot09_emit_nop_seq(void)

{
  asm_puts((void *)0x3420116d);
  pending_code_size = pending_code_size + 4;
  return;
}


/* ---- asm_emit_load_ds @ 136b:0f12  [] ---- */
/* Back-end slot 24: 'mov ds,cs:DGROUP@', or 'mov reg,DGROUP / mov ds,reg' - prologue DS load. */

/* Back-end slot 24: 'mov ds,cs:DGROUP@', or 'mov reg,DGROUP / mov ds,reg' - prologue DS load. */

void __stdcall16far asm_emit_load_ds(int reg)

{
  char *pcVar1;
  int iVar2;
  
  if (opt_model == 0) {
    asm_puts((void *)0x3420117e);
    need_dgroup_ref = 1;
  }
  else {
    asm_puts((void *)0x34201192);
    asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + reg)->name));
    asm_puts((void *)0x34200fac);
    if ((char *)data_group_name == (char *)0x0 && data_group_name._2_2_ == 0) {
      pcVar1 = (char *)data_seg_name;
      iVar2 = data_seg_name._2_2_;
    }
    else {
      pcVar1 = (char *)data_group_name;
      iVar2 = data_group_name._2_2_;
    }
    asm_puts((char *)CONCAT22(iVar2,pcVar1));
    asm_puts((void *)0x34201198);
    asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + reg)->name));
    asm_puts((void *)0x34200eb0);
  }
  return;
}


/* ---- asm_emit_mov_reg_offset @ 136b:0f99  [inferred] ---- */
/* 'mov reg, offset label'. */

/* 'mov reg, offset label'. */

void __stdcall16far asm_emit_mov_reg_offset(int a1,long a2)

{
  asm_puts((void *)0x34201192);
  asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + a1)->name));
  asm_puts(s_mov_bx_offset_3420_1155 + 7);
  if ((char *)code_group_name != (char *)0x0 || code_group_name._2_2_ != 0) {
    asm_puts((char *)CONCAT22(code_group_name._2_2_,(char *)code_group_name));
    asm_putc(':');
  }
  asm_putc('@');
  asm_put_int(*(int *)((int)a2 + 0x12));
  asm_putc('\n');
  return;
}


/* ---- asm_emit_switch_indexed @ 136b:0ff6  [backend] ---- */
/* Back-end slot 11 (called through backend+44 = 3420:4F5A). */

/* Back-end slot 11 (called through backend+44 = 3420:4F5A). */

void __stdcall16far asm_emit_switch_indexed(int a1)

{
  asm_puts(s_jmp_word_ptr_cs__bx_3420_11a2);
  asm_put_signed_offset(a1);
  asm_puts((void *)0x342011b7);
  pending_code_size = pending_code_size + 4;
  return;
}


/* ---- asm_write_file_record @ 136b:1018  [verified] ---- */
/* Writes the source-file name/timestamp record as 'db' bytes. */

/* Writes the source-file name/timestamp record as 'db' bytes. */

void __cdecl16far asm_write_file_record(void)

{
  word wVar1;
  uint a1;
  int iVar2;
  long lVar3;
  char local_c;
  char cStack_b;
  char local_a;
  char cStack_9;
  char *local_8;
  
  a1 = strlen(cur_file_name);
  wVar1 = asm_open_segment;
  asm_open_segment = 0xffff;
  asm_puts((void *)0x34200e98);
  asm_put_hex_byte(0xe9);
  lVar3 = get_file_timestamp(cur_file_name);
  local_c = (char)lVar3;
  asm_put_hex_byte((int)local_c);
  cStack_b = (char)((ulong)lVar3 >> 8);
  asm_put_hex_byte((int)cStack_b);
  local_a = (char)((ulong)lVar3 >> 0x10);
  asm_put_hex_byte((int)local_a);
  cStack_9 = (char)((ulong)lVar3 >> 0x18);
  asm_put_hex_byte((int)cStack_9);
  asm_put_hex_byte(a1);
  local_8 = cur_file_name;
  do {
    iVar2 = 0;
    do {
      asm_put_hex_byte((int)*local_8);
      local_8 = (char *)CONCAT22(local_8._2_2_,(char *)local_8 + 1);
      if (*local_8 == '\0') {
        asm_puts((void *)0x34200eb0);
        asm_open_segment = wVar1;
        return;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x15);
    asm_puts((void *)0x34200ea3);
  } while( true );
}


/* ---- asm_emit_insn @ 136b:10c7  [backend] ---- */
/* Backend slot: prints one instruction; arg1 = Insn index (mnemonic table 3420:0B7C), arg2 = operand form. Was misnamed asm_emit_push_imm. */

/* Backend slot: prints one instruction; arg1 = Insn index (mnemonic table 3420:0B7C), arg2 =
   operand form. Was misnamed asm_emit_push_imm. */

void __stdcall16far asm_emit_insn(int insn,int form)

{
  int *piVar1;
  word a1;
  int iVar2;
  
  asm_putc('\t');
  a1 = insn_dst.value;
  if ((insn == 0x35) && (insn_dst.kind == 4)) {
    asm_putc('i');
  }
  else if ((insn == 0x23) && (form == 0x13)) {
    iVar2 = (int)((ulong)insn_dst.sym >> 0x10);
    if ((opt_model == 0) ||
       (((Node *)insn_dst.sym != (Node *)0x0 || iVar2 != 0 &&
        (*(char *)((int)&((Node *)insn_dst.sym)->left + 2) != '\x02')))) {
      asm_puts((void *)0x342011ba);
      asm_write_operand((InsnOperand *)&insn_dst,0x11);
      asm_putc('\n');
      goto LAB_136b_12d5;
    }
  }
  else {
    if ((insn == 0x2c) && (insn_dst.kind == 4)) {
      if (((int)insn_dst.value < 0x80) && (-0x81 < (int)insn_dst.value)) {
        asm_puts((void *)0x342010dc);
        asm_put_int(0x6a);
        asm_puts(s___push_immediate_3420_11c9);
        asm_puts((void *)0x342010db);
        asm_put_int(a1 & 0xff);
        asm_puts((void *)0x34200eb0);
        goto LAB_136b_1183;
      }
      asm_puts((void *)0x342010dc);
      asm_put_int(0x68);
      asm_puts(s___push_immediate_3420_11c9);
      asm_slot10_emit_word(a1);
      goto LAB_136b_12ae;
    }
    if ((insn == 0x3d) && ((func_type_flags & 8) == 0)) {
      asm_puts((void *)0x342011dc);
      pending_code_size = pending_code_size + 1;
    }
  }
  asm_puts((void *)CONCAT22(*(undefined2 *)(insn * 4 + 0xb7e),
                            (void *)*(undefined2 *)(insn * 4 + 0xb7c)));
  asm_putc('\t');
  if (insn == 0x21) {
LAB_136b_125d:
    if (insn_dst.kind != 4) {
      asm_put_segment_override((long)insn_dst.sym);
    }
    asm_write_operand((InsnOperand *)&insn_dst,0);
    if (insn == 0x21) {
      iVar2 = 4;
    }
    else {
      iVar2 = 2;
    }
    pending_code_size = pending_code_size + iVar2;
    piVar1 = (int *)(cur_segment * 2 + 0x744c);
    *piVar1 = *piVar1 + iVar2;
    goto override_jmp_136b_1330_case_10;
  }
  if (insn < 0x22) {
    if ((uint)insn < 0x12) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((char *)s_push_cs_call_near_ptr_3420_11f4 + 2 + insn * 2))
      {
      case 0x14947:
        asm_puts((void *)0x342011e5);
        asm_put_int(insn_dst.value);
        asm_puts((void *)0x342010ec);
LAB_136b_12ae:
        pending_code_size = pending_code_size + 3;
        return;
      case 0x14966:
override_jmp_136b_11f1_case_16:
        asm_putc('d');
        break;
      case 0x1496e:
        if (form == 0xc) goto override_jmp_136b_11f1_case_16;
      }
    }
  }
  else {
    if (insn == 0x3d) {
LAB_136b_1249:
      if (insn_src.kind != 0) {
        asm_put_int(insn_src.value);
      }
      goto override_jmp_136b_1330_case_10;
    }
    if (insn < 0x3e) {
      if (insn == 0x22) goto LAB_136b_125d;
      if (insn == 0x25) goto LAB_136b_1249;
      if ((insn == 0x35) && (insn_dst.kind == 4)) {
        asm_puts((void *)0x342011ed);
      }
    }
    else {
      if (insn == 0x3e) {
        asm_put_int(insn_src.value);
        asm_puts((void *)0x342011e9);
LAB_136b_12d5:
        pending_code_size = pending_code_size + 4;
        return;
      }
      if (insn == 0x45) {
        asm_put_int(insn_dst.value);
LAB_136b_1183:
        pending_code_size = pending_code_size + 2;
        return;
      }
    }
  }
  asm_write_operand((InsnOperand *)&insn_dst,form);
  if (insn_src.kind != 0) {
    asm_putc(',');
    if (insn == 0x41) {
      asm_putc('d');
    }
    asm_write_operand((InsnOperand *)&insn_src,form);
  }
  if (0x4e < (uint)insn) goto override_jmp_136b_1330_case_10;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((int)&reg_desc[0xc].busy + insn * 2)) {
  case 0x14a83:
    pending_code_size = pending_code_size + 1;
    if (form != 0x13) goto override_jmp_136b_1330_case_10;
    break;
  case 0x14a8f:
    if (insn_dst.kind != 1) goto override_jmp_136b_1330_case_36;
  case 0x14ab2:
override_jmp_136b_1330_case_37:
    pending_code_size = pending_code_size + 1;
    goto override_jmp_136b_1330_case_10;
  case 0x14a96:
override_jmp_136b_1330_case_36:
    if (((insn_src.kind == 4) && (insn_dst.kind == 1)) &&
       ((insn_dst.reg == 1 || (insn_dst.reg == 0xe)))) goto override_jmp_136b_1330_case_37;
    break;
  case 0x14ab8:
    pending_code_size = pending_code_size + 3;
  case 0x14ac4:
    goto override_jmp_136b_1330_case_10;
  }
  pending_code_size = pending_code_size + 2;
override_jmp_136b_1330_case_10:
  asm_putc('\n');
  return;
}


/* ---- asm_emit_call @ 136b:1422  [backend] ---- */
/* Back-end slot 16 (called through backend+64 = 3420:4F6E). */

/* Back-end slot 16 (called through backend+64 = 3420:4F6E). */

void __stdcall16far asm_emit_call(void *a1)

{
  strupr(a1);
  declare_runtime_helper(a1);
  regtrack_reset();
  pending_code_size = pending_code_size + 5;
  if (opt_model == 0) {
    asm_puts(s_push_cs_call_near_ptr_3420_11f4);
  }
  else if (opt_near_helpers == 0) {
    asm_puts(s_call_far_ptr_3420_120d);
  }
  else {
    asm_puts(s_push_cs_call_near_ptr_3420_11f4 + 9);
  }
  asm_puts(a1);
  asm_putc('\n');
  return;
}


/* ---- asm_write_operand @ 136b:1482  [inferred] ---- */
/* Writes one instruction operand (register, memory, immediate, label) as text. */

/* Writes one instruction operand (register, memory, immediate, label) as text. */

void asm_write_operand(InsnOperand *op,int width)

{
  uint uVar1;
  bool bVar2;
  
  bVar2 = false;
  uVar1 = op->kind - 1;
  if (4 < uVar1) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0x14a2)) {
  case 0x14b5c:
    asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + op->reg)->name));
    return;
  case 0x14b79:
    asm_put_int(op->value);
    if (width < 3) {
      pending_code_size = pending_code_size + 1;
      return;
    }
    break;
  case 0x14b8f:
    asm_puts(s_mov_bx_offset_3420_1155 + 8);
    asm_put_segment_override(CONCAT22(*(undefined2 *)((int)&op->sym + 2),*(undefined2 *)&op->sym));
    bVar2 = *(int *)&op->sym != 0 || *(int *)((int)&op->sym + 2) != 0;
    if (bVar2) {
                    /* WARNING: Load size is inaccurate */
      asm_put_symbol_name((void *)CONCAT22(*(undefined2 *)((int)&op->sym + 2),op->sym));
    }
    pending_code_size = pending_code_size + 2;
    goto asm_put_displacement;
  case 0x14bbc:
    asm_puts((void *)0x3420121c);
    asm_put_segment_override(CONCAT22(*(undefined2 *)((int)&op->sym + 2),*(undefined2 *)&op->sym));
    if (*(int *)&op->sym != 0 || *(int *)((int)&op->sym + 2) != 0) {
                    /* WARNING: Load size is inaccurate */
      asm_put_symbol_name((void *)CONCAT22(*(undefined2 *)((int)&op->sym + 2),op->sym));
    }
    break;
  case 0x14be4:
    if (width != 0) {
      if (width - 1U < 0x13) {
                    /* WARNING: Switch is manually overridden */
        switch((undefined4)*(undefined2 *)((width - 1U) * 2 + 0x154f)) {
        case 0x14c25:
          asm_puts((void *)0x34201039);
          break;
        case 0x14c2f:
          asm_puts((void *)0x34201049);
          break;
        case 0x14c39:
          asm_puts(s_dword_3420_1043);
          break;
        case 0x14c43:
          asm_puts(s_tbyte_3420_1221);
          break;
        case 0x14c4d:
          asm_puts((void *)0x3420104f);
          break;
        case 0x14c57:
          asm_puts((void *)0x34201227);
          break;
        case 0x14c61:
          goto override_jmp_136b_154a_case_2;
        }
      }
      else {
override_jmp_136b_154a_case_2:
        asm_puts((void *)0x3420103e);
      }
      asm_puts(s_push_cs_call_near_ptr_3420_11f4 + 0x13);
    }
    if (op->b1 == 0) {
      asm_put_segment_override(CONCAT22(*(undefined2 *)((int)&op->sym + 2),*(undefined2 *)&op->sym))
      ;
    }
    else {
      asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + op->b1)->name));
      asm_putc(':');
      pending_code_size = pending_code_size + 1;
    }
    if (*(int *)&op->sym == 0 && *(int *)((int)&op->sym + 2) == 0) {
      if ((op->reg == 0) && (op->b2 == 0)) {
        asm_putc('[');
        asm_put_int(op->value);
        asm_putc(']');
        break;
      }
      if (((int)op->value < -0x80) || (0x7f < (int)op->value)) goto LAB_136b_163e;
      if (op->value != 0) {
        pending_code_size = pending_code_size + 1;
      }
    }
    else {
                    /* WARNING: Load size is inaccurate */
      asm_put_symbol_name((void *)CONCAT22(*(undefined2 *)((int)&op->sym + 2),op->sym));
      bVar2 = true;
LAB_136b_163e:
      pending_code_size = pending_code_size + 2;
    }
    if ((op->reg != 0) || (op->b2 != 0)) {
      asm_putc('[');
      bVar2 = op->reg != 0;
      if (bVar2) {
        asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + op->reg)->name));
      }
      if (op->b2 != 0) {
        if (bVar2) {
          asm_putc('+');
        }
        asm_puts((char *)CONCAT22(0x3420,((RegDesc *)reg_desc + op->b2)->name));
        bVar2 = true;
      }
      if (op->value != 0) {
        if ((bVar2) && (0 < (int)op->value)) {
          asm_putc('+');
        }
        asm_put_int(op->value);
      }
      asm_putc(']');
      return;
    }
asm_put_displacement:
                    /* asm_write_operand: write '+disp' of the memory operand at SI - Writes the
                       operand's displacement with a sign. */
    if (op->value == 0) {
      return;
    }
    if ((bVar2) && (0 < (int)op->value)) {
      asm_putc('+');
    }
    asm_put_int(op->value);
    return;
  }
                    /* asm_write_operand common exit - Empty function. */
  pending_code_size = pending_code_size + 2;
  return;
}


/* ---- asm_put_segment_override @ 136b:16fc  [inferred] ---- */
/* Writes a segment override prefix for an operand when needed. */

/* Writes a segment override prefix for an operand when needed. */

void asm_put_segment_override(long a1)

{
  if (a1 != 0) {
    if (*(char *)((int)*(undefined4 *)((int)a1 + 0xc) + 4) == '\x11') {
      if ((char *)code_group_name == (char *)0x0 && code_group_name._2_2_ == 0) {
        return;
      }
      asm_puts((char *)CONCAT22(code_group_name._2_2_,(char *)code_group_name));
    }
    else {
      if ((*(char *)((int)a1 + 8) == '\x02') && (ds_not_dgroup != 0)) {
        return;
      }
      if ((*(char *)((int)a1 + 0x12) == '\x04') &&
         ((char *)bss_group_name != (char *)0x0 || bss_group_name._2_2_ != 0)) {
        asm_puts((char *)CONCAT22(bss_group_name._2_2_,(char *)bss_group_name));
      }
      else {
        if ((*(char *)((int)a1 + 0x12) != '\x02') && (*(char *)((int)a1 + 0x12) != '\x03')) {
          return;
        }
        if ((char *)data_group_name == (char *)0x0 && data_group_name._2_2_ == 0) {
          return;
        }
        asm_puts((char *)CONCAT22(data_group_name._2_2_,(char *)data_group_name));
      }
    }
    asm_putc(':');
  }
  return;
}


/* ---- asm_write_db_byte @ 136b:178e  [verified] ---- */
/* 'db n' line. */

/* 'db n' line. */

void __stdcall16far asm_write_db_byte(uchar a1)

{
  asm_write_text((void *)0x342010db);
  asm_write_int((uint)a1);
  asm_write_text((void *)0x34200eb0);
  return;
}


/* ---- asm_write_text @ 136b:17ae  [verified] ---- */
/* Writes text directly to the output (\n -> \r\n). */

/* Writes text directly to the output (\n -> \r\n). */

void asm_write_text(void *a1)

{
  void *pvVar1;
  
  while (pvVar1 = a1, *(char *)a1 != '\0') {
    if (*(char *)a1 == '\n') {
      out_putc('\r');
    }
    a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
    out_putc(*(char *)pvVar1);
  }
  return;
}


/* ---- asm_write_int @ 136b:17e0  [verified] ---- */
/* Writes a signed decimal integer directly. */

/* Writes a signed decimal integer directly. */

void asm_write_int(int a1)

{
  if (a1 == 0) {
    out_putc('0');
  }
  else {
    if (a1 < 0) {
      out_putc('-');
      a1 = -a1;
    }
    asm_write_uint_rec(a1);
  }
  return;
}


/* ---- asm_write_uint_rec @ 136b:1810  [verified] ---- */
/* Recursive unsigned decimal output. */

/* Recursive unsigned decimal output. */

void asm_write_uint_rec(int a1)

{
  if (a1 != 0) {
    asm_write_uint_rec((uint)a1 / 10);
    out_putc((char)((uint)a1 % 10) + '0');
  }
  return;
}


/* ---- asm_put_symbol_name @ 136b:183f  [inferred] ---- */
/* Writes a symbol's public name (uppercased when case-insensitive). */

/* Writes a symbol's public name (uppercased when case-insensitive). */

void asm_put_symbol_name(void *a1)

{
  int iVar1;
  void *pvVar2;
  undefined2 uVar3;
  char *local_6;
  
  uVar3 = (undefined2)((ulong)a1 >> 0x10);
  pvVar2 = (void *)a1;
  if (*(char *)((int)pvVar2 + 8) != '\x03') {
    if ((*(byte *)((int)pvVar2 + 9) & 0x80) != 0) {
      local_6 = *(char **)a1;
      while (*local_6 != '\0') {
        iVar1 = toupper((int)*local_6);
        asm_putc((uchar)iVar1);
        local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
      }
      return;
    }
    if (opt_underscores != 0) {
      asm_putc('_');
    }
  }
  asm_puts((void *)CONCAT22(*(undefined2 *)((int)pvVar2 + 2),*(void **)a1));
  return;
}

