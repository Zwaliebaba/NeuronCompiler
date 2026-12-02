/* expr.c - module in code segment 2ef5 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- parse_unary_expr @ 2ef5:0008  [verified] ---- */
/* Unary/primary/postfix: identifiers, constants, string concatenation, casts and sizeof, prefix ++ -- & * + - ! ~ (switch on token - TOK_INC). */

/* Unary/primary/postfix: identifiers, constants, string concatenation, casts and sizeof, prefix ++
   -- & * + - ! ~ (switch on token - TOK_INC). */

Node * parse_unary_expr(int a1,int a2,int a3)

{
  long name;
  Token TVar1;
  int iVar2;
  word a1_00;
  Node *pNVar3;
  uint uVar4;
  undefined2 uVar5;
  Node *pNVar6;
  Symbol *pSVar7;
  Node *pNVar8;
  Type *pTVar9;
  uchar uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined4 local_14;
  Node *local_10;
  int iStack_c;
  undefined2 uStack_a;
  
  name = token_value;
  cur_line = src_line;
  if (a2 != 0 || a1 != 0) {
    uVar11 = (undefined1)a1;
    uVar12 = (undefined1)((uint)a1 >> 8);
    if ((cur_token == TOK_LPAREN) &&
       (pSVar7 = lookup_symbol((char *)CONCAT13(uVar12,CONCAT12(uVar11,a2))),
       pSVar7 == (Symbol *)0x0)) {
      if (warning_flags[0x1d] == 0) {
        warning(0xbd,a2,uVar11);
      }
      uVar4 = 0;
      if (opt_pascal != 0) {
        uVar4 = 0x80;
      }
      if (model_far_code != 0) {
        uVar4 = uVar4 | 0x100;
      }
      check_redeclaration((char *)CONCAT13(uVar12,CONCAT12(uVar11,a2)),2,
                          (Type *)CONCAT13((char)((uint)type_int_func._2_2_ >> 8),
                                           CONCAT12((char)type_int_func._2_2_,(Type *)type_int_func)
                                          ),uVar4);
    }
    local_14 = expr_identifier((char *)CONCAT13(uVar12,CONCAT12(uVar11,a2)));
    goto LAB_2ef5_05eb;
  }
  uVar4 = (uint)cur_token;
  if (uVar4 != 0x2a) {
    if (uVar4 < 0x2b) {
      if (uVar4 == 0x16) {
        next_token();
        pNVar8 = parse_unary_expr(0,0,a3);
        if (pNVar8 != (Node *)0x0) {
          local_14 = build_expr(0x2b,pNVar8,(Node *)0x0);
          goto LAB_2ef5_05eb;
        }
        goto LAB_2ef5_07cd;
      }
      if (uVar4 < 0x17) {
        if (uVar4 == 1) {
          TVar1 = next_token();
          iVar2 = is_decl_specifier_start((uint)TVar1);
          if (iVar2 != 0) {
            pTVar9 = parse_type_name();
            if ((pTVar9 != (Type *)0x0) &&
               (pNVar8 = parse_unary_expr(0,0,a3), pNVar8 != (Node *)0x0)) {
              local_14 = convert_expr(pNVar8,pTVar9,1,0,0);
              goto LAB_2ef5_05eb;
            }
            goto LAB_2ef5_07cd;
          }
          local_14 = parse_binary_expr(0,0,0,0,0,1);
          if (local_14 == (Node *)0x0) goto LAB_2ef5_07cd;
          if (cur_token == TOK_RPAREN) goto LAB_2ef5_04c8;
        }
        else {
          if (uVar4 == 0x14) {
            next_token();
            local_14 = parse_unary_expr(0,0,a3);
            if (local_14 != (Node *)0x0) goto LAB_2ef5_05eb;
            goto LAB_2ef5_07cd;
          }
          if (uVar4 == 0x15) {
            next_token();
            pNVar8 = parse_unary_expr(0,0,a3);
            if (pNVar8 != (Node *)0x0) {
              local_14 = build_expr(0x28,pNVar8,(Node *)0x0);
              goto LAB_2ef5_05eb;
            }
            goto LAB_2ef5_07cd;
          }
        }
      }
      else {
        if (uVar4 == 0x19) {
          next_token();
          pNVar8 = parse_unary_expr(0,0,a3);
          if (pNVar8 != (Node *)0x0) {
            local_14 = build_expr(0x2c,pNVar8,(Node *)0x0);
            goto LAB_2ef5_05eb;
          }
          goto LAB_2ef5_07cd;
        }
        if (uVar4 == 0x28) {
          next_token();
          pNVar8 = parse_unary_expr(0,0,a3);
          if (pNVar8 != (Node *)0x0) {
            local_14 = build_expr(0x2a,pNVar8,(Node *)0x0);
            goto LAB_2ef5_05eb;
          }
          goto LAB_2ef5_07cd;
        }
        if (uVar4 == 0x29) {
          next_token();
          pNVar8 = parse_unary_expr(0,0,a3);
          if (pNVar8 != (Node *)0x0) {
            local_14 = build_expr(0x29,pNVar8,(Node *)0x0);
            goto LAB_2ef5_05eb;
          }
          goto LAB_2ef5_07cd;
        }
      }
    }
    else if (uVar4 - 0x2b < 9) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((uVar4 - 0x2b) * 2 + 0x81)) {
      case 0x2f104:
        next_token();
        pNVar8 = parse_unary_expr(0,0,a3);
        if (pNVar8 == (Node *)0x0) goto LAB_2ef5_07cd;
        pNVar6 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                 CONCAT12((char)type_int._2_2_,(Type *)type_int)),1)
        ;
        local_14 = build_expr(0x18,pNVar8,pNVar6);
        break;
      case 0x2f154:
        next_token();
        pNVar8 = parse_unary_expr(0,0,a3);
        if (pNVar8 == (Node *)0x0) goto LAB_2ef5_07cd;
        pNVar6 = make_int_const((Type *)CONCAT13((char)((uint)type_int._2_2_ >> 8),
                                                 CONCAT12((char)type_int._2_2_,(Type *)type_int)),1)
        ;
        local_14 = build_expr(0x19,pNVar8,pNVar6);
        break;
      case 0x2f31a:
        if ((Scope *)cur_scope == (Scope *)0x0 && cur_scope._2_2_ == 0) {
          error(0x65);
        }
        pNVar8 = make_int_leaf('\t',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0);
        local_14 = build_expr(0x2c,pNVar8,(Node *)0x0);
        goto LAB_2ef5_04c8;
      case 0x2f361:
        TVar1 = next_token();
        uStack_a = (undefined2)name;
        if ((TVar1 == TOK_LPAREN) && (pSVar7 = lookup_symbol((char *)name), pSVar7 == (Symbol *)0x0)
           ) {
          if (warning_flags[0x1d] == 0) {
            warning(0xbd,uStack_a,(char)((ulong)name >> 0x10));
          }
          uVar4 = 0;
          if (opt_pascal != 0) {
            uVar4 = 0x80;
          }
          if (model_far_code != 0) {
            uVar4 = uVar4 | 0x100;
          }
          check_redeclaration((char *)name,2,
                              (Type *)CONCAT13((char)((uint)type_int_func._2_2_ >> 8),
                                               CONCAT12((char)type_int_func._2_2_,
                                                        (Type *)type_int_func)),uVar4);
        }
        local_14 = expr_identifier((char *)name);
        break;
      case 0x2f3df:
        pTVar9 = basic_type((int)(char)token_num_kind,0);
        local_14 = make_int_const(pTVar9,token_value);
        goto LAB_2ef5_04c8;
      case 0x2f403:
        local_14 = make_float_const((char *)&token_value,(int)(char)token_num_kind);
        goto LAB_2ef5_04c8;
      case 0x2f420:
        (*(void *)backend.select_segment3)(0);
        a1_00 = string_pool_size;
        iStack_c = 0;
        do {
          read_string_literal(a3);
          iStack_c = iStack_c + (int)token_value;
          TVar1 = next_token();
        } while (TVar1 == TOK_STRING);
        if (a3 != 0) {
          data_emit_byte(0);
        }
        if (opt_merge_strings != 0) {
          a1_00 = merge_string_literal(a1_00);
        }
        pTVar9 = make_array_type(iStack_c + 1,(Type *)CONCAT22(type_char._2_2_,(Type *)type_char),0)
        ;
        pNVar8 = make_global_ref(pTVar9,(char *)0x34202f8a);
        *(word *)&((Node *)pNVar8)->right = a1_00;
        uVar10 = ',';
        pTVar9 = make_pointer_type((Type *)CONCAT22(type_char._2_2_,(Type *)type_char),0);
        local_14 = make_node(uVar10,pTVar9,pNVar8,(Node *)0x0);
        break;
      case 0x2f4be:
        goto override_jmp_2ef5_007c_case_2;
      }
      goto LAB_2ef5_05eb;
    }
override_jmp_2ef5_007c_case_2:
    syntax_error_recover(0x3b);
LAB_2ef5_07cd:
    local_14._2_2_ = 0;
    local_14._0_2_ = (Node *)0x0;
LAB_2ef5_0824:
    return (Node *)CONCAT22(local_14._2_2_,(Node *)local_14);
  }
  TVar1 = next_token();
  if (TVar1 == TOK_LPAREN) {
    TVar1 = next_token();
    iVar2 = is_decl_specifier_start((uint)TVar1);
    if (iVar2 == 0) {
      pNVar8 = parse_binary_expr(0,0,0,0,0,0);
      if (pNVar8 == (Node *)0x0) goto LAB_2ef5_07cd;
      if (cur_token != TOK_RPAREN) goto override_jmp_2ef5_007c_case_2;
      next_token();
      goto LAB_2ef5_02c1;
    }
    pTVar9 = parse_type_name();
    if (pTVar9 == (Type *)0x0) goto LAB_2ef5_07cd;
  }
  else {
    pNVar8 = parse_unary_expr(0,0,a3);
    if (pNVar8 == (Node *)0x0) goto LAB_2ef5_07cd;
LAB_2ef5_02c1:
    uVar5 = (undefined2)((ulong)pNVar8 >> 0x10);
    pNVar3 = (Node *)pNVar8;
    if ((pNVar8->op == OP_ADDR) &&
       ((((Node *)pNVar3->left)->kind == TK_ARRAY || (((Node *)pNVar3->left)->kind == TK_KIND_11))))
    {
      pTVar9 = ((Node *)pNVar3->left)->type;
    }
    else {
      pTVar9 = pNVar3->type;
    }
  }
  uVar4 = type_sizeof(pTVar9);
  token_value = (long)uVar4;
  if (uVar4 == 0) {
    error(0x5e);
  }
  pTVar9 = basic_type(6,0);
  local_14 = make_int_const(pTVar9,token_value);
LAB_2ef5_05eb:
  do {
    if (cur_token == TOK_DEC) {
      local_14 = build_expr(0x2f,local_14,(Node *)0x0);
    }
    else if (cur_token < TOK_DOT) {
      if (cur_token == TOK_LPAREN) {
        TVar1 = next_token();
        if (TVar1 == TOK_RPAREN) {
          local_10 = (Node *)0x0;
        }
        else {
          local_10 = parse_binary_expr(0,0,0,1,0,1);
          if (local_10 == (Node *)0x0) goto LAB_2ef5_07cd;
          if (cur_token != TOK_RPAREN) break;
        }
        cur_line = src_line;
        local_14 = build_call_expr(local_14,local_10);
      }
      else if (cur_token == TOK_LBRACKET) {
        next_token();
        pNVar8 = parse_binary_expr(0,0,0,0,0,1);
        if (pNVar8 == (Node *)0x0) goto LAB_2ef5_07cd;
        if (cur_token != TOK_RBRACKET) {
          syntax_error_recover(0x71);
          goto LAB_2ef5_07cd;
        }
        local_14 = build_array_index(local_14,pNVar8);
      }
      else {
        if (cur_token != TOK_INC) goto LAB_2ef5_0824;
        local_14 = build_expr(0x2e,local_14,(Node *)0x0);
      }
    }
    else if (cur_token == TOK_DOT) {
      TVar1 = next_token();
      if (TVar1 != TOK_IDENT) {
        syntax_error_recover(0x73);
        goto LAB_2ef5_07cd;
      }
      cur_line = src_line;
      if (((Node *)local_14)->kind != TK_NONE) {
        if (((Node *)local_14)->kind == TK_STRUCT) {
          if (local_14->op == OP_CALL) {
            uVar10 = ',';
                    /* WARNING: Load size is inaccurate */
            pTVar9 = make_pointer_type_temp
                               ((Type *)CONCAT22(*(undefined2 *)((int)&((Node *)local_14)->type + 2)
                                                 ,((Node *)local_14)->type),'\0');
            local_14 = make_node(uVar10,pTVar9,local_14,(Node *)0x0);
          }
          else {
            local_14 = build_expr(0x2c,local_14,(Node *)0x0);
          }
          goto LAB_2ef5_079d;
        }
        error(0x4c);
LAB_2ef5_0810:
        local_14 = new_null_node();
      }
    }
    else {
      if (cur_token != TOK_ARROW) goto LAB_2ef5_0824;
      TVar1 = next_token();
      if (TVar1 != TOK_IDENT) {
        syntax_error_recover(0x74);
        goto LAB_2ef5_07cd;
      }
      cur_line = src_line;
      if (((Node *)local_14)->kind != TK_NONE) {
        if (((*(byte *)((char)((Node *)local_14)->kind + 0x2fb1) & 0x14) == 0) ||
           (pTVar9 = ((Node *)local_14)->type->base, ((Type *)pTVar9)->kind != TK_STRUCT)) {
          error(0x4f);
          goto LAB_2ef5_0810;
        }
LAB_2ef5_079d:
        local_14 = build_member_access(local_14,(char *)token_value);
      }
    }
LAB_2ef5_04c8:
    next_token();
  } while( true );
  syntax_error_recover(0x72);
  goto LAB_2ef5_07cd;
}


/* ---- parse_expression @ 2ef5:082c  [verified] ---- */
/* Full expression including comma: parse_binary_expr(1, 0, ...). */

/* Full expression including comma: parse_binary_expr(1, 0, ...). */

Node * __stdcall16far parse_expression(int a1,int a2,int a3)

{
  Node *pNVar1;
  
  pNVar1 = parse_binary_expr(0,a1,a2,a3,0,1);
  return pNVar1;
}


/* ---- parse_binary_expr @ 2ef5:0847  [verified] ---- */
/* Precedence climbing: precedence table 3420:49DC, operator table 3420:4A04; ?: handled inline; W181 for mixed-precedence warnings; recursion depth check -> fatal 6. */

/* Precedence climbing: precedence table 3420:49DC, operator table 3420:4A04; ?: handled inline;
   W181 for mixed-precedence warnings; recursion depth check -> fatal 6. */

Node * parse_binary_expr(int a1,int a2,int a3,int a4,int a5,int a6)

{
  char cVar1;
  word wVar2;
  int a1_00;
  int a5_00;
  Node *left;
  Node *right;
  Node *pNVar3;
  undefined1 local_12 [4];
  undefined2 uStack_e;
  
  if (local_12 + -6 < (undefined1 *)0x78fc) {
    fatal(6);
  }
  left = parse_unary_expr(a2,a3,a6);
  if (left == (Node *)0x0) {
LAB_2ef5_0a00:
    left = (Node *)0x0;
  }
  else {
    cVar1 = *(char *)(a1 + 0x4a2c);
    while ((((wVar2 = src_line, cur_token < TOK_NOT && ((a4 != 4 || (cur_token != TOK_NEWLINE)))) &&
            ((a4 != 2 || (cur_token != TOK_COMMA)))) &&
           (((a4 != 3 || (cur_token != TOK_COLON)) &&
            (a1_00 = (int)*(char *)(cur_token + 0x49dc), a1_00 != 0))))) {
      a5_00 = (int)*(char *)(cur_token + 0x4a04);
      cur_line = src_line;
      if ((((a5_00 != a5) && (6 < a1)) && (6 < a1_00)) &&
         (((a1 < 0xd && (a1_00 < 0xd)) ||
          (((a1 == 0xd && (a1_00 == 0xc)) || ((a1 == 0xc && (a1_00 == 0xd)))))))) {
        warning(0xb5);
      }
      if (a1_00 < a1) {
        return left;
      }
      if ((a1 == a1_00) && (cVar1 == '\x01')) {
        return left;
      }
      if (a5_00 == 0x30) {
        next_token();
        pNVar3 = parse_binary_expr(0,0,0,3,0,a6);
        if (pNVar3 == (Node *)0x0) goto LAB_2ef5_0a00;
        if (cur_token != TOK_COLON) {
          syntax_error_recover(0x3b);
          goto LAB_2ef5_0a00;
        }
        next_token();
        right = parse_binary_expr((int)DAT_3420_49fa,0,0,a4,0,a6);
        if (right == (Node *)0x0) goto LAB_2ef5_0a00;
        cur_line = wVar2;
        pNVar3 = build_expr(0x31,pNVar3,right);
        left = build_expr(0x30,left,pNVar3);
      }
      else {
        next_token();
        pNVar3 = parse_binary_expr(a1_00,0,0,a4,a5_00,a6);
        uStack_e = (undefined2)((ulong)pNVar3 >> 0x10);
        if (pNVar3 == (Node *)0x0) goto LAB_2ef5_0a00;
        cur_line = wVar2;
        if (a5_00 == 0x38) {
          if (a4 == 1) {
            left = make_node('9',(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),left,pNVar3);
          }
          else {
                    /* WARNING: Load size is inaccurate */
            left = make_node('8',(Type *)CONCAT22(*(undefined2 *)((int)&((Node *)pNVar3)->type + 2),
                                                  ((Node *)pNVar3)->type),left,pNVar3);
          }
        }
        else {
          left = build_expr(a5_00,left,pNVar3);
        }
      }
    }
  }
  return left;
}


/* ---- parse_type_name @ 2ef5:0a8f  [verified] ---- */
/* Type name for casts and sizeof: specifiers + abstract declarator. */

/* Type name for casts and sizeof: specifiers + abstract declarator. */

Type * __cdecl16far parse_type_name(void)

{
  Type *pTVar1;
  Declarator *d;
  
  pTVar1 = parse_decl_specifiers();
  if (decl_storage_class != 0) {
    error(0x8c);
  }
  if ((pTVar1 != (Type *)0x0) && (d = parse_abstract_declarator(), d != (Declarator *)0x0)) {
    if (cur_token == TOK_RPAREN) {
      next_token();
      pTVar1 = build_declarator_type(d,pTVar1);
      return pTVar1;
    }
    syntax_error_recover();
  }
  return (Type *)0x0;
}


/* ---- parse_constant_expr @ 2ef5:0afb  [inferred] ---- */
/* Name inferred from: E121 Constant expression required */

/* Name inferred from: E121 Constant expression required */

int __stdcall16far parse_constant_expr(int a1)

{
  undefined2 uVar1;
  Node *pNVar2;
  Node *pNVar3;
  Node *local_6;
  
  if (a1 - 1U < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((a1 - 1U) * 2 + 0xb16)) {
    case 0x2fa70:
      local_6 = parse_binary_expr(0,0,0,0,0,1);
      if (cur_token != TOK_RBRACKET) {
        syntax_error_recover();
        return 0;
      }
      next_token();
      break;
    case 0x2faa1:
      local_6 = parse_binary_expr(0,0,0,2,0,1);
      if ((cur_token != TOK_COMMA) && (cur_token != TOK_SEMI)) {
        syntax_error_recover();
        return 0;
      }
      break;
    case 0x2fadc:
      local_6 = parse_binary_expr(0,0,0,2,0,1);
      if ((cur_token != TOK_COMMA) && (cur_token != TOK_RBRACE)) {
        syntax_error_recover();
        return 0;
      }
      break;
    case 0x2fb16:
      line_mode = 1;
      next_token();
      local_6 = parse_binary_expr(0,0,0,4,0,1);
      line_mode = 0;
      if (cur_token != TOK_NEWLINE) {
        error(0x3b);
        token_value._0_2_ = 0;
        token_value._2_2_ = 0;
        return 0;
      }
      break;
    case 0x2fb61:
      local_6 = parse_binary_expr(0,0,0,3,0,1);
      if (cur_token != TOK_COLON) {
        error(0x78);
        token_value._0_2_ = 0;
        token_value._2_2_ = 0;
        return 1;
      }
    }
  }
  pNVar3 = fold_tree(local_6);
  pNVar2 = (Node *)pNVar3;
  uVar1 = (undefined2)((ulong)pNVar3 >> 0x10);
  if (pNVar2->kind != TK_NONE) {
    if (pNVar3->op == OP_ICONST) {
      token_value._0_2_ = *(undefined2 *)&pNVar2->left;
      token_value._2_2_ = *(undefined2 *)((int)&pNVar2->left + 2);
      return 1;
    }
    error(0x79);
  }
  token_value._2_2_ = 0;
  token_value._0_2_ = 0;
  return 1;
}

