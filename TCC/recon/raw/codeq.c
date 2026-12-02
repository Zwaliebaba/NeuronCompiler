/* codeq.c - module in code segment 22e4 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- code_flush_all_thunk @ 22e4:0008  [] ---- */

void __cdecl16far code_flush_all_thunk(void)

{
  while ((CodeItem *)code_head != (CodeItem *)0x0 || code_head._2_2_ != 0) {
    queue_min_size = 500;
    queue_max_size = 500;
    code_resolve_and_emit();
  }
  queue_min_size = 0;
  queue_max_size = 0;
  code_ptr = (char *)work_buf + 1;
  code_chunk_start = (char *)work_buf + 1;
  code_flush_ptr = (char *)work_buf;
  return;
}


/* ---- code_flush_all @ 22e4:0018  [] ---- */
/* Drains the code queue completely and resets the byte ring buffer. */

/* Drains the code queue completely and resets the byte ring buffer. */

void __cdecl16far code_flush_all(void)

{
  while ((CodeItem *)code_head != (CodeItem *)0x0 || code_head._2_2_ != 0) {
    queue_min_size = 500;
    queue_max_size = 500;
    code_resolve_and_emit();
  }
  queue_min_size = 0;
  queue_max_size = 0;
  code_ptr = (char *)work_buf + 1;
  code_chunk_start = (char *)work_buf + 1;
  code_flush_ptr = (char *)work_buf;
  return;
}


/* ---- code_new_item @ 22e4:003d  [verified] ---- */
/* Appends a 20-byte item to the code queue (3420:7490 head / 7494 tail, free list 7498). kind: 1 jmp, 2 label, 3 jcc, 4/5 jcc short/long, 6 deleted jmp, 7 long jmp, 8 run of code bytes, 9 marker. */

/* Appends a 20-byte item to the code queue (3420:7490 head / 7494 tail, free list 7498). kind: 1
   jmp, 2 label, 3 jcc, 4/5 jcc short/long, 6 deleted jmp, 7 long jmp, 8 run of code bytes, 9
   marker. */

CodeItem * code_new_item(int kind,int min_size,int max_size)

{
  CodeItem *pCVar1;
  undefined2 uVar2;
  undefined4 local_6;
  
  if (code_free == (CodeItem *)0x0) {
    local_6 = xalloc(0x14);
  }
  else {
    local_6 = code_free;
    code_free = ((CodeItem *)code_free)->next;
  }
  if ((CodeItem *)code_head == (CodeItem *)0x0 && code_head._2_2_ == 0) {
    code_head._0_2_ = (CodeItem *)local_6;
    code_head._2_2_ = local_6._2_2_;
  }
  else {
    uVar2 = (undefined2)((ulong)code_tail >> 0x10);
    pCVar1 = (CodeItem *)code_tail;
    *(int *)((int)&pCVar1->next + 2) = local_6._2_2_;
    *(CodeItem **)&pCVar1->next = (CodeItem *)local_6;
  }
  *(undefined2 *)((int)&((CodeItem *)local_6)->prev + 2) = code_tail._2_2_;
  *(CodeItem **)&local_6->prev = (CodeItem *)code_tail;
  *(undefined2 *)((int)&((CodeItem *)local_6)->next + 2) = 0;
  *(undefined2 *)&((CodeItem *)local_6)->next = 0;
  ((CodeItem *)local_6)->kind = (CodeKind)kind;
  ((CodeItem *)local_6)->min_size = min_size;
  ((CodeItem *)local_6)->max_size = max_size;
  ((CodeItem *)local_6)->w14 = 0;
  code_tail = local_6;
  queue_min_size = queue_min_size + min_size;
  queue_max_size = queue_max_size + max_size;
  return local_6;
}


/* ---- code_jump @ 22e4:00f4  [] ---- */
/* Queues an unconditional jmp to label (kind 1). */

/* Queues an unconditional jmp to label (kind 1). */

void __stdcall16far code_jump(Label *label)

{
  undefined2 uVar1;
  CodeItem *pCVar2;
  Label *pLStack_6;
  undefined2 uStack_4;
  
  code_flush_bytes();
  pCVar2 = code_new_item(1,0,3);
  uStack_4 = (undefined2)((ulong)label >> 0x10);
  pLStack_6 = (Label *)label;
  uVar1 = (undefined2)((ulong)pCVar2 >> 0x10);
  *(undefined2 *)((int)&((CodeItem *)pCVar2)->target + 2) = uStack_4;
  *(Label **)&((CodeItem *)pCVar2)->target = pLStack_6;
  code_resolve_and_emit();
  return;
}


/* ---- code_label @ 22e4:0129  [verified] ---- */
/* Defines label (kind 2); a preceding jmp is provisionally made short. */

/* Defines label (kind 2); a preceding jmp is provisionally made short. */

void __stdcall16far code_label(Label *label)

{
  undefined2 uVar1;
  CodeItem *pCVar2;
  int iVar3;
  CodeItem *pCVar4;
  undefined4 local_6;
  
  regtrack_reset();
  code_flush_bytes();
  iVar3 = (int)((ulong)code_tail >> 0x10);
  pCVar2 = (CodeItem *)code_tail;
  local_6 = code_tail;
  if (pCVar2 == (CodeItem *)0x0 && iVar3 == 0) goto LAB_22e4_0164;
  if (pCVar2->kind != CK_BYTES) goto LAB_22e4_0164;
  if (pCVar2->max_size != 0) goto LAB_22e4_0164;
  do {
    local_6 = local_6->prev;
LAB_22e4_0164:
  } while (((CodeItem *)local_6 != (CodeItem *)0x0 || local_6._2_2_ != 0) &&
          (((CodeItem *)local_6)->kind == CK_MARKER));
  if ((CodeItem *)local_6 != (CodeItem *)0x0 || local_6._2_2_ != 0) {
    if (((CodeItem *)local_6)->kind == CK_JMP) {
      ((CodeItem *)local_6)->min_size = 2;
      queue_min_size = queue_min_size + 2;
    }
  }
  pCVar4 = code_new_item(2,0,0);
  uVar1 = (undefined2)((ulong)pCVar4 >> 0x10);
  *(undefined2 *)((int)&((CodeItem *)pCVar4)->target + 2) = label._2_2_;
  *(Label **)&((CodeItem *)pCVar4)->target = (Label *)label;
  code_resolve_and_emit();
  return;
}


/* ---- code_cond_jump @ 22e4:01c0  [verified] ---- */
/* Queues a conditional jump (kind 3, 2 bytes short / 5 bytes long). */

/* Queues a conditional jump (kind 3, 2 bytes short / 5 bytes long). */

void __stdcall16far code_cond_jump(Label *label,uchar cond)

{
  undefined2 uVar1;
  CodeItem *pCVar2;
  CodeItem *pCVar3;
  
  pCVar3 = code_new_item(3,2,5);
  pCVar2 = (CodeItem *)pCVar3;
  uVar1 = (undefined2)((ulong)pCVar3 >> 0x10);
  *(undefined2 *)((int)&pCVar2->target + 2) = label._2_2_;
  *(Label **)&pCVar2->target = (Label *)label;
  pCVar2->cond = cond;
  return;
}


/* ---- code_flush_bytes @ 22e4:01f9  [] ---- */
/* Turns the bytes pending in the ring buffer 3420:50FE..60FD into a kind-8 item. */

/* Turns the bytes pending in the ring buffer 3420:50FE..60FD into a kind-8 item. */

void __cdecl16far code_flush_bytes(void)

{
  undefined2 uVar1;
  CodeItem *pCVar2;
  CodeItem *pCVar3;
  
  if (code_pending != 0) {
    pCVar3 = code_new_item(8,pending_code_size,pending_code_size);
    pCVar2 = (CodeItem *)pCVar3;
    uVar1 = (undefined2)((ulong)pCVar3 >> 0x10);
    *(undefined2 *)((int)&pCVar2->target + 2) = 0x3420;
    *(char **)&pCVar2->target = code_chunk_start;
    pCVar2->w14 = code_pending;
    pending_code_size = 0;
    code_pending = 0;
    code_chunk_start = code_ptr;
  }
  return;
}


/* ---- code_resolve_and_emit @ 22e4:0248  [verified] ---- */
/* Branch shortening: jumps to the next label are deleted, others resolved short (<=126 bytes) or long; finished items go to backend slot 8. */

/* Branch shortening: jumps to the next label are deleted, others resolved short (<=126 bytes) or
   long; finished items go to backend slot 8. */

void __cdecl16far code_resolve_and_emit(void)

{
  CodeItem *pCVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  CodeItem *pCVar5;
  undefined2 uVar6;
  
LAB_22e4_0478:
  do {
    pCVar1 = (CodeItem *)code_head;
    iVar2 = code_head._2_2_;
    if ((CodeItem *)code_head == (CodeItem *)0x0 && code_head._2_2_ == 0) {
      code_tail = (CodeItem *)0x0;
      return;
    }
    uVar3 = ((CodeItem *)code_head)->kind - 1;
  } while (8 < uVar3);
                    /* WARNING: Switch is manually overridden */
  pCVar5 = (CodeItem *)code_tail;
  uVar6 = (undefined2)((ulong)code_tail >> 0x10);
  switch((undefined4)*(undefined2 *)(uVar3 * 2 + 0x273)) {
  case 0x230c5:
    if (((pCVar5->kind == CK_LABEL) &&
        (*(int *)((int)&((CodeItem *)code_head)->target + 2) == *(int *)((int)&pCVar5->target + 2)))
       && (*(int *)&((CodeItem *)code_head)->target == *(int *)&pCVar5->target)) {
      if (queue_max_size < 0x82) {
        ((CodeItem *)code_head)->kind = CK_DELETED;
        queue_max_size = queue_max_size + (pCVar1->min_size - pCVar1->max_size);
        pCVar1->max_size = pCVar1->min_size;
      }
      else {
        if (queue_min_size < 0x80) {
          return;
        }
        ((CodeItem *)code_head)->kind = CK_LONG_JMP;
        queue_min_size = queue_min_size + (pCVar1->max_size - pCVar1->min_size);
        pCVar1->min_size = pCVar1->max_size;
      }
    }
    if (queue_min_size < 0x104) {
      return;
    }
    iVar4 = label_in_short_range
                      ((Label *)CONCAT22(*(undefined2 *)((int)&pCVar1->target + 2),
                                         *(Label **)&pCVar1->target));
    if (iVar4 == 0) {
      pCVar1->kind = CK_LONG_JMP;
LAB_22e4_0327:
      queue_min_size = queue_min_size + (pCVar1->max_size - pCVar1->min_size);
      pCVar1->min_size = pCVar1->max_size;
      goto LAB_22e4_0478;
    }
    pCVar1->kind = CK_DELETED;
    break;
  case 0x23181:
    if (((pCVar5->kind == CK_LABEL) &&
        (*(int *)((int)&((CodeItem *)code_head)->target + 2) == *(int *)((int)&pCVar5->target + 2)))
       && (*(int *)&((CodeItem *)code_head)->target == *(int *)&pCVar5->target)) {
      if (queue_max_size < 0x82) {
        ((CodeItem *)code_head)->kind = CK_JCC_SHORT;
        queue_max_size = queue_max_size + (pCVar1->min_size - pCVar1->max_size);
        pCVar1->max_size = pCVar1->min_size;
      }
      else {
        if (queue_min_size < 0x80) {
          return;
        }
        ((CodeItem *)code_head)->kind = CK_JCC_LONG;
        queue_min_size = queue_min_size + (pCVar1->max_size - pCVar1->min_size);
        pCVar1->min_size = pCVar1->max_size;
      }
    }
    if (queue_min_size < 0x104) {
      return;
    }
    iVar4 = label_in_short_range
                      ((Label *)CONCAT22(*(undefined2 *)((int)&pCVar1->target + 2),
                                         *(Label **)&pCVar1->target));
    if (iVar4 == 0) {
      pCVar1->kind = CK_JCC_LONG;
      goto LAB_22e4_0327;
    }
    pCVar1->kind = CK_JCC_SHORT;
    break;
  case 0x2323d:
    if (queue_min_size < 0x103) {
      return;
    }
    delete_jumps_to_label
              ((Label *)CONCAT22(*(undefined2 *)((int)&((CodeItem *)code_head)->target + 2),
                                 *(Label **)&((CodeItem *)code_head)->target));
  case 0x23256:
    code_flush_ptr = code_flush_ptr + pCVar1->w14;
    if ((char *)work_buf + 0xfff < code_flush_ptr) {
      code_flush_ptr = code_flush_ptr + -0x1000;
    }
  case 0x23275:
    goto override_jmp_22e4_026e_case_3;
  }
  queue_max_size = queue_max_size + (pCVar1->min_size - pCVar1->max_size);
  pCVar1->max_size = pCVar1->min_size;
  goto LAB_22e4_0478;
override_jmp_22e4_026e_case_3:
  (*(void *)backend.emit_code_item)(0x2000,pCVar1);
  code_head = pCVar1->next;
  *(int *)((int)&pCVar1->next + 2) = code_free._2_2_;
  *(CodeItem **)&pCVar1->next = (CodeItem *)code_free;
  code_free._2_2_ = iVar2;
  code_free._0_2_ = pCVar1;
  queue_min_size = queue_min_size - pCVar1->min_size;
  queue_max_size = queue_max_size - pCVar1->max_size;
  goto LAB_22e4_0478;
}


/* ---- label_in_short_range @ 22e4:0494  [] ---- */
/* 1 if label is defined within 126 bytes ahead in the queue. */

/* 1 if label is defined within 126 bytes ahead in the queue. */

int label_in_short_range(Label *label)

{
  CodeItem **ppCVar1;
  CodeItem *pCVar2;
  int iVar3;
  int iVar4;
  CodeItem *local_6;
  
  iVar4 = 0;
  pCVar2 = ((CodeItem *)code_head)->next;
  local_6 = (CodeItem *)pCVar2;
  iVar3 = (int)((ulong)pCVar2 >> 0x10);
  do {
    if ((local_6 == (CodeItem *)0x0 && iVar3 == 0) || (0x7e < iVar4)) {
      return 0;
    }
    if (local_6->kind == CK_LABEL) {
      if ((*(int *)((int)&local_6->target + 2) == label._2_2_) &&
         (*(Label **)&local_6->target == (Label *)label)) {
        return 1;
      }
    }
    iVar4 = iVar4 + local_6->max_size;
    ppCVar1 = &local_6->next;
    local_6 = (CodeItem *)*ppCVar1;
    iVar3 = (int)((ulong)*ppCVar1 >> 0x10);
  } while( true );
}


/* ---- delete_jumps_to_label @ 22e4:04f7  [] ---- */

int delete_jumps_to_label(Label *label)

{
  CodeItem **ppCVar1;
  CodeItem *pCVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  CodeItem *local_6;
  
  iVar4 = 0;
  iVar5 = 0;
  pCVar2 = ((CodeItem *)code_head)->next;
  local_6 = (CodeItem *)pCVar2;
  iVar3 = (int)((ulong)pCVar2 >> 0x10);
  do {
    if ((local_6 == (CodeItem *)0x0 && iVar3 == 0) || (0x7e < iVar5)) {
      return iVar4;
    }
    if ((local_6->kind == CK_JMP) &&
       (label == (Label *)CONCAT22(*(undefined2 *)((int)&local_6->target + 2),
                                   *(Label **)&local_6->target))) {
      local_6->kind = CK_DELETED;
      queue_max_size = queue_max_size - 1;
LAB_22e4_056d:
      iVar4 = 1;
      local_6->max_size = local_6->min_size;
    }
    else if ((local_6->kind == CK_JCC) &&
            (label == (Label *)CONCAT22(*(undefined2 *)((int)&local_6->target + 2),
                                        *(Label **)&local_6->target))) {
      local_6->kind = CK_JCC_SHORT;
      queue_max_size = queue_max_size - 3;
      goto LAB_22e4_056d;
    }
    iVar5 = iVar5 + local_6->max_size;
    ppCVar1 = &local_6->next;
    local_6 = (CodeItem *)*ppCVar1;
    iVar3 = (int)((ulong)*ppCVar1 >> 0x10);
  } while( true );
}


/* ---- code_byte @ 22e4:05a5  [verified] ---- */
/* Appends one code byte to the ring buffer. */

/* Appends one code byte to the ring buffer. */

void __stdcall16far code_byte(uchar b)

{
  if (code_ptr == code_flush_ptr) {
    code_flush_bytes();
    code_flush_all_thunk();
  }
  *code_ptr = b;
  code_ptr = code_ptr + 1;
  if ((char *)work_buf + 0xfff < code_ptr) {
    code_ptr = (char *)work_buf;
  }
  code_pending = code_pending + 1;
  return;
}


/* ---- code_line_marker @ 22e4:05e2  [] ---- */
/* Kind-9 marker, sub 0xC: line-number record, only with debug-info options. */

/* Kind-9 marker, sub 0xC: line-number record, only with debug-info options. */

void __stdcall16far code_line_marker(int file,int line)

{
  undefined2 uVar1;
  CodeItem *pCVar2;
  CodeItem *pCVar3;
  
  if ((file != 0) && (((opt_line_numbers != 0 || (opt_debug_info != 0)) || (opt_asm_output != 0))))
  {
    code_flush_bytes();
    pCVar3 = code_new_item(9,0,0);
    pCVar2 = (CodeItem *)pCVar3;
    uVar1 = (undefined2)((ulong)pCVar3 >> 0x10);
    *(int *)((int)&pCVar2->target + 2) = file;
    *(int *)&pCVar2->target = line;
    pCVar2->cond = 0xc;
    code_resolve_and_emit();
  }
  return;
}


/* ---- code_marker @ 22e4:0638  [] ---- */
/* Kind-9 code item (marker) with subtype 'sub' (0x0D, 0x0E, fixups) and a far argument stored as the item's target. */

/* Kind-9 code item (marker) with subtype 'sub' (0x0D, 0x0E, fixups) and a far argument stored as
   the item's target. */

void __stdcall16far code_marker(uchar sub,char *arg)

{
  undefined2 uVar1;
  CodeItem *pCVar2;
  CodeItem *pCVar3;
  
  code_flush_bytes();
  pCVar3 = code_new_item(9,0,0);
  pCVar2 = (CodeItem *)pCVar3;
  uVar1 = (undefined2)((ulong)pCVar3 >> 0x10);
  *(undefined2 *)((int)&pCVar2->target + 2) = arg._2_2_;
  *(char **)&pCVar2->target = (char *)arg;
  pCVar2->cond = sub;
  code_resolve_and_emit();
  return;
}


/* ---- code_marker_d @ 22e4:0675  [] ---- */
/* code_marker(arg, 0xD). */

/* code_marker(arg, 0xD). */

void __stdcall16far code_marker_d(void *a1)

{
  code_marker('\r',a1);
  return;
}


/* ---- code_marker_e @ 22e4:068a  [] ---- */
/* code_marker(arg, 0xE). */

/* code_marker(arg, 0xE). */

void __stdcall16far code_marker_e(void *a1)

{
  code_marker('\x0e',a1);
  return;
}

