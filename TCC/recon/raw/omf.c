/* omf.c - module in code segment 1891 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- omf_note_source_open @ 1891:000a  [inferred] ---- */
/* Records a source/include file (26-byte record, list 3420:747E) for line-number info. */

/* Records a source/include file (26-byte record, list 3420:747E) for line-number info. */

int __stdcall16far omf_note_source_open(char *name)

{
  OmfSource *pOVar1;
  undefined2 uVar2;
  OmfSource *local_6;
  
  if (omf_sources == (OmfSource *)0x0) {
    omf_sources = xalloc(0x1a);
    local_6 = omf_sources;
  }
  else {
    local_6 = xalloc(0x1a);
    *(undefined2 *)((int)&((OmfSource *)omf_sources_tail)->next + 2) = (int)((ulong)local_6 >> 0x10)
    ;
    *(OmfSource **)&omf_sources_tail->next = (OmfSource *)local_6;
  }
  uVar2 = (undefined2)((ulong)local_6 >> 0x10);
  pOVar1 = (OmfSource *)local_6;
  omf_sources_tail = local_6;
  *(undefined2 *)((int)&pOVar1->next + 2) = 0;
  *(undefined2 *)&local_6->next = 0;
  *(undefined2 *)((int)&pOVar1->name + 2) = name._2_2_;
  *(char **)&pOVar1->name = (char *)name;
  *(undefined2 *)((int)&pOVar1->lines_head + 2) = 0;
  *(undefined2 *)&pOVar1->lines_head = 0;
  *(undefined2 *)&pOVar1->field_0x8 = 0;
  *(undefined2 *)((int)&pOVar1->lines_tail + 2) = 0;
  *(undefined2 *)&pOVar1->lines_tail = 0;
  *(undefined2 *)((int)&pOVar1->alias + 2) = 0;
  *(undefined2 *)&pOVar1->alias = 0;
  omf_source_count = omf_source_count + 1;
  pOVar1->index = omf_source_count;
  pOVar1->written = 0;
  return pOVar1->index;
}


/* ---- omf_note_source_close @ 1891:00b8  [inferred] ---- */
/* Marks the end of a source file in the file list. */

/* Marks the end of a source file in the file list. */

int __stdcall16far omf_note_source_close(int index)

{
  OmfSource *pOVar1;
  word wVar2;
  OmfSource *pOVar3;
  undefined2 uVar4;
  OmfSource *pOVar5;
  undefined2 uVar6;
  OmfSource *pOVar7;
  undefined4 local_a;
  
  pOVar1 = omf_sources;
  while ((local_a._0_2_ = (OmfSource *)pOVar1, local_a._2_2_ = (int)((ulong)pOVar1 >> 0x10),
         (OmfSource *)local_a != (OmfSource *)0x0 || local_a._2_2_ != 0 &&
         (((OmfSource *)local_a)->index != index))) {
    pOVar1 = pOVar1->next;
  }
  if ((OmfSource *)local_a == (OmfSource *)0x0 && local_a._2_2_ == 0) {
    wVar2 = 0;
  }
  else {
    pOVar7 = xalloc(0x1a);
    uVar4 = (undefined2)((ulong)pOVar7 >> 0x10);
    pOVar3 = (OmfSource *)pOVar7;
    *(undefined2 *)((int)&((OmfSource *)omf_sources_tail)->next + 2) = uVar4;
    *(OmfSource **)&omf_sources_tail->next = pOVar3;
    omf_sources_tail = pOVar7;
    *(undefined2 *)((int)&pOVar3->next + 2) = 0;
    *(undefined2 *)&pOVar7->next = 0;
    uVar6 = *(undefined2 *)&((OmfSource *)local_a)->name;
    *(undefined2 *)((int)&pOVar3->name + 2) =
         *(undefined2 *)((int)&((OmfSource *)local_a)->name + 2);
    *(undefined2 *)&pOVar3->name = uVar6;
    local_a = pOVar1;
    while (uVar6 = (undefined2)((ulong)local_a >> 0x10), pOVar5 = (OmfSource *)local_a,
          *(int *)&pOVar5->alias != 0 || *(int *)((int)&pOVar5->alias + 2) != 0) {
      local_a = pOVar5->alias;
    }
    *(undefined2 *)((int)&pOVar3->alias + 2) = uVar6;
    *(OmfSource **)&pOVar3->alias = pOVar5;
    *(undefined2 *)((int)&pOVar3->lines_head + 2) = 0;
    *(undefined2 *)&pOVar3->lines_head = 0;
    *(undefined2 *)&pOVar3->field_0x8 = 0;
    *(undefined2 *)((int)&pOVar3->lines_tail + 2) = 0;
    *(undefined2 *)&pOVar3->lines_tail = 0;
    omf_source_count = omf_source_count + 1;
    pOVar3->index = omf_source_count;
    pOVar3->written = 0;
    wVar2 = pOVar3->index;
  }
  return wVar2;
}


/* ---- omf_add_line_number @ 1891:01a5  [inferred] ---- */
/* Adds a (line, code offset) pair for the current file. */

/* Adds a (line, code offset) pair for the current file. */

void __stdcall16far omf_add_line_number(int a1,int a2)

{
  int iVar1;
  int iVar2;
  OmfSource *pOVar3;
  undefined4 *puVar4;
  undefined2 *puVar5;
  undefined2 uVar6;
  int *piVar7;
  undefined2 *puVar8;
  undefined4 *local_10;
  int iStack_e;
  OmfSource *local_a;
  int iStack_8;
  
  pOVar3 = omf_sources;
  while( true ) {
    local_a = (OmfSource *)pOVar3;
    iStack_8 = (int)((ulong)pOVar3 >> 0x10);
    if ((local_a == (OmfSource *)0x0 && iStack_8 == 0) || (local_a->index == a1)) break;
    pOVar3 = pOVar3->next;
  }
  if (local_a != (OmfSource *)0x0 || iStack_8 != 0) {
    if (*(int *)(cur_segment * 4 + 0x7456) == 0 && *(int *)(cur_segment * 4 + 0x7458) == 0) {
      piVar7 = (int *)omf_new_data_block();
    }
    else {
      piVar7 = (int *)*(undefined4 *)(cur_segment * 4 + 0x746a);
    }
    iVar1 = ((int *)piVar7)[1];
    iVar2 = *piVar7;
    if (*(int *)&local_a->lines_tail != 0 || *(int *)((int)&local_a->lines_tail + 2) != 0) {
      if (*(int *)((int)(void *)local_a->lines_tail + 4) == a2) {
        return;
      }
      if ((uint)a2 < *(uint *)((int)(void *)local_a->lines_tail + 4)) {
        puVar4 = local_a->lines_head;
        while( true ) {
          local_10 = (undefined4 *)puVar4;
          iStack_e = (int)((ulong)puVar4 >> 0x10);
          if (local_10 == (undefined4 *)0x0 && iStack_e == 0) break;
          if (*(int *)(local_10 + 1) == a2) {
            return;
          }
          puVar4 = (undefined4 *)*puVar4;
        }
      }
    }
    puVar8 = xalloc(8);
    uVar6 = (undefined2)((ulong)puVar8 >> 0x10);
    puVar5 = (undefined2 *)puVar8;
    puVar5[1] = 0;
    *puVar8 = 0;
    if (*(int *)&local_a->lines_tail == 0 && *(int *)((int)&local_a->lines_tail + 2) == 0) {
      *(undefined2 *)((int)&local_a->lines_head + 2) = uVar6;
      *(undefined2 **)&local_a->lines_head = puVar5;
    }
    else {
      puVar8 = local_a->lines_tail;
      ((undefined2 *)puVar8)[1] = uVar6;
      *puVar8 = puVar5;
    }
    *(undefined2 *)((int)&local_a->lines_tail + 2) = uVar6;
    *(undefined2 **)&local_a->lines_tail = puVar5;
    *(int *)&local_a->field_0x8 = *(int *)&local_a->field_0x8 + 1;
    puVar5[2] = a2;
    puVar5[3] = iVar1 + iVar2;
  }
  return;
}


/* ---- omf_find_source @ 1891:02f1  [verified] ---- */
/* Finds the file record with a given index. */

/* Finds the file record with a given index. */

OmfSource * __stdcall16far omf_find_source(int index)

{
  OmfSource *pOVar1;
  OmfSource *local_6;
  int iStack_4;
  
  pOVar1 = omf_sources;
  while ((local_6 = (OmfSource *)pOVar1, iStack_4 = (int)((ulong)pOVar1 >> 0x10),
         local_6 != (OmfSource *)0x0 || iStack_4 != 0 && (local_6->index != index))) {
    pOVar1 = pOVar1->next;
  }
  return pOVar1;
}


/* ---- omf_write_file_info @ 1891:0330  [inferred] ---- */
/* Writes a source file's name/timestamp records. */

/* Writes a source file's name/timestamp records. */

void __stdcall16far omf_write_file_info(OmfSource *os)

{
  OmfSource *pOVar1;
  OmfSource *pOVar2;
  word wVar3;
  undefined2 uVar4;
  long lVar5;
  char local_a;
  char cStack_9;
  char local_8;
  char cStack_7;
  OmfSource *local_6;
  int iStack_4;
  
  wVar3 = 0;
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(-0x1800);
  uVar4 = (undefined2)((ulong)os >> 0x10);
  pOVar2 = (OmfSource *)os;
  if (*(int *)&pOVar2->alias != 0 || *(int *)((int)&pOVar2->alias + 2) != 0) {
    os = pOVar2->alias;
  }
  uVar4 = (undefined2)((ulong)os >> 0x10);
  pOVar2 = (OmfSource *)os;
  if (pOVar2->written == 0) {
    *omf_rec_ptr = '\0';
    omf_rec_ptr = omf_rec_ptr + 1;
                    /* WARNING: Load size is inaccurate */
    omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&pOVar2->name + 2),pOVar2->name));
                    /* WARNING: Load size is inaccurate */
    lVar5 = get_file_timestamp((char *)CONCAT22(*(undefined2 *)((int)&pOVar2->name + 2),pOVar2->name
                                               ));
    local_a = (char)lVar5;
    *omf_rec_ptr = local_a;
    omf_rec_ptr = omf_rec_ptr + 1;
    cStack_9 = (char)((ulong)lVar5 >> 8);
    *omf_rec_ptr = cStack_9;
    omf_rec_ptr = omf_rec_ptr + 1;
    local_8 = (char)((ulong)lVar5 >> 0x10);
    *omf_rec_ptr = local_8;
    omf_rec_ptr = omf_rec_ptr + 1;
    cStack_7 = (char)((ulong)lVar5 >> 0x18);
    *omf_rec_ptr = cStack_7;
    omf_rec_ptr = omf_rec_ptr + 1;
    for (pOVar1 = omf_sources; local_6 = (OmfSource *)pOVar1,
        iStack_4 = (int)((ulong)pOVar1 >> 0x10), local_6 != (OmfSource *)0x0 || iStack_4 != 0;
        pOVar1 = pOVar1->next) {
      if (wVar3 < local_6->written) {
        wVar3 = local_6->written;
      }
    }
    wVar3 = wVar3 + 1;
    pOVar2->written = wVar3;
  }
  else {
    wVar3 = omf_put_index(pOVar2->written);
  }
  omf_flush_record(CONCAT11((char)(wVar3 >> 8),0x88));
  return;
}


/* ---- omf_write_line_records @ 1891:041f  [inferred] ---- */
/* Writes LINNUM records for all files. */

/* Writes LINNUM records for all files. */

void __cdecl16near omf_write_line_records(void)

{
  OmfSource *pOVar1;
  undefined4 *puVar2;
  bool bVar3;
  int iVar4;
  undefined4 *local_a;
  uint uStack_8;
  undefined4 local_6;
  
  bVar3 = false;
  omf_source_count = 0;
  pOVar1 = omf_sources;
  while( true ) {
    local_6._0_2_ = (OmfSource *)pOVar1;
    local_6._2_2_ = (int)((ulong)pOVar1 >> 0x10);
    if ((OmfSource *)local_6 == (OmfSource *)0x0 && local_6._2_2_ == 0) break;
    if (*(int *)&((OmfSource *)local_6)->field_0x8 != 0) {
      bVar3 = true;
    }
    ((OmfSource *)local_6)->index = 0;
    pOVar1 = pOVar1->next;
  }
  if ((bVar3) || ((OmfSource *)omf_sources == (OmfSource *)0x0 && omf_sources._2_2_ == 0)) {
    local_6 = omf_sources;
    while( true ) {
      if ((OmfSource *)local_6 == (OmfSource *)0x0 && local_6._2_2_ == 0) break;
      if (*(int *)&((OmfSource *)local_6)->field_0x8 != 0) {
        omf_write_file_info(local_6);
        iVar4 = 0;
        work_buf[0] = (char)omf_seg_groups[0].grpdef;
        work_buf[1] = '\x01';
        omf_rec_ptr = (char *)work_buf + 2;
        puVar2 = ((OmfSource *)local_6)->lines_head;
        while( true ) {
          local_a = (undefined4 *)puVar2;
          uStack_8 = (uint)((ulong)puVar2 >> 0x10);
          if (((uint)local_a | uStack_8) == 0) break;
          if (999 < iVar4) {
            omf_flush_record(CONCAT11((char)(((uint)local_a | uStack_8) >> 8),0x94));
            work_buf[0] = (char)omf_seg_groups[0].grpdef;
            work_buf[1] = '\x01';
            omf_rec_ptr = (char *)work_buf + 2;
            iVar4 = 0;
          }
          omf_put_word(*(int *)(local_a + 1));
          omf_put_word(*(int *)((int)local_a + 6));
          puVar2 = (undefined4 *)*puVar2;
          iVar4 = iVar4 + 1;
        }
        omf_flush_record(0x94);
      }
      local_6 = local_6->next;
    }
  }
  else {
    omf_write_file_info(omf_sources);
  }
  return;
}


/* ---- omf_new_data_block @ 1891:0543  [verified] ---- */
/* Allocates a 0x40C-byte data/fixup block for the current segment. */

/* Allocates a 0x40C-byte data/fixup block for the current segment. */

long __cdecl16near omf_new_data_block(void)

{
  undefined4 uVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 uVar5;
  undefined2 *dest;
  
  dest = xalloc(0x40c);
  uVar3 = (undefined2)((ulong)dest >> 0x10);
  puVar2 = (undefined2 *)dest;
  setmem(dest,0xc,'\0');
  *dest = *(undefined2 *)(cur_segment * 2 + 0x744c);
  puVar2[5] = 0;
  puVar2[4] = 0;
  if (*(int *)(cur_segment * 4 + 0x7456) == 0 && *(int *)(cur_segment * 4 + 0x7458) == 0) {
    iVar4 = cur_segment * 4;
    *(undefined2 *)(iVar4 + 0x7458) = uVar3;
    *(undefined2 *)(iVar4 + 0x7456) = puVar2;
  }
  else {
    uVar1 = *(undefined4 *)(cur_segment * 4 + 0x746a);
    uVar5 = (undefined2)((ulong)uVar1 >> 0x10);
    iVar4 = (int)uVar1;
    *(undefined2 *)(iVar4 + 10) = uVar3;
    *(undefined2 *)(iVar4 + 8) = puVar2;
  }
  iVar4 = cur_segment * 4;
  *(undefined2 *)(iVar4 + 0x746c) = uVar3;
  *(undefined2 *)(iVar4 + 0x746a) = puVar2;
  return (long)dest;
}


/* ---- omf_dump_blocks_as_db @ 1891:05e8  [inferred] ---- */
/* Asm back end: writes queued data blocks as 'db' lines. */

/* Asm back end: writes queued data blocks as 'db' lines. */

void __cdecl16far omf_dump_blocks_as_db(void)

{
  char *pcVar1;
  undefined2 uVar2;
  uint uVar3;
  char *local_6;
  
  pcVar1 = string_pool_first;
  while (uVar2 = (undefined2)((ulong)pcVar1 >> 0x10), local_6 = (char *)pcVar1,
        pcVar1 != (char *)0x0) {
    uVar3 = 0;
    while( true ) {
      if (*(uint *)(local_6 + 2) <= uVar3) break;
      asm_write_db_byte(local_6[uVar3 + 0xc]);
      uVar3 = uVar3 + 1;
    }
    pcVar1 = *(char **)(local_6 + 8);
  }
  return;
}


/* ---- omf_add_fixup_entry @ 1891:0631  [verified] ---- */
/* Appends a fixup (target, kind) to the current segment's block. */

/* Appends a fixup (target, kind) to the current segment's block. */

void __stdcall16far omf_add_fixup_entry(int a1,Node *target)

{
  undefined2 uVar1;
  undefined4 uVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  long lVar5;
  undefined1 *puVar6;
  int local_6;
  undefined2 uStack_4;
  
  if (*(int *)(cur_segment * 4 + 0x7456) == 0 && *(int *)(cur_segment * 4 + 0x7458) == 0) {
    lVar5 = omf_new_data_block();
    local_6 = (int)lVar5;
    uStack_4 = (undefined2)((ulong)lVar5 >> 0x10);
  }
  else {
    uVar2 = *(undefined4 *)(cur_segment * 4 + 0x746a);
    local_6 = (int)uVar2;
    uStack_4 = (undefined2)((ulong)uVar2 >> 0x10);
  }
  if (a1 == 7) {
    if (*(uint *)(local_6 + 2) < 0x3fd) goto LAB_1891_068d;
  }
  else if (*(uint *)(local_6 + 2) < 0x3ff) goto LAB_1891_068d;
  lVar5 = omf_new_data_block();
  local_6 = (int)lVar5;
  uStack_4 = (undefined2)((ulong)lVar5 >> 0x10);
LAB_1891_068d:
  puVar6 = xalloc(0xc);
  puVar4 = (undefined1 *)puVar6;
  uVar3 = (undefined2)((ulong)puVar6 >> 0x10);
  *puVar6 = (undefined1)a1;
  *(undefined2 *)(puVar4 + 2) = *(undefined2 *)(local_6 + 2);
  *(undefined2 *)(puVar4 + 6) = target._2_2_;
  *(Node **)(puVar4 + 4) = (Node *)target;
  uVar1 = *(undefined2 *)(local_6 + 4);
  *(undefined2 *)(puVar4 + 10) = *(undefined2 *)(local_6 + 6);
  *(undefined2 *)(puVar4 + 8) = uVar1;
  *(undefined2 *)(local_6 + 6) = uVar3;
  *(int *)(local_6 + 4) = (int)puVar4;
  return;
}


/* ---- obj_slot00_begin_proc @ 1891:06ed  [backend,inferred] ---- */
/* Writes debug info when -v. */

/* Writes debug info when -v. */

void obj_slot00_begin_proc(void)

{
  if (opt_debug_info != 0) {
    omf_write_comment_e7();
  }
  return;
}


/* ---- obj_write_header @ 1891:06f8  [] ---- */
/* Writes THEADR + COMENT translator record 'TC86 Borland Turbo C 2.0'. */

/* Writes THEADR + COMENT translator record 'TC86 Borland Turbo C 2.0'. */

void __stdcall16far obj_write_header(void *a1)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 in_AX;
  undefined1 uVar4;
  int iVar3;
  int iVar5;
  int iVar6;
  word local_4;
  
  uVar4 = (undefined1)((uint)in_AX >> 8);
  omf_rec_ptr = (char *)work_buf;
  omf_put_name(a1);
  omf_flush_record(CONCAT11(uVar4,0x80));
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(0);
  uVar4 = 0x1c;
  omf_put_name(s_TC86_Borland_Turbo_C_2_0_3420_1c79);
  omf_flush_record(CONCAT11(uVar4,0x88));
  local_4 = 6;
  if (separate_bss == 0) {
    omf_seg_groups[3].segdef = 2;
    bss_group_name._2_2_ = 0;
    bss_group_name._0_2_ = (char *)0x0;
  }
  else {
    local_4 = 8;
    omf_seg_groups[3].segdef = 3;
  }
  omf_seg_groups[0].grpdef = 0;
  omf_seg_groups[1].grpdef = 0;
  omf_seg_groups[3].grpdef = 0;
  if ((char *)code_group_name != (char *)0x0 || code_group_name._2_2_ != 0) {
    omf_seg_groups[0].grp_lname = local_4;
    local_4 = local_4 + 1;
  }
  omf_seg_groups[0].in_group = (char *)code_group_name != (char *)0x0 || code_group_name._2_2_ != 0;
  if ((char *)data_group_name != (char *)0x0 || data_group_name._2_2_ != 0) {
    omf_seg_groups[1].grp_lname = local_4;
    local_4 = local_4 + 1;
  }
  omf_seg_groups[1].in_group = (char *)data_group_name != (char *)0x0 || data_group_name._2_2_ != 0;
  if ((char *)bss_group_name != (char *)0x0 || bss_group_name._2_2_ != 0) {
    omf_seg_groups[3].grp_lname = local_4;
  }
  omf_seg_groups[3].in_group = (char *)bss_group_name != (char *)0x0 || bss_group_name._2_2_ != 0;
  local_4 = 1;
  for (iVar6 = 1; iVar6 < 5; iVar6 = iVar6 + 1) {
    if (*(char *)(iVar6 * 10 + 0x1c03) != '\0') {
      for (iVar5 = iVar6; iVar5 < 5; iVar5 = iVar5 + 1) {
        if ((*(char *)(iVar5 * 10 + 0x1c03) != '\0') && (*(int *)(iVar5 * 10 + 0x1c04) == 0)) {
          puVar1 = (undefined2 *)*(undefined4 *)(iVar6 * 10 + 0x1bfe);
          puVar2 = (undefined2 *)*(undefined4 *)(iVar5 * 10 + 0x1bfe);
          iVar3 = strcmp((char *)CONCAT22(((undefined2 *)puVar1)[1],(char *)*puVar1),
                         (char *)CONCAT22(((undefined2 *)puVar2)[1],(char *)*puVar2));
          if (iVar3 == 0) {
            *(int *)(iVar5 * 10 + 0x1c04) = local_4;
          }
        }
      }
      local_4 = local_4 + 1;
    }
  }
  omf_seg_groups[2].grpdef = omf_seg_groups[1].grpdef;
  return;
}


/* ---- omf_write_source_comment @ 1891:089b  [verified] ---- */
/* COMENT (88h) record with the source file name and timestamp. */

/* COMENT (88h) record with the source file name and timestamp. */

void __cdecl16far omf_write_source_comment(void)

{
  uint uVar1;
  long lVar2;
  uchar *local_a;
  uchar uStack_3;
  
  uVar1 = strlen((char *)cur_file_name);
  omf_begin_record(CONCAT11((char)(uVar1 >> 8),0x88),uVar1 + 8);
  omf_out_byte('\0');
  omf_out_byte(0xe9);
  lVar2 = get_file_timestamp((char *)cur_file_name);
  uStack_3 = (uchar)((ulong)lVar2 >> 0x18);
  omf_out_byte((uchar)lVar2);
  omf_out_byte((uchar)((ulong)lVar2 >> 8));
  omf_out_byte((uchar)((ulong)lVar2 >> 0x10));
  omf_out_byte(uStack_3);
  omf_out_byte((uchar)uVar1);
  local_a = cur_file_name;
  while (*local_a != '\0') {
    omf_out_byte(*local_a);
    local_a = (uchar *)CONCAT22(local_a._2_2_,(uchar *)local_a + 1);
  }
  omf_end_record();
  return;
}


/* ---- obj_end_module @ 1891:0922  [backend] ---- */
/* Back-end slot 4 (called through backend+16 = 3420:4F3E). */

/* Back-end slot 4 (called through backend+16 = 3420:4F3E). */

void __cdecl16far obj_end_module(void)

{
  Symbol **ppSVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  Type *t;
  Symbol *pSVar4;
  Tag *pTVar5;
  word wVar6;
  uint uVar7;
  int iVar8;
  undefined1 uVar11;
  uint uVar9;
  word wVar10;
  Type *pTVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  undefined2 uStack_c;
  Symbol *local_a;
  uint uStack_8;
  Tag *local_6;
  int iStack_4;
  
  omf_rec_ptr = (char *)work_buf;
  uVar11 = 0xe9;
  omf_put_word(-0x1700);
  omf_flush_record(CONCAT11(uVar11,0x88));
  if (opt_debug_info != 0) {
    omf_rec_ptr = (char *)work_buf;
    uVar11 = 0xea;
    omf_put_word(-0x1600);
    *omf_rec_ptr = '\x01';
    omf_rec_ptr = omf_rec_ptr + 1;
    *omf_rec_ptr = opt_underscores << 3 | opt_model;
    omf_rec_ptr = omf_rec_ptr + 1;
    omf_flush_record(CONCAT11(uVar11,0x88));
  }
  work_buf[0] = '\0';
  omf_rec_ptr = (char *)work_buf + 1;
  omf_put_name((char *)CONCAT22(code_seg_name._2_2_,(char *)code_seg_name));
  omf_put_name((char *)CONCAT22(code_class._2_2_,(char *)code_class));
  omf_put_name((char *)CONCAT22(data_seg_name._2_2_,(char *)data_seg_name));
  omf_put_name((char *)CONCAT22(data_class._2_2_,(char *)data_class));
  if (separate_bss != 0) {
    omf_put_name((char *)CONCAT22(bss_seg_name._2_2_,(char *)bss_seg_name));
    omf_put_name((char *)CONCAT22(bss_class._2_2_,(char *)bss_class));
  }
  if ((char *)code_group_name != (char *)0x0 || code_group_name._2_2_ != 0) {
    omf_put_name((char *)CONCAT22(code_group_name._2_2_,(char *)code_group_name));
  }
  if ((char *)data_group_name != (char *)0x0 || data_group_name._2_2_ != 0) {
    omf_put_name((char *)CONCAT22(data_group_name._2_2_,(char *)data_group_name));
  }
  uVar7 = (uint)(char *)bss_group_name | bss_group_name._2_2_;
  if (uVar7 != 0) {
    omf_put_name((char *)CONCAT22(bss_group_name._2_2_,(char *)bss_group_name));
  }
  omf_flush_record(CONCAT11((char)(uVar7 >> 8),0x96));
  if ((char)(CARRY2(data_size,string_pool_size) + CARRY2(data_size + string_pool_size,bss_size)) !=
      '\0') {
    fatal(0x1f);
  }
  segdef_records[0].seg_len = code_offset;
  segdef_records[2].seg_len = bss_size;
  segdef_records[1].seg_len = data_size + string_pool_size;
  omf_write_raw_record(segdef_records);
  omf_write_raw_record(segdef_records + 1);
  if (separate_bss != 0) {
    omf_write_raw_record(segdef_records + 2);
  }
  for (iVar13 = 1; iVar13 < 5; iVar13 = iVar13 + 1) {
    if (*(char *)(iVar13 * 10 + 0x1c03) != '\0') {
      work_buf[0] = *(char *)(iVar13 * 10 + 0x1c06);
      iVar8 = CONCAT11(0x34,work_buf[0]);
      omf_rec_ptr = (char *)work_buf + 1;
      for (iVar15 = iVar13; iVar15 < 5; iVar15 = iVar15 + 1) {
        iVar8 = 0x3420;
        if (*(char *)(iVar15 * 10 + 0x1c03) != '\0') {
          puVar2 = (undefined2 *)*(undefined4 *)(iVar13 * 10 + 0x1bfe);
          puVar3 = (undefined2 *)*(undefined4 *)(iVar15 * 10 + 0x1bfe);
          iVar8 = strcmp((char *)CONCAT22(((undefined2 *)puVar2)[1],(char *)*puVar2),
                         (char *)CONCAT22(((undefined2 *)puVar3)[1],(char *)*puVar3));
          if (iVar8 == 0) {
            *omf_rec_ptr = -1;
            omf_rec_ptr = omf_rec_ptr + 1;
            *omf_rec_ptr = *(char *)(iVar15 * 10 + 0x1c02);
            omf_rec_ptr = omf_rec_ptr + 1;
            iVar8 = 0x3420;
            *(undefined1 *)(iVar15 * 10 + 0x1c03) = 0;
          }
        }
      }
      omf_flush_record(CONCAT11((char)((uint)iVar8 >> 8),0x9a));
    }
  }
  omf_rec_ptr = (char *)work_buf;
  uVar14 = 1;
  uVar7 = (uint)((ulong)file_scope.symbols >> 0x10);
  local_a = (Symbol *)file_scope.symbols;
  while (uVar9 = (uint)local_a | uVar7, uVar9 != 0) {
    if ((local_a->sclass == 2) && (local_a->uses != 0)) {
      local_a->offset = uVar14;
      uVar14 = uVar14 + 1;
      omf_put_symbol_name((Symbol *)CONCAT22(uVar7,local_a));
      *omf_rec_ptr = '\0';
      omf_rec_ptr = omf_rec_ptr + 1;
      uVar11 = (undefined1)(uVar9 >> 8);
      if (opt_debug_info == 0) {
        if ((uVar14 & 0x7f) != 0) goto LAB_1891_0c04;
        omf_flush_record(CONCAT11(uVar11,0x8c));
      }
      else {
        omf_flush_record(CONCAT11(uVar11,0x8c));
                    /* WARNING: Load size is inaccurate */
        omf_write_type_debug
                  ((Type *)CONCAT22(*(undefined2 *)((int)&local_a->type + 2),local_a->type));
        omf_rec_ptr = (char *)work_buf;
        omf_put_word(-0x2000);
        iVar13 = omf_put_index(*(int *)&((Type *)local_a->type + 1)->base);
        omf_flush_record(CONCAT11((char)((uint)iVar13 >> 8),0x88));
      }
      omf_rec_ptr = (char *)work_buf;
    }
LAB_1891_0c04:
    ppSVar1 = &local_a->next;
    uVar7 = (uint)((ulong)*ppSVar1 >> 0x10);
    local_a = (Symbol *)*ppSVar1;
  }
  if (float_used == 0) {
    uVar11 = 0;
    pSVar4 = file_scope.symbols;
    if ((int)uVar14 < 2) goto LAB_1891_0d83;
  }
  else {
    uVar11 = 0x1c;
    omf_put_name(s___turboFloat_3420_1c93);
    *omf_rec_ptr = '\0';
    omf_rec_ptr = omf_rec_ptr + 1;
  }
  omf_flush_record(CONCAT11(uVar11,0x8c));
  pSVar4 = file_scope.symbols;
LAB_1891_0d83:
  while( true ) {
    wVar6 = data_size;
    local_a = (Symbol *)pSVar4;
    uStack_8 = (uint)((ulong)pSVar4 >> 0x10);
    if (local_a == (Symbol *)0x0 && uStack_8 == 0) break;
    if (local_a->sclass == 1) {
      work_buf[0] = *(char *)((char)local_a->segkind * 10 + 0x1c04);
      work_buf[1] = *(char *)((char)local_a->segkind * 10 + 0x1c02);
      omf_rec_ptr = (char *)work_buf + 2;
      wVar10 = CONCAT11(0x34,work_buf[1]);
      if (local_a->segkind == 3) {
        local_a->offset = local_a->offset + data_size;
        wVar10 = wVar6;
      }
      uVar11 = (undefined1)(wVar10 >> 8);
      omf_put_symbol_name(pSVar4);
      omf_put_word(local_a->offset);
      *omf_rec_ptr = '\0';
      omf_rec_ptr = omf_rec_ptr + 1;
      omf_flush_record(CONCAT11(uVar11,0x90));
      if (opt_debug_info != 0) {
        t = local_a->type;
        pTVar12 = (Type *)t;
        uStack_c = (undefined2)((ulong)t >> 0x10);
        omf_write_type_debug(t);
        omf_rec_ptr = (char *)work_buf;
        omf_put_word(-0x1f00);
        iVar13 = omf_put_index(*(int *)&(pTVar12 + 1)->base);
        if ((pTVar12->kind == TK_KIND_11) && ((local_a->flags & 0x40) != 0)) {
          if ((pTVar12->flags & 7) == 3) {
            iVar13 = 0x98;
          }
          else {
            iVar13 = 0x18;
          }
          *omf_rec_ptr = (char)iVar13;
        }
        else {
          *omf_rec_ptr = '\0';
        }
        omf_rec_ptr = omf_rec_ptr + 1;
        omf_flush_record(CONCAT11((char)((uint)iVar13 >> 8),0x88));
      }
    }
    else if ((local_a->sclass == 3) && (local_a->segkind == 3)) {
      local_a->offset = local_a->offset + data_size;
    }
    pSVar4 = local_a->next;
  }
  if (opt_debug_info != 0) {
    iVar13 = (int)((ulong)file_scope.symbols >> 0x10);
    local_a = (Symbol *)file_scope.symbols;
    while (local_a != (Symbol *)0x0 || iVar13 != 0) {
      if (local_a->sclass == 3) {
                    /* WARNING: Load size is inaccurate */
        omf_write_type_debug
                  ((Type *)CONCAT22(*(undefined2 *)((int)&local_a->type + 2),local_a->type));
      }
      ppSVar1 = &local_a->next;
      iVar13 = (int)((ulong)*ppSVar1 >> 0x10);
      local_a = (Symbol *)*ppSVar1;
    }
    omf_rec_ptr = (char *)work_buf;
    omf_put_word(-0x1a00);
    uVar14 = 1;
    uVar7 = (uint)((ulong)file_scope.symbols >> 0x10);
    local_a = (Symbol *)file_scope.symbols;
    while (pSVar4 = file_scope.symbols, ((uint)local_a | uVar7) != 0) {
      if (local_a->sclass == 3) {
        if ((uVar14 & 0x3f) == 0) {
          omf_flush_record(CONCAT11((char)(((uint)local_a | uVar7) >> 8),0x88));
          omf_rec_ptr = (char *)work_buf;
          omf_put_word(-0x1a00);
          uVar14 = 1;
        }
        omf_write_symbol_debug((Symbol *)CONCAT22(uVar7,local_a));
        uVar14 = uVar14 + 1;
      }
      ppSVar1 = &local_a->next;
      uVar7 = (uint)((ulong)*ppSVar1 >> 0x10);
      local_a = (Symbol *)*ppSVar1;
    }
    while( true ) {
      local_a = (Symbol *)pSVar4;
      uStack_8 = (uint)((ulong)pSVar4 >> 0x10);
      pTVar5 = file_scope.tags;
      if (((uint)local_a | uStack_8) == 0) break;
      if ((local_a->sclass == 8) && (*(int *)&((Type *)local_a->type + 1)->base != 0)) {
        if ((uVar14 & 0x3f) == 0) {
          omf_flush_record(CONCAT11((char)(((uint)local_a | uStack_8) >> 8),0x88));
          omf_rec_ptr = (char *)work_buf;
          omf_put_word(-0x1a00);
          uVar14 = 1;
        }
        uVar14 = uVar14 + 1;
                    /* WARNING: Load size is inaccurate */
        omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_a->name + 2),pSVar4->name));
        omf_put_index(*(int *)&((Type *)local_a->type + 1)->base);
        *omf_rec_ptr = '\x06';
        omf_rec_ptr = omf_rec_ptr + 1;
      }
      pSVar4 = local_a->next;
    }
    while( true ) {
      local_6 = (Tag *)pTVar5;
      iStack_4 = (int)((ulong)pTVar5 >> 0x10);
      if (local_6 == (Tag *)0x0 && iStack_4 == 0) break;
      if (((*(int *)&local_6->type != 0 || *(int *)((int)&local_6->type + 2) != 0) &&
          (*(int *)&((Type *)local_6->type + 1)->base != 0)) &&
         (uVar7 = *(uint *)&local_6->name | *(uint *)((int)&local_6->name + 2), uVar7 != 0)) {
        if ((uVar14 & 0x3f) == 0) {
          omf_flush_record(CONCAT11((char)(uVar7 >> 8),0x88));
          omf_rec_ptr = (char *)work_buf;
          omf_put_word(-0x1a00);
          uVar14 = 1;
        }
                    /* WARNING: Load size is inaccurate */
        omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_6->name + 2),local_6->name));
        omf_put_index(*(int *)&((Type *)local_6->type + 1)->base);
        *omf_rec_ptr = '\a';
        omf_rec_ptr = omf_rec_ptr + 1;
        uVar14 = uVar14 + 1;
      }
      pTVar5 = pTVar5->next;
    }
    if (1 < (int)uVar14) {
      omf_flush_record(0x88);
    }
  }
  omf_write_segment_data(2);
  omf_write_segment_data(3);
  omf_write_segment_data(1);
  omf_write_line_records();
  omf_write_raw_record(modend_record);
  return;
}


/* ---- omf_write_symbol_debug @ 1891:0f66  [inferred] ---- */
/* Debug record for one symbol. */

/* Debug record for one symbol. */

void omf_write_symbol_debug(Symbol *sym)

{
  Symbol *pSVar1;
  undefined2 uVar2;
  char local_3;
  
  local_3 = '\0';
  uVar2 = (undefined2)((ulong)sym >> 0x10);
  pSVar1 = (Symbol *)sym;
  if (((Type *)pSVar1->type)->kind == TK_KIND_11) {
    if (opt_asm_output != 0) {
      return;
    }
    if ((pSVar1->flags & 0x40) != 0) {
      if ((((Type *)pSVar1->type)->flags & 7) == 3) {
        local_3 = -0x68;
      }
      else {
        local_3 = '\x18';
      }
    }
  }
                    /* WARNING: Load size is inaccurate */
  omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&pSVar1->name + 2),sym->name));
  omf_put_index(*(int *)&((Type *)pSVar1->type + 1)->base);
  *omf_rec_ptr = local_3;
  omf_rec_ptr = omf_rec_ptr + 1;
  *omf_rec_ptr = *(char *)((char)pSVar1->segkind * 10 + 0x1c04);
  omf_rec_ptr = omf_rec_ptr + 1;
  *omf_rec_ptr = *(char *)((char)pSVar1->segkind * 10 + 0x1c02);
  omf_rec_ptr = omf_rec_ptr + 1;
  omf_put_word(pSVar1->offset);
  return;
}


/* ---- omf_write_type_debug @ 1891:102f  [inferred] ---- */
/* Recursive debug record for a type (structs, arrays, pointers). */

/* Recursive debug record for a type (structs, arrays, pointers). */

void omf_write_type_debug(Type *t)

{
  word wVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  byte bVar5;
  Type *pTVar6;
  Tag *pTVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  Tag *pTStack_e;
  int iStack_a;
  char *local_6;
  undefined2 local_4;
  
  uVar8 = (undefined2)((ulong)t >> 0x10);
  pTVar6 = (Type *)t;
  if (*(int *)&(pTVar6 + 1)->base != 0) {
    return;
  }
  local_4 = 0x3420;
  local_6 = (char *)s_TC86_Borland_Turbo_C_2_0_3420_1c79 + 0x19;
  *(word *)&(pTVar6 + 1)->base = omf_next_type_index;
  wVar1 = omf_next_type_index + 1;
  uVar3 = (int)(char)pTVar6->kind - 7;
  if (0xc < uVar3) {
LAB_1891_12a3:
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((char *)s_s__label_byte_3420_1061 + 0xd + uVar3 * 2)) {
  case 0x19998:
    pTStack_e = pTVar6->tag;
    uVar9 = (undefined2)((ulong)pTStack_e >> 0x10);
    omf_next_type_index = wVar1;
    *(undefined2 *)((int)&((Tag *)pTStack_e)->type + 2) = uVar8;
    *(Type **)&((Tag *)pTStack_e)->type = pTVar6;
    omf_write_member_types(pTStack_e);
    break;
  case 0x199d3:
    pTStack_e = pTVar6->tag;
    uVar9 = (undefined2)((ulong)pTStack_e >> 0x10);
    pTVar7 = (Tag *)pTStack_e;
    omf_next_type_index = wVar1;
    *(undefined2 *)((int)&pTVar7->type + 2) = uVar8;
    *(Type **)&pTVar7->type = pTVar6;
    if (pTVar7->kind == 1) {
      iStack_a = 0x1e;
    }
    else {
      iStack_a = 0x1f;
    }
    omf_write_struct_debug(pTStack_e,iStack_a);
    break;
  case 0x19a0c:
                    /* WARNING: Load size is inaccurate */
    omf_next_type_index = wVar1;
    omf_write_type_debug((Type *)CONCAT22(*(undefined2 *)((int)&pTVar6->base + 2),t->base));
    goto LAB_1891_1112;
  case 0x19a1b:
    goto LAB_1891_12a3;
  }
  uVar9 = (undefined2)((ulong)pTStack_e >> 0x10);
  pTVar7 = (Tag *)pTStack_e;
  if (*(int *)&pTVar7->name != 0 || *(int *)((int)&pTVar7->name + 2) != 0) {
    local_4 = (undefined2)((ulong)pTVar7->name >> 0x10);
    local_6 = (char *)pTVar7->name;
  }
LAB_1891_1112:
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(-0x1d00);
  omf_put_index(*(int *)&(pTVar6 + 1)->base);
  omf_put_name((char *)CONCAT22(local_4,local_6));
  iVar4 = type_sizeof(t);
  omf_put_word(iVar4);
  uVar3 = (int)(char)pTVar6->kind - 7;
  if (0xc < uVar3) goto override_jmp_1891_1158_case_1;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((char *)s_mov_bx_offset_3420_1155 + 8 + uVar3 * 2)) {
  case 0x19a87:
    *omf_rec_ptr = '\"';
    omf_rec_ptr = omf_rec_ptr + 1;
    *omf_rec_ptr = '\0';
    omf_rec_ptr = omf_rec_ptr + 1;
    omf_put_word(-0x8000);
    uVar3 = 0x7fff;
    omf_put_word(0x7fff);
    omf_next_type_index = omf_next_type_index + 1;
    break;
  case 0x19ab2:
    uVar3 = CONCAT11((char)(uVar3 >> 8),(char)iStack_a);
    *omf_rec_ptr = (char)iStack_a;
    omf_rec_ptr = omf_rec_ptr + 1;
    break;
  case 0x19ac2:
    *omf_rec_ptr = '\x1a';
    goto LAB_1891_11f8;
  case 0x19acf:
    *omf_rec_ptr = '\x15';
    omf_rec_ptr = omf_rec_ptr + 1;
    iVar4 = omf_put_index(*(int *)&((Type *)t->base + 1)->base);
    uVar3 = CONCAT11((char)((uint)iVar4 >> 8),pTVar6->flags) & 0xff0f;
    *omf_rec_ptr = (char)uVar3;
    omf_rec_ptr = omf_rec_ptr + 1;
    break;
  case 0x19afd:
    *omf_rec_ptr = '\x17';
LAB_1891_11f8:
    omf_rec_ptr = omf_rec_ptr + 1;
    uVar3 = omf_put_index(*(int *)&((Type *)t->base + 1)->base);
    break;
  case 0x19b18:
    *omf_rec_ptr = '\x16';
    omf_rec_ptr = omf_rec_ptr + 1;
    omf_put_index(*(int *)&((Type *)t->base + 1)->base);
    uVar3 = 0;
    *omf_rec_ptr = (pTVar6->flags & 0xf) == 6;
    omf_rec_ptr = omf_rec_ptr + 1;
    break;
  case 0x19b53:
    bVar2 = pTVar6->flags & 3;
    if ((pTVar6->flags & 0x28) != 0) {
      bVar2 = bVar2 | 4;
    }
    *omf_rec_ptr = '#';
    omf_rec_ptr = omf_rec_ptr + 1;
    iVar4 = omf_put_index(*(int *)&((Type *)t->base + 1)->base);
    bVar5 = (byte)((uint)iVar4 >> 8);
    *omf_rec_ptr = bVar2;
    omf_rec_ptr = omf_rec_ptr + 1;
    if ((pTVar6->flags & 0x80) == 0) {
      uVar3 = (uint)bVar5 << 8;
    }
    else {
      uVar3 = CONCAT11(bVar5,1);
    }
    *omf_rec_ptr = (char)uVar3;
    omf_rec_ptr = omf_rec_ptr + 1;
  }
override_jmp_1891_1158_case_1:
  omf_flush_record(CONCAT11((char)(uVar3 >> 8),0x88));
  return;
}


/* ---- omf_write_member_types @ 1891:12a9  [inferred] ---- */
/* Writes debug types of a struct's members. */

/* Writes debug types of a struct's members. */

void omf_write_member_types(Tag *tag)

{
  Member **ppMVar1;
  Member *pMVar2;
  int iVar3;
  char cVar4;
  undefined2 uVar5;
  Member *local_6;
  int iStack_4;
  
  uVar5 = (undefined2)((ulong)tag >> 0x10);
  pMVar2 = ((Tag *)tag)->members;
  iVar3 = (int)((ulong)pMVar2 >> 0x10);
  local_6 = (Member *)pMVar2;
  while (local_6 != (Member *)0x0 || iVar3 != 0) {
                    /* WARNING: Load size is inaccurate */
    omf_write_type_debug((Type *)CONCAT22(*(undefined2 *)((int)&local_6->type + 2),local_6->type));
    ppMVar1 = &local_6->next;
    iVar3 = (int)((ulong)*ppMVar1 >> 0x10);
    local_6 = (Member *)*ppMVar1;
  }
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(-0x1c00);
  pMVar2 = ((Tag *)tag)->members;
  while (local_6 = (Member *)pMVar2, iStack_4 = (int)((ulong)pMVar2 >> 0x10),
        local_6 != (Member *)0x0 || iStack_4 != 0) {
    if ((char *)work_buf + 0xd9 < omf_rec_ptr) {
      omf_flush_record(CONCAT11((char)((uint)omf_rec_ptr >> 8),0x88));
      omf_rec_ptr = (char *)work_buf;
      omf_put_word(-0x1c00);
    }
    if (*(int *)&local_6->next == 0 && *(int *)((int)&local_6->next + 2) == 0) {
      cVar4 = -0x80;
    }
    else {
      cVar4 = '\0';
    }
    *omf_rec_ptr = cVar4;
    omf_rec_ptr = omf_rec_ptr + 1;
                    /* WARNING: Load size is inaccurate */
    omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_6->name + 2),pMVar2->name));
    omf_put_word(local_6->offset);
    pMVar2 = local_6->next;
  }
  omf_flush_record(0x88);
  return;
}


/* ---- omf_write_struct_debug @ 1891:1373  [inferred] ---- */
/* Debug record for a struct/union layout. */

/* Debug record for a struct/union layout. */

void omf_write_struct_debug(Tag *tag,int kind)

{
  Member **ppMVar1;
  Member *pMVar2;
  Type *pTVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined2 uVar8;
  Member *local_8;
  int iStack_6;
  char local_4;
  
  iVar7 = 0;
  iVar6 = 0;
  uVar8 = (undefined2)((ulong)tag >> 0x10);
  pMVar2 = ((Tag *)tag)->members;
  iVar5 = (int)((ulong)pMVar2 >> 0x10);
  local_8 = (Member *)pMVar2;
  while (local_8 != (Member *)0x0 || iVar5 != 0) {
                    /* WARNING: Load size is inaccurate */
    omf_write_type_debug((Type *)CONCAT22(*(undefined2 *)((int)&local_8->type + 2),local_8->type));
    ppMVar1 = &local_8->next;
    iVar5 = (int)((ulong)*ppMVar1 >> 0x10);
    local_8 = (Member *)*ppMVar1;
  }
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(-0x1e00);
  pMVar2 = ((Tag *)tag)->members;
  while (local_8 = (Member *)pMVar2, iStack_6 = (int)((ulong)pMVar2 >> 0x10),
        local_8 != (Member *)0x0 || iStack_6 != 0) {
    if (kind == 0x1e) {
      if (local_8->offset != iVar7) {
        local_4 = (char)local_8->offset - (char)iVar7;
        *omf_rec_ptr = local_4 * '\b' - (char)iVar6;
        omf_rec_ptr = omf_rec_ptr + 1;
        *omf_rec_ptr = '\0';
        omf_rec_ptr = omf_rec_ptr + 1;
        *omf_rec_ptr = '\0';
        omf_rec_ptr = omf_rec_ptr + 1;
        iVar7 = local_8->offset;
        iVar6 = 0;
      }
    }
    if ((char *)work_buf + 0xd5 < omf_rec_ptr) {
      omf_flush_record(CONCAT11((char)((uint)omf_rec_ptr >> 8),0x88));
      omf_rec_ptr = (char *)work_buf;
      omf_put_word(-0x1e00);
    }
    if (((Type *)local_8->type)->kind == TK_BITFIELD) {
      iVar5 = ((Type *)local_8->type)->dim;
      if (*(int *)&local_8->next == 0 && *(int *)((int)&local_8->next + 2) == 0) {
        cVar4 = -0x80;
      }
      else {
        cVar4 = '\0';
      }
      local_4 = (char)iVar5;
      *omf_rec_ptr = cVar4 + local_4;
      omf_rec_ptr = omf_rec_ptr + 1;
      iVar6 = iVar6 + iVar5;
      if (opt_word_align == 0) {
        for (; 7 < iVar6; iVar6 = iVar6 + -8) {
          iVar7 = iVar7 + 1;
        }
      }
      else if (0xf < iVar6) {
        iVar7 = iVar7 + 2;
        iVar6 = 0;
      }
                    /* WARNING: Load size is inaccurate */
      omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_8->name + 2),pMVar2->name));
      pTVar3 = local_8->type->base;
      omf_put_index(*(int *)&((Type *)pTVar3 + 1)->base);
    }
    else {
      if (*(int *)&local_8->next == 0 && *(int *)((int)&local_8->next + 2) == 0) {
        cVar4 = -0x80;
      }
      else {
        cVar4 = '\0';
      }
      *omf_rec_ptr = cVar4;
      omf_rec_ptr = omf_rec_ptr + 1;
                    /* WARNING: Load size is inaccurate */
      iVar5 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&local_8->type + 2),local_8->type));
      iVar7 = iVar7 + iVar5;
      iVar6 = 0;
                    /* WARNING: Load size is inaccurate */
      omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_8->name + 2),pMVar2->name));
      omf_put_index(*(int *)&((Type *)local_8->type + 1)->base);
    }
    pMVar2 = local_8->next;
  }
  omf_flush_record(0x88);
  return;
}


/* ---- omf_write_comment_e5 @ 1891:152b  [verified] ---- */
/* COMENT record class E5h. */

/* COMENT record class E5h. */

void __cdecl16far omf_write_comment_e5(void)

{
  undefined2 uVar1;
  uchar a1;
  
  uVar1 = *(undefined2 *)(cur_segment * 2 + 0x744c);
  a1 = (uchar)((uint)uVar1 >> 8);
  omf_begin_record(CONCAT11(a1,0x88),6);
  omf_out_byte('\0');
  omf_out_byte(0xe5);
  omf_out_byte('\x01');
  omf_out_byte((uchar)uVar1);
  omf_out_byte(a1);
  omf_end_record();
  return;
}


/* ---- omf_write_scope_debug @ 1891:1572  [inferred] ---- */
/* Debug records for a function's local symbols. */

/* Debug records for a function's local symbols. */

void __stdcall16far omf_write_scope_debug(long a1)

{
  undefined2 *puVar1;
  undefined4 *puVar2;
  char cVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  undefined2 uVar9;
  undefined2 *local_a;
  uint uStack_8;
  undefined4 *local_6;
  int iStack_4;
  
  movmem(work_buf,ident_buf,0x101);
  uVar9 = (undefined2)((ulong)a1 >> 0x10);
  iVar7 = (int)a1;
  iVar5 = (int)((ulong)*(undefined4 *)(iVar7 + 4) >> 0x10);
  local_a = (undefined2 *)*(undefined4 *)(iVar7 + 4);
  while (local_a != (undefined2 *)0x0 || iVar5 != 0) {
    if (((*(char *)((int)local_a + 8) != '\x05') || ((*(byte *)((int)local_a + 9) & 0x80) != 0)) ||
       (*(int *)((int)local_a + 0x10) != 0)) {
      omf_write_type_debug
                ((Type *)CONCAT22(*(undefined2 *)((int)local_a + 0xe),
                                  (Type *)*(undefined2 *)((int)local_a + 0xc)));
    }
    puVar2 = (undefined4 *)((int)local_a + 4);
    iVar5 = (int)((ulong)*puVar2 >> 0x10);
    local_a = (undefined2 *)*puVar2;
  }
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(-0x1a00);
  puVar1 = (undefined2 *)*(undefined4 *)(iVar7 + 4);
  uVar8 = 1;
  do {
    local_a = (undefined2 *)puVar1;
    uStack_8 = (uint)((ulong)puVar1 >> 0x10);
    if (((uint)local_a | uStack_8) == 0) {
      puVar2 = (undefined4 *)*(undefined4 *)(iVar7 + 8);
      while( true ) {
        local_6 = (undefined4 *)puVar2;
        iStack_4 = (int)((ulong)puVar2 >> 0x10);
        if (local_6 == (undefined4 *)0x0 && iStack_4 == 0) break;
        if ((*(int *)(local_6 + 2) != 0 || *(int *)((int)local_6 + 10) != 0) &&
           (uVar6 = *(uint *)(local_6 + 3) | *(uint *)((int)local_6 + 0xe), uVar6 != 0)) {
          if ((uVar8 & 0x3f) == 0) {
            omf_flush_record(CONCAT11((char)(uVar6 >> 8),0x88));
            omf_rec_ptr = (char *)work_buf;
            omf_put_word(-0x1a00);
            uVar8 = 1;
          }
          omf_put_name((char *)CONCAT22(*(undefined2 *)((int)local_6 + 0xe),*(char **)(local_6 + 3))
                      );
          omf_put_index(*(int *)((int)local_6[2] + 0xe));
          *omf_rec_ptr = '\a';
          omf_rec_ptr = omf_rec_ptr + 1;
          uVar8 = uVar8 + 1;
        }
        puVar2 = (undefined4 *)*puVar2;
      }
      if (1 < (int)uVar8) {
        omf_flush_record(0x88);
      }
      if (opt_asm_output == 0) {
        omf_write_comment_e7();
      }
      movmem(ident_buf,work_buf,0x101);
      return;
    }
    if ((((*(char *)(local_a + 4) == '\x05') && ((*(byte *)((int)local_a + 9) & 0x80) == 0)) &&
        (local_a[8] == 0)) ||
       ((*(char *)(local_a + 4) == '\x02' || (*(char *)(local_a + 4) == '\t'))))
    goto switchD_1000_9f87_default;
    if ((uVar8 & 0x3f) == 0) {
      omf_flush_record(CONCAT11((char)(((uint)local_a | uStack_8) >> 8),0x88));
      omf_rec_ptr = (char *)work_buf;
      omf_put_word(-0x1a00);
      uVar8 = 1;
    }
    uVar8 = uVar8 + 1;
    omf_put_name((char *)CONCAT22(local_a[1],(char *)*puVar1));
    omf_put_index(*(int *)((int)*(undefined4 *)(local_a + 6) + 0xe));
    if (4 < (int)*(char *)(local_a + 4) - 4U) goto switchD_1000_9f87_default;
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(((int)*(char *)(local_a + 4) - 4U) * 2 + 0x167c)) {
    case 0x19f96:
      *omf_rec_ptr = '\0';
      omf_rec_ptr = omf_rec_ptr + 1;
      if (*(char *)(local_a + 9) == '\x02') {
        cVar3 = (char)omf_seg_groups[1].grpdef;
      }
      else {
        cVar3 = (char)omf_seg_groups[3].grpdef;
      }
      *omf_rec_ptr = cVar3;
      omf_rec_ptr = omf_rec_ptr + 1;
      if (*(char *)(local_a + 9) == '\x02') {
        bVar4 = 2;
      }
      else {
        bVar4 = omf_seg_groups[3].segdef;
      }
      *omf_rec_ptr = bVar4;
      omf_rec_ptr = omf_rec_ptr + 1;
      goto LAB_1891_16c8;
    case 0x19fe4:
      if ((*(byte *)((int)local_a + 9) & 0x80) == 0) {
        *omf_rec_ptr = '\x02';
        omf_rec_ptr = omf_rec_ptr + 1;
        goto LAB_1891_16c8;
      }
      *omf_rec_ptr = '\x04';
LAB_1891_170d:
      omf_rec_ptr = omf_rec_ptr + 1;
      iVar5 = reg_var_register(local_a[8]);
      *omf_rec_ptr = *(char *)((int)&segdef_records[2].checksum + iVar5);
      omf_rec_ptr = omf_rec_ptr + 1;
      break;
    case 0x1a008:
      if ((*(byte *)((int)local_a + 9) & 0x80) != 0) {
        *omf_rec_ptr = '\f';
        goto LAB_1891_170d;
      }
      *omf_rec_ptr = '\n';
      omf_rec_ptr = omf_rec_ptr + 1;
LAB_1891_16c8:
      omf_put_word(local_a[5]);
      break;
    case 0x1a048:
      *omf_rec_ptr = '\x06';
      omf_rec_ptr = omf_rec_ptr + 1;
    }
switchD_1000_9f87_default:
    puVar1 = *(undefined2 **)(local_a + 2);
  } while( true );
}


/* ---- obj_slot13_end_function @ 1891:1808  [backend,inferred] ---- */
/* End of function: flushes the code queue, writes LEDATA/FIXUPP and line numbers. */

/* End of function: flushes the code queue, writes LEDATA/FIXUPP and line numbers. */

void __stdcall16far obj_slot13_end_function(Scope *scope,void *info)

{
  Symbol **ppSVar1;
  Symbol *pSVar2;
  int iVar3;
  uint uVar4;
  undefined2 uVar5;
  Symbol *local_6;
  uint uStack_4;
  
  code_flush_bytes();
  code_flush_all_thunk();
  uVar5 = (undefined2)((ulong)scope >> 0x10);
  pSVar2 = ((Scope *)scope)->symbols;
  iVar3 = (int)((ulong)pSVar2 >> 0x10);
  local_6 = (Symbol *)pSVar2;
  while (local_6 != (Symbol *)0x0 || iVar3 != 0) {
    if (local_6->sclass == 6) {
                    /* WARNING: Load size is inaccurate */
      omf_write_type_debug((Type *)CONCAT22(*(undefined2 *)((int)&local_6->type + 2),local_6->type))
      ;
    }
    ppSVar1 = &local_6->next;
    iVar3 = (int)((ulong)*ppSVar1 >> 0x10);
    local_6 = (Symbol *)*ppSVar1;
  }
  omf_rec_ptr = (char *)work_buf;
  omf_put_word(-0x1a00);
  pSVar2 = ((Scope *)scope)->symbols;
  uVar4 = 1;
  while( true ) {
    local_6 = (Symbol *)pSVar2;
    uStack_4 = (uint)((ulong)pSVar2 >> 0x10);
    if (((uint)local_6 | uStack_4) == 0) break;
    if (local_6->sclass == 6) {
      if ((uVar4 & 0x3f) == 0) {
        omf_flush_record(CONCAT11((char)(((uint)local_6 | uStack_4) >> 8),0x88));
        omf_rec_ptr = (char *)work_buf;
        omf_put_word(-0x1a00);
        uVar4 = 1;
      }
      uVar4 = uVar4 + 1;
                    /* WARNING: Load size is inaccurate */
      omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_6->name + 2),pSVar2->name));
      if ((((Type *)local_6->type)->kind == TK_FLOAT) &&
         (uVar5 = (undefined2)((ulong)info >> 0x10),
         *(int *)((int)(void *)info + 8) == 0 && *(int *)((int)(void *)info + 10) == 0)) {
        *omf_rec_ptr = '\r';
        omf_rec_ptr = omf_rec_ptr + 1;
      }
      else {
        omf_put_index(*(int *)&((Type *)local_6->type + 1)->base);
      }
      *omf_rec_ptr = '\n';
      omf_rec_ptr = omf_rec_ptr + 1;
      omf_put_word(local_6->offset);
    }
    pSVar2 = local_6->next;
  }
  if (1 < (int)uVar4) {
    omf_flush_record(0x88);
  }
  return;
}


/* ---- omf_write_comment_e7 @ 1891:191e  [verified] ---- */
/* COMENT record class E7h. */

/* COMENT record class E7h. */

void __cdecl16near omf_write_comment_e7(void)

{
  undefined2 uVar1;
  uchar a1;
  
  uVar1 = *(undefined2 *)(cur_segment * 2 + 0x744c);
  a1 = (uchar)((uint)uVar1 >> 8);
  omf_begin_record(CONCAT11(a1,0x88),5);
  omf_out_byte('\0');
  omf_out_byte(0xe7);
  omf_out_byte((uchar)uVar1);
  omf_out_byte(a1);
  omf_end_record();
  return;
}


/* ---- omf_write_global_debug @ 1891:195f  [inferred] ---- */
/* Debug records for all global symbols. */

/* Debug records for all global symbols. */

void __cdecl16far omf_write_global_debug(void)

{
  Symbol **ppSVar1;
  Symbol *pSVar2;
  undefined2 uVar3;
  Tag *pTVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  Symbol *local_a;
  uint uStack_8;
  Tag *local_6;
  int iStack_4;
  
  pSVar2 = file_scope.symbols;
  do {
    uVar3 = (undefined2)((ulong)pSVar2 >> 0x10);
    local_a = (Symbol *)pSVar2;
    if (pSVar2 == (Symbol *)0x0) {
      omf_rec_ptr = (char *)work_buf;
      omf_put_word(-0x1a00);
      uVar7 = 1;
      uVar6 = (uint)((ulong)file_scope.symbols >> 0x10);
      local_a = (Symbol *)file_scope.symbols;
      while (pSVar2 = file_scope.symbols, ((uint)local_a | uVar6) != 0) {
        if (local_a->sclass == 3) {
          if ((uVar7 & 0x3f) == 0) {
            omf_flush_record(CONCAT11((char)(((uint)local_a | uVar6) >> 8),0x88));
            omf_rec_ptr = (char *)work_buf;
            omf_put_word(-0x1a00);
            uVar7 = 1;
          }
          omf_write_symbol_debug((Symbol *)CONCAT22(uVar6,local_a));
          uVar7 = uVar7 + 1;
        }
        ppSVar1 = &local_a->next;
        uVar6 = (uint)((ulong)*ppSVar1 >> 0x10);
        local_a = (Symbol *)*ppSVar1;
      }
      while( true ) {
        local_a = (Symbol *)pSVar2;
        uStack_8 = (uint)((ulong)pSVar2 >> 0x10);
        pTVar4 = file_scope.tags;
        if (((uint)local_a | uStack_8) == 0) break;
        if ((local_a->sclass == 8) && (*(int *)&((Type *)local_a->type + 1)->base != 0)) {
          if ((uVar7 & 0x3f) == 0) {
            omf_flush_record(CONCAT11((char)(((uint)local_a | uStack_8) >> 8),0x88));
            omf_rec_ptr = (char *)work_buf;
            omf_put_word(-0x1a00);
            uVar7 = 1;
          }
          uVar7 = uVar7 + 1;
                    /* WARNING: Load size is inaccurate */
          omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_a->name + 2),pSVar2->name));
          omf_put_index(*(int *)&((Type *)local_a->type + 1)->base);
          *omf_rec_ptr = '\x06';
          omf_rec_ptr = omf_rec_ptr + 1;
        }
        pSVar2 = local_a->next;
      }
      while( true ) {
        local_6 = (Tag *)pTVar4;
        iStack_4 = (int)((ulong)pTVar4 >> 0x10);
        if (local_6 == (Tag *)0x0 && iStack_4 == 0) break;
        if (((*(int *)&local_6->type != 0 || *(int *)((int)&local_6->type + 2) != 0) &&
            (*(int *)&((Type *)local_6->type + 1)->base != 0)) &&
           (uVar6 = *(uint *)&local_6->name | *(uint *)((int)&local_6->name + 2), uVar6 != 0)) {
          if ((uVar7 & 0x3f) == 0) {
            omf_flush_record(CONCAT11((char)(uVar6 >> 8),0x88));
            omf_rec_ptr = (char *)work_buf;
            omf_put_word(-0x1a00);
            uVar7 = 1;
          }
                    /* WARNING: Load size is inaccurate */
          omf_put_name((char *)CONCAT22(*(undefined2 *)((int)&local_6->name + 2),local_6->name));
          omf_put_index(*(int *)&((Type *)local_6->type + 1)->base);
          *omf_rec_ptr = '\a';
          omf_rec_ptr = omf_rec_ptr + 1;
          uVar7 = uVar7 + 1;
        }
        pTVar4 = pTVar4->next;
      }
      if (1 < (int)uVar7) {
        omf_flush_record(0x88);
      }
      return;
    }
    if ((local_a->sclass == 2) && (local_a->uses != 0)) {
                    /* WARNING: Load size is inaccurate */
      omf_write_type_debug((Type *)CONCAT22(*(undefined2 *)((int)&local_a->type + 2),local_a->type))
      ;
      omf_rec_ptr = (char *)work_buf;
      omf_put_word(-0x1500);
      omf_put_symbol_name(pSVar2);
      iVar5 = omf_put_index(*(int *)&((Type *)local_a->type + 1)->base);
LAB_1891_1a39:
      omf_flush_record(CONCAT11((char)((uint)iVar5 >> 8),0x88));
    }
    else {
      if (local_a->sclass == 1) {
                    /* WARNING: Load size is inaccurate */
        omf_write_type_debug
                  ((Type *)CONCAT22(*(undefined2 *)((int)&local_a->type + 2),local_a->type));
        omf_rec_ptr = (char *)work_buf;
        omf_put_word(-0x1400);
        omf_put_symbol_name(pSVar2);
        iVar5 = omf_put_index(*(int *)&((Type *)local_a->type + 1)->base);
        if ((((Type *)local_a->type)->kind == TK_KIND_11) && ((local_a->flags & 0x40) != 0)) {
          if ((((Type *)local_a->type)->flags & 7) == 3) {
            iVar5 = 0x98;
          }
          else {
            iVar5 = 0x18;
          }
          *omf_rec_ptr = (char)iVar5;
          omf_rec_ptr = omf_rec_ptr + 1;
        }
        else {
          *omf_rec_ptr = '\0';
          omf_rec_ptr = omf_rec_ptr + 1;
        }
        goto LAB_1891_1a39;
      }
      if (local_a->sclass == 3) {
                    /* WARNING: Load size is inaccurate */
        omf_write_type_debug
                  ((Type *)CONCAT22(*(undefined2 *)((int)&local_a->type + 2),local_a->type));
      }
    }
    pSVar2 = local_a->next;
  } while( true );
}


/* ---- omf_write_segment_data @ 1891:1be5  [inferred] ---- */
/* Writes a segment's LEDATA/LIDATA and FIXUPP records. */

/* Writes a segment's LEDATA/LIDATA and FIXUPP records. */

void omf_write_segment_data(int a1)

{
  undefined4 *puVar1;
  int *a1_00;
  uchar a1_01;
  int iVar2;
  int iVar3;
  int *local_12;
  int iStack_10;
  void *local_e;
  undefined4 local_a;
  
  cur_segment = a1;
  a1_00 = (int *)*(undefined4 *)(a1 * 4 + 0x7456);
  while (local_12 = (int *)a1_00, iStack_10 = (int)((ulong)a1_00 >> 0x10),
        local_12 != (int *)0x0 || iStack_10 != 0) {
    iVar2 = local_12[1];
    omf_rec_ptr = (char *)work_buf;
    iVar3 = (int)((ulong)*(void **)(local_12 + 2) >> 0x10);
    local_e = (void *)*(void **)(local_12 + 2);
    while (local_e != (void *)0x0 || iVar3 != 0) {
      omf_encode_fixup(a1_00,(void *)CONCAT22(iVar3,local_e));
      puVar1 = (undefined4 *)((int)local_e + 8);
      iVar3 = (int)((ulong)*puVar1 >> 0x10);
      local_e = (void *)(void *)*puVar1;
    }
    omf_begin_record(0xa0,iVar2 + 4);
    if (a1 == 1) {
      a1_01 = '\x01';
    }
    else {
      a1_01 = '\x02';
    }
    omf_out_byte(a1_01);
    if (a1 == 3) {
      iVar3 = *a1_00 + data_size;
    }
    else {
      iVar3 = *a1_00;
    }
    omf_out_byte((uchar)iVar3);
    omf_out_byte((uchar)((uint)iVar3 >> 8));
    local_a = (int *)CONCAT22(iStack_10,local_12 + 6);
    for (; iVar2 != 0; iVar2 = iVar2 + -1) {
      omf_out_byte((uchar)*local_a);
      local_a = (int *)CONCAT22(local_a._2_2_,(int *)((int)(int *)local_a + 1));
    }
    iVar2 = omf_end_record();
    omf_flush_record(CONCAT11((char)((uint)iVar2 >> 8),0x9c));
    a1_00 = *(int **)(local_12 + 4);
  }
  return;
}


/* ---- omf_flush_record @ 1891:1ce2  [verified] ---- */
/* Writes the record buffer 3420:50FE as an OMF record of the given type (or as 'db' in asm mode). */

/* Writes the record buffer 3420:50FE as an OMF record of the given type (or as 'db' in asm mode).
    */

void omf_flush_record(int a1)

{
  uchar *local_6;
  
  if (0 < (int)(omf_rec_ptr + -0x50fe)) {
    if (opt_asm_output == 0) {
      omf_begin_record(a1,(int)(omf_rec_ptr + -0x50fd));
      local_6 = (uchar *)work_buf;
      while ((uchar *)local_6 < omf_rec_ptr) {
        omf_out_byte(*local_6);
        local_6 = (uchar *)CONCAT22(local_6._2_2_,(uchar *)local_6 + 1);
      }
      omf_end_record();
    }
    else {
      asm_debug_record((int)(omf_rec_ptr + -0x50fe));
    }
  }
  return;
}


/* ---- omf_encode_fixup @ 1891:1d39  [inferred] ---- */
/* Encodes one fixup into the FIXUPP buffer. */

/* Encodes one fixup into the FIXUPP buffer. */

void omf_encode_fixup(void *a1,void *a2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  undefined2 uVar5;
  int iVar6;
  int *piVar7;
  void *pvVar8;
  undefined2 uVar9;
  int local_4;
  
  uVar9 = (undefined2)((ulong)a2 >> 0x10);
  piVar4 = (int *)*(undefined4 *)((int)(void *)a2 + 4);
  piVar7 = (int *)piVar4;
  uVar5 = (undefined2)((ulong)piVar4 >> 0x10);
  iVar3 = *(int *)((int)(void *)a2 + 2);
  iVar6 = (int)*(char *)a2;
  pvVar8 = (void *)a1;
  uVar9 = (undefined2)((ulong)a1 >> 0x10);
  if (iVar6 == 3) {
    local_4 = *piVar4;
LAB_1891_1da8:
    *(int *)((int)pvVar8 + iVar3 + 0xc) = local_4 - (*(int *)a1 + iVar3 + 2);
    return;
  }
  if (iVar6 == 5) {
    local_4._0_1_ = (char)*piVar4 - ((char)*(undefined2 *)a1 + (char)iVar3 + '\x01');
    *(char *)((int)pvVar8 + iVar3 + 0xc) = (char)local_4;
    return;
  }
  if (iVar6 == 6) {
    if ((char)piVar7[4] != '\x02') {
      local_4 = piVar7[5];
      goto LAB_1891_1da8;
    }
  }
  else if (((iVar6 == 2) || (iVar6 == 7)) && ((char)piVar7[4] != '\x02')) {
    piVar1 = (int *)((int)pvVar8 + iVar3 + 0xc);
    *piVar1 = *piVar1 + piVar7[5];
  }
  *omf_rec_ptr = (byte)((uint)iVar3 >> 8) | *(byte *)(iVar6 + 0x1c6d);
  omf_rec_ptr = omf_rec_ptr + 1;
  *omf_rec_ptr = (char)iVar3;
  omf_rec_ptr = omf_rec_ptr + 1;
  if (iVar6 == 1) {
    piVar1 = (int *)((int)pvVar8 + iVar3 + 0xc);
    *piVar1 = *piVar1 + *piVar4;
    if (omf_seg_groups[0].grpdef == 0) {
      *omf_rec_ptr = 'T';
    }
    else {
      *omf_rec_ptr = '\x14';
      omf_rec_ptr = omf_rec_ptr + 1;
      *omf_rec_ptr = (char)omf_seg_groups[0].grpdef;
    }
    omf_rec_ptr = omf_rec_ptr + 1;
    *omf_rec_ptr = '\x01';
    omf_rec_ptr = omf_rec_ptr + 1;
    return;
  }
  if (*(char *)a2 == '\n') {
    if (omf_seg_groups[1].grpdef == 0) {
      *omf_rec_ptr = 'T';
    }
    else {
      *omf_rec_ptr = '\x14';
      omf_rec_ptr = omf_rec_ptr + 1;
      *omf_rec_ptr = '\x01';
    }
    omf_rec_ptr = omf_rec_ptr + 1;
    *omf_rec_ptr = '\x02';
    omf_rec_ptr = omf_rec_ptr + 1;
    return;
  }
  if (*(char *)a2 == '\v') {
    *omf_rec_ptr = 'F';
    omf_rec_ptr = omf_rec_ptr + 1;
LAB_1891_1f2f:
    omf_put_index(piVar7[5]);
  }
  else {
    cVar2 = (char)piVar7[4];
    if (cVar2 != '\x01') {
      if (cVar2 == '\x02') {
        if (((char)piVar7[9] == '\x05') || (*(int *)((char)piVar7[9] * 10 + 0x1c04) == 0)) {
          *omf_rec_ptr = 'V';
          omf_rec_ptr = omf_rec_ptr + 1;
        }
        else {
          *omf_rec_ptr = '\x16';
          omf_rec_ptr = omf_rec_ptr + 1;
          *omf_rec_ptr = *(char *)((char)piVar7[9] * 10 + 0x1c04);
          omf_rec_ptr = omf_rec_ptr + 1;
        }
        goto LAB_1891_1f2f;
      }
      if (cVar2 != '\x03') {
        return;
      }
    }
    local_4 = (int)(char)piVar7[9];
    if (local_4 == 3) {
      local_4 = 2;
    }
    if (*(int *)(local_4 * 10 + 0x1c04) == 0) {
      *omf_rec_ptr = 'T';
    }
    else {
      *omf_rec_ptr = '\x14';
      omf_rec_ptr = omf_rec_ptr + 1;
      *omf_rec_ptr = *(char *)(local_4 * 10 + 0x1c04);
    }
    omf_rec_ptr = omf_rec_ptr + 1;
    *omf_rec_ptr = *(char *)(local_4 * 10 + 0x1c02);
    omf_rec_ptr = omf_rec_ptr + 1;
  }
  return;
}


/* ---- omf_put_index @ 1891:1fc9  [verified] ---- */
/* OMF index: 1 byte, or 2 bytes with the high bit set when > 127. */

/* OMF index: 1 byte, or 2 bytes with the high bit set when > 127. */

int omf_put_index(int a1)

{
  undefined2 in_AX;
  undefined1 uVar1;
  
  uVar1 = (undefined1)((uint)in_AX >> 8);
  if (0x7f < (uint)a1) {
    uVar1 = 0;
    *omf_rec_ptr = (byte)((uint)a1 >> 8) | 0x80;
    omf_rec_ptr = omf_rec_ptr + 1;
    a1 = a1 & 0xff;
  }
  *omf_rec_ptr = (char)a1;
  omf_rec_ptr = omf_rec_ptr + 1;
  return CONCAT11(uVar1,(char)a1);
}


/* ---- omf_put_name @ 1891:1ffb  [verified] ---- */
/* Length-prefixed name into the record buffer. */

/* Length-prefixed name into the record buffer. */

void omf_put_name(char *name)

{
  uint uVar1;
  
  uVar1 = strlen(name);
  *omf_rec_ptr = (char)uVar1;
  while (omf_rec_ptr = omf_rec_ptr + 1, *name != '\0') {
    *omf_rec_ptr = *name;
    name = (char *)CONCAT22(name._2_2_,(char *)name + 1);
  }
  return;
}


/* ---- omf_put_symbol_name @ 1891:2035  [inferred] ---- */
/* Symbol's public name (leading _, uppercased when needed) into the record buffer. */

/* Symbol's public name (leading _, uppercased when needed) into the record buffer. */

void omf_put_symbol_name(Symbol *sym)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  char *local_6;
  
  local_6 = sym->name;
  if ((((Symbol *)sym)->flags & 0x80) == 0) {
    if (opt_underscores == 0) {
      uVar2 = strlen(local_6);
      *omf_rec_ptr = (char)uVar2;
      omf_rec_ptr = omf_rec_ptr + 1;
    }
    else {
      uVar2 = strlen(local_6);
      *omf_rec_ptr = (char)uVar2 + '\x01';
      omf_rec_ptr = omf_rec_ptr + 1;
      *omf_rec_ptr = '_';
      omf_rec_ptr = omf_rec_ptr + 1;
    }
    while (*local_6 != '\0') {
      *omf_rec_ptr = *local_6;
      omf_rec_ptr = omf_rec_ptr + 1;
      local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
    }
  }
  else {
    uVar2 = strlen(local_6);
    *omf_rec_ptr = (char)uVar2;
    while (pcVar1 = local_6, omf_rec_ptr = omf_rec_ptr + 1, *local_6 != '\0') {
      local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
      iVar3 = toupper((int)*pcVar1);
      *omf_rec_ptr = (char)iVar3;
    }
  }
  return;
}


/* ---- omf_put_word @ 1891:20f1  [verified] ---- */
/* Word into the record buffer. */

/* Word into the record buffer. */

void omf_put_word(int a1)

{
  *omf_rec_ptr = (char)a1;
  omf_rec_ptr = omf_rec_ptr + 1;
  *omf_rec_ptr = (char)((uint)a1 >> 8);
  omf_rec_ptr = omf_rec_ptr + 1;
  return;
}


/* ---- omf_put_data_byte @ 1891:2118  [verified] ---- */
/* Data byte into the current segment's block. */

/* Data byte into the current segment's block. */

void __stdcall16far omf_put_data_byte(uchar a1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  long local_6;
  
  if (cur_segment != 4) {
    if (*(int *)(cur_segment * 4 + 0x7456) == 0 && *(int *)(cur_segment * 4 + 0x7458) == 0) {
      local_6 = omf_new_data_block();
    }
    else {
      local_6 = *(long *)(cur_segment * 4 + 0x746a);
    }
    if (0x3ff < *(uint *)((int)local_6 + 2)) {
      local_6 = omf_new_data_block();
    }
    uVar4 = (undefined2)((ulong)local_6 >> 0x10);
    iVar3 = (int)local_6;
    iVar2 = *(int *)(iVar3 + 2);
    *(int *)(iVar3 + 2) = *(int *)(iVar3 + 2) + 1;
    *(uchar *)(iVar3 + iVar2 + 0xc) = a1;
  }
  if (*(int *)(cur_segment * 2 + 0x744c) == -1) {
    if (cur_segment == 1) {
      iVar2 = 0x4d;
    }
    else {
      iVar2 = 0x1f;
    }
    fatal(iVar2);
  }
  piVar1 = (int *)(cur_segment * 2 + 0x744c);
  *piVar1 = *piVar1 + 1;
  return;
}


/* ---- omf_add_fixup_kind3 @ 1891:21b0  [verified] ---- */
/* omf_add_fixup_entry(.., 3). */

/* omf_add_fixup_entry(.., 3). */

void __stdcall16far omf_add_fixup_kind3(Node *target)

{
  omf_add_fixup_entry(3,target);
  return;
}


/* ---- omf_add_fixup_kind5 @ 1891:21c5  [verified] ---- */
/* omf_add_fixup_entry(.., 5). */

/* omf_add_fixup_entry(.., 5). */

void __stdcall16far omf_add_fixup_kind5(Node *target)

{
  omf_add_fixup_entry(5,target);
  return;
}


/* ---- omf_begin_record @ 1891:21da  [verified] ---- */
/* Writes record type and length, resets the checksum. */

/* Writes record type and length, resets the checksum. */

int omf_begin_record(int a1,int a2)

{
  uint uVar1;
  
  omf_checksum = 0;
  omf_out_byte((uchar)a1);
  omf_out_byte((uchar)a2);
  uVar1 = (uint)a2 >> 8;
  omf_out_byte((uchar)((uint)a2 >> 8));
  return uVar1;
}


/* ---- omf_out_byte @ 1891:2201  [verified] ---- */
/* Writes a byte and adds it to the checksum. */

/* Writes a byte and adds it to the checksum. */

void omf_out_byte(uchar a1)

{
  omf_checksum = omf_checksum + a1;
  out_putc(a1);
  return;
}


/* ---- omf_end_record @ 1891:2219  [verified] ---- */
/* Writes the checksum byte. */

/* Writes the checksum byte. */

int __cdecl16near omf_end_record(void)

{
  uint uVar1;
  
  uVar1 = -omf_checksum & 0xff;
  omf_out_byte((uchar)-omf_checksum);
  return uVar1;
}


/* ---- omf_write_raw_record @ 1891:222c  [verified] ---- */
/* Writes a prebuilt record and its checksum. */

/* Writes a prebuilt record and its checksum. */

void omf_write_raw_record(void *a1)

{
  char cVar1;
  byte bVar2;
  void *pvVar3;
  int iVar4;
  undefined2 uVar5;
  char *local_8;
  
  cVar1 = '\0';
  uVar5 = (undefined2)((ulong)a1 >> 0x10);
  pvVar3 = (void *)a1;
  local_8 = a1;
  for (iVar4 = *(byte *)((int)pvVar3 + 1) + 2; 0 < iVar4; iVar4 = iVar4 + -1) {
    cVar1 = cVar1 + *local_8;
    local_8 = (char *)CONCAT22(local_8._2_2_,(char *)local_8 + 1);
  }
  *local_8 = -cVar1;
  bVar2 = *(byte *)((int)pvVar3 + 1);
  local_8 = a1;
  while ((char *)local_8 < (char *)((int)pvVar3 + bVar2 + 3)) {
    out_putc(*local_8);
    local_8 = (char *)CONCAT22(local_8._2_2_,(char *)local_8 + 1);
  }
  return;
}

