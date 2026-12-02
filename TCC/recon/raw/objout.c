/* objout.c - module in code segment 177a of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- obj_emit_code_item @ 177a:0008  [backend] ---- */
/* Backend slot 8: writes one finished code-queue item (bytes / label / jump / marker). */

/* Backend slot 8: writes one finished code-queue item (bytes / label / jump / marker). */

void __stdcall16far obj_emit_code_item(long a1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  uVar7 = (undefined2)((ulong)a1 >> 0x10);
  iVar3 = (int)a1;
  uVar2 = *(byte *)(iVar3 + 8) - 1;
  if (8 < uVar2) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x28)) {
  case 0x177da:
    bVar1 = *(byte *)(iVar3 + 9);
    if (bVar1 == 0xd) {
      omf_write_comment_e5();
    }
    else {
      if (bVar1 < 0xe) {
        if (bVar1 == 1) {
          uVar8 = (undefined2)((ulong)*(undefined4 *)(iVar3 + 0x10) >> 0x10);
          iVar6 = (int)*(undefined4 *)(iVar3 + 0x10);
          omf_add_fixup_entry((uint)*(byte *)(iVar3 + 9),
                              (Node *)CONCAT22(*(undefined2 *)(iVar6 + 0xc),
                                               (Node *)*(undefined2 *)(iVar6 + 10)));
          return;
        }
        if (bVar1 == 0xc) {
          omf_add_line_number(*(int *)(iVar3 + 0x12),*(int *)(iVar3 + 0x10));
          return;
        }
      }
      else if (bVar1 == 0xe) {
        omf_write_scope_debug
                  (CONCAT13((char)((uint)*(undefined2 *)(iVar3 + 0x12) >> 8),
                            CONCAT12((char)*(undefined2 *)(iVar3 + 0x12),
                                     *(undefined2 *)(iVar3 + 0x10))));
        return;
      }
      omf_add_fixup_entry((uint)*(byte *)(iVar3 + 9),
                          (Node *)CONCAT22(*(undefined2 *)(iVar3 + 0x12),
                                           (Node *)*(undefined2 *)(iVar3 + 0x10)));
    }
    break;
  case 0x17863:
    pcVar5 = (char *)*(undefined2 *)(iVar3 + 0x10);
    for (iVar6 = *(int *)(iVar3 + 0xe); 0 < iVar6; iVar6 = iVar6 + -1) {
      pcVar4 = pcVar5 + 1;
      omf_put_data_byte((uchar)*(undefined2 *)pcVar5);
      if ((char *)work_buf + 0xfff < pcVar4) {
        pcVar4 = (char *)work_buf;
      }
      pcVar5 = pcVar4;
    }
    break;
  case 0x17892:
    omf_put_data_byte((*(byte *)(iVar3 + 9) & 0xfe) + ('\x01' - ((*(byte *)(iVar3 + 9) & 1) != 0)));
    omf_put_data_byte('\x03');
  case 0x178b9:
    omf_put_data_byte(0xe9);
    uVar8 = (undefined2)((ulong)*(undefined4 *)(iVar3 + 0x10) >> 0x10);
    iVar3 = (int)*(undefined4 *)(iVar3 + 0x10);
    uVar7 = *(undefined2 *)(iVar3 + 0xc);
    omf_add_fixup_kind3((Node *)CONCAT13((char)((uint)uVar7 >> 8),
                                         CONCAT12((char)uVar7,*(undefined2 *)(iVar3 + 10))));
    omf_put_data_byte('\0');
    goto LAB_177a_017d;
  case 0x178df:
    *(word *)*(undefined4 *)((int)*(undefined4 *)(iVar3 + 0x10) + 10) = code_offset;
    break;
  case 0x178f2:
    omf_put_data_byte(*(uchar *)(iVar3 + 9));
    goto LAB_177a_0169;
  case 0x17901:
    omf_put_data_byte(0xeb);
LAB_177a_0169:
    uVar8 = (undefined2)((ulong)*(undefined4 *)(iVar3 + 0x10) >> 0x10);
    iVar3 = (int)*(undefined4 *)(iVar3 + 0x10);
    uVar7 = *(undefined2 *)(iVar3 + 0xc);
    omf_add_fixup_kind5((Node *)CONCAT13((char)((uint)uVar7 >> 8),
                                         CONCAT12((char)uVar7,*(undefined2 *)(iVar3 + 10))));
LAB_177a_017d:
    omf_put_data_byte('\0');
  }
  return;
}


/* ---- obj_put_code_byte @ 177a:018b  [verified] ---- */
/* Code byte to the code queue or the current OMF record. */

/* Code byte to the code queue or the current OMF record. */

void obj_put_code_byte(int a1)

{
  if (cur_segment == 1) {
    code_byte((uchar)a1);
    pending_code_size = pending_code_size + 1;
  }
  else {
    omf_put_data_byte((uchar)a1);
  }
  return;
}


/* ---- obj_emit_byte @ 177a:01af  [backend] ---- */
/* Slot 12. */

/* Slot 12. */

void __stdcall16far obj_emit_byte(int a1)

{
  obj_put_code_byte(a1);
  return;
}


/* ---- obj_put_code_word @ 177a:01bc  [verified] ---- */
/* Code word, low byte first. */

/* Code word, low byte first. */

void obj_put_code_word(int a1)

{
  undefined2 in_AX;
  
  obj_put_code_byte(CONCAT11((char)((uint)in_AX >> 8),(undefined1)a1));
  obj_put_code_byte(a1 >> 8);
  return;
}


/* ---- obj_put_fixup_offset @ 177a:01d7  [verified] ---- */
/* Offset fixup plus a zero word. */

/* Offset fixup plus a zero word. */

void obj_put_fixup_offset(Node *target)

{
  obj_add_fixup('\x01',target);
  obj_put_code_word(0);
  return;
}


/* ---- obj_fixup_kind1 @ 177a:01f0  [inferred] ---- */
/* Fixup of kind 1. */

/* Fixup of kind 1. */

void obj_fixup_kind1(Node *target)

{
  obj_add_fixup('\x01',target);
  return;
}


/* ---- obj_fixup_kind2 @ 177a:0203  [inferred] ---- */
/* Fixup of kind 2. */

/* Fixup of kind 2. */

void obj_fixup_kind2(Node *target)

{
  obj_add_fixup('\x02',target);
  return;
}


/* ---- obj_fixup_kind7 @ 177a:0216  [inferred] ---- */
/* Fixup of kind 7 (far call target). */

/* Fixup of kind 7 (far call target). */

void obj_fixup_kind7(Node *target)

{
  obj_add_fixup('\a',target);
  return;
}


/* ---- obj_fixup_kind6 @ 177a:0229  [inferred] ---- */
/* Fixup of kind 6. */

/* Fixup of kind 6. */

void obj_fixup_kind6(Node *target)

{
  obj_add_fixup('\x06',target);
  return;
}


/* ---- obj_fixup_kind4 @ 177a:023c  [inferred] ---- */
/* Fixup of kind 4. */

/* Fixup of kind 4. */

void obj_fixup_kind4(Node *target)

{
  obj_add_fixup('\x04',target);
  return;
}


/* ---- obj_add_fixup @ 177a:024f  [verified] ---- */
/* Fixup: queued as a code marker in code mode, else written to the FIXUPP record. */

/* Fixup: queued as a code marker in code mode, else written to the FIXUPP record. */

void obj_add_fixup(uchar a1,Node *target)

{
  if (cur_segment == 1) {
    code_marker(a1,(char *)target);
  }
  else {
    omf_add_fixup_entry((int)(char)a1,target);
  }
  return;
}


/* ---- obj_begin_file @ 177a:027f  [verified] ---- */
/* Selects the OBJ back end (copies obj_backend_table -> backend), creates the .OBJ. Verified. */

/* Selects the OBJ back end (copies obj_backend_table -> backend), creates the .OBJ. Verified. */

void __stdcall16far obj_begin_file(int a1,int a2)

{
  char *pcVar1;
  char *pcVar2;
  
  F_SCOPY_(&backend,&obj_backend);
  pcVar1 = (char *)((uint)(char *)opt_object_name | opt_object_name._2_2_);
  if (pcVar1 == (char *)0x0) {
    pcVar2 = strcat((char *)CONCAT22(out_file_name._2_2_,(char *)out_file_name),(char *)0x34201bb1);
    pcVar1 = (char *)pcVar2;
  }
  else {
    if (*opt_object_name == ' ') {
      error(0x21);
                    /* WARNING: Subroutine does not return */
      exit(0x208b);
    }
    out_file_name._2_2_ = opt_object_name._2_2_;
    out_file_name._0_2_ = (char *)opt_object_name;
    opt_object_name = (char *)0x34201baf;
  }
  out_create((char *)CONCAT22(out_file_name._2_2_,(char *)out_file_name));
  if ((int)pcVar1 < 0) {
    fatal(5,(char *)out_file_name);
  }
  obj_write_header((void *)CONCAT22(a1,a2));
  return;
}


/* ---- obj_begin_data_segment @ 177a:031a  [] ---- */
/* Slot 23. */

/* Slot 23. */

void obj_begin_data_segment(void)

{
  cur_segment = 2;
  return;
}


/* ---- obj_select_segment3 @ 177a:0321  [] ---- */
/* Back-end slot 22: cur_segment = 3. */

/* Back-end slot 22: cur_segment = 3. */

void __cdecl16far obj_select_segment3(void)

{
  cur_segment = 3;
  return;
}


/* ---- obj_begin_bss_segment @ 177a:0328  [] ---- */
/* Back-end slot 21: switch to the BSS segment, or to _DATA when there is no separate BSS (3420:4FA6 == 0). */

/* Back-end slot 21: switch to the BSS segment, or to _DATA when there is no separate BSS (3420:4FA6
   == 0). */

void __cdecl16far obj_begin_bss_segment(void)

{
  if (separate_bss == 0) {
    obj_begin_data_segment(0x177a);
  }
  else {
    cur_segment = 4;
  }
  return;
}


/* ---- obj_begin_segment @ 177a:033c  [backend] ---- */
/* Back-end slot 15 (called through backend+60 = 3420:4F6A). */

/* Back-end slot 15 (called through backend+60 = 3420:4F6A). */

void obj_begin_segment(void)

{
  cur_segment = 1;
  return;
}


/* ---- obj_slot05_inline_text @ 177a:0343  [backend,verified] ---- */
/* Empty in the OBJ back end. */

/* Empty in the OBJ back end. */

void obj_slot05_inline_text(void)

{
  return;
}


/* ---- obj_slot10_emit_word @ 177a:0350  [backend,verified] ---- */
/* Data/code word. */

/* Data/code word. */

int __stdcall16far obj_slot10_emit_word(int a1)

{
  undefined2 in_AX;
  uint a1_00;
  
  obj_put_code_byte(CONCAT11((char)((uint)in_AX >> 8),(undefined1)a1));
  a1_00 = (uint)a1 >> 8;
  obj_put_code_byte(a1_00);
  return a1_00;
}


/* ---- obj_slot01_define_symbol @ 177a:036b  [backend,verified] ---- */
/* Reserves n bytes of data; F31 Too much global data defined in file. */

/* Reserves n bytes of data; F31 Too much global data defined in file. */

void __stdcall16far obj_slot01_define_symbol(int a1)

{
  if (cur_segment == 4) {
    if ((CARRY2(bss_size,a1)) || (bss_size + a1 == -1)) {
      fatal(0x1f);
    }
    bss_size = bss_size + a1;
  }
  else if (cur_segment == 3) {
    for (; a1 != 0; a1 = a1 + -1) {
      data_emit_byte(0);
    }
  }
  else {
    for (; a1 != 0; a1 = a1 + -1) {
      omf_put_data_byte('\0');
    }
  }
  return;
}


/* ---- obj_slot19_align @ 177a:03cc  [backend,verified] ---- */
/* Pads to a word boundary. */

/* Pads to a word boundary. */

void __stdcall16far obj_slot19_align(int a1)

{
  if (((opt_word_align != 0) && (1 < a1)) && ((*(uint *)(cur_segment * 2 + 0x744c) & 1) != 0)) {
    omf_put_data_byte('\0');
  }
  return;
}


/* ---- obj_emit_label @ 177a:03f6  [backend] ---- */
/* Back-end slot 18 (called through backend+72 = 3420:4F76). */

/* Back-end slot 18 (called through backend+72 = 3420:4F76). */

void __stdcall16far obj_emit_label(Symbol *sym)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)sym >> 0x10);
  ((Symbol *)sym)->offset = *(int *)(cur_segment * 2 + 0x744c);
  ((Symbol *)sym)->segkind = (byte)cur_segment;
  return;
}


/* ---- obj_begin_proc @ 177a:0415  [backend] ---- */
/* Back-end slot 3 (called through backend+12 = 3420:4F3A). */

/* Back-end slot 3 (called through backend+12 = 3420:4F3A). */

void __stdcall16far obj_begin_proc(Symbol *sym)

{
  undefined2 uVar1;
  
  code_flush_bytes();
  code_flush_all_thunk();
  cur_segment = 1;
  uVar1 = (undefined2)((ulong)sym >> 0x10);
  ((Symbol *)sym)->offset = code_offset;
  ((Symbol *)sym)->segkind = 1;
  if (opt_debug_info != 0) {
    code_marker_d(&func_scope);
  }
  code_resolve_and_emit();
  return;
}


/* ---- obj_emit_cond_jump @ 177a:0451  [backend] ---- */
/* Backend slot 20: conditional jump to a label (called by gen_branch_true/false). Inferred. */

/* Backend slot 20: conditional jump to a label (called by gen_branch_true/false). Inferred. */

void __stdcall16far obj_emit_cond_jump(int relop,int kind,Label *label)

{
  undefined4 local_6;
  
  if (kind - 2U < 0xd) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((kind - 2U) * 2 + 0x46a)) {
    case 0x17c24:
      local_6 = 0x34201ba3;
      goto LAB_177a_0496;
    }
  }
  local_6 = 0x34201b97;
LAB_177a_0496:
  code_flush_bytes();
  code_cond_jump(label,*(uchar *)((int)local_6 + relop + -0x22));
  code_resolve_and_emit();
  return;
}


/* ---- obj_emit_switch_jump @ 177a:04bf  [backend] ---- */
/* Back-end slot 6 (called through backend+24 = 3420:4F46). */

/* Back-end slot 6 (called through backend+24 = 3420:4F46). */

void __stdcall16far obj_emit_switch_jump(Node *target)

{
  undefined2 in_AX;
  int iVar1;
  
  iVar1 = CONCAT11((char)((uint)in_AX >> 8),0x2e);
  obj_put_code_byte(iVar1);
  iVar1 = CONCAT11((char)((uint)iVar1 >> 8),0xff);
  obj_put_code_byte(iVar1);
  obj_put_code_byte(CONCAT11((char)((uint)iVar1 >> 8),0xa7));
  obj_put_fixup_offset(target);
  code_label((Label *)target);
  return;
}


/* ---- obj_slot02_emit_code @ 177a:04ec  [backend,inferred] ---- */
/* Offset fixup word. */

/* Offset fixup word. */

void __stdcall16far obj_slot02_emit_code(Node *target)

{
  obj_put_fixup_offset(target);
  return;
}


/* ---- obj_emit_switch_lookup @ 177a:04fc  [backend] ---- */
/* Back-end slot 7 (called through backend+28 = 3420:4F4A). */

/* Back-end slot 7 (called through backend+28 = 3420:4F4A). */

void __stdcall16far obj_emit_switch_lookup(Node *target)

{
  undefined2 in_AX;
  
  obj_put_code_byte(CONCAT11((char)((uint)in_AX >> 8),0xbb));
  obj_put_fixup_offset(target);
  return;
}


/* ---- obj_slot14_loop @ 177a:0512  [backend,verified] ---- */
/* E2 F7 (loop $-7). */

/* E2 F7 (loop $-7). */

void __stdcall16far obj_slot14_loop(int a1,int a2)

{
  undefined2 in_AX;
  int a1_00;
  
  a1_00 = CONCAT11((char)((uint)in_AX >> 8),0xe2);
  obj_put_code_byte(a1_00);
  obj_put_code_byte(CONCAT11((char)((uint)a1_00 >> 8),0xf7));
  return;
}


/* ---- obj_slot09_emit_nop_seq @ 177a:0525  [backend,verified] ---- */
/* 2E 3B 07 (cmp ax, cs:[bx]). */

/* 2E 3B 07 (cmp ax, cs:[bx]). */

void obj_slot09_emit_nop_seq(void)

{
  undefined2 in_AX;
  int iVar1;
  
  iVar1 = CONCAT11((char)((uint)in_AX >> 8),0x2e);
  obj_put_code_byte(iVar1);
  iVar1 = CONCAT11((char)((uint)iVar1 >> 8),0x3b);
  obj_put_code_byte(iVar1);
  obj_put_code_byte(CONCAT11((char)((uint)iVar1 >> 8),7));
  return;
}


/* ---- obj_emit_load_ds @ 177a:0538  [] ---- */
/* Back-end slot 24: encodes the DS load of the prologue (CS: mov ds,[DGROUP@] or mov reg,seg DGROUP / mov ds,reg). */

/* Back-end slot 24: encodes the DS load of the prologue (CS: mov ds,[DGROUP@] or mov reg,seg DGROUP
   / mov ds,reg). */

void __stdcall16far obj_emit_load_ds(int reg)

{
  undefined1 uVar1;
  undefined2 in_AX;
  undefined1 uVar2;
  Node *target;
  
  uVar2 = (undefined1)((uint)in_AX >> 8);
  if (opt_model == 0) {
    obj_put_code_byte(CONCAT11(uVar2,0x2e));
    obj_put_code_byte(CONCAT11(uVar2,0x8e));
    obj_put_code_byte(CONCAT11(uVar2,0x1e));
    target = declare_runtime_helper((char *)0x34201bb6);
    obj_fixup_kind2(target);
    obj_slot10_emit_word(0);
  }
  else {
    if (reg == 0x18) {
      uVar1 = 0xbd;
    }
    else {
      uVar1 = 0xb8;
    }
    obj_put_code_byte(CONCAT11(uVar2,uVar1));
    obj_add_fixup('\n',(Node *)0x0);
    obj_slot10_emit_word(0);
    gen_op_r_r(I_MOV,0xb,reg);
  }
  return;
}


/* ---- obj_emit_reg_op_fixup @ 177a:05a1  [inferred] ---- */
/* Opcode + register (table 3420:1B7D) followed by an offset fixup. */

/* Opcode + register (table 3420:1B7D) followed by an offset fixup. */

void __stdcall16far obj_emit_reg_op_fixup(int a1,Node *target)

{
  undefined2 in_AX;
  
  obj_put_code_byte(CONCAT11((char)((uint)in_AX >> 8),*(char *)(a1 + 0x1b7d) + -0x48));
  obj_put_fixup_offset(target);
  return;
}


/* ---- obj_emit_switch_indexed @ 177a:05be  [backend] ---- */
/* Back-end slot 11 (called through backend+44 = 3420:4F5A). */

/* Back-end slot 11 (called through backend+44 = 3420:4F5A). */

void __stdcall16far obj_emit_switch_indexed(int a1)

{
  undefined2 in_AX;
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = CONCAT11((char)((uint)in_AX >> 8),0x2e);
  obj_put_code_byte(iVar1);
  iVar1 = CONCAT11((char)((uint)iVar1 >> 8),0xff);
  obj_put_code_byte(iVar1);
  uVar2 = (undefined1)((uint)iVar1 >> 8);
  if ((uint)a1 < 0x80) {
    obj_put_code_byte(CONCAT11(uVar2,0x67));
    obj_put_code_byte(a1);
  }
  else {
    obj_put_code_byte(CONCAT11(uVar2,0xa7));
    obj_put_code_word(a1);
  }
  return;
}


/* ---- obj_fixup_helper @ 177a:05f2  [verified] ---- */
/* Fixup to a runtime helper. */

/* Fixup to a runtime helper. */

int obj_fixup_helper(int a1)

{
  uchar a1_00;
  Node *pNVar1;
  Node *target;
  
  a1_00 = '\v';
  target = declare_runtime_helper((char *)CONCAT22(0x3420,a1));
  pNVar1 = (Node *)target;
  obj_add_fixup(a1_00,target);
  return (int)pNVar1;
}


/* ---- obj_emit_insn @ 177a:060a  [backend] ---- */
/* Backend slot: encodes one instruction into the object code buffer. Was misnamed obj_emit_push_imm. */

/* Backend slot: encodes one instruction into the object code buffer. Was misnamed
   obj_emit_push_imm. */

void __stdcall16far obj_emit_insn(int insn,int form)

{
  char cVar1;
  word a1;
  Node *target;
  int iVar2;
  undefined1 uVar5;
  undefined1 uVar4;
  uint uVar3;
  char cVar6;
  undefined2 unaff_BP;
  int iVar7;
  int iStack_6;
  undefined1 local_3;
  
  frame_reg_noted = 0;
  obj_note_frame_reg(0x4cd6);
  obj_note_frame_reg(0x4ce0);
  _local_3 = CONCAT21(unaff_BP,*(undefined1 *)(insn * 4 + 0x1ae6));
  if (insn == 0x4e) {
    obj_fixup_helper(0x1bbe);
    obj_slot10_emit_word(-0x6470);
    return;
  }
  if ((0x1d < insn) && (frame_reg_noted != 0)) {
    iVar2 = segreg_prefix(frame_reg_noted);
    obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),(char)iVar2 + '&'));
  }
  if (0x3d < insn) {
    obj_put_code_byte(*(int *)(insn + 0x1b2d));
  }
  target = insn_dst.sym;
  a1 = insn_dst.value;
  if (0x44 < (uint)insn) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  uVar4 = (undefined1)((uint)insn >> 8);
  uVar5 = (undefined1)(insn_dst.value >> 8);
  switch((undefined4)*(undefined2 *)(insn * 2 + 0x68d)) {
  case 0x17eb7:
    if (insn_dst.value == 3) {
      obj_put_code_byte(CONCAT11(uVar4,0xcc));
      return;
    }
    obj_put_code_byte(CONCAT11(uVar4,0xcd));
    goto LAB_177a_075c;
  case 97999:
    if (insn_src.kind == 4) {
      obj_put_code_byte(CONCAT11(uVar4,0xe4));
      obj_put_code_byte(insn_src.value);
    }
    else {
      obj_put_code_byte(CONCAT11(uVar4,0xec));
    }
    break;
  case 0x17eef:
    if (insn_dst.kind == 1) {
      obj_put_code_byte(CONCAT11(uVar4,0xee));
      return;
    }
    obj_put_code_byte(CONCAT11(uVar4,0xe6));
LAB_177a_075c:
    obj_put_code_byte(insn_dst.value);
    break;
  case 0x17f0f:
    if (form == 0xc) {
      _local_3 = CONCAT21(unaff_BP,0xd8);
    }
  case 0x17f19:
    if (frame_reg_noted - 10 < 4) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((frame_reg_noted - 10) * 2 + 0x78d)) {
      case 0x17f35:
        iVar2 = obj_fixup_helper(0x1bc5);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x9b));
        iVar2 = obj_fixup_helper(0x1bcc);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x3e));
        break;
      case 0x17f51:
        iVar2 = obj_fixup_helper(0x1bd3);
        iVar2 = CONCAT11((char)((uint)iVar2 >> 8),0x9b);
        obj_put_code_byte(iVar2);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x26));
        break;
      case 0x17f66:
        iVar2 = obj_fixup_helper(0x1bda);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x9b));
        iVar2 = obj_fixup_helper(0x1be1);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x36));
        break;
      case 0x17f82:
        iVar2 = obj_fixup_helper(0x1be8);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x9b));
        iVar2 = obj_fixup_helper(0x1bef);
        obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x2e));
      }
    }
    else {
      iVar2 = obj_fixup_helper(0x1bf6);
      obj_put_code_byte(CONCAT11((char)((uint)iVar2 >> 8),0x9b));
    }
    if (insn_dst.kind == 0) {
      obj_slot10_emit_word(*(int *)(insn * 4 + 0x1ae4));
    }
    else if (insn_dst.kind == 1) {
      obj_slot10_emit_word(*(int *)(insn * 4 + 0x1ae4) + (uint)insn_dst.reg * 0x100);
    }
    else {
      obj_put_code_byte(iVar7);
      obj_put_modrm(0x4cd6,(int)*(char *)(insn * 4 + 0x1ae7));
    }
    break;
  case 0x1801a:
    uVar3 = obj_slot10_emit_word(insn_src.value);
    obj_put_code_byte(uVar3 & 0xff00);
    break;
  case 0x1802b:
    if (insn_dst.kind == 1) {
      cVar1 = *(char *)(insn_dst.reg + 0x1b7d);
      cVar6 = cVar1 >> 7;
      if ((insn_dst.reg < 0xe) || (0x15 < insn_dst.reg)) {
        obj_put_code_byte(CONCAT11(cVar6,cVar1 + 'H'));
      }
      else {
        obj_put_code_byte(CONCAT11(cVar6,0xfe));
        obj_put_code_byte(CONCAT11(cVar6,cVar1 + -0x38));
      }
    }
    else {
      if (form < 3) {
        iVar7 = CONCAT11(uVar4,0xfe);
      }
      else {
        iVar7 = CONCAT11(uVar4,0xff);
      }
      obj_put_code_byte(iVar7);
      obj_put_modrm(0x4cd6,8);
    }
    break;
  case 0x18088:
    if (insn_dst.kind == 1) {
      cVar1 = *(char *)(insn_dst.reg + 0x1b7d);
      cVar6 = cVar1 >> 7;
      if ((insn_dst.reg < 0xe) || (0x15 < insn_dst.reg)) {
        obj_put_code_byte(CONCAT11(cVar6,cVar1 + '@'));
        return;
      }
      obj_put_code_byte(CONCAT11(cVar6,0xfe));
      obj_put_code_byte(CONCAT11(cVar6,cVar1 + -0x40));
      return;
    }
    if (form < 3) {
      iVar7 = CONCAT11(uVar4,0xfe);
    }
    else {
      iVar7 = CONCAT11(uVar4,0xff);
    }
    obj_put_code_byte(iVar7);
    goto LAB_177a_0937;
  case 0x180e4:
    if (insn_dst.kind == 1) {
      iVar7 = segreg_prefix((uint)insn_dst.reg);
      if (iVar7 < 0) {
        obj_put_code_byte((uint)(byte)(*(char *)(insn_dst.reg + 0x1b7d) + 0x58));
        return;
      }
      iVar7 = segreg_prefix((uint)insn_dst.reg);
      obj_put_code_byte(CONCAT11((char)((uint)iVar7 >> 8),(char)iVar7 + '\a'));
      return;
    }
    obj_put_code_byte(CONCAT11(uVar4,0x8f));
LAB_177a_0937:
    obj_put_modrm(0x4cd6,0);
    break;
  case 0x18126:
    if (insn_dst.kind == 1) {
      iVar7 = segreg_prefix((uint)insn_dst.reg);
      if (iVar7 < 0) {
        obj_put_code_byte((uint)(byte)(*(char *)(insn_dst.reg + 0x1b7d) + 0x50));
        return;
      }
      iVar7 = segreg_prefix((uint)insn_dst.reg);
      obj_put_code_byte(CONCAT11((char)((uint)iVar7 >> 8),(char)iVar7 + '\x06'));
      return;
    }
    if (insn_dst.kind != 4) {
      obj_put_code_byte(CONCAT11(uVar4,0xff));
      obj_put_modrm(0x4cd6,0x30);
      return;
    }
    if ((0x7f < (int)insn_dst.value) || ((int)insn_dst.value < -0x80)) {
      obj_put_code_byte(CONCAT11(uVar5,0x68));
LAB_177a_09ef:
      obj_slot10_emit_word(a1);
      return;
    }
    iVar7 = CONCAT11(uVar5,0x6a);
    obj_put_code_byte(iVar7);
    uVar4 = (undefined1)((uint)iVar7 >> 8);
    goto LAB_177a_09dd;
  case 0x181ad:
    if (insn_dst.kind != 4) {
      if (form < 3) {
        iVar7 = CONCAT11(uVar4,0xf6);
      }
      else {
        iVar7 = CONCAT11(uVar4,0xf7);
      }
      obj_put_code_byte(iVar7);
      obj_put_modrm(0x4cd6,(int)*(char *)(insn + 0x1b2d));
      return;
    }
    if ((0x7f < (int)insn_dst.value) || ((int)insn_dst.value < -0x80)) {
      iVar7 = CONCAT11(uVar5,0x69);
      obj_put_code_byte(iVar7);
      obj_put_code_byte(CONCAT11((char)((uint)iVar7 >> 8),0xc0));
      goto LAB_177a_09ef;
    }
    iVar7 = CONCAT11(uVar5,0x6b);
    obj_put_code_byte(iVar7);
    iVar7 = CONCAT11((char)((uint)iVar7 >> 8),0xc0);
    obj_put_code_byte(iVar7);
    uVar4 = (undefined1)((uint)iVar7 >> 8);
LAB_177a_09dd:
    iStack_6._0_1_ = (undefined1)a1;
    obj_put_code_byte(CONCAT11(uVar4,(undefined1)iStack_6));
    break;
  case 0x18200:
    if (((insn_src.kind == 4) || (insn_src.kind == 2)) || (insn_src.kind == 3)) {
      if (insn_dst.kind == 1) {
        iStack_6 = *(char *)(insn_dst.reg + 0x1b7d) + 0xb0;
        if (2 < form) {
          iStack_6 = *(char *)(insn_dst.reg + 0x1b7d) + 0xb8;
        }
        obj_put_code_byte(iStack_6);
      }
      else {
        iStack_6 = 0xc6;
        if (2 < form) {
          iStack_6 = 199;
        }
        obj_put_code_byte(iStack_6);
        obj_put_modrm(0x4cd6,0);
      }
      obj_put_immediate(form,0);
      return;
    }
    iStack_6 = 0x88;
    if (2 < form) {
      iStack_6 = 0x89;
    }
    if (insn_dst.kind == 1) {
      iVar7 = segreg_prefix((uint)insn_dst.reg);
      if (-1 < iVar7) {
        obj_put_code_byte(CONCAT11((char)((uint)iVar7 >> 8),0x8e));
        goto LAB_177a_0c22;
      }
      if ((insn_src.kind != 1) || (iVar7 = segreg_prefix((uint)insn_src.reg), iVar7 < 0)) {
        if (((insn_dst.reg == 1) || (insn_dst.reg == 0xe)) &&
           (((insn_src.kind != 1 && (insn_src.reg == 0)) && (insn_src.b2 == 0)))) {
          iStack_6 = 0x9a;
          if (2 < form) {
            iStack_6 = 0x9b;
          }
          obj_put_modrm(0x4ce0,iStack_6);
          return;
        }
        goto LAB_177a_0b53;
      }
    }
    else {
      iVar7 = segreg_prefix((uint)insn_src.reg);
      if (iVar7 < 0) {
        if ((((insn_src.reg != 1) && (insn_src.reg != 0xe)) || (insn_dst.reg != 0)) ||
           (insn_dst.b2 != 0)) goto LAB_177a_0bf6;
        iStack_6 = 0x9c;
        if (2 < form) {
          iStack_6 = 0x9d;
        }
        goto LAB_177a_0bb8;
      }
    }
    obj_put_code_byte(CONCAT11((char)((uint)iVar7 >> 8),0x8c));
    obj_put_modrm(0x4cd6,iVar7);
    break;
  case 0x18365:
    iVar7 = obj_encode_short_form(insn,form);
    if (iVar7 != 0) {
      return;
    }
    iStack_6 = (int)*(char *)(insn + 0x1b2d);
    if (2 < form) {
      iStack_6 = iStack_6 + 1;
    }
    if (insn_dst.kind == 1) {
      if (insn != 0x3c) {
LAB_177a_0b53:
        iStack_6 = iStack_6 + 2;
      }
      cVar1 = *(char *)(insn_dst.reg + 0x1b7d);
    }
    else {
LAB_177a_0bf6:
      cVar1 = *(char *)(insn_src.reg + 0x1b7d);
      F_SCOPY_(&insn_src,&insn_dst);
    }
    iVar7 = (int)cVar1 << 3;
    obj_put_code_byte(iStack_6);
LAB_177a_0c22:
    obj_put_modrm(0x4ce0,iVar7);
    break;
  case 0x183cd:
    obj_put_modrm(0x4ce0,(int)*(char *)(insn_dst.reg + 0x1b7d) << 3);
    break;
  case 0x183ea:
    if ((insn_src.kind == 4) && (insn_src.value != 1)) {
      iStack_6 = 0xc0;
      if (2 < form) {
        iStack_6 = 0xc1;
      }
    }
    else {
      iStack_6 = 0xd0;
      if (2 < form) {
        iStack_6 = 0xd1;
      }
      if (insn_src.kind != 4) {
        iStack_6 = iStack_6 + 2;
      }
    }
    obj_put_code_byte(iStack_6);
    if (insn == 0x26) {
      iVar7 = 0x20;
    }
    else if (insn == 0x27) {
      iVar7 = 0x28;
    }
    else if (insn == 0x29) {
      iVar7 = 0x10;
    }
    else if (insn == 0x2a) {
      iVar7 = 0x18;
    }
    else {
      iVar7 = 0x38;
    }
    uVar4 = 0x4c;
    obj_put_modrm(0x4cd6,iVar7);
    if ((insn_src.kind == 4) && (insn_src.value != 1)) {
      obj_put_code_byte(CONCAT11(uVar4,(undefined1)insn_src.value));
    }
    break;
  case 0x1847a:
    if (insn_src.kind == 0) {
      obj_put_code_byte(CONCAT11(uVar4,0xcb));
      return;
    }
    obj_put_code_byte(CONCAT11(uVar4,0xca));
    goto LAB_177a_0cff;
  case 0x18492:
    if (insn_src.kind == 0) {
      obj_put_code_byte(CONCAT11(uVar4,0xc3));
      return;
    }
    obj_put_code_byte(CONCAT11(uVar4,0xc2));
LAB_177a_0cff:
    obj_slot10_emit_word(insn_src.value);
    break;
  case 0x184b3:
    if (insn_dst.kind == 1) {
      obj_put_code_byte((uint)(byte)(*(char *)(insn_dst.reg + 0x1b7d) - 0x30));
      return;
    }
    if (form == 0xc) {
      iStack_6 = 0x18;
    }
    else {
      iStack_6 = 0x10;
    }
LAB_177a_0bb8:
    obj_put_modrm(0x4cd6,iStack_6);
    break;
  case 0x184e4:
    if (form == 0x13) {
      if ((opt_model != 0) && (*(char *)((int)&((Node *)insn_dst.sym)->left + 2) == '\x02')) {
        obj_put_code_byte(CONCAT11(uVar4,0x9a));
        obj_fixup_kind7(target);
        obj_put_code_word(0);
        goto LAB_177a_0dc2;
      }
      insn = CONCAT11(uVar4,0xe);
      obj_put_code_byte(insn);
    }
    obj_put_code_byte(CONCAT11((char)((uint)insn >> 8),0xe8));
    obj_fixup_kind6(target);
    goto LAB_177a_0dc2;
  case 0x18532:
    F_SCOPY_(&insn_src,&insn_dst);
    obj_put_immediate(5,0);
    break;
  case 0x18550:
    obj_fixup_kind7(insn_dst.sym);
    obj_put_code_word(insn_dst.value);
LAB_177a_0dc2:
    obj_put_code_word(0);
  }
  return;
}


/* ---- obj_note_frame_reg @ 177a:0dd0  [inferred] ---- */
/* Records the first register operand (3420:4F0C). */

/* Records the first register operand (3420:4F0C). */

void obj_note_frame_reg(int a1)

{
  if ((*(char *)a1 == '\x05') && (frame_reg_noted == 0)) {
    frame_reg_noted = (word)*(byte *)(a1 + 1);
  }
  return;
}


/* ---- segreg_prefix @ 177a:0dee  [inferred] ---- */
/* Segment-override prefix byte for es/ds/cs/ss. */

/* Segment-override prefix byte for es/ds/cs/ss. */

int segreg_prefix(int a1)

{
  int iVar1;
  
  if (a1 - 10U < 4) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((a1 - 10U) * 2 + 0xe05)) {
    case 0x185ad:
      iVar1 = 0;
      break;
    case 0x185b1:
      iVar1 = 0x10;
      break;
    case 0x185b6:
      iVar1 = 0x18;
      break;
    case 0x185bb:
      iVar1 = 8;
    }
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}


/* ---- obj_encode_short_form @ 177a:0e27  [inferred] ---- */
/* Tries the short encoding of an immediate operand. */

/* Tries the short encoding of an immediate operand. */

int obj_encode_short_form(int a1,int a2)

{
  int local_6;
  int local_4;
  
  if (((insn_src.kind != 2) && (insn_src.kind != 3)) && (insn_src.kind != 4)) {
    return 0;
  }
  if (insn_src.kind == 4) {
    if ((a2 < 3) || (((insn_src.value & 0xff80) != 0 && ((insn_src.value & 0xff80) != 0xff80)))) {
      local_6 = 0;
    }
    else {
      local_6 = 2;
    }
    if (((a1 != 0x31) && (a1 != 0x32)) && ((a1 != 0x3c && (a1 != 0x34)))) goto LAB_177a_0e8f;
  }
  local_6 = 0;
LAB_177a_0e8f:
  if ((insn_dst.kind == 1) && ((insn_dst.reg == 1 || (insn_dst.reg == 0xe)))) {
    if (a1 - 0x2fU < 0xe) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((a1 - 0x2fU) * 2 + 0xebd)) {
      case 0x18679:
        local_6 = 4;
        break;
      case 0x18680:
        local_6 = 0x2c;
        break;
      case 0x18687:
        local_6 = 0x14;
        break;
      case 0x1868e:
        local_6 = 0x1c;
        break;
      case 0x18695:
        local_6 = 0x3c;
        break;
      case 0x1869c:
        local_6 = 0x24;
        break;
      case 0x186a3:
        local_6 = 0xc;
        break;
      case 0x186aa:
        local_6 = 0xa8;
        break;
      case 0x186b1:
        local_6 = 0x34;
      }
    }
    if (2 < a2) {
      local_6 = local_6 + 1;
    }
    obj_put_code_byte(local_6);
    local_6 = 0;
  }
  else {
    if (a1 == 0x3c) {
      local_4 = 0xf6;
    }
    else {
      local_4 = 0x80;
    }
    local_4 = local_4 + local_6;
    if (2 < a2) {
      local_4 = local_4 + 1;
    }
    obj_put_code_byte(local_4);
    if (a1 - 0x2fU < 0xe) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((a1 - 0x2fU) * 2 + 0xf60)) {
      case 0x1871c:
        local_4 = 0x28;
        break;
      case 0x18723:
        local_4 = 0x10;
        break;
      case 0x1872a:
        local_4 = 0x18;
        break;
      case 0x18731:
        local_4 = 0x38;
        break;
      case 0x18738:
        local_4 = 0x20;
        break;
      case 0x1873f:
        local_4 = 8;
        break;
      case 0x18746:
        local_4 = 0;
        break;
      case 0x1874d:
        local_4 = 0x30;
      }
    }
    obj_put_modrm(0x4cd6,local_4);
  }
  obj_put_immediate(a2,local_6);
  return 1;
}


/* ---- obj_put_immediate @ 177a:0fd2  [inferred] ---- */
/* Writes an immediate operand (byte/word, with fixup). */

/* Writes an immediate operand (byte/word, with fixup). */

void obj_put_immediate(int a1,int a2)

{
  if (insn_src.kind != 2) {
    if (insn_src.kind == 4) {
      obj_put_code_byte(insn_src.value & 0xff);
      if (a1 < 3) {
        return;
      }
      if (a2 == 0) {
        obj_put_code_byte((int)insn_src.value >> 8);
        return;
      }
      return;
    }
    if (insn_src.kind != 5) {
      obj_fixup_kind4((Node *)CONCAT22(insn_src.sym._2_2_,(Node *)insn_src.sym));
      obj_put_code_word(0);
      return;
    }
    if ((Node *)insn_src.sym == (Node *)0x0 && insn_src.sym._2_2_ == 0) goto LAB_177a_1021;
  }
  obj_fixup_kind2((Node *)CONCAT22(insn_src.sym._2_2_,(Node *)insn_src.sym));
LAB_177a_1021:
  obj_put_code_word(insn_src.value);
  return;
}


/* ---- obj_emit_call @ 177a:103f  [backend] ---- */
/* Back-end slot 16 (called through backend+64 = 3420:4F6E). */

/* Back-end slot 16 (called through backend+64 = 3420:4F6E). */

void __stdcall16far obj_emit_call(void *a1)

{
  int a1_00;
  undefined1 uVar1;
  Node *target;
  
  target = declare_runtime_helper(a1);
  uVar1 = (undefined1)((ulong)target >> 8);
  regtrack_reset();
  if (opt_near_helpers == 0) {
    if (opt_model != 0) {
      obj_put_code_byte(CONCAT11(uVar1,0x9a));
      obj_fixup_kind7(target);
      obj_put_code_word(0);
      goto LAB_177a_1097;
    }
    a1_00 = CONCAT11(uVar1,0xe);
    obj_put_code_byte(a1_00);
    uVar1 = (undefined1)((uint)a1_00 >> 8);
  }
  obj_put_code_byte(CONCAT11(uVar1,0xe8));
  obj_fixup_kind6(target);
LAB_177a_1097:
  obj_put_code_word(0);
  return;
}


/* ---- obj_put_modrm @ 177a:10a3  [inferred] ---- */
/* ModR/M byte plus displacement for an operand. */

/* ModR/M byte plus displacement for an operand. */

void obj_put_modrm(int a1,int a2)

{
  uint uVar1;
  uint uVar2;
  
  if (*(char *)a1 == '\x01') {
    obj_put_code_byte((uint)(byte)((*(char *)(*(byte *)(a1 + 3) + 0x1b7d) + (char)a2) - 0x40));
  }
  else {
    if ((*(char *)(a1 + 3) == '\0') && (*(char *)(a1 + 2) == '\0')) {
      uVar2 = 0x80;
      uVar1 = a2 + 6;
    }
    else {
      if ((*(int *)(a1 + 6) == 0 && *(int *)(a1 + 8) == 0) &&
         ((*(int *)(a1 + 4) < 0x80 && (-0x81 < *(int *)(a1 + 4))))) {
        if ((*(int *)(a1 + 4) == 0) &&
           ((*(char *)(a1 + 3) != '\x18' || (*(char *)(a1 + 2) != '\0')))) {
          uVar2 = 0;
        }
        else {
          uVar2 = 0x40;
        }
      }
      else {
        uVar2 = 0x80;
      }
      a2 = a2 | uVar2;
      if (*(char *)(a1 + 2) == '\x06') {
        a2 = a2 | 1;
      }
      if (*(char *)(a1 + 3) == '\x18') {
        a2 = a2 | 2;
      }
      if (((*(char *)(a1 + 2) == '\0') || (uVar1 = a2, *(char *)(a1 + 3) == '\0')) &&
         (uVar1 = a2 | 4, *(char *)(a1 + 3) == '\x03')) {
        uVar1 = a2 | 7;
      }
    }
    a2 = uVar1;
    obj_put_code_byte(a2);
    if (uVar2 == 0x80) {
      if (*(int *)(a1 + 6) != 0 || *(int *)(a1 + 8) != 0) {
        obj_fixup_kind2((Node *)CONCAT22(*(undefined2 *)(a1 + 8),(Node *)*(undefined2 *)(a1 + 6)));
      }
      obj_put_code_word(*(int *)(a1 + 4));
    }
    else if (uVar2 == 0x40) {
      obj_put_code_byte(*(int *)(a1 + 4));
    }
  }
  return;
}

