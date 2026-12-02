/* labels.c - module in code segment 234d of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- find_goto_label @ 234d:000f  [verified] ---- */
/* Finds or creates the label record for a goto/label name (list 3420:506E). */

/* Finds or creates the label record for a goto/label name (list 3420:506E). */

Label * __stdcall16far find_goto_label(char *name)

{
  undefined2 *puVar1;
  char **ppcVar2;
  GotoLabel *pGVar3;
  undefined2 uVar4;
  GotoLabel *pGVar5;
  Label *pLVar6;
  undefined4 local_6;
  
  pGVar5 = goto_labels;
  while( true ) {
    local_6._0_2_ = (GotoLabel *)pGVar5;
    local_6._2_2_ = (int)((ulong)pGVar5 >> 0x10);
    if ((GotoLabel *)local_6 == (GotoLabel *)0x0 && local_6._2_2_ == 0) break;
    puVar1 = (undefined2 *)((int)&((GotoLabel *)local_6)->name + 2);
                    /* WARNING: Load size is inaccurate */
    ppcVar2 = &((GotoLabel *)local_6)->name;
    local_6 = pGVar5;
    if (name == (char *)CONCAT22(*puVar1,*ppcVar2)) goto LAB_234d_0090;
    pGVar5 = pGVar5->next;
  }
  pGVar5 = arena_alloc(0xc);
  pGVar3 = (GotoLabel *)pGVar5;
  local_6._2_2_ = (int)((ulong)pGVar5 >> 0x10);
  *(undefined2 *)((int)&pGVar3->next + 2) = goto_labels._2_2_;
  *(GotoLabel **)&pGVar5->next = (GotoLabel *)goto_labels;
  goto_labels = pGVar5;
  *(undefined2 *)((int)&pGVar3->name + 2) = name._2_2_;
  *(char **)&pGVar3->name = (char *)name;
  pLVar6 = new_label();
  *(undefined2 *)((int)&pGVar3->label + 2) = (int)((ulong)pLVar6 >> 0x10);
  *(Label **)&pGVar3->label = (Label *)pLVar6;
  local_6 = pGVar5;
LAB_234d_0090:
  uVar4 = (undefined2)((ulong)local_6 >> 0x10);
                    /* WARNING: Load size is inaccurate */
  return (Label *)CONCAT22(*(undefined2 *)((int)&((GotoLabel *)local_6)->label + 2),
                           ((GotoLabel *)local_6)->label);
}


/* ---- define_label @ 234d:00a1  [inferred] ---- */
/* Name inferred from: E70 Redeclaration (labels) */

/* Name inferred from: E70 Redeclaration (labels) */

Label * __stdcall16far define_label(char *name)

{
  GotoLabel *pGVar1;
  Label *pLVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  GotoLabel *pGVar5;
  Label *pLVar6;
  undefined4 local_6;
  
  pGVar5 = goto_labels;
  do {
    local_6._0_2_ = (GotoLabel *)pGVar5;
    local_6._2_2_ = (int)((ulong)pGVar5 >> 0x10);
    if ((GotoLabel *)local_6 == (GotoLabel *)0x0 && local_6._2_2_ == 0) {
      pGVar5 = arena_alloc(0xc);
      pGVar1 = (GotoLabel *)pGVar5;
      local_6._2_2_ = (int)((ulong)pGVar5 >> 0x10);
      *(undefined2 *)((int)&pGVar1->next + 2) = goto_labels._2_2_;
      *(GotoLabel **)&pGVar5->next = (GotoLabel *)goto_labels;
      goto_labels = pGVar5;
      *(undefined2 *)((int)&pGVar1->name + 2) = name._2_2_;
      *(char **)&pGVar1->name = (char *)name;
      pLVar6 = new_label();
      *(undefined2 *)((int)&pGVar1->label + 2) = (int)((ulong)pLVar6 >> 0x10);
      *(Label **)&pGVar1->label = (Label *)pLVar6;
      local_6 = pGVar5;
LAB_234d_014b:
      uVar4 = (undefined2)((ulong)local_6 >> 0x10);
      uVar3 = *(undefined2 *)((int)&((GotoLabel *)local_6)->label + 2);
                    /* WARNING: Load size is inaccurate */
      pLVar2 = ((GotoLabel *)local_6)->label;
LAB_234d_0156:
      return (Label *)CONCAT22(uVar3,pLVar2);
    }
                    /* WARNING: Load size is inaccurate */
    if (name == (char *)CONCAT22(*(undefined2 *)((int)&((GotoLabel *)local_6)->name + 2),
                                 ((GotoLabel *)local_6)->name)) {
      uVar3 = (undefined2)((ulong)((GotoLabel *)local_6)->label >> 0x10);
      pLVar2 = (Label *)((GotoLabel *)local_6)->label;
      local_6 = pGVar5;
      if (*(int *)&pLVar2->prev == 0 && *(int *)((int)&pLVar2->prev + 2) == 0) goto LAB_234d_014b;
      error(0x46,(char *)name,name._2_2_);
      uVar3 = 0;
      pLVar2 = (Label *)0x0;
      goto LAB_234d_0156;
    }
    pGVar5 = pGVar5->next;
  } while( true );
}


/* ---- check_undefined_labels @ 234d:015c  [inferred] ---- */
/* Name inferred from: E71 Undefined label '%s' */

/* Name inferred from: E71 Undefined label '%s' */

uchar __cdecl16far check_undefined_labels(void)

{
  GotoLabel *pGVar1;
  Label *pLVar2;
  undefined2 uVar3;
  GotoLabel *local_6;
  int iStack_4;
  
  for (pGVar1 = goto_labels; local_6 = (GotoLabel *)pGVar1, iStack_4 = (int)((ulong)pGVar1 >> 0x10),
      local_6 != (GotoLabel *)0x0 || iStack_4 != 0; pGVar1 = pGVar1->next) {
    uVar3 = (undefined2)((ulong)local_6->label >> 0x10);
    pLVar2 = (Label *)local_6->label;
    if ((*(int *)&pLVar2->prev == 0 && *(int *)((int)&pLVar2->prev + 2) == 0) &&
       ((*(int *)((int)&local_6->label + 2) != stmt_head._2_2_ ||
        (*(Stmt **)&local_6->label != (Stmt *)stmt_head)))) {
      error(0x47,*(undefined2 *)&local_6->name,*(undefined2 *)((int)&local_6->name + 2));
    }
  }
  return '\0';
}

