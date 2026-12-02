/* stmt.c - module in code segment 2c3f of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- parse_compound_statement @ 2c3f:000c  [inferred] ---- */
/* MODULE stmt (2c3f)
Statement parser (E122, E129, W178) */

/* MODULE stmt (2c3f)
   Statement parser (E122, E129, W178) */

int __stdcall16far parse_compound_statement(int a1)

{
  undefined2 uVar1;
  Token TVar2;
  int iVar3;
  Scope *pSVar4;
  undefined2 uVar5;
  Scope *pSVar6;
  undefined2 uVar7;
  undefined2 unaff_SS;
  Scope *local_c;
  int local_8;
  undefined4 local_6;
  
  local_c = cur_scope;
  local_6._2_2_ = 0;
  local_6._0_2_ = (StmtScope *)0x0;
  TVar2 = next_token();
  iVar3 = is_decl_specifier_start((uint)TVar2);
  if (iVar3 != 0) {
    if (a1 == 0) {
      local_c = arena_alloc(0x16);
      uVar5 = (undefined2)((ulong)local_c >> 0x10);
      pSVar4 = (Scope *)local_c;
      setmem(local_c,0x16,'\0');
      iVar3 = cur_scope._2_2_;
      pSVar6 = (Scope *)cur_scope;
      *(int *)((int)&pSVar4->outer + 2) = cur_scope._2_2_;
      *(Scope **)&local_c->outer = pSVar6;
      if (pSVar6 != (Scope *)0x0 || iVar3 != 0) {
        uVar7 = (undefined2)((ulong)cur_scope >> 0x10);
        pSVar6 = (Scope *)cur_scope;
        if (*(int *)&pSVar6->children != 0 || *(int *)((int)&pSVar6->children + 2) != 0) {
          uVar1 = *(undefined2 *)&pSVar6->children;
          *(undefined2 *)((int)&pSVar4->sibling + 2) = *(undefined2 *)((int)&pSVar6->children + 2);
          *(undefined2 *)&pSVar4->sibling = uVar1;
        }
        uVar7 = (undefined2)((ulong)cur_scope >> 0x10);
        *(undefined2 *)((int)&((Scope *)cur_scope)->children + 2) = uVar5;
        *(Scope **)&((Scope *)cur_scope)->children = pSVar4;
      }
      a1 = 1;
      cur_scope = local_c;
      if (opt_debug_info != 0) {
        local_6 = stmt_scope_begin(local_c);
      }
    }
    do {
      parse_local_declaration();
      if (cur_token != TOK_SEMI) {
        syntax_error_recover();
      }
      TVar2 = next_token();
      iVar3 = is_decl_specifier_start((uint)TVar2);
    } while (iVar3 != 0);
  }
  local_8 = 1;
  while ((cur_token != TOK_RBRACE && (cur_token != TOK_EOF))) {
    unget_token();
    parse_statement((int *)CONCAT22(unaff_SS,&local_8));
    next_token();
  }
  cur_line = src_line;
  if (cur_token != TOK_RBRACE) {
    error(0x7a);
  }
  if (a1 != 0) {
    cur_scope = local_c->outer;
    check_block_scope_symbols((long)local_c);
    if (local_6 != (StmtScope *)0x0) {
      stmt_scope_end(local_6);
    }
  }
  return local_8;
}


/* ---- loop_weight_enter @ 2c3f:0170  [verified] ---- */
/* Entering a loop: register-variable usage weight *= 3. */

/* Entering a loop: register-variable usage weight *= 3. */

void __cdecl16near loop_weight_enter(void)

{
  if ((opt_speed != 0) && ((int)loop_weight < 0x2000)) {
    loop_weight = loop_weight * 3;
  }
  return;
}


/* ---- loop_weight_leave @ 2c3f:018b  [verified] ---- */
/* Leaving a loop: usage weight /= 3. */

/* Leaving a loop: usage weight /= 3. */

void __cdecl16near loop_weight_leave(void)

{
  if (1 < (int)loop_weight) {
    loop_weight = (int)loop_weight / 3;
  }
  return;
}


/* ---- check_unreachable_code @ 2c3f:019f  [inferred] ---- */
/* Name inferred from: W178 Unreachable code */

/* Name inferred from: W178 Unreachable code */

void check_unreachable_code(void *a1)

{
  if (*(int *)a1 == 0) {
    warning(0xb2);
  }
  return;
}


/* ---- parse_statement @ 2c3f:01ba  [verified] ---- */
/* Statement dispatcher: labels (IDENT ':'), compound, if/else, while/do/for/switch/case/default/goto/return/break/continue (jump table on token-0x55), asm, expression statements. Was misnamed parse_if_else. */

/* Statement dispatcher: labels (IDENT ':'), compound, if/else,
   while/do/for/switch/case/default/goto/return/break/continue (jump table on token-0x55), asm,
   expression statements. Was misnamed parse_if_else. */

void parse_statement(void *a1)

{
  SwitchCase *pSVar1;
  undefined2 uVar2;
  Token TVar3;
  SwitchCase *pSVar4;
  int iVar5;
  uint uVar6;
  StmtSwitch *pSVar7;
  Node *pNVar8;
  word wVar9;
  word unaff_DI;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined2 unaff_SS;
  Node *pNVar12;
  StmtExpr *s;
  Label *pLVar13;
  Label *pLVar14;
  StmtJump *pSVar15;
  Label *local_44;
  undefined2 local_42;
  undefined4 local_38;
  void *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  StmtSwitch *pSStack_22;
  undefined4 uStack_1e;
  char *local_1a;
  int local_18;
  char *local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  word local_e;
  word local_c;
  word local_a;
  word local_8;
  uint local_6;
  uint local_4;
  
  pLVar14 = (Label *)CONCAT22(local_42,local_44);
LAB_2c3f_01c2:
  poll_ctrl_break();
  local_18 = 0;
  local_1a = (char *)0x0;
  next_token();
  wVar9 = token_line;
  cur_line = src_line;
  local_e = token_file;
  uVar6 = (uint)cur_token;
  if (uVar6 != 0x54) {
    if (uVar6 < 0x55) {
      if (uVar6 == 0x2f) {
        local_18 = (int)((ulong)token_value >> 0x10);
        local_1a = (char *)token_value;
        TVar3 = next_token();
        if (TVar3 == TOK_COLON) {
          pLVar13 = define_label((char *)CONCAT22(local_18,local_1a));
          stmt_label(pLVar13);
          *(undefined2 *)a1 = 1;
          goto LAB_2c3f_01c2;
        }
      }
      else if (uVar6 < 0x30) {
        if (uVar6 < 8) {
                    /* WARNING: Switch is manually overridden */
          switch((undefined4)*(undefined2 *)(uVar6 * 2 + 0x210)) {
          case 0x2c7db:
            unget_token();
          case 0x2c7e0:
            error(0x8b);
            return;
          case 0x2d1e7:
            check_unreachable_code(a1);
            iVar5 = parse_compound_statement(0);
            *(int *)a1 = iVar5;
            return;
          case 0x2d2dd:
            return;
          }
        }
      }
      else {
        if (uVar6 == 0x52) {
          check_unreachable_code(a1);
          local_14 = 0x3420;
          local_16 = (char *)0x49a2;
          TVar3 = next_token();
          if (TVar3 != TOK_LPAREN) goto LAB_2c3f_0a4a;
          next_token();
          pLVar14 = new_label();
          pNVar12 = parse_expression(0,0,0);
          local_6 = (uint)(Node *)pNVar12 | (uint)((ulong)pNVar12 >> 0x10);
          if (local_6 == 0) {
            return;
          }
          stmt_if_false_jump(pNVar12,pLVar14,local_e,wVar9,token_file,token_line);
          *(uint *)a1 = (uint)(-1 < (int)local_6);
          if (cur_token == TOK_RPAREN) {
            parse_statement(a1);
            wVar9 = token_line;
            local_e = token_file;
            TVar3 = next_token();
            if (TVar3 != TOK_ELSE) {
              if (local_6 != 0) {
                *(undefined2 *)a1 = 1;
              }
              unget_token();
              stmt_label(pLVar14);
              return;
            }
            local_4 = *(uint *)a1;
            if (local_6 == 0) {
              *(undefined2 *)a1 = 0;
            }
            else {
              *(undefined2 *)a1 = 1;
            }
            pLVar13 = new_label();
            stmt_jump(pLVar13,(uchar)local_e,wVar9);
            stmt_label(pLVar14);
            parse_statement(a1);
            stmt_label(pLVar13);
            if (local_6 == 0) {
              *(uint *)a1 = local_4;
              return;
            }
            *(uint *)a1 = *(uint *)a1 | local_4;
            return;
          }
          goto LAB_2c3f_0ac1;
        }
        if (uVar6 < 0x53) {
          if (uVar6 == 0x34) {
            check_unreachable_code(a1);
            asm_statement();
            return;
          }
          if (uVar6 == 0x51) {
            check_unreachable_code(a1);
            TVar3 = next_token();
            if (TVar3 != TOK_IDENT) {
              syntax_error_recover(0x8a);
              return;
            }
            pLVar14 = find_goto_label((char *)token_value);
            stmt_jump(pLVar14,(uchar)local_e,wVar9);
            TVar3 = next_token();
            if (TVar3 != TOK_SEMI) {
              syntax_error_recover(0x84,0x49d5,0x3420);
            }
            goto LAB_2c3f_0e62;
          }
        }
        else if (uVar6 == 0x53) {
          error(0x81);
          goto LAB_2c3f_01c2;
        }
      }
override_jmp_2c3f_020b_case_1:
      check_unreachable_code(a1);
      pNVar12 = parse_expression(local_18,(int)local_1a,0);
      if (pNVar12 == (Node *)0x0) {
        return;
      }
      stmt_expr(pNVar12,(uchar)local_e,wVar9,(uchar)token_file,token_line);
      if (cur_token != TOK_SEMI) {
        syntax_error_recover(0x8b);
      }
      *(undefined2 *)a1 = 1;
      return;
    }
    if (7 < uVar6 - 0x55) goto override_jmp_2c3f_020b_case_1;
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uVar6 - 0x55) * 2 + 0x25c)) {
    case 0x2c65c:
      *(undefined2 *)a1 = 1;
      next_token();
      iVar5 = parse_constant_expr(3);
      if (iVar5 == 0) {
        return;
      }
      pLVar14 = new_label();
      if ((StmtSwitch *)cur_switch == (StmtSwitch *)0x0 && cur_switch._2_2_ == 0) {
        error(0x7b);
      }
      else if (((StmtSwitch *)cur_switch)->ncases < 0x101) {
        pSVar1 = ((StmtSwitch *)cur_switch)->cases;
        while( true ) {
          uStack_1e._0_2_ = (SwitchCase *)pSVar1;
          uStack_1e._2_2_ = (int)((ulong)pSVar1 >> 0x10);
          if ((SwitchCase *)uStack_1e == (SwitchCase *)0x0 && uStack_1e._2_2_ == 0) break;
          if ((((SwitchCase *)uStack_1e)->value >> 0xf == token_value._2_2_) &&
             (((SwitchCase *)uStack_1e)->value == (int)token_value)) {
            uStack_1e = pSVar1;
            error(0x7c);
            pSVar1 = uStack_1e;
            break;
          }
          pSVar1 = pSVar1->next;
        }
        uStack_1e = pSVar1;
        if ((SwitchCase *)uStack_1e != (SwitchCase *)0x0 || uStack_1e._2_2_ != 0)
        goto LAB_2c3f_01c2;
        uStack_1e = arena_alloc(10);
        local_42 = (undefined2)((ulong)pLVar14 >> 0x10);
        local_44 = (Label *)pLVar14;
        pSVar4 = (SwitchCase *)uStack_1e;
        uVar2 = (undefined2)((ulong)uStack_1e >> 0x10);
        uVar10 = (undefined2)((ulong)cur_switch >> 0x10);
        uVar11 = *(undefined2 *)&((StmtSwitch *)cur_switch)->cases;
        *(undefined2 *)((int)&pSVar4->next + 2) =
             *(undefined2 *)((int)&((StmtSwitch *)cur_switch)->cases + 2);
        *(undefined2 *)&uStack_1e->next = uVar11;
        uVar11 = (undefined2)((ulong)cur_switch >> 0x10);
        pSVar7 = (StmtSwitch *)cur_switch;
        *(undefined2 *)((int)&pSVar7->cases + 2) = uVar2;
        *(SwitchCase **)&pSVar7->cases = pSVar4;
        pSVar7->ncases = pSVar7->ncases + 1;
        *(undefined2 *)((int)&pSVar4->label + 2) = local_42;
        *(Label **)&pSVar4->label = local_44;
        pSVar4->value = (int)token_value;
      }
      else {
        error(0x7d);
      }
      stmt_label(pLVar14);
      goto LAB_2c3f_01c2;
    case 0x2c763:
      goto override_jmp_2c3f_0257_case_6;
    case 0x2cbc4:
      check_unreachable_code(a1);
      local_14 = 0x3420;
      local_16 = (char *)s_Do_while_3420_49a9;
      local_30 = loop_ctx_stack;
      loop_ctx_stack = (void *)CONCAT22(unaff_SS,&local_30);
      local_28 = new_label();
      local_2c = new_label();
      local_24 = 0;
      pLVar14 = new_label();
      stmt_label(pLVar14);
      loop_weight_enter();
      *(undefined2 *)a1 = 1;
      parse_statement(a1);
      TVar3 = next_token();
      wVar9 = token_line;
      if (TVar3 != TOK_WHILE) {
        syntax_error_recover(0x85);
        return;
      }
      local_e = token_file;
      TVar3 = next_token();
      if (TVar3 != TOK_LPAREN) goto LAB_2c3f_0a4a;
      next_token();
      loop_ctx_stack = local_30;
      stmt_label(local_28);
      pNVar12 = parse_expression(0,0,0);
      uVar6 = (uint)(Node *)pNVar12 | (uint)((ulong)pNVar12 >> 0x10);
      if (uVar6 == 0) {
        return;
      }
      stmt_do_while_jump(pNVar12,pLVar14,local_e,wVar9,token_file,token_line);
      if (-1 < (int)uVar6) {
        local_24 = 1;
      }
      loop_weight_leave();
      *(int *)a1 = local_24;
      stmt_label(local_2c);
      if (cur_token != TOK_RPAREN) goto LAB_2c3f_0ac1;
      TVar3 = next_token();
      if (TVar3 == TOK_SEMI) {
        return;
      }
      goto LAB_2c3f_05f4;
    case 0x2cce0:
      check_unreachable_code(a1);
      local_14 = 0x3420;
      local_16 = (char *)s_While_3420_49b2;
      TVar3 = next_token();
      if (TVar3 != TOK_LPAREN) goto LAB_2c3f_0a4a;
      next_token();
      local_30 = loop_ctx_stack;
      loop_ctx_stack = (void *)CONCAT22(unaff_SS,&local_30);
      local_28 = new_label();
      local_2c = new_label();
      local_24 = 0;
      *(undefined2 *)a1 = 1;
      pNVar12 = parse_expression(0,0,0);
      if (pNVar12 == (Node *)0x0) {
        return;
      }
      if (cur_token != TOK_RPAREN) goto LAB_2c3f_0ac1;
      loop_weight_enter();
      local_a = token_file;
      local_8 = token_line;
      pNVar12 = prepare_condition(pNVar12);
      pSVar15 = stmt_jump(local_28,'\0',0);
      uVar11 = (undefined2)((ulong)pSVar15 >> 0x10);
      pLVar14 = new_label();
      stmt_label(pLVar14);
      parse_statement(a1);
      loop_weight_leave();
      if ((token_line == wVar9) && (token_file == local_e)) {
        ((StmtJump *)pSVar15)->sub = (byte)local_e;
        ((StmtJump *)pSVar15)->line = wVar9;
      }
      loop_ctx_stack = local_30;
      stmt_label(local_28);
      iVar5 = gen_cond_jump_true(pNVar12,pLVar14,local_e,wVar9,local_a,local_8);
      if (iVar5 != 0) {
        local_24 = 1;
      }
      *(int *)a1 = local_24;
      goto LAB_2c3f_0a22;
    case 0x2ce20:
      check_unreachable_code(a1);
      local_14 = 0x3420;
      local_16 = (char *)s_Switch_3420_49b8;
      TVar3 = next_token();
      if (TVar3 != TOK_LPAREN) goto LAB_2c3f_0a4a;
      next_token();
      pNVar12 = parse_expression(0,0,0);
      if (pNVar12 == (Node *)0x0) {
        return;
      }
      pNVar12 = convert_expr(pNVar12,(Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                      CONCAT12((char)type_int._2_2_,(Type *)type_int
                                                              )),0,0x6b,0xa4);
      pSStack_22 = cur_switch;
      stmt_switch_begin(pNVar12,(uchar)local_e,wVar9,(uchar)token_file,token_line);
      if (cur_token == TOK_RPAREN) {
        local_2c = new_label();
        if ((void *)loop_ctx_stack == (void *)0x0 && loop_ctx_stack._2_2_ == 0) {
          local_28._2_2_ = 0;
          local_28._0_2_ = (Label *)0x0;
        }
        else {
          local_28._2_2_ =
               (undefined2)((ulong)*(undefined4 *)((int)(void *)loop_ctx_stack + 8) >> 0x10);
          local_28._0_2_ = (Label *)*(undefined4 *)((int)(void *)loop_ctx_stack + 8);
        }
        local_30 = loop_ctx_stack;
        local_24 = 0;
        loop_ctx_stack = (void *)CONCAT22(unaff_SS,&local_30);
        *(undefined2 *)a1 = 1;
        parse_statement(a1);
        uVar11 = (undefined2)((ulong)cur_switch >> 0x10);
        if (*(int *)&((StmtSwitch *)cur_switch)->default_label == 0 &&
            *(int *)((int)&((StmtSwitch *)cur_switch)->default_label + 2) == 0) {
          pLVar14 = new_label();
          uVar11 = (undefined2)((ulong)cur_switch >> 0x10);
          pSVar7 = (StmtSwitch *)cur_switch;
          *(undefined2 *)((int)&pSVar7->default_label + 2) = (int)((ulong)pLVar14 >> 0x10);
          *(Label **)&pSVar7->default_label = (Label *)pLVar14;
                    /* WARNING: Load size is inaccurate */
          stmt_label((Label *)CONCAT22(*(undefined2 *)((int)&pSVar7->default_label + 2),
                                       pSVar7->default_label));
        }
        else if (local_24 == 0) goto LAB_2c3f_0b6d;
        *(undefined2 *)a1 = 1;
LAB_2c3f_0b6d:
        stmt_switch_end(a1._2_2_,(int)(void *)a1);
        stmt_label(local_2c);
        loop_ctx_stack = local_30;
        cur_switch = pSStack_22;
        return;
      }
      goto LAB_2c3f_0ac1;
    case 0x2cf8c:
      check_unreachable_code(a1);
      TVar3 = next_token();
      if (TVar3 != TOK_SEMI) {
        syntax_error_recover(0x84,(char *)s_Break_3420_49bf,0x3420);
        return;
      }
      if (((void *)loop_ctx_stack == (void *)0x0 && loop_ctx_stack._2_2_ == 0) ||
         (*(int *)((int)(void *)loop_ctx_stack + 4) == 0 &&
          *(int *)((int)(void *)loop_ctx_stack + 6) == 0)) {
        error(0x88);
      }
      else {
        stmt_jump((Label *)CONCAT22(*(undefined2 *)((int)(void *)loop_ctx_stack + 6),
                                    (Label *)*(undefined2 *)((int)(void *)loop_ctx_stack + 4)),
                  (uchar)local_e,wVar9);
        *(undefined2 *)((int)(void *)loop_ctx_stack + 0xc) = 1;
      }
      break;
    case 0x2cff9:
      check_unreachable_code(a1);
      TVar3 = next_token();
      if (TVar3 != TOK_SEMI) {
        syntax_error_recover(0x84,(char *)s_Continue_3420_49c5,0x3420);
        return;
      }
      if (((void *)loop_ctx_stack == (void *)0x0 && loop_ctx_stack._2_2_ == 0) ||
         (*(int *)((int)(void *)loop_ctx_stack + 8) == 0 &&
          *(int *)((int)(void *)loop_ctx_stack + 10) == 0)) {
        error(0x89);
      }
      else {
        stmt_jump((Label *)CONCAT22(*(undefined2 *)((int)(void *)loop_ctx_stack + 10),
                                    (Label *)*(undefined2 *)((int)(void *)loop_ctx_stack + 8)),
                  (uchar)local_e,wVar9);
      }
      break;
    case 0x2d05c:
      check_unreachable_code(a1);
      *(undefined2 *)a1 = 0;
      TVar3 = next_token();
      if (TVar3 == TOK_SEMI) {
        if (((func_return_type._2_2_ == type_int._2_2_) &&
            ((Type *)func_return_type == (Type *)type_int)) ||
           (((Type *)func_return_type)->kind == TK_KIND_F)) {
          if (return_kinds == 2) {
            warning(0xae);
          }
        }
        else {
          warning(0xaf);
        }
        return_kinds = 1;
      }
      else {
        local_38 = parse_expression(0,0,0);
        if (local_38 == (Node *)0x0) {
          return;
        }
        if (((Type *)func_return_type)->kind == TK_KIND_F) {
          warning(0xad);
        }
        else {
          local_38 = convert_switch_selector(local_38,func_return_type);
        }
        uVar11 = (undefined2)((ulong)local_38 >> 0x10);
        pNVar8 = (Node *)local_38;
        iVar5 = struct_needs_hidden_return
                          (CONCAT22(*(undefined2 *)((int)&pNVar8->type + 2),
                                    *(undefined2 *)&pNVar8->type));
        if (iVar5 != 0) {
                    /* WARNING: Load size is inaccurate */
          pNVar12 = make_global_ref((Type *)CONCAT22(*(undefined2 *)((int)&pNVar8->type + 2),
                                                     pNVar8->type),(char *)0x34202f9e);
          *(word *)&((Node *)pNVar12)->right = func_static_base;
          pNVar12 = build_expr(0x17,pNVar12,local_38);
          uVar11 = (undefined2)((ulong)pNVar12 >> 0x10);
          stmt_expr(pNVar12,(uchar)local_e,wVar9,(uchar)token_file,token_line);
                    /* WARNING: Load size is inaccurate */
          local_38 = make_global_ref((Type *)CONCAT22(*(undefined2 *)
                                                       ((int)&((Node *)pNVar12)->type + 2),
                                                      ((Node *)pNVar12)->type),(char *)0x34202f9e);
          *(word *)&((Node *)local_38)->right = func_static_base;
        }
        stmt_return(local_38,(uchar)local_e,wVar9,(uchar)token_file,token_line);
        if (return_kinds == 1) {
          warning(0xae);
        }
        return_kinds = 2;
        if (cur_token != TOK_SEMI) {
          syntax_error_recover(0x84,(char *)s_Return_3420_49ce,0x3420);
        }
      }
      stmt_jump((Label *)CONCAT22(return_label._2_2_,(Label *)return_label),'\0',0);
      return;
    }
LAB_2c3f_0e62:
    *(undefined2 *)a1 = 0;
    return;
  }
  check_unreachable_code(a1);
  local_14 = 0x3420;
  local_16 = (char *)0x49a5;
  TVar3 = next_token();
  if (TVar3 != TOK_LPAREN) {
LAB_2c3f_0a4a:
    syntax_error_recover(0x82,local_16,local_14);
    return;
  }
  TVar3 = next_token();
  if (TVar3 == TOK_SEMI) {
    local_e = 0;
  }
  else {
    pNVar12 = parse_expression(0,0,0);
    if (pNVar12 == (Node *)0x0) {
      return;
    }
    stmt_expr(pNVar12,(uchar)local_e,wVar9,(uchar)token_file,token_line);
    local_e = token_file;
    wVar9 = token_line;
    if (cur_token != TOK_SEMI) goto LAB_2c3f_05f4;
  }
  loop_weight_enter();
  TVar3 = next_token();
  if (TVar3 == TOK_SEMI) {
    local_38 = (Node *)0x0;
  }
  else {
    local_c = token_line;
    unaff_DI = token_file;
    if ((wVar9 == token_line) && (local_e == token_file)) {
      unaff_DI = 0;
    }
    pNVar12 = parse_expression(0,0,0);
    if (pNVar12 == (Node *)0x0) {
      return;
    }
    if (cur_token != TOK_SEMI) {
LAB_2c3f_05f4:
      syntax_error_recover(0x84,local_16,local_14);
      return;
    }
    if (unaff_DI == 0) {
      local_a = 0;
    }
    else {
      local_a = token_file;
      local_8 = token_line;
    }
    local_38 = prepare_condition(pNVar12);
  }
  TVar3 = next_token();
  if (TVar3 == TOK_RPAREN) {
    s = (StmtExpr *)0x0;
  }
  else {
    local_10 = (undefined2)((ulong)cur_file_name >> 0x10);
    local_12 = (undefined2)cur_file_name;
    if ((wVar9 == token_line) && (local_e == token_file)) {
      local_e = 0;
    }
    else {
      local_e = token_file;
      wVar9 = token_line;
    }
    pNVar12 = parse_expression(0,0,0);
    if (pNVar12 == (Node *)0x0) {
      return;
    }
    if (cur_token != TOK_RPAREN) {
LAB_2c3f_0ac1:
      syntax_error_recover(0x83,local_16,local_14);
      return;
    }
    s = make_deferred_expr_stmt(pNVar12,local_e,wVar9,(uchar)token_file,token_line);
  }
  local_30 = loop_ctx_stack;
  loop_ctx_stack = (void *)CONCAT22(unaff_SS,&local_30);
  local_2c = new_label();
  local_28 = new_label();
  local_24 = 0;
  pLVar13 = new_label();
  if ((Node *)local_38 != (Node *)0x0 || local_38._2_2_ != 0) {
    pLVar14 = new_label();
    stmt_jump(pLVar14,'\0',0);
    if ((local_38->op == OP_ICONST) &&
       (*(int *)&((Node *)local_38)->left == 0 && *(int *)((int)&((Node *)local_38)->left + 2) == 0)
       ) {
      *(undefined2 *)a1 = 0;
      goto LAB_2c3f_0745;
    }
  }
  stmt_label(pLVar13);
LAB_2c3f_0745:
  parse_statement(a1);
  stmt_label(local_28);
  if (s != (StmtExpr *)0x0) {
    stmt_emit_deferred(s,(char *)CONCAT13((char)((uint)local_10 >> 8),
                                          CONCAT12((char)local_10,local_12)));
  }
  if ((Node *)local_38 == (Node *)0x0 && local_38._2_2_ == 0) {
    stmt_jump(pLVar13,'\0',0);
  }
  else {
    stmt_label(pLVar14);
    iVar5 = gen_cond_jump_true(local_38,pLVar13,unaff_DI,local_c,local_a,local_8);
    if (-1 < iVar5) {
      local_24 = 1;
    }
  }
  loop_weight_leave();
  *(int *)a1 = local_24;
  loop_ctx_stack = local_30;
LAB_2c3f_0a22:
  stmt_label(local_2c);
  return;
override_jmp_2c3f_0257_case_6:
  *(undefined2 *)a1 = 1;
  TVar3 = next_token();
  if (TVar3 == TOK_COLON) {
    if ((StmtSwitch *)cur_switch == (StmtSwitch *)0x0 && cur_switch._2_2_ == 0) {
      error(0x7f);
    }
    else if (*(int *)&((StmtSwitch *)cur_switch)->default_label == 0 &&
             *(int *)((int)&((StmtSwitch *)cur_switch)->default_label + 2) == 0) {
      pLVar13 = new_label();
      uVar11 = (undefined2)((ulong)cur_switch >> 0x10);
      pSVar7 = (StmtSwitch *)cur_switch;
      *(undefined2 *)((int)&pSVar7->default_label + 2) = (int)((ulong)pLVar13 >> 0x10);
      *(Label **)&pSVar7->default_label = (Label *)pLVar13;
                    /* WARNING: Load size is inaccurate */
      stmt_label((Label *)CONCAT22(*(undefined2 *)((int)&pSVar7->default_label + 2),
                                   pSVar7->default_label));
    }
    else {
      error(0x80);
    }
  }
  else {
    error(0x7e);
    unget_token();
  }
  goto LAB_2c3f_01c2;
}

