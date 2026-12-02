/* frame.c - module in code segment 120d of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- gen_function_prologue @ 120d:0003  [verified] ---- */
/* Function entry: backend begin-proc, line marker, register-variable choice, frame offsets, push bp/si/di, frame allocation, stack check, parameter setup. */

/* Function entry: backend begin-proc, line marker, register-variable choice, frame offsets, push
   bp/si/di, frame allocation, stack check, parameter setup. */

void __cdecl16far gen_function_prologue(void)

{
  byte *pbVar1;
  uint uVar2;
  undefined2 uVar3;
  
  regtrack_reset();
  (*(void *)backend.begin_code_segment)(0x104e);
  code_line_marker(func_file,func_line);
  (*(void *)backend.begin_proc)(0x22e4,(Symbol *)cur_func,cur_func._2_2_);
  if (opt_register_vars != 0) {
    choose_register_vars(&func_scope);
  }
  uVar2 = assign_local_offsets(&func_scope,0);
  frame_size = uVar2 + 1 & 0xfffe;
  uVar3 = (undefined2)((ulong)cur_func >> 0x10);
                    /* WARNING: Load size is inaccurate */
  param_bytes = assign_param_offsets
                          (&func_scope,
                           (Type *)CONCAT22(*(undefined2 *)((int)&((Symbol *)cur_func)->type + 2),
                                            ((Symbol *)cur_func)->type));
  if ((char)regvar_level < (char)func_scope.reg_level) {
    regvar_level = func_scope.reg_level;
  }
  saved_reg_bytes = 0;
  if (opt_register_vars != 0) {
    reg_reset(5);
    reg_reset(6);
  }
  if ((func_type_flags & 7) == 3) {
    prologue_kind = 8;
    saved_reg_bytes = 0x12;
    regvar_level = 2;
    gen_op_r(I_PUSH,1);
    gen_op_r(I_PUSH,3);
    gen_op_r(I_PUSH,4);
    gen_op_r(I_PUSH,2);
    gen_op_r(I_PUSH,10);
    gen_op_r(I_PUSH,0xb);
    gen_op_r(I_PUSH,5);
    gen_op_r(I_PUSH,6);
    gen_op_r(I_PUSH,0x18);
    (*(void *)backend.emit_load_ds)(0x104e,0x18);
    if (((frame_size != 0) || (param_bytes != 0)) || (opt_std_frame != 0)) {
      gen_op_r_r(I_MOV,0x18,0x19);
    }
    gen_alloc_frame();
  }
  else {
    prologue_kind = func_type_flags & 0x18;
    if (((frame_size != 0) || (param_bytes != 0)) || (opt_std_frame != 0)) {
      saved_reg_bytes = 2;
      if (((opt_186 == 0) || (opt_speed != 0)) || (frame_size == 0)) {
        gen_op_r(I_PUSH,0x18);
        gen_op_r_r(I_MOV,0x18,0x19);
        gen_alloc_frame();
      }
      else {
        gen_insn(0xc4,0x3e,0,(ulong)frame_size);
        sp_offset = -frame_size;
      }
    }
    if (regvar_level != 0) {
      gen_op_r(I_PUSH,5);
    }
    if ('\x01' < (char)regvar_level) {
      gen_op_r(I_PUSH,6);
    }
    if ((opt_model == 5) || ((func_type_flags & 0x20) != 0)) {
      gen_op_r(I_PUSH,0xb);
      if (saveregs_pending == 0) {
        (*(void *)backend.emit_load_ds)(0x104e,1);
      }
      else {
        gen_op_r(I_PUSH,1);
        (*(void *)backend.emit_load_ds)(0x104e,1);
        gen_op_r(I_POP,1);
      }
    }
  }
  gen_stack_check();
  uVar3 = (undefined2)((ulong)cur_func >> 0x10);
                    /* WARNING: Load size is inaccurate */
  gen_param_setup((Type *)CONCAT22(*(undefined2 *)((int)&((Symbol *)cur_func)->type + 2),
                                   ((Symbol *)cur_func)->type));
  if (saved_reg_bytes != 0) {
    pbVar1 = &((Symbol *)cur_func)->flags;
    *pbVar1 = *pbVar1 | 0x40;
  }
  saveregs_pending = 0;
  return;
}


/* ---- gen_alloc_frame @ 120d:026d  [verified] ---- */
/* sub sp,<locals> and records the SP offset (3420:4F0A). */

/* sub sp,<locals> and records the SP offset (3420:4F0A). */

void __cdecl16near gen_alloc_frame(void)

{
  if (frame_size == 0) {
    sp_offset = 0;
  }
  else {
    gen_op_r_i(I_SUB,0x19,frame_size);
    sp_offset = -frame_size;
  }
  return;
}


/* ---- gen_free_frame @ 120d:0296  [verified] ---- */
/* Frame teardown: mov sp,bp / leave / pop bp as needed. */

/* Frame teardown: mov sp,bp / leave / pop bp as needed. */

void __cdecl16near gen_free_frame(void)

{
  if (frame_size == 0) {
    if (((param_bytes == 0) && (opt_std_frame == 0)) && ((func_type_flags & 7) != 3)) {
      return;
    }
  }
  else {
    if (opt_186 != 0) {
      gen_op(I_LEAVE);
      return;
    }
    gen_op_r_r(I_MOV,0x19,0x18);
  }
  gen_op_r(I_POP,0x18);
  return;
}


/* ---- gen_stack_check @ 120d:02ea  [inferred] ---- */
/* Stack overflow check (-N): compares SP against the stack limit symbol and calls the overflow handler. */

/* Stack overflow check (-N): compares SP against the stack limit symbol and calls the overflow
   handler. */

void __cdecl16near gen_stack_check(void)

{
  undefined2 uVar1;
  undefined2 unaff_SS;
  Label *label;
  Label *label_00;
  Node *pNVar2;
  Label *local_a;
  undefined2 local_8;
  undefined4 local_6;
  
  label_00 = (Label *)CONCAT22(local_8,local_a);
  if (opt_stack_check != 0) {
    label = new_label_with_buf();
    if (200 < frame_size) {
      label_00 = new_label_with_buf();
    }
    pNVar2 = make_global_ref((Type *)CONCAT22(type_int._2_2_,(Type *)type_int),(char *)stklen_sym);
    local_6._0_2_ = (Node *)pNVar2;
    local_6._2_2_ = (undefined2)((ulong)pNVar2 >> 0x10);
    ((Symbol *)stklen_sym)->uses = 1;
    lower_tree((Node **)CONCAT22(unaff_SS,&local_6));
    if (opt_model == 5) {
      gen_insn(0xe7,0x24,1,(long)CONCAT22(local_6._2_2_,(Node *)local_6));
      gen_op_r_r(I_MOV,10,1);
      *(undefined1 *)((int)&((Node *)local_6)->type + 2) = 10;
    }
    if (200 < frame_size) {
      gen_op_r_r(I_CMP,0x18,0x19);
      (*(void *)backend.emit_cond_jump)(0x104e,label_00,6,0x25);
    }
    uVar1 = 0x104e;
    gen_op_n_r(I_CMP,(Node *)CONCAT22(local_6._2_2_,(Node *)local_6),0x19);
    if (model_far_data == 0) {
      (*(void *)backend.emit_cond_jump)(0x104e,label,6,0x25);
    }
    else {
      (*(void *)backend.emit_cond_jump)(0x104e,label,6,0x24);
    }
    if (200 < frame_size) {
      uVar1 = 0x22e4;
      code_label(label_00);
    }
    (*(void *)backend.emit_call)(uVar1,0x228,0x3420);
    code_label(label);
  }
  return;
}


/* ---- gen_function_epilogue @ 120d:0418  [verified] ---- */
/* Function exit: line marker, restore registers (interrupt functions pop all and IRET), ret/retf with Pascal pop count, flush the code queue. */

/* Function exit: line marker, restore registers (interrupt functions pop all and IRET), ret/retf
   with Pascal pop count, flush the code queue. */

void __stdcall16far gen_function_epilogue(long a1,int a2,int a3)

{
  Insn insn;
  undefined2 uVar1;
  
  code_line_marker(a2,a3);
  if ((func_type_flags & 7) == 3) {
    gen_free_frame();
    gen_op_r(I_POP,6);
    gen_op_r(I_POP,5);
    gen_op_r(I_POP,0xb);
    gen_op_r(I_POP,10);
    gen_op_r(I_POP,2);
    gen_op_r(I_POP,4);
    gen_op_r(I_POP,3);
    gen_op_r(I_POP,1);
    gen_op(I_IRET);
  }
  else {
    if ((opt_model == 5) || ((func_type_flags & 0x20) != 0)) {
      gen_op_r(I_POP,0xb);
    }
    if ('\x01' < (char)regvar_level) {
      gen_op_r(I_POP,6);
    }
    if (regvar_level != 0) {
      gen_op_r(I_POP,5);
    }
    gen_free_frame();
    if ((func_type_flags & 8) == 0) {
      insn = I_RET;
    }
    else {
      insn = I_RET_3D;
    }
    if (((func_type_flags & 7) == 1) && (param_bytes != 0)) {
      gen_op_r_i(insn,0xc,param_bytes);
    }
    else {
      gen_op(insn);
    }
  }
  free_reg(6);
  free_reg(5);
  if (opt_debug_info != 0) {
    uVar1 = (undefined2)((ulong)a1 >> 0x10);
    code_marker_e((void *)CONCAT22(*(undefined2 *)((int)a1 + 0xc),
                                   (void *)*(undefined2 *)((int)a1 + 10)));
  }
  code_flush_bytes();
  code_flush_all_thunk();
  (*(void *)backend.slot00_begin_proc)();
  return;
}


/* ---- assign_local_offsets @ 120d:0564  [inferred] ---- */
/* Assigns negative BP offsets to auto variables, nested scopes overlapping; returns the frame size. */

/* Assigns negative BP offsets to auto variables, nested scopes overlapping; returns the frame size.
    */

uint assign_local_offsets(Scope *scope,int base)

{
  Symbol **ppSVar1;
  Scope **ppSVar2;
  Symbol *pSVar3;
  Scope *pSVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined2 uVar8;
  Symbol *local_c;
  Scope *local_8;
  uint local_4;
  
  uVar8 = (undefined2)((ulong)scope >> 0x10);
  pSVar3 = ((Scope *)scope)->symbols;
  iVar5 = (int)((ulong)pSVar3 >> 0x10);
  local_c = (Symbol *)pSVar3;
  while (local_c != (Symbol *)0x0 || iVar5 != 0) {
    if (((local_c->sclass == 5) && (local_c->uses != 0)) && ((local_c->flags & 0x80) == 0)) {
                    /* WARNING: Load size is inaccurate */
      iVar6 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&local_c->type + 2),local_c->type));
      local_c->offset = base - iVar6;
      if ('\x02' < (char)((Type *)local_c->type)->kind) {
        local_c->offset = local_c->offset & 0xfffe;
      }
      base = local_c->offset;
    }
    ppSVar1 = &local_c->next;
    iVar5 = (int)((ulong)*ppSVar1 >> 0x10);
    local_c = (Symbol *)*ppSVar1;
  }
  local_4 = -base;
  pSVar4 = ((Scope *)scope)->children;
  iVar5 = (int)((ulong)pSVar4 >> 0x10);
  local_8 = (Scope *)pSVar4;
  while (local_8 != (Scope *)0x0 || iVar5 != 0) {
    uVar7 = assign_local_offsets((Scope *)CONCAT22(iVar5,local_8),base);
    if (local_4 < uVar7) {
      local_4 = uVar7;
    }
    ppSVar2 = &local_8->sibling;
    iVar5 = (int)((ulong)*ppSVar2 >> 0x10);
    local_8 = (Scope *)*ppSVar2;
  }
  return local_4;
}


/* ---- assign_param_offsets @ 120d:0628  [inferred] ---- */
/* Assigns positive BP offsets to parameters (sizes from table 3420:0268). */

/* Assigns positive BP offsets to parameters (sizes from table 3420:0268). */

uint assign_param_offsets(Scope *scope,Type *fntype)

{
  Symbol **ppSVar1;
  Symbol *pSVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined2 uVar6;
  Symbol *local_a;
  
  uVar5 = 0;
  pSVar2 = ((Scope *)scope)->symbols;
  iVar3 = (int)((ulong)pSVar2 >> 0x10);
  local_a = (Symbol *)pSVar2;
  while (local_a != (Symbol *)0x0 || iVar3 != 0) {
    if (local_a->sclass == 6) {
      iVar4 = *(int *)((char)((Type *)local_a->type)->kind * 2 + 0x268);
      if ((iVar4 == 0) ||
         (uVar6 = (undefined2)((ulong)fntype >> 0x10),
         *(int *)&((Type *)fntype)->tag != 0 || *(int *)((int)&((Type *)fntype)->tag + 2) != 0)) {
                    /* WARNING: Load size is inaccurate */
        iVar4 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&local_a->type + 2),local_a->type)
                           );
      }
      else {
        iVar4 = *(int *)(iVar4 * 2 + 0x2a8);
      }
      uVar5 = uVar5 + iVar4;
      if ((uVar5 & 1) != 0) {
        uVar5 = uVar5 + 1;
      }
    }
    ppSVar1 = &local_a->next;
    iVar3 = (int)((ulong)*ppSVar1 >> 0x10);
    local_a = (Symbol *)*ppSVar1;
  }
  return uVar5;
}


/* ---- gen_param_setup @ 120d:06b7  [inferred] ---- */
/* Copies parameters into their register variables and handles float parameters (fld/fstp). */

/* Copies parameters into their register variables and handles float parameters (fld/fstp). */

void gen_param_setup(Type *fntype)

{
  Symbol **ppSVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  Symbol *pSVar4;
  int iVar5;
  Node *pNVar6;
  word wVar7;
  char *pcVar8;
  Node *pNVar9;
  Node *dst;
  undefined1 uVar10;
  undefined1 uVar11;
  Symbol *local_14;
  int iStack_12;
  word local_c;
  
  pcVar8 = (char *)s_call_far_ptr_3420_120d;
  if ((func_type_flags & 7) == 3) {
    local_c = 0;
  }
  else {
    if ((func_type_flags & 8) == 0) {
      local_c = 2;
    }
    else {
      local_c = 4;
    }
    local_c = local_c + saved_reg_bytes;
  }
  param_offset_base = local_c;
  wVar7 = param_bytes;
  pSVar4 = func_scope.symbols;
  if ((func_type_flags & 7) == 1) {
    wVar7 = 0;
  }
  while( true ) {
    uVar3 = (undefined2)((ulong)pSVar4 >> 0x10);
    local_14 = (Symbol *)pSVar4;
    if (pSVar4 == (Symbol *)0x0) break;
    if (local_14->sclass == 6) {
      if ((func_type_flags & 7) == 1) {
        local_14->offset = wVar7 + local_c;
        iVar5 = *(int *)((char)((Type *)local_14->type)->kind * 2 + 0x268);
        if ((iVar5 == 0) ||
           (*(int *)&((Type *)fntype)->tag != 0 || *(int *)((int)&((Type *)fntype)->tag + 2) != 0))
        {
          uVar2 = *(undefined2 *)((int)&local_14->type + 2);
          pcVar8 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a;
          iVar5 = type_sizeof((Type *)CONCAT13((char)((uint)uVar2 >> 8),
                                               CONCAT12((char)uVar2,*(undefined2 *)&local_14->type))
                             );
        }
        else {
          iVar5 = *(int *)(iVar5 * 2 + 0x2a8);
        }
        wVar7 = wVar7 + iVar5;
        if ((wVar7 & 1) != 0) {
          wVar7 = wVar7 + 1;
        }
      }
      else {
        iVar5 = *(int *)((char)((Type *)local_14->type)->kind * 2 + 0x268);
        if ((iVar5 == 0) ||
           (*(int *)&((Type *)fntype)->tag != 0 || *(int *)((int)&((Type *)fntype)->tag + 2) != 0))
        {
          uVar2 = *(undefined2 *)((int)&local_14->type + 2);
          pcVar8 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a;
          iVar5 = type_sizeof((Type *)CONCAT13((char)((uint)uVar2 >> 8),
                                               CONCAT12((char)uVar2,*(undefined2 *)&local_14->type))
                             );
        }
        else {
          iVar5 = *(int *)(iVar5 * 2 + 0x2a8);
        }
        wVar7 = wVar7 - iVar5;
        if ((wVar7 & 1) != 0) {
          wVar7 = wVar7 - 1;
        }
        local_14->offset = wVar7 + local_c;
      }
    }
    pSVar4 = local_14->next;
  }
  local_14 = (Symbol *)func_scope.symbols;
  iStack_12 = (int)((ulong)func_scope.symbols >> 0x10);
  if (opt_debug_info != 0) {
    (*(void *)backend.end_function)(pcVar8,fntype,(Scope *)&func_scope,0x20);
  }
  while (local_14 != (Symbol *)0x0 || iStack_12 != 0) {
    if (local_14->sclass == 6) {
      if ((local_14->flags & 0x80) == 0) {
        if ((((Type *)local_14->type)->kind == TK_FLOAT) &&
           (*(int *)&((Type *)fntype)->tag == 0 && *(int *)((int)&((Type *)fntype)->tag + 2) == 0))
        {
          pNVar9 = make_int_leaf('\b',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),
                                 local_14->offset);
          pNVar6 = (Node *)pNVar9;
          uVar3 = (undefined2)((ulong)pNVar9 >> 0x10);
          *(undefined2 *)((int)&pNVar6->type + 2) = 0;
          *(undefined2 *)&pNVar6->type = 0;
          pNVar6->kind = TK_DOUBLE;
          dst = make_int_leaf('\b',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),
                              local_14->offset);
          pNVar6 = (Node *)dst;
          uVar3 = (undefined2)((ulong)dst >> 0x10);
          *(undefined2 *)((int)&pNVar6->type + 2) = 0;
          *(undefined2 *)&pNVar6->type = 0;
          pNVar6->kind = TK_FLOAT;
          gen_op_n(I_FLD,pNVar9);
          gen_op_n(I_FSTP_17,dst);
          gen_op(I_FWAIT);
        }
      }
      else {
                    /* WARNING: Load size is inaccurate */
        pNVar9 = make_int_leaf('\b',(Type *)CONCAT22(*(undefined2 *)((int)&local_14->type + 2),
                                                     local_14->type),local_14->offset);
        uVar3 = (undefined2)((ulong)pNVar9 >> 0x10);
        *(undefined2 *)((int)&((Node *)pNVar9)->type + 2) = 0;
        *(undefined2 *)&((Node *)pNVar9)->type = 0;
        uVar10 = 0x24;
        uVar11 = 0;
        iVar5 = reg_var_register(local_14->uses);
        gen_op_r_n(CONCAT11(uVar11,uVar10),iVar5,pNVar9);
      }
    }
    ppSVar1 = &local_14->next;
    iStack_12 = (int)((ulong)*ppSVar1 >> 0x10);
    local_14 = (Symbol *)*ppSVar1;
  }
  return;
}


/* ---- choose_register_vars @ 120d:0946  [inferred] ---- */
/* Picks SI/DI register variables by usage weight. */

/* Picks SI/DI register variables by usage weight. */

void choose_register_vars(Scope *scope)

{
  int level;
  int iVar1;
  
  level = (int)(char)regvar_level;
  do {
    level = level + 1;
    if (2 < level) {
      return;
    }
    iVar1 = pick_register_var(level,scope);
  } while (iVar1 != 0);
  return;
}


/* ---- pick_register_var @ 120d:096c  [inferred] ---- */
/* Selects the best candidate for one register. */

/* Selects the best candidate for one register. */

int pick_register_var(int level,Scope *scope)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined4 local_10;
  Scope *local_c;
  undefined4 local_8;
  uint local_4;
  
  iVar1 = 0;
  while( true ) {
    local_4 = 1;
    local_8 = (Symbol *)0x0;
    local_c = (Scope *)0x0;
    find_register_candidate
              (level,scope,(uint *)CONCAT22(unaff_SS,&local_4),
               (Symbol **)CONCAT22(unaff_SS,&local_8),(Scope **)CONCAT22(unaff_SS,&local_c));
    if ((Symbol *)local_8 == (Symbol *)0x0 && local_8._2_2_ == 0) break;
    ((Symbol *)local_8)->flags = ((Symbol *)local_8)->flags | 0x80;
    ((Symbol *)local_8)->uses = level + -1;
    uVar2 = (undefined2)((ulong)local_c >> 0x10);
    for (local_10 = local_c; (Scope *)local_10 != (Scope *)0x0 || local_10._2_2_ != 0;
        local_10 = local_10->outer) {
      ((Scope *)local_10)->reg_level = (byte)level;
    }
                    /* WARNING: Load size is inaccurate */
    set_scope_levels((Scope *)CONCAT22(*(undefined2 *)((int)&((Scope *)local_c)->children + 2),
                                       ((Scope *)local_c)->children),level);
    iVar1 = 1;
  }
  return iVar1;
}


/* ---- find_register_candidate @ 120d:0a07  [inferred] ---- */
/* Recursive search of the scope tree for the heaviest eligible variable. */

/* Recursive search of the scope tree for the heaviest eligible variable. */

void find_register_candidate
               (int level,Scope *scope,uint *best_weight,Symbol **best_sym,Scope **best_scope)

{
  Symbol *sym;
  Scope *scope_00;
  uint uVar1;
  Scope *pSVar2;
  undefined2 uVar3;
  Symbol *local_6;
  int iStack_4;
  
  uVar3 = (undefined2)((ulong)scope >> 0x10);
  pSVar2 = (Scope *)scope;
  if ((char)pSVar2->reg_level < level) {
    sym = pSVar2->symbols;
    while (local_6 = (Symbol *)sym, iStack_4 = (int)((ulong)sym >> 0x10),
          local_6 != (Symbol *)0x0 || iStack_4 != 0) {
      uVar1 = register_var_weight(sym);
      if (*best_weight <= uVar1) {
        *(int *)((int)(Symbol **)best_sym + 2) = iStack_4;
        *(Symbol **)best_sym = local_6;
        *(undefined2 *)((int)(Scope **)best_scope + 2) = uVar3;
        *(Scope **)best_scope = pSVar2;
        *best_weight = uVar1;
      }
      sym = local_6->next;
    }
  }
  scope_00 = pSVar2->children;
  while (scope._0_2_ = (Scope *)scope_00, scope._2_2_ = (int)((ulong)scope_00 >> 0x10),
        (Scope *)scope != (Scope *)0x0 || scope._2_2_ != 0) {
    find_register_candidate(level,scope_00,best_weight,best_sym,best_scope);
    scope_00 = ((Scope *)scope)->sibling;
  }
  return;
}


/* ---- set_scope_levels @ 120d:0ac2  [verified] ---- */
/* Sets the level byte (+0x14) through a scope tree. */

/* Sets the level byte (+0x14) through a scope tree. */

void set_scope_levels(Scope *scope,int level)

{
  while ((Scope *)scope != (Scope *)0x0 || scope._2_2_ != 0) {
    ((Scope *)scope)->reg_level = (byte)level;
                    /* WARNING: Load size is inaccurate */
    set_scope_levels((Scope *)CONCAT22(*(undefined2 *)((int)&((Scope *)scope)->children + 2),
                                       ((Scope *)scope)->children),level);
    scope = ((Scope *)scope)->sibling;
  }
  return;
}


/* ---- register_var_weight @ 120d:0af8  [inferred] ---- */
/* Usage weight of an int/uint/near-pointer local that is eligible for SI/DI. */

/* Usage weight of an int/uint/near-pointer local that is eligible for SI/DI. */

uint register_var_weight(Symbol *sym)

{
  TypeKind TVar1;
  Symbol *pSVar2;
  Type *pTVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  uVar7 = (undefined2)((ulong)sym >> 0x10);
  pSVar2 = (Symbol *)sym;
  if (((pSVar2->sclass != 4) && (pSVar2->sclass != 2)) && ((pSVar2->flags & 0x88) == 0)) {
    uVar8 = (undefined2)((ulong)pSVar2->type >> 0x10);
    pTVar3 = (Type *)pSVar2->type;
    if (((pTVar3->flags & 0x80) == 0) &&
       (((TVar1 = pTVar3->kind, TVar1 == TK_INT || (TVar1 == TK_UINT)) || (TVar1 == TK_KIND7_SIZE2))
       )) {
      if ((pSVar2->flags & 0x40) == 0) {
        if (opt_register_vars == 2) {
          return 0;
        }
        if (((func_type_flags & 7) == 3) && (pSVar2->sclass == 6)) {
          return 0;
        }
        iVar4 = 0;
      }
      else {
        iVar4 = -0x8000;
      }
      if ((uint)pSVar2->uses < 0x8000) {
        uVar5 = iVar4 + pSVar2->uses;
      }
      else {
        uVar5 = iVar4 + 0x7fff;
      }
      if (pSVar2->sclass == 6) {
        uVar6 = 2;
      }
      else {
        uVar6 = 1;
      }
      if (uVar6 <= uVar5) {
        return uVar5 - uVar6;
      }
    }
  }
  return 0;
}


/* ---- gen_return_value @ 120d:0bb9  [inferred] ---- */
/* Moves the return value into AX / DX:AX / ST(0) by kind; small structs are retyped. */

/* Moves the return value into AX / DX:AX / ST(0) by kind; small structs are retyped. */

void __stdcall16far gen_return_value(Node *n)

{
  Type *pTVar1;
  void *pvVar2;
  uint uVar3;
  int unaff_SI;
  undefined2 uVar4;
  
  while( true ) {
    uVar4 = (undefined2)((ulong)n >> 0x10);
    uVar3 = (int)(char)((Node *)n)->kind - 1;
    if (0x11 < uVar3) break;
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar3 * 2 + 0xbd7)) {
    case 0x12ccb:
      unaff_SI = -0x7f80;
      goto override_jmp_120d_0bd2_case_4;
    case 0x12cd1:
      pTVar1 = ((Node *)n)->type;
      pvVar2 = ((Type *)pTVar1)->tag;
      unaff_SI = *(int *)((int)(void *)pvVar2 + 0x10);
      if ((4 < unaff_SI) || (unaff_SI == 3)) {
        if ((func_type_flags & 8) != 0) {
          if (ds_not_dgroup == 0) {
            gen_op_r_r(I_MOV,2,0xb);
          }
          else {
            gen_insn(0xe7,0x24,2,(long)n);
          }
        }
        gen_insn(0xe6,0x24,1,(long)n);
        return;
      }
      retype_small_struct(n,unaff_SI);
      break;
    case 0x12d51:
      unaff_SI = 0x16;
      goto override_jmp_120d_0bd2_case_4;
    case 0x12d56:
      unaff_SI = 1;
    case 0x12d59:
      goto override_jmp_120d_0bd2_case_4;
    }
  }
override_jmp_120d_0bd2_case_4:
  gen_value(n,unaff_SI);
  return;
}

