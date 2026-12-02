/* pp.c - module in code segment 24e5 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- pp_directive @ 24e5:0007  [inferred] ---- */
/* Reads a directive name after '#', looks it up in pp_directive_table and sets pp_directive_code. With execute != 0 it calls the handler, passing the first character after the name; with 0 (pp_skip_false_group) it only classifies the directive. Unknown name: E38. */

/* Reads a directive name after '#', looks it up in pp_directive_table and sets pp_directive_code.
   With execute != 0 it calls the handler, passing the first character after the name; with 0
   (pp_skip_false_group) it only classifies the directive. Unknown name: E38. */

void __stdcall16far pp_directive(int execute)

{
  byte *pbVar1;
  int a1;
  int iVar2;
  PpDirective *pPVar3;
  char *pcVar4;
  uint local_4;
  
  local_4 = pp_skip_space_getc(0x20);
  if ((local_4 == 0xd) || (local_4 == 0x1a)) {
    pp_directive_code = 0;
  }
  else {
    cur_line = src_line;
    pcVar4 = (char *)ident_buf;
    while ((((undefined *)&_ctype_plus1)[local_4] & 0xc) != 0) {
      *pcVar4 = (char)local_4;
      pbVar1 = src_ptr;
      pcVar4 = pcVar4 + 1;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        local_4 = (uint)*pbVar1;
      }
      else {
        local_4 = source_getc_slow();
      }
    }
    *pcVar4 = '\0';
    a1 = pp_skip_space_getc(local_4);
    for (pPVar3 = (PpDirective *)pp_directive_table; pPVar3 < (PpDirective *)0x2ec4;
        pPVar3 = pPVar3 + 1) {
      iVar2 = strcmp((char *)CONCAT22(0x3420,pPVar3->name),ident_buf);
      if (iVar2 == 0) {
        if (execute == 0) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
          pp_directive_code = (int)(char)pPVar3->code;
          return;
        }
        cur_line = src_line;
        (*(code *)pPVar3->handler)();
        return;
      }
    }
    pp_directive_code = 0;
    error(0x26,(char *)ident_buf);
    pp_skip_to_eol(a1);
  }
  return;
}


/* ---- pragma_warn @ 24e5:00e3  [verified] ---- */
/* #pragma warn +xxx / -xxx / .xxx: looks the 3-letter code up in the warning table (3420:3578); E38 on unknown. */

/* #pragma warn +xxx / -xxx / .xxx: looks the 3-letter code up in the warning table (3420:3578); E38
   on unknown. */

int pragma_warn(int a1)

{
  int c;
  WarningEntry *pWVar1;
  int iVar2;
  undefined4 local_6;
  
  if ((((a1 == 0x2d) || (a1 == 0x2b)) || (c = a1, a1 == 0x2e)) &&
     (c = pp_skip_space_getc(0x20), (((undefined *)&_ctype_plus1)[c] & 0xc) != 0)) {
    c = pp_read_identifier(c);
    iVar2 = 0;
    local_6 = warning_table;
    while( true ) {
      pWVar1 = (WarningEntry *)local_6;
      if (local_6->code[0] == '\0') break;
      if (((local_6->code[0] == ident_buf[0]) && (pWVar1->code[1] == ident_buf[1])) &&
         (pWVar1->code[2] == ident_buf[2])) {
        if (a1 == 0x2e) {
          ((byte *)warning_flags)[iVar2] = pWVar1->default_on;
        }
        else if (a1 == 0x2b) {
          ((byte *)warning_flags)[iVar2] = 1;
        }
        else {
          ((byte *)warning_flags)[iVar2] = 0;
        }
      }
      local_6 = (WarningEntry *)CONCAT22(local_6._2_2_,pWVar1 + 1);
      iVar2 = iVar2 + 1;
    }
    if (pWVar1 != (WarningEntry *)0x0 || local_6._2_2_ != 0) {
      return c;
    }
  }
  error(0x26,(char *)s_pragma_3420_2ed8,0x3420);
  return c;
}


/* ---- pragma_inline @ 24e5:019c  [verified] ---- */
/* #pragma inline: restarts the compile through the assembler path (longjmp(top_level, 2)). */

/* #pragma inline: restarts the compile through the assembler path (longjmp(top_level, 2)). */

int pragma_inline(int a1)

{
  if (opt_asm_output == 0) {
    if ((opt_object_name != (char *)0x0) && (*opt_object_name == ' ')) {
      opt_object_name = out_file_name;
    }
    longjmp(2,(undefined *)&top_level_jmpbuf);
  }
  return a1;
}


/* ---- pragma_saveregs @ 24e5:01da  [verified] ---- */
/* #pragma saveregs: sets 3420:74AC. */

/* #pragma saveregs: sets 3420:74AC. */

int pragma_saveregs(int a1)

{
  saveregs_pending = 1;
  return a1;
}


/* ---- pragma_option @ 24e5:01e9  [inferred] ---- */
/* #pragma option -x...: applies a command-line option from source. */

/* #pragma option -x...: applies a command-line option from source. */

int pragma_option(int a1)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = src_ptr;
  if (a1 == 0x2d) {
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      a1 = (int)*pbVar1;
    }
    else {
      a1 = source_getc_slow();
    }
    pbVar1 = src_ptr;
    if (a1 == 0x76) {
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar2 = (uint)*pbVar1;
      }
      else {
        uVar2 = source_getc_slow();
      }
      if (uVar2 == 0x2d) {
        opt_debug_info = 0;
        return 0x2d;
      }
      if (uVar2 == 0x2e) {
        opt_debug_info = saved_options[0x10];
        return 0x2e;
      }
      opt_debug_info = 1;
      return uVar2;
    }
  }
  error(0x26,(char *)s_pragma_3420_2ed8,0x3420);
  return a1;
}


/* ---- pp_pragma @ 24e5:0274  [verified] ---- */
/* #pragma dispatcher: name table at 3420:2EC4 (warn, inline, saveregs, option). */

/* #pragma dispatcher: name table at 3420:2EC4 (warn, inline, saveregs, option). */

void pp_pragma(int c)

{
  int iVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 *local_1a;
  undefined2 local_16 [10];
  
  F_SCOPY_((undefined2 *)CONCAT22(unaff_SS,local_16),(void *)0x34202ec4);
  if ((((undefined *)&_ctype_plus1)[c] & 0xc) != 0) {
    iVar1 = pp_read_identifier(c);
    c = pp_skip_space_getc(iVar1);
    _local_1a = (undefined2 *)CONCAT22(unaff_SS,local_16);
    while (uVar3 = (undefined2)((ulong)_local_1a >> 0x10), puVar2 = (undefined2 *)_local_1a,
          puVar2[1] != 0) {
      iVar1 = strcmp(ident_buf,(char *)CONCAT22(0x3420,(char *)puVar2[1]));
      if (iVar1 == 0) {
        c = (*(code *)*_local_1a)();
        break;
      }
      _local_1a = (undefined2 *)CONCAT22(uVar3,puVar2 + 2);
    }
  }
  pp_skip_to_eol(c);
  return;
}


/* ---- pp_error @ 24e5:02ee  [inferred] ---- */
/* Name inferred from: F8 Error directive: %s */

/* Name inferred from: F8 Error directive: %s */

void pp_error(int c)

{
  byte *pbVar1;
  
  tokbuf_ptr = (char *)work_buf;
  work_buf[0] = '\0';
  while ((c != 0x1a && (c != 0xd))) {
    tokbuf_putc_escaped((uchar)c);
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      c = (int)*pbVar1;
    }
    else {
      c = source_getc_slow();
    }
  }
  fatal(8,(char *)work_buf,0x3420);
  return;
}


/* ---- pp_include @ 24e5:0348  [inferred] ---- */
/* Name inferred from: E39 Bad file name format, E40, E35 File name too long, E41 Unable to open include file */

/* Name inferred from: E39 Bad file name format, E40, E35 File name too long, E41 Unable to open
   include file */

void pp_include(int c)

{
  char cVar1;
  byte *pbVar2;
  char *pcVar3;
  uint uVar4;
  char *pcVar5;
  int iVar6;
  
  tokbuf_ptr = (char *)work_buf;
  if ((c == 0x3c) || (c == 0x22)) {
    work_buf[0] = '\0';
    if (c == 0x3c) {
      uVar4 = 0x3e;
    }
    else {
      uVar4 = 0x22;
    }
    do {
      tokbuf_putc_escaped((uchar)c);
      pbVar2 = src_ptr;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        c = (int)*pbVar2;
      }
      else {
        c = source_getc_slow();
      }
    } while (((c != 0x1a) && (c != 0xd)) && (c != uVar4));
    if (c == uVar4) {
      tokbuf_putc_escaped((uchar)c);
      c = 0x20;
    }
    tokbuf_ptr = (char *)work_buf;
    pp_skip_to_eol(c);
  }
  else {
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    pp_read_line_text((MacroArg *)0x0,1);
  }
  pcVar3 = (char *)tokbuf_trim_spaces();
  uVar4 = strlen((char *)CONCAT22(0x3420,pcVar3));
  pcVar5 = pcVar3 + (uVar4 - 1);
  if ((*pcVar3 != '\"') && (*pcVar3 != '<')) {
    error(0x27);
    return;
  }
  if (((*pcVar3 == '\"') && (*pcVar5 != '\"')) || ((*pcVar3 == '<' && (*pcVar5 != '>')))) {
    error(0x28);
    return;
  }
  cVar1 = *pcVar3;
  *pcVar5 = '\0';
  uVar4 = strlen((char *)CONCAT22(0x3420,pcVar3 + 1));
  if (0x100 < uVar4) {
    error(0x23);
    return;
  }
  strcpy(ident_buf,(char *)CONCAT22(0x3420,pcVar3 + 1));
  strcpy(work_buf,ident_buf);
  if ((((((cVar1 != '\"') && (ident_buf[1] != ':')) && (ident_buf[0] != '/')) &&
       ((ident_buf[0] != '\\' && (*opt_include_dir != '\0')))) ||
      (iVar6 = open_source_file(ident_buf), iVar6 == 0)) &&
     (iVar6 = search_include_paths(), iVar6 == 0)) {
    error(0x29,(char *)ident_buf,0x3420);
  }
  (*(void *)backend.write_file_record)();
  return;
}


/* ---- tokbuf_trim_spaces @ 24e5:04cc  [verified] ---- */
/* Trims trailing spaces of the token buffer (3420:50FE). */

/* Trims trailing spaces of the token buffer (3420:50FE). */

int __cdecl16near tokbuf_trim_spaces(void)

{
  char *pcVar1;
  uint uVar2;
  
  if (work_buf[0] == '\0') {
    pcVar1 = (char *)work_buf;
  }
  else {
    uVar2 = strlen(work_buf);
    for (pcVar1 = (char *)(uVar2 + 0x50fd);
        ((char *)0x50fd < pcVar1 && (((*pcVar1 == ' ' || (*pcVar1 == '\r')) || (*pcVar1 == '\t'))));
        pcVar1 = pcVar1 + -1) {
    }
    if (((char *)work_buf < pcVar1) || (*pcVar1 != ' ')) {
      pcVar1[1] = '\0';
    }
    else {
      *pcVar1 = '\0';
    }
    for (pcVar1 = (char *)work_buf; (*pcVar1 == ' ' || (*pcVar1 == '\t')); pcVar1 = pcVar1 + 1) {
    }
  }
  return (int)pcVar1;
}


/* ---- pp_define @ 24e5:0537  [inferred] ---- */
/* Name inferred from: E44 Define directive needs an identifier, E45, E46 */

/* Name inferred from: E44 Define directive needs an identifier, E45, E46 */

void pp_define(int c)

{
  MacroArg *pMVar1;
  int iVar2;
  int iVar3;
  MacroArg *pMVar4;
  uint uVar5;
  undefined2 uVar6;
  undefined2 unaff_SS;
  MacroArg *pMVar7;
  MacroArg *local_34;
  undefined2 uStack_32;
  MacroArg *local_30;
  char local_2c [34];
  char *local_a;
  undefined2 uStack_8;
  char *local_6;
  undefined2 local_4;
  
  if (((((undefined *)&_ctype_plus1)[c] & 0xc) == 0) && (c != 0x5f)) {
    error(0x2c);
LAB_24e5_0669:
    pp_skip_to_eol(c);
  }
  else {
    iVar2 = pp_read_identifier(c);
    iVar3 = expand_builtin_macro(ident_buf);
    if (iVar3 != 0) {
      error(0x2c);
    }
    strcpy((char *)CONCAT22(unaff_SS,local_2c),ident_buf);
    iVar3 = -1;
    if (iVar2 == 0x28) {
      local_30 = (MacroArg *)0x0;
      iVar3 = 0;
      c = pp_skip_space_getc(0x20);
      pMVar1 = (MacroArg *)0x0;
      if (c != 0x29) {
LAB_24e5_05c7:
        uStack_32 = (undefined2)((ulong)pMVar1 >> 0x10);
        local_34 = (MacroArg *)pMVar1;
        if (((((undefined *)&_ctype_plus1)[c] & 0xc) == 0) && (c != 0x5f)) {
          error(0x2d);
        }
        else {
          iVar2 = pp_read_identifier(c);
          uVar5 = strlen(ident_buf);
          pMVar7 = mem_alloc(uVar5 + 0xb);
          uVar6 = (undefined2)((ulong)pMVar7 >> 0x10);
          pMVar4 = (MacroArg *)pMVar7;
          *(undefined2 *)((int)&pMVar4->next + 2) = 0;
          *(undefined2 *)&pMVar4->next = 0;
          strcpy((char *)CONCAT22(uVar6,&pMVar4->text),ident_buf);
          if (pMVar1 == (MacroArg *)0x0) {
            local_30 = pMVar7;
          }
          else {
            *(undefined2 *)((int)&local_34->next + 2) = uVar6;
            *(MacroArg **)&local_34->next = pMVar4;
          }
          iVar3 = iVar3 + 1;
          c = pp_skip_space_getc(iVar2);
          if (c == 0x29) {
            pp_skip_space_getc(0x20);
            src_ptr._0_2_ = (byte *)src_ptr + -1;
            tokbuf_ptr = (char *)work_buf;
            work_buf[0] = '\0';
            pp_read_line_text(local_30,0);
            do {
              pMVar1 = ((MacroArg *)local_30)->next;
              mem_free(local_30);
              local_30 = pMVar1;
            } while ((MacroArg *)pMVar1 != (MacroArg *)0x0 || (int)((ulong)pMVar1 >> 0x10) != 0);
            goto LAB_24e5_06d2;
          }
          if (c == 0x2c) goto LAB_24e5_0672;
          error(0x2e);
        }
        goto LAB_24e5_0669;
      }
    }
    else {
      src_ptr._0_2_ = (byte *)src_ptr + -1;
    }
    pp_read_line_text((MacroArg *)0x0,0);
LAB_24e5_06d2:
    local_a = (char *)tokbuf_trim_spaces();
    uStack_8 = 0x3420;
    uVar5 = strlen((char *)CONCAT22(0x3420,local_a));
    local_4 = uStack_8;
    local_a[uVar5] = ' ';
    local_6 = local_a + uVar5 + 1;
    *local_6 = '\0';
    define_macro((char *)CONCAT22(unaff_SS,local_2c),(char *)CONCAT22(uStack_8,local_a),iVar3);
  }
  return;
LAB_24e5_0672:
  c = pp_skip_space_getc(0x20);
  pMVar1 = pMVar7;
  goto LAB_24e5_05c7;
}


/* ---- pp_undef @ 24e5:071c  [inferred] ---- */
/* Name inferred from: E47 Bad undef directive syntax */

/* Name inferred from: E47 Bad undef directive syntax */

void pp_undef(int c)

{
  int iVar1;
  
  if (((((undefined *)&_ctype_plus1)[c] & 0xc) == 0) && (c != 0x5f)) {
    error(0x2f);
    pp_skip_to_eol(c);
  }
  else {
    iVar1 = pp_read_identifier(c);
    pp_skip_to_eol(iVar1);
    iVar1 = expand_builtin_macro(ident_buf);
    if (iVar1 != 0) {
      error(0x2f);
    }
    undefine_macro(ident_buf);
  }
  return;
}


/* ---- push_if_state @ 24e5:0774  [verified] ---- */
/* Pushes a conditional-compilation frame {prev, state, line}. */

/* Pushes a conditional-compilation frame {prev, state, line}. */

void push_if_state(int state)

{
  undefined2 uVar1;
  IfState *pIVar2;
  IfState *pIVar3;
  
  pIVar3 = mem_alloc(8);
  pIVar2 = (IfState *)pIVar3;
  uVar1 = (undefined2)((ulong)pIVar3 >> 0x10);
  *(undefined2 *)((int)&pIVar2->prev + 2) = if_stack._2_2_;
  *(IfState **)&pIVar3->prev = (IfState *)if_stack;
  pIVar2->state = state;
  pIVar2->line = src_line - 1;
  if_stack._2_2_ = uVar1;
  if_stack._0_2_ = pIVar2;
  return;
}


/* ---- pp_if @ 24e5:07b7  [verified] ---- */
/* #if: evaluates a constant expression, skips the group when false. */

/* #if: evaluates a constant expression, skips the group when false. */

void pp_if(int c)

{
  int iVar1;
  
  src_ptr._0_2_ = (byte *)src_ptr + -1;
  iVar1 = parse_constant_expr(5);
  src_ptr._0_2_ = (byte *)src_ptr + -1;
  if ((iVar1 == 0) || ((int)token_value == 0 && token_value._2_2_ == 0)) {
    pp_skip_false_group(2,0);
    if (pp_directive_code == 8) {
      push_if_state(2);
      return;
    }
    if (pp_directive_code != 10) {
      return;
    }
  }
  push_if_state(1);
  return;
}


/* ---- pp_ifdef @ 24e5:0809  [inferred] ---- */
/* Name inferred from: E49 Bad ifdef directive syntax */

/* Name inferred from: E49 Bad ifdef directive syntax */

void pp_ifdef(int c)

{
  int iVar1;
  
  if (((((undefined *)&_ctype_plus1)[c] & 0xc) == 0) && (c != 0x5f)) {
    error(0x31);
    pp_skip_to_eol(c);
  }
  else {
    iVar1 = pp_read_identifier(c);
    pp_skip_to_eol(iVar1);
    iVar1 = is_macro_defined(ident_buf);
    if (iVar1 == 0) {
      pp_skip_false_group(1,1);
      if (pp_directive_code == 8) {
        push_if_state(2);
        return;
      }
      return;
    }
  }
  push_if_state(1);
  return;
}


/* ---- pp_ifndef @ 24e5:086d  [inferred] ---- */
/* Name inferred from: E50 Bad ifndef directive syntax */

/* Name inferred from: E50 Bad ifndef directive syntax */

void pp_ifndef(int c)

{
  int iVar1;
  
  if (((((undefined *)&_ctype_plus1)[c] & 0xc) == 0) && (c != 0x5f)) {
    error(0x32);
    pp_skip_to_eol(c);
  }
  else {
    iVar1 = pp_read_identifier(c);
    pp_skip_to_eol(iVar1);
    iVar1 = is_macro_defined(ident_buf);
    if (iVar1 != 0) {
      pp_skip_false_group(1,1);
      if (pp_directive_code == 8) {
        push_if_state(2);
        return;
      }
      return;
    }
  }
  push_if_state(1);
  return;
}


/* ---- pp_else @ 24e5:08d1  [inferred] ---- */
/* Name inferred from: E51 Misplaced else directive */

/* Name inferred from: E51 Misplaced else directive */

void pp_else(int c)

{
  IfState *p;
  
  if ((if_stack == (IfState *)0x0) || (((IfState *)if_stack)->state != 1)) {
    pp_skip_to_eol(c);
    error(0x33);
  }
  else {
    pp_skip_to_eol(c);
    pp_skip_false_group(0,0);
    p = if_stack;
    if_stack = if_stack->prev;
    mem_free(p);
  }
  return;
}


/* ---- pp_elif @ 24e5:0937  [inferred] ---- */
/* Name inferred from: E48 Misplaced elif directive */

/* Name inferred from: E48 Misplaced elif directive */

void pp_elif(int c)

{
  IfState *p;
  
  if ((if_stack == (IfState *)0x0) || (((IfState *)if_stack)->state != 1)) {
    pp_skip_to_eol(c);
    error(0x30);
  }
  else {
    pp_skip_to_eol(c);
    do {
      do {
        pp_skip_false_group(2,1);
        p = if_stack;
      } while (pp_directive_code == 10);
    } while (pp_directive_code == 8);
    if_stack = if_stack->prev;
    mem_free(p);
  }
  return;
}


/* ---- pp_endif @ 24e5:09af  [inferred] ---- */
/* Name inferred from: E52 Misplaced endif directive */

/* Name inferred from: E52 Misplaced endif directive */

void pp_endif(int c)

{
  IfState *p;
  
  p = if_stack;
  if (if_stack == (IfState *)0x0) {
    error(0x34);
  }
  else {
    if_stack = if_stack->prev;
    mem_free(p);
  }
  pp_skip_to_eol(c);
  return;
}


/* ---- pp_line @ 24e5:09f9  [inferred] ---- */
/* Name inferred from: E39 Bad file name format (#line "file") */

/* Name inferred from: E39 Bad file name format (#line "file") */

void pp_line(int c)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  
  tokbuf_ptr = (char *)work_buf;
  src_ptr._0_2_ = (byte *)src_ptr + -1;
  pp_read_line_text((MacroArg *)0x0,1);
  tokbuf_ptr = (char *)work_buf;
  pcVar2 = (char *)tokbuf_trim_spaces();
  iVar6 = 0;
  while ((((undefined *)&_ctype_plus1)[*pcVar2] & 2) != 0) {
    iVar6 = iVar6 * 10 + (int)*pcVar2 + -0x30;
    pcVar2 = pcVar2 + 1;
  }
  for (; *pcVar2 == ' '; pcVar2 = pcVar2 + 1) {
  }
  if (*pcVar2 != '\0') {
    uVar3 = strlen((char *)CONCAT22(0x3420,pcVar2));
    if ((*pcVar2 != '\"') || (pcVar2[uVar3 - 1] != '\"')) {
      error(0x27);
      pcVar1 = (char *)CONCAT22(cur_file_name._2_2_,(char *)cur_file_name);
      goto LAB_24e5_0ab8;
    }
    pcVar5 = pcVar2 + 1;
    pcVar2[uVar3 - 1] = '\0';
    iVar4 = stricmp((char *)CONCAT22(cur_file_name._2_2_,(char *)cur_file_name),
                    (char *)CONCAT22(0x3420,pcVar5));
    if (iVar4 != 0) {
      uVar3 = strlen((char *)CONCAT22(0x3420,pcVar5));
      cur_file_name = xalloc(uVar3 + 1);
      strcpy(cur_file_name,(char *)CONCAT22(0x3420,pcVar5));
    }
  }
  src_line = iVar6 - 1;
  pcVar1 = cur_file_name;
LAB_24e5_0ab8:
  cur_file_name._2_2_ = (undefined2)((ulong)pcVar1 >> 0x10);
  cur_file_name._0_2_ = (char *)pcVar1;
  return;
}


/* ---- pp_read_identifier @ 24e5:0ac0  [verified] ---- */
/* Reads an identifier (letters, digits, _ and $) into 3420:72FE, truncated to the significant length. */

/* Reads an identifier (letters, digits, _ and $) into 3420:72FE, truncated to the significant
   length. */

int pp_read_identifier(int c)

{
  byte *pbVar1;
  char *local_6;
  
  local_6 = ident_buf;
  while ((((((undefined *)&_ctype_plus1)[c] & 0xe) != 0 || (c == 0x5f)) || (c == 0x24))) {
    if ((char *)local_6 < (char *)ident_buf + (char)opt_ident_length) {
      *local_6 = (char)c;
      local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
    }
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      c = (int)*pbVar1;
    }
    else {
      c = source_getc_slow();
    }
  }
  *local_6 = '\0';
  return c;
}


/* ---- pp_skip_false_group @ 24e5:0b30  [inferred] ---- */
/* Name inferred from: E36 EOF in conditional, E51/E48 misplaced else/elif while skipping */

/* Name inferred from: E36 EOF in conditional, E51/E48 misplaced else/elif while skipping */

void __stdcall16far pp_skip_false_group(int mode,int taken)

{
  byte *pbVar1;
  word wVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  wVar2 = src_line;
  iVar5 = 0;
  do {
    while( true ) {
      pbVar1 = src_ptr;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar3 = (uint)*pbVar1;
      }
      else {
        uVar3 = source_getc_slow();
      }
      uVar3 = pp_skip_space_getc(uVar3);
      if (uVar3 == 0x1a) {
        error(0x24,wVar2);
        return;
      }
      if (uVar3 == 0x23) break;
LAB_24e5_0c44:
      pp_skip_to_eol(uVar3);
      pbVar1 = src_ptr;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar3 = (uint)*pbVar1;
      }
      else {
        uVar3 = source_getc_slow();
      }
      if (iVar5 < 0) goto LAB_24e5_0c7f;
      if (uVar3 == 0xd) {
        lex_newline();
      }
    }
    pp_directive(0);
    if (((pp_directive_code == 7) || (pp_directive_code == 4)) || (pp_directive_code == 5)) {
      iVar5 = iVar5 + 1;
      goto LAB_24e5_0c23;
    }
    if (pp_directive_code == 6) {
LAB_24e5_0bc8:
      iVar5 = iVar5 + -1;
LAB_24e5_0c23:
      pbVar1 = src_ptr;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar3 = (uint)*pbVar1;
      }
      else {
        uVar3 = source_getc_slow();
      }
      goto LAB_24e5_0c44;
    }
    if ((pp_directive_code == 8) && (iVar5 == 0)) {
      if (mode == 1) goto LAB_24e5_0bc8;
      if (mode == 2) {
        if (taken == 0) goto LAB_24e5_0bc8;
        mode = 0;
      }
      else {
        error(0x33);
      }
      goto LAB_24e5_0c23;
    }
    if ((pp_directive_code != 10) || (iVar5 != 0)) goto LAB_24e5_0c23;
    if (mode != 2) {
      error(0x30);
      goto LAB_24e5_0c23;
    }
    if (taken != 0) goto LAB_24e5_0c23;
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    iVar4 = parse_constant_expr(5);
  } while ((iVar4 == 0) || ((int)token_value == 0 && token_value._2_2_ == 0));
LAB_24e5_0c7f:
  src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
  return;
}

