/* expand.c - module in code segment 2493 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- expand_macro_call @ 2493:0006  [inferred] ---- */
/* Function-like/object macro invocation: collects arguments and pushes the expansion as an input source. */

/* Function-like/object macro invocation: collects arguments and pushes the expansion as an input
   source. */

int __cdecl16far expand_macro_call(void)

{
  Symbol *m;
  MacroArg *args;
  MacroArg *pMVar1;
  MacroArg *pMVar2;
  int iVar3;
  uint uVar4;
  MacroArg *pMVar5;
  undefined2 uVar6;
  Symbol *pSVar7;
  undefined2 uVar8;
  MacroArg *pMVar9;
  MacroArg *local_10;
  undefined2 uStack_e;
  undefined4 local_c;
  uchar local_7;
  undefined4 local_6;
  
  m = ((Ident *)cur_ident)->binding;
  uVar8 = (undefined2)((ulong)m >> 0x10);
  pSVar7 = (Symbol *)m;
  if (pSVar7->flags != 0xff) {
    do {
      iVar3 = pp_skip_space_getc(0x20);
      if (line_mode != 0) break;
    } while ((char)iVar3 == '\r');
    if ((char)iVar3 != '(') {
      src_ptr._0_2_ = (byte *)src_ptr + -1;
      return 0;
    }
    iVar3 = (int)(char)pSVar7->flags;
    local_c = (char *)CONCAT22(0x3420,tokbuf_ptr);
    local_7 = lex_read_macro_arg_text();
    while (*local_c == ' ') {
      local_c = (char *)CONCAT22(local_c._2_2_,(char *)local_c + 1);
    }
    pMVar1 = (MacroArg *)0x0;
    pMVar2 = (MacroArg *)0x0;
    if ((*local_c != '\0') || (pMVar1 = (MacroArg *)0x0, pMVar2 = (MacroArg *)0x0, local_7 != ')'))
    {
      while( true ) {
        uStack_e = (undefined2)((ulong)pMVar2 >> 0x10);
        local_10 = (MacroArg *)pMVar2;
        uVar4 = strlen(local_c);
        local_6 = (char *)CONCAT22(local_c._2_2_,(char *)local_c + (uVar4 - 1));
        while( true ) {
          if (((char *)local_6 < (char *)local_c) || (*local_6 != ' ')) break;
          local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + -1);
        }
        ((char *)local_6)[1] = '\0';
        if (iVar3 == 0) break;
        uVar4 = strlen(local_c);
        pMVar9 = mem_alloc(uVar4 + 0xb);
        uVar6 = (undefined2)((ulong)pMVar9 >> 0x10);
        pMVar5 = (MacroArg *)pMVar9;
        strcpy((char *)CONCAT22(uVar6,&pMVar5->text),local_c);
        args = pMVar9;
        if (pMVar2 != (MacroArg *)0x0) {
          *(undefined2 *)((int)&local_10->next + 2) = uVar6;
          *(MacroArg **)&local_10->next = pMVar5;
          args = pMVar1;
        }
        *(undefined2 *)((int)&pMVar5->next + 2) = 0;
        *(undefined2 *)&pMVar5->next = 0;
        iVar3 = iVar3 + -1;
        if (local_7 != ',') {
          if (iVar3 != 0) {
            collect_macro_args(*(int *)((int)&pSVar7->name + 2),*(int *)&m->name);
          }
          push_macro_text_source((Macro *)m,args,(char *)CONCAT22(uVar8,&pSVar7->offset));
          return 1;
        }
        local_c = (char *)CONCAT22(0x3420,tokbuf_ptr);
        local_7 = lex_read_macro_arg_text();
        while (pMVar1 = args, pMVar2 = pMVar9, *local_c == ' ') {
          local_c = (char *)CONCAT22(local_c._2_2_,(char *)local_c + 1);
        }
      }
      collect_macro_args(*(int *)((int)&pSVar7->name + 2),*(int *)&m->name);
      return 1;
    }
    if (iVar3 != 0) {
      collect_macro_args(*(int *)((int)&pSVar7->name + 2),*(int *)&m->name);
    }
  }
  push_macro_text_source((Macro *)m,(MacroArg *)0x0,(char *)CONCAT22(uVar8,&pSVar7->offset));
  return 1;
}


/* ---- collect_macro_args @ 2493:01d8  [inferred] ---- */
/* Name inferred from: E56 Wrong number of arguments in call of '%s' */

/* Name inferred from: E56 Wrong number of arguments in call of '%s' */

void collect_macro_args(int a1,int a2)

{
  error(0x38,a2,a1);
  return;
}


/* ---- expand_builtin_macro @ 2493:01f0  [inferred] ---- */
/* Name inferred from: __FILE__ / __LINE__ / __DATE__ / __TIME__ */

/* Name inferred from: __FILE__ / __LINE__ / __DATE__ / __TIME__ */

int __stdcall16far expand_builtin_macro(char *name)

{
  char *pcVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)name >> 0x10);
  if ((*name == '_') && (((char *)name)[1] == '_')) {
    pcVar1 = (char *)name + 2;
    iVar2 = strcmp((char *)CONCAT22(uVar3,pcVar1),(char *)0x34202e58);
    if ((iVar2 == 0) && (opt_keywords != 0)) {
      return 1;
    }
    iVar2 = strcmp((char *)CONCAT22(uVar3,pcVar1),s_FILE___3420_2e5f);
    if (iVar2 == 0) {
      return 2;
    }
    iVar2 = strcmp((char *)CONCAT22(uVar3,pcVar1),s_LINE___3420_2e66);
    if (iVar2 == 0) {
      return 3;
    }
    iVar2 = strcmp((char *)CONCAT22(uVar3,pcVar1),s_DATE___3420_2e6d);
    if (iVar2 == 0) {
      return 4;
    }
    iVar2 = strcmp((char *)CONCAT22(uVar3,pcVar1),s_TIME___3420_2e74);
    if (iVar2 == 0) {
      return 5;
    }
  }
  return 0;
}

