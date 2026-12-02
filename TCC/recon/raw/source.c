/* source.c - module in code segment 25ce of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- set_current_source @ 25ce:000b  [verified] ---- */
/* Makes a source record current and loads src_ptr/src_end from its buffer. */

/* Makes a source record current and loads src_ptr/src_end from its buffer. */

void set_current_source(Source *s)

{
  Source *pSVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)s >> 0x10);
  pSVar1 = (Source *)s;
  cur_source = s;
  src_ptr._2_2_ = (int)((ulong)pSVar1->buf >> 0x10);
  src_ptr._0_2_ = (byte *)((char *)pSVar1->buf + pSVar1->pos);
  src_end._2_2_ = (int)((ulong)pSVar1->buf >> 0x10);
  src_end._0_2_ = (byte *)((char *)pSVar1->buf + pSVar1->len);
  return;
}


/* ---- push_source @ 25ce:0049  [verified] ---- */
/* Pushes a new input source (file, macro text or string), saving the current position. */

/* Pushes a new input source (file, macro text or string), saving the current position. */

void push_source(Source *s)

{
  Source *pSVar1;
  undefined2 uVar2;
  
  if (cur_source != (Source *)0x0) {
    ((Source *)cur_source)->pos = (int)(byte *)src_ptr - *(int *)&((Source *)cur_source)->buf;
  }
  uVar2 = (undefined2)((ulong)s >> 0x10);
  pSVar1 = (Source *)s;
  *(undefined2 *)((int)&pSVar1->prev + 2) = cur_source._2_2_;
  *(Source **)&pSVar1->prev = (Source *)cur_source;
  cur_source = s;
  src_ptr._2_2_ = (int)((ulong)pSVar1->buf >> 0x10);
  src_ptr._0_2_ = (byte *)((char *)pSVar1->buf + pSVar1->pos);
  src_end._2_2_ = (int)((ulong)pSVar1->buf >> 0x10);
  src_end._0_2_ = (byte *)((char *)pSVar1->buf + pSVar1->len);
  return;
}


/* ---- open_source_file @ 25ce:00b4  [inferred] ---- */
/* Name inferred from: Called by search_include_paths for each -I directory */

/* Name inferred from: Called by search_include_paths for each -I directory */

int __stdcall16far open_source_file(char *name)

{
  char *pcVar1;
  char *pcVar2;
  IfState *pIVar3;
  word wVar4;
  int iVar5;
  Source *pSVar6;
  uint uVar7;
  undefined2 uVar8;
  Source *pSVar9;
  
  wVar4 = _open(name,0);
  if ((int)wVar4 < 0) {
    iVar5 = 0;
    pcVar1 = (char *)CONCAT22(cur_file_name._2_2_,(char *)cur_file_name);
    pSVar9 = (Source *)CONCAT22(cur_file_source._2_2_,(Source *)cur_file_source);
  }
  else {
    pSVar9 = mem_alloc(0x41a);
    uVar8 = (undefined2)((ulong)pSVar9 >> 0x10);
    pSVar6 = (Source *)pSVar9;
    pSVar9->handle = wVar4;
    pSVar6->len = 0;
    *(undefined2 *)((int)&pSVar6->buf + 2) = uVar8;
    *(Source **)&pSVar6->buf = pSVar6 + 1;
    pSVar6->pos = 0;
    pcVar2 = (char *)cur_file_name;
    *(undefined2 *)((int)&pSVar6->saved_file_name + 2) = cur_file_name._2_2_;
    *(char **)&pSVar6->saved_file_name = pcVar2;
    pSVar6->saved_line = src_line;
    pIVar3 = (IfState *)if_stack;
    *(undefined2 *)((int)&pSVar6->saved_if_stack + 2) = if_stack._2_2_;
    *(IfState **)&pSVar6->saved_if_stack = pIVar3;
    push_source(pSVar9);
    if_stack._2_2_ = 0;
    if_stack._0_2_ = (IfState *)0x0;
    cur_file_source = pSVar9;
    uVar7 = strlen(name);
    cur_file_name = xalloc(uVar7 + 1);
    strcpy(cur_file_name,name);
    src_line = 0;
    push_string_source((char *)0x34202f3c);
    if (((opt_line_numbers != 0) || (opt_debug_info != 0)) || (opt_asm_output != 0)) {
      pSVar6->omf_file = src_file_index;
      src_file_index = omf_note_source_open(cur_file_name);
    }
    iVar5 = 1;
    pcVar1 = cur_file_name;
    pSVar9 = cur_file_source;
  }
  cur_file_source._2_2_ = (undefined2)((ulong)pSVar9 >> 0x10);
  cur_file_source._0_2_ = (Source *)pSVar9;
  cur_file_name._2_2_ = (undefined2)((ulong)pcVar1 >> 0x10);
  cur_file_name._0_2_ = (char *)pcVar1;
  return iVar5;
}


/* ---- free_source_file @ 25ce:01c5  [verified] ---- */
/* _close() the handle and free the record. */

/* _close() the handle and free the record. */

void free_source_file(Source *s)

{
  _close(s->handle);
  mem_free(s);
  return;
}


/* ---- close_source_file @ 25ce:01e6  [inferred] ---- */
/* Name inferred from: E36 Unexpected end of file in conditional; looped by compile_file on abort */

/* Name inferred from: E36 Unexpected end of file in conditional; looped by compile_file on abort */

int __stdcall16far close_source_file(int mode)

{
  Source *s;
  IfState *p;
  int iVar1;
  Source *pSVar2;
  undefined2 uVar3;
  int iStack_4;
  
  if (cur_source == (Source *)0x0) {
LAB_25ce_0310:
    iVar1 = 0;
  }
  else {
    if ((cur_source->handle == 0xfffd) || (cur_source->handle == 0xfffe)) {
                    /* WARNING: Load size is inaccurate */
      set_current_source((Source *)
                         CONCAT22(*(undefined2 *)((int)&((Source *)cur_source)->prev + 2),
                                  ((Source *)cur_source)->prev));
    }
    else {
      if (if_stack != (IfState *)0x0) {
        if (mode == 0) {
          error(0x24);
        }
        while( true ) {
          p = if_stack;
          if ((IfState *)if_stack == (IfState *)0x0 && if_stack._2_2_ == 0) break;
          if_stack = if_stack->prev;
          mem_free(p);
        }
      }
      uVar3 = (undefined2)((ulong)cur_source >> 0x10);
      pSVar2 = (Source *)cur_source;
      s = pSVar2->prev;
      iStack_4 = (int)((ulong)s >> 0x10);
      if ((Source *)s == (Source *)0x0 && iStack_4 == 0) {
        _close(cur_source->handle);
        goto LAB_25ce_0310;
      }
      if_stack = pSVar2->saved_if_stack;
      src_line = pSVar2->saved_line;
      if ((mode == 0) &&
         (((opt_line_numbers != 0 || (opt_debug_info != 0)) || (opt_asm_output != 0)))) {
        src_file_index = omf_note_source_close(pSVar2->omf_file);
      }
      cur_line = src_line;
      cur_file_name._2_2_ = (undefined2)((ulong)pSVar2->saved_file_name >> 0x10);
      cur_file_name._0_2_ = (char *)pSVar2->saved_file_name;
      free_source_file(cur_source);
      cur_file_source._2_2_ = iStack_4;
      cur_file_source._0_2_ = (Source *)s;
      set_current_source(s);
    }
    iVar1 = 1;
  }
  return iVar1;
}


/* ---- push_macro_text_source @ 25ce:0318  [inferred] ---- */
/* Pushes macro text (a macro body, or one argument's text when m is NULL) as a 22-byte input source (handle 0xFFFE). While m is expanding, its Ident.binding is set to m->shadowed so the name does not expand recursively; source_getc_slow restores it. */

/* Pushes macro text (a macro body, or one argument's text when m is NULL) as a 22-byte input source
   (handle 0xFFFE). While m is expanding, its Ident.binding is set to m->shadowed so the name does
   not expand recursively; source_getc_slow restores it. */

void __stdcall16far push_macro_text_source(Macro *m,MacroArg *args,char *text)

{
  undefined2 uVar1;
  char *pcVar2;
  Source *pSVar3;
  word wVar4;
  undefined2 uVar5;
  Source *local_e;
  byte *local_6;
  
  if (m != (Macro *)0x0) {
    pcVar2 = (char *)m->name;
    uVar1 = (undefined2)((ulong)m->name >> 0x10);
    uVar5 = *(undefined2 *)&((Macro *)m)->shadowed;
    *(undefined2 *)(pcVar2 + -4) = *(undefined2 *)((int)&((Macro *)m)->shadowed + 2);
    *(undefined2 *)(pcVar2 + -6) = uVar5;
  }
  if ((Source *)macro_source_free == (Source *)0x0 && macro_source_free._2_2_ == 0) {
    local_e = xalloc(0x16);
    local_e->handle = 0xfffe;
  }
  else {
    local_e = macro_source_free;
    macro_source_free = ((Source *)macro_source_free)->prev;
  }
  uVar5 = (undefined2)((ulong)local_e >> 0x10);
  pSVar3 = (Source *)local_e;
  pSVar3->pos = 0;
  wVar4 = 0;
  local_6 = (byte *)text;
  while ((*local_6 != 0 && ((*local_6 & 0x80) == 0))) {
    wVar4 = wVar4 + 1;
    local_6 = (byte *)CONCAT22(local_6._2_2_,(byte *)local_6 + 1);
  }
  pSVar3->len = wVar4;
  pSVar3->omf_file = m._2_2_;
  pSVar3->saved_line = (word)(Macro *)m;
  *(undefined2 *)((int)&pSVar3->saved_file_name + 2) = args._2_2_;
  *(MacroArg **)&pSVar3->saved_file_name = (MacroArg *)args;
  *(undefined2 *)((int)&pSVar3->buf + 2) = (int)((ulong)text >> 0x10);
  *(char **)&pSVar3->buf = (char *)text;
  push_source(local_e);
  return;
}


/* ---- push_string_source @ 25ce:03ec  [verified] ---- */
/* Pushes a C string as an input source (built-in macros, -D). */

/* Pushes a C string as an input source (built-in macros, -D). */

void __stdcall16far push_string_source(char *text)

{
  string_source.pos = 0;
  string_source.buf = text;
  string_source.len = strlen(text);
  push_source(&string_source);
  return;
}


/* ---- source_getc_slow @ 25ce:0418  [verified] ---- */
/* Refills: reads the next buffer of the current file (_read), pops finished macro/string sources, returns the next char (0x1A at end). */

/* Refills: reads the next buffer of the current file (_read), pops finished macro/string sources,
   returns the next char (0x1A at end). */

int __cdecl16far source_getc_slow(void)

{
  byte bVar1;
  undefined4 *puVar2;
  char *pcVar3;
  byte *pbVar4;
  word wVar5;
  Source *pSVar6;
  undefined4 *puVar7;
  int iVar8;
  char *pcVar9;
  byte *pbVar10;
  uint uVar11;
  int iVar12;
  undefined2 uVar13;
  undefined2 uVar14;
  int iVar15;
  undefined4 local_e;
  char *local_6;
  undefined2 uStack_4;
  
  do {
    wVar5 = cur_source->handle;
    if (wVar5 == 0xfffc) {
      return 0x1a;
    }
    if (wVar5 == 0xfffd) {
      set_current_source((Source *)CONCAT22(string_source.prev._2_2_,(Source *)string_source.prev));
    }
    else {
      pSVar6 = (Source *)cur_source;
      iVar12 = (int)((ulong)cur_source >> 0x10);
      if (wVar5 != 0xfffe) {
                    /* WARNING: Load size is inaccurate */
        wVar5 = _read(cur_source->handle,
                      (void *)CONCAT22(*(undefined2 *)((int)&pSVar6->buf + 2),pSVar6->buf),0x400);
        pSVar6 = (Source *)cur_source;
        uVar13 = (undefined2)((ulong)cur_source >> 0x10);
        if ((int)wVar5 < 1) {
          pSVar6->pos = 1;
          pSVar6->len = 2;
          *(undefined2 *)((int)&pSVar6->buf + 2) = 0x3420;
          *(undefined2 *)&pSVar6->buf = 0x2f4c;
          src_ptr = (byte *)((long)&string_source.saved_file_name + 1);
          src_end = (byte *)((long)&string_source.saved_file_name + 2);
          return 0xd;
        }
        pSVar6->len = wVar5;
        pSVar6->pos = 1;
        uVar14 = (undefined2)((ulong)cur_source >> 0x10);
        pcVar3 = ((Source *)cur_source)->buf;
        src_end = (byte *)CONCAT22((int)((ulong)pcVar3 >> 0x10),(char *)pcVar3 + wVar5);
        src_ptr = (byte *)CONCAT22((int)((ulong)pSVar6->buf >> 0x10),(char *)pSVar6->buf + 1);
        return (uint)(byte)*((Source *)cur_source)->buf;
      }
      uVar11 = (uint)*src_end;
      if (uVar11 == 0) {
        puVar2 = *(undefined4 **)&pSVar6->saved_line;
        puVar7 = (undefined4 *)puVar2;
        iVar15 = (int)((ulong)puVar2 >> 0x10);
        if (puVar7 != (undefined4 *)0x0 || iVar15 != 0) {
          uVar14 = (undefined2)((ulong)*puVar2 >> 0x10);
          iVar8 = (int)*puVar2;
          uVar13 = *(undefined2 *)(iVar8 + -6);
          *(undefined2 *)((int)puVar7 + 6) = *(undefined2 *)(iVar8 + -4);
          *(undefined2 *)(puVar7 + 1) = uVar13;
          *(int *)(iVar8 + -4) = iVar15;
          *(undefined2 *)(iVar8 + -6) = puVar7;
        }
                    /* WARNING: Load size is inaccurate */
        set_current_source((Source *)CONCAT22(*(undefined2 *)((int)&pSVar6->prev + 2),pSVar6->prev))
        ;
        while( true ) {
          pcVar3 = pSVar6->saved_file_name;
          iVar15 = (int)((ulong)pcVar3 >> 0x10);
          pcVar9 = (char *)pcVar3;
          if (pcVar9 == (char *)0x0 && iVar15 == 0) break;
          uVar13 = *(undefined2 *)(pcVar9 + 4);
          *(undefined2 *)((int)&pSVar6->saved_file_name + 2) = *(undefined2 *)(pcVar9 + 6);
          *(undefined2 *)&pSVar6->saved_file_name = uVar13;
          mem_free(pcVar3);
        }
        *(int *)((int)&pSVar6->prev + 2) = macro_source_free._2_2_;
        *(Source **)&pSVar6->prev = (Source *)macro_source_free;
        macro_source_free._0_2_ = pSVar6;
        macro_source_free._2_2_ = iVar12;
      }
      else {
        pbVar10 = (byte *)src_end;
        uVar13 = (undefined2)((ulong)src_end >> 0x10);
        local_e = (byte *)CONCAT22(uVar13,pbVar10 + 1);
        if (uVar11 - 0xfc < 4) {
                    /* WARNING: Switch is manually overridden */
          switch((undefined4)*(undefined2 *)((uVar11 - 0xfc) * 2 + 0x5b0)) {
          case 0x26298:
            bVar1 = *local_e;
            local_e = (byte *)CONCAT22(uVar13,pbVar10 + 2);
            if (((bVar1 & 0x80) == 0) || (0xfb < bVar1)) {
              error(0x25);
              local_e = (byte *)CONCAT22(uVar13,pbVar10 + 1);
              goto override_jmp_25ce_05ab_case_2;
            }
            pcVar3 = pSVar6->saved_file_name;
            uVar11 = bVar1 & 0x7f;
            while( true ) {
              pending_string._2_2_ = (undefined2)((ulong)pcVar3 >> 0x10);
              if ((int)uVar11 < 2) break;
              pcVar3 = *(char **)((char *)pcVar3 + 4);
              uVar11 = uVar11 - 1;
            }
            pending_string._0_2_ = (char *)pcVar3 + 10;
            uVar11 = 0x22;
            break;
          case 0x262fb:
            uVar11 = 0;
            no_expand_next = '\x01';
            break;
          case 0x26304:
            uVar11 = (uint)*local_e;
            local_e = (byte *)CONCAT22(uVar13,pbVar10 + 2);
            break;
          case 0x26352:
            goto override_jmp_25ce_05ab_case_2;
          }
        }
        else {
          uVar11 = uVar11 & 0x7f;
          pcVar3 = pSVar6->saved_file_name;
          while( true ) {
            local_6 = (char *)pcVar3;
            uStack_4 = (undefined2)((ulong)pcVar3 >> 0x10);
            if ((int)uVar11 < 2) break;
            pcVar3 = *(char **)(local_6 + 4);
            uVar11 = uVar11 - 1;
          }
          push_macro_text_source
                    ((Macro *)0x0,(MacroArg *)0x0,(char *)CONCAT22(uStack_4,local_6 + 10));
override_jmp_25ce_05ab_case_2:
          uVar11 = 0;
        }
        *(undefined2 *)((int)&pSVar6->buf + 2) = local_e._2_2_;
        *(byte **)&pSVar6->buf = (byte *)local_e;
        if ((iVar12 == cur_source._2_2_) && (pSVar6 == (Source *)cur_source)) {
          src_ptr = local_e;
        }
        while( true ) {
          if ((*local_e == 0) || ((*local_e & 0x80) != 0)) break;
          local_e = (byte *)CONCAT22(local_e._2_2_,(byte *)local_e + 1);
        }
        pSVar6->pos = 0;
        pSVar6->len = (int)(byte *)local_e - *(int *)&pSVar6->buf;
        if ((iVar12 == cur_source._2_2_) && (pSVar6 == (Source *)cur_source)) {
          src_end = local_e;
        }
        if (uVar11 != 0) {
          return uVar11;
        }
      }
    }
    pbVar4 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      return (uint)*pbVar4;
    }
  } while( true );
}


/* ---- scan_quoted_text @ 25ce:0723  [verified] ---- */
/* Copies a quoted string/char literal through a callback; E111 Unterminated string or character constant. */

/* Copies a quoted string/char literal through a callback; E111 Unterminated string or character
   constant. */

int __stdcall16far scan_quoted_text(int a1,int a2,int a3,int a4)

{
  byte *pbVar1;
  uint uVar2;
  undefined2 uVar3;
  char *pcVar4;
  undefined4 local_6;
  
  pcVar4 = (char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13;
  (*(code *)a3)((char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13,a1);
  if ((char *)pending_string == (char *)0x0 && pending_string._2_2_ == 0) {
    while( true ) {
      while( true ) {
        pbVar1 = src_ptr;
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          uVar2 = (uint)*pbVar1;
        }
        else {
          uVar2 = source_getc_slow();
        }
        pbVar1 = src_ptr;
        if ((uVar2 == 0x1a) || (uVar2 == 0xd)) {
          if (a4 != 0) {
            error(0x6f);
          }
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
          return 0;
        }
        if (uVar2 != 0x5c) break;
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          uVar2 = (uint)*pbVar1;
        }
        else {
          uVar2 = source_getc_slow();
        }
        pbVar1 = src_ptr;
        if (uVar2 != 0xd) {
          (*(code *)a3)(pcVar4,0x5c);
          goto LAB_25ce_07f8;
        }
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          uVar2 = (uint)*pbVar1;
        }
        else {
          uVar2 = source_getc_slow();
        }
        if (uVar2 != 10) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
        }
        pcVar4 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x2d0;
        lex_newline();
      }
      if ((int)(char)a1 == uVar2) break;
LAB_25ce_07f8:
      (*(code *)a3)(pcVar4,uVar2);
    }
    (*(code *)a3)(pcVar4,uVar2);
  }
  else {
    for (local_6 = pending_string; *local_6 != '\0';
        local_6 = (char *)CONCAT22(uVar3,(char *)local_6 + 1)) {
      uVar3 = (undefined2)((ulong)local_6 >> 0x10);
      if ((*local_6 == ' ') && (((char *)local_6)[1] == '\0')) break;
      (*(code *)a3)((char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13,*local_6);
    }
    (*(code *)a3)((char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13,a1);
    pending_string = (char *)0x0;
  }
  return 1;
}

