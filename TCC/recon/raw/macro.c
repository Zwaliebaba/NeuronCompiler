/* macro.c - module in code segment 24bc of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- define_macro @ 24bc:0007  [inferred] ---- */
/* Name inferred from: W186 Redefinition of '%s' is not identical; called by define_cmdline_macros */

/* Name inferred from: W186 Redefinition of '%s' is not identical; called by define_cmdline_macros
    */

Macro * __stdcall16far define_macro(char *name,char *body,int nparams)

{
  undefined2 uVar1;
  Symbol *p;
  undefined2 uVar2;
  Ident *pIVar3;
  int iVar4;
  uint uVar5;
  Macro *pMVar6;
  Symbol *pSVar7;
  undefined2 uVar8;
  Ident *pIVar9;
  Macro *pMVar10;
  Symbol *local_a;
  undefined2 uStack_8;
  
  pIVar9 = intern_name(name,0);
  pIVar3 = (Ident *)pIVar9;
  uVar2 = (undefined2)((ulong)pIVar9 >> 0x10);
  p = pIVar3->binding;
  uVar8 = (undefined2)((ulong)p >> 0x10);
  pSVar7 = (Symbol *)p;
  if ((p != (Symbol *)0x0) && (pSVar7->sclass == 0xc)) {
    iVar4 = strcmp(body,(char *)CONCAT22(uVar8,&pSVar7->offset));
    if ((iVar4 == 0) && ((char)pSVar7->flags == nparams)) {
      return (Macro *)p;
    }
    uVar1 = *(undefined2 *)&pSVar7->next;
    *(undefined2 *)((int)&pIVar3->binding + 2) = *(undefined2 *)((int)&pSVar7->next + 2);
    *(undefined2 *)&pIVar3->binding = uVar1;
    mem_free(p);
    p = pIVar3->binding;
    warning(0xba,(char *)name);
  }
  uStack_8 = (undefined2)((ulong)p >> 0x10);
  local_a = (Symbol *)p;
  uVar5 = strlen(body);
  pMVar10 = mem_alloc(uVar5 + 0xb);
  uVar8 = (undefined2)((ulong)pMVar10 >> 0x10);
  pMVar6 = (Macro *)pMVar10;
  strcpy((char *)CONCAT22(uVar8,&pMVar6->body),body);
  *(undefined2 *)((int)&pIVar3->binding + 2) = uVar8;
  *(Macro **)&pIVar3->binding = pMVar6;
  *(undefined2 *)((int)&pMVar6->name + 2) = uVar2;
  *(char **)&pMVar10->name = &pIVar3->name;
  *(undefined2 *)((int)&pMVar6->shadowed + 2) = uStack_8;
  *(Symbol **)&pMVar6->shadowed = local_a;
  pMVar6->nparams = (byte)nparams;
  pMVar6->sclass = 0xc;
  return pMVar10;
}


/* ---- undefine_macro @ 24bc:0121  [verified] ---- */
/* #undef: removes the macro definition from the name entry. */

/* #undef: removes the macro definition from the name entry. */

void __stdcall16far undefine_macro(char *name)

{
  undefined2 uVar1;
  Symbol *p;
  undefined2 uVar2;
  Ident *pIVar3;
  Symbol *pSVar4;
  int iVar5;
  Ident *pIVar6;
  
  pIVar6 = intern_name(name,0);
  pIVar3 = (Ident *)pIVar6;
  uVar2 = (undefined2)((ulong)pIVar6 >> 0x10);
  p = pIVar3->binding;
  iVar5 = (int)((ulong)p >> 0x10);
  pSVar4 = (Symbol *)p;
  if ((pSVar4 != (Symbol *)0x0 || iVar5 != 0) && (pSVar4->sclass == 0xc)) {
    uVar1 = *(undefined2 *)&pSVar4->next;
    *(undefined2 *)((int)&pIVar3->binding + 2) = *(undefined2 *)((int)&pSVar4->next + 2);
    *(undefined2 *)&pIVar3->binding = uVar1;
    mem_free(p);
  }
  return;
}


/* ---- is_macro_defined @ 24bc:017a  [verified] ---- */
/* defined(name) / #ifdef test, including built-in macros. */

/* defined(name) / #ifdef test, including built-in macros. */

int __stdcall16far is_macro_defined(void *a1)

{
  Symbol *pSVar1;
  int iVar2;
  Symbol *pSVar3;
  Ident *pIVar4;
  
  iVar2 = expand_builtin_macro(a1);
  if (iVar2 == 0) {
    pIVar4 = intern_name(a1,0);
    pSVar1 = ((Ident *)pIVar4)->binding;
    iVar2 = (int)((ulong)pSVar1 >> 0x10);
    pSVar3 = (Symbol *)pSVar1;
    if ((pSVar3 == (Symbol *)0x0 && iVar2 == 0) || (pSVar3->sclass != 0xc)) {
      iVar2 = 0;
    }
    else {
      iVar2 = 1;
    }
  }
  else {
    iVar2 = 1;
  }
  return iVar2;
}


/* ---- lookup_macro_for_token @ 24bc:01cb  [verified] ---- */
/* Interns the current token and returns whether it names a macro (sets 3420:501E). */

/* Interns the current token and returns whether it names a macro (sets 3420:501E). */

int __cdecl16far lookup_macro_for_token(void)

{
  Symbol *pSVar1;
  Symbol *pSVar2;
  int iVar3;
  Ident *pIVar4;
  
  pIVar4 = intern_name((char *)CONCAT22(0x3420,tokbuf_ptr),0);
  cur_ident._2_2_ = (undefined2)((ulong)pIVar4 >> 0x10);
  cur_ident._0_2_ = (Ident *)pIVar4;
  pSVar1 = ((Ident *)pIVar4)->binding;
  iVar3 = (int)((ulong)pSVar1 >> 0x10);
  pSVar2 = (Symbol *)pSVar1;
  if ((pSVar2 == (Symbol *)0x0 && iVar3 == 0) || (pSVar2->sclass != 0xc)) {
    iVar3 = 0;
  }
  else {
    iVar3 = 1;
  }
  return iVar3;
}


/* ---- macro_param_index @ 24bc:0214  [verified] ---- */
/* 1-based index of the current identifier in a macro's parameter list, 0 if none. */

/* 1-based index of the current identifier in a macro's parameter list, 0 if none. */

int __stdcall16far macro_param_index(MacroArg *params)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 1;
  while( true ) {
    if ((!((MacroArg *)params != (MacroArg *)0x0 || params._2_2_ != 0)) ||
       (iVar1 = names_equal_sig((char *)CONCAT22(params._2_2_,&((MacroArg *)params)->text),
                                (char *)CONCAT22(0x3420,tokbuf_ptr)), iVar1 != 0)) break;
    iVar2 = iVar2 + 1;
    params = ((MacroArg *)params)->next;
  }
  if ((MacroArg *)params == (MacroArg *)0x0 && params._2_2_ == 0) {
    iVar2 = 0;
  }
  return iVar2;
}


/* ---- names_equal_sig @ 24bc:025d  [verified] ---- */
/* Compares two names up to the significant length (-i, 3420:2406). */

/* Compares two names up to the significant length (-i, 3420:2406). */

int names_equal_sig(void *a1,void *a2)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if ((char)opt_ident_length <= iVar1) {
      return 1;
    }
    if (*(char *)a1 != *(char *)a2) break;
    if (*(char *)a1 == '\0') {
      return 1;
    }
    iVar1 = iVar1 + 1;
    a1 = (void *)CONCAT22(a1._2_2_,(void *)((int)(void *)a1 + 1));
    a2 = (void *)CONCAT22(a2._2_2_,(void *)((int)(void *)a2 + 1));
  }
  return 0;
}

