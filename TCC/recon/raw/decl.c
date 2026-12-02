/* decl.c - module in code segment 27cf of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- parse_translation_unit @ 27cf:000b  [verified] ---- */
/* Top-level loop: next_token until TOK_EOF; asm -> asm_statement; '}' -> E145; else decl specifiers + parse_declaration. */

/* Top-level loop: next_token until TOK_EOF; asm -> asm_statement; '}' -> E145; else decl specifiers
   + parse_declaration. */

void __cdecl16far parse_translation_unit(void)

{
  Token TVar1;
  int iVar2;
  Type *t;
  
LAB_27cf_0011:
  poll_ctrl_break();
  TVar1 = next_token();
  if (TVar1 == TOK_EOF) {
    return;
  }
  cur_line = src_line;
  if (cur_token != TOK_ASM) {
    if (cur_token == TOK_RBRACE) {
      error(0x91);
      goto LAB_27cf_00c8;
    }
    iVar2 = is_decl_specifier_start((uint)cur_token);
    if (iVar2 != 0) goto code_r0x00027d4b;
    decl_storage_class = 1;
    t = (Type *)0x0;
    goto LAB_27cf_00a4;
  }
  asm_statement();
  goto LAB_27cf_00c8;
code_r0x00027d4b:
  t = parse_decl_specifiers();
  if (t == (Type *)0x0) goto LAB_27cf_0011;
  if (decl_storage_class != 0) {
    if ((decl_storage_class != 5) && (decl_storage_class != 10)) goto LAB_27cf_00a4;
    error(0x8c);
  }
  decl_storage_class = 1;
LAB_27cf_00a4:
  if (cur_token != TOK_SEMI) {
    decl_params._2_2_ = 0;
    decl_params._0_2_ = (char *)0x0;
    parse_declaration(decl_storage_class,t,1);
  }
LAB_27cf_00c8:
  arena_release_all();
  goto LAB_27cf_0011;
}


/* ---- is_decl_specifier_start @ 27cf:00d4  [verified] ---- */
/* True if the token begins a declaration: token-flag table 3420:3022 & 0x30, or TOK_IDENT naming a typedef (lookup_typedef_name). */

/* True if the token begins a declaration: token-flag table 3420:3022 & 0x30, or TOK_IDENT naming a
   typedef (lookup_typedef_name). */

int __stdcall16far is_decl_specifier_start(int a1)

{
  int iVar1;
  Type *pTVar2;
  
  if ((((char *)s__JanFebMarAprMayJunJulAugSepOctN_3420_2ffd + 0x25)[a1] & 0x30U) == 0) {
    if (a1 == 0x2f) {
      pTVar2 = lookup_typedef_name((char *)CONCAT22(token_value._2_2_,(char *)token_value));
      if (pTVar2 != (Type *)0x0) goto LAB_27cf_00f5;
    }
    iVar1 = 0;
  }
  else {
LAB_27cf_00f5:
    iVar1 = 1;
  }
  return iVar1;
}


/* ---- parse_decl_specifiers @ 27cf:0100  [inferred] ---- */
/* Name inferred from: E156 Too many types in declaration */

/* Name inferred from: E156 Too many types in declaration */

Type * __cdecl16far parse_decl_specifiers(void)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  int kind;
  uint flag;
  Tag *tag;
  Type *pTVar6;
  Type *local_14;
  int local_12;
  Tag *pTStack_10;
  undefined2 uStack_e;
  
  tag = (Tag *)CONCAT22(uStack_e,pTStack_10);
  local_14 = (Type *)0x0;
  local_12 = 0;
  bVar5 = false;
  bVar4 = false;
  bVar3 = false;
  bVar2 = false;
  kind = 0;
  flag = 0;
  decl_storage_class = 0;
  do {
    bVar1 = false;
    if (0x2e < cur_token - 0x2f) goto override_jmp_27cf_0147_case_1;
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((cur_token - 0x2f) * 2 + 0x14c)) {
    case 0x27e9a:
      if (decl_storage_class != 0) {
        error(0x9a);
      }
      decl_storage_class = 3;
      break;
    case 0x27eb5:
      if (decl_storage_class != 0) {
        error(0x9a);
      }
      decl_storage_class = 2;
      break;
    case 0x27ed0:
      if (decl_storage_class != 0) {
        error(0x9a);
      }
      decl_storage_class = 8;
      break;
    case 0x27eeb:
      if (decl_storage_class != 0) {
        error(0x9a);
      }
      decl_storage_class = 5;
      break;
    case 0x27f06:
      if (decl_storage_class != 0) {
        error(0x9a);
      }
      decl_storage_class = 10;
      break;
    case 0x27f21:
      if ((flag & 0x40) != 0) {
        error(0x9b);
      }
      flag = flag | 0x40;
      break;
    case 0x27f39:
      if ((flag & 0x80) != 0) {
        error(0x9b);
      }
      flag = flag | 0x80;
      break;
    case 0x27f51:
      if (kind != 0) {
        error(0x9c);
      }
      kind = 0xf;
      break;
    case 0x27f66:
      if (kind != 0) {
        error(0x9c);
      }
      kind = 1;
      break;
    case 0x27f7b:
      bVar3 = true;
      break;
    case 0x27f83:
      bVar2 = true;
      break;
    case 0x27f8b:
      bVar5 = true;
      break;
    case 0x27f93:
      bVar4 = true;
      break;
    case 0x27f9b:
      if (kind != 0) {
        error(0x9c);
      }
      kind = 5;
      break;
    case 0x27fb0:
      if (kind != 0) {
        error(0x9c);
      }
      kind = 0xd;
      break;
    case 0x27fc5:
      if (kind != 0) {
        error(0x9c);
      }
      kind = 0xc;
      break;
    case 0x27fda:
      if (kind != 0) {
        error(0x9c);
      }
      tag = parse_enum_specifier();
      if (tag == (Tag *)0x0) goto LAB_27cf_034d;
      kind = 0x13;
      goto LAB_27cf_0357;
    case 0x27ffb:
      if (kind != 0) {
        error(0x9c);
      }
      tag = parse_struct_union_specifier(1);
      goto joined_r0x0002803b;
    case 0x2801d:
      if (kind != 0) {
        error(0x9c);
      }
      tag = parse_struct_union_specifier(2);
joined_r0x0002803b:
      if (tag == (Tag *)0x0) {
LAB_27cf_034d:
        local_12 = 0;
        local_14 = (Type *)0x0;
        goto LAB_27cf_04d7;
      }
      kind = 0x12;
LAB_27cf_0357:
      unget_token();
      break;
    case 0x2804e:
      if (kind == 0) {
        pTVar6 = lookup_typedef_name((char *)CONCAT22(token_value._2_2_,(char *)token_value));
        local_14 = (Type *)pTVar6;
        local_12 = (int)((ulong)pTVar6 >> 0x10);
        if (pTVar6 != (Type *)0x0) {
          kind = -1;
          break;
        }
      }
    case 0x2806c:
override_jmp_27cf_0147_case_1:
      unget_token();
      bVar1 = true;
    }
    next_token();
    cur_line = src_line;
    if (bVar1) {
      if (((bVar2) && (bVar3)) || ((bVar4 && (bVar5)))) {
        error(0x9c);
      }
      if (kind + 1U < 0x15) {
                    /* WARNING: Switch is manually overridden */
        switch((undefined4)*(undefined2 *)((kind + 1U) * 2 + 0x3d1)) {
        case 0x280eb:
          if ((bVar5) || ((!bVar4 && (opt_unsigned_char != 0)))) {
            kind = 2;
          }
          break;
        case 0x2810c:
          if (bVar2) {
            kind = 0xd;
          }
          break;
        case 0x2811b:
          if (bVar2) {
            kind = 0xe;
          }
          break;
        case 0x2812a:
          pTVar6 = make_tagged_type(kind,tag,flag);
          local_14 = (Type *)pTVar6;
          local_12 = (int)((ulong)pTVar6 >> 0x10);
          break;
        case 0x28140:
          if (flag != 0) {
            pTVar6 = intern_type_from((Type *)CONCAT22(local_12,local_14),
                                      local_14->flags | (byte)flag);
            local_14 = (Type *)pTVar6;
            local_12 = (int)((ulong)pTVar6 >> 0x10);
          }
          break;
        case 0x28166:
          if ((!bVar2) || (!bVar5)) {
            if (bVar2) {
              kind = 8;
            }
            else if ((!bVar3) || (!bVar5)) {
              if (bVar3) {
                kind = 3;
              }
              else if (bVar5) {
                kind = 6;
              }
              else {
                kind = 5;
              }
            }
            else {
              kind = 4;
            }
          }
          else {
            kind = 9;
          }
        }
      }
      if (local_14 == (Type *)0x0 && local_12 == 0) {
        pTVar6 = basic_type(kind,flag);
        local_14 = (Type *)pTVar6;
        local_12 = (int)((ulong)pTVar6 >> 0x10);
      }
LAB_27cf_04d7:
      return (Type *)CONCAT22(local_12,local_14);
    }
  } while( true );
}


/* ---- lookup_typedef_name @ 27cf:04dd  [inferred] ---- */
/* Looks up the current identifier as a typedef name (called only by is_decl_specifier_start / decl_27cf_00d4). */

/* Looks up the current identifier as a typedef name (called only by is_decl_specifier_start /
   decl_27cf_00d4). */

Type * lookup_typedef_name(char *name)

{
  undefined2 uVar1;
  Symbol *pSVar2;
  Type *pTVar3;
  undefined2 uVar4;
  Symbol *pSVar5;
  
  pSVar5 = lookup_symbol(name);
  pSVar2 = (Symbol *)pSVar5;
  uVar1 = (undefined2)((ulong)pSVar5 >> 0x10);
  if (pSVar5 != (Symbol *)0x0) {
    if (pSVar2->sclass == 8) {
      uVar4 = *(undefined2 *)((int)&pSVar2->type + 2);
                    /* WARNING: Load size is inaccurate */
      pTVar3 = pSVar2->type;
      goto LAB_27cf_0510;
    }
  }
  uVar4 = 0;
  pTVar3 = (Type *)0x0;
LAB_27cf_0510:
  return (Type *)CONCAT22(uVar4,pTVar3);
}


/* ---- parse_struct_union_specifier @ 27cf:0516  [verified] ---- */
/* struct/union [tag] { members } ; E142 Structure or union syntax error. */

/* struct/union [tag] { members } ; E142 Structure or union syntax error. */

Tag * parse_struct_union_specifier(int a1)

{
  word wVar1;
  Token TVar2;
  int iVar3;
  Type *t;
  Tag *pTVar4;
  Tag *local_e;
  undefined2 uStack_c;
  char *local_6;
  int local_4;
  
  wVar1 = decl_storage_class;
  TVar2 = next_token();
  if (TVar2 == TOK_IDENT) {
    local_4 = (int)((ulong)token_value >> 0x10);
    local_6 = (char *)token_value;
    next_token();
  }
  else {
    local_4 = 0;
    local_6 = (char *)0x0;
  }
  if (cur_token == TOK_LBRACE) {
    pTVar4 = declare_tag((char *)CONCAT22(local_4,local_6),a1);
    local_e = (Tag *)pTVar4;
    uStack_c = (undefined2)((ulong)pTVar4 >> 0x10);
    do {
      TVar2 = next_token();
      if ((TVar2 == TOK_RBRACE) || (cur_token == TOK_EOF)) break;
      t = parse_decl_specifiers();
      if (decl_storage_class != 0) {
        error(0x8c);
      }
      if (cur_token == TOK_COLON) {
        next_token();
        iVar3 = parse_constant_expr(2);
        if (iVar3 != 0) {
          layout_bitfield(pTVar4,(int)token_value);
        }
      }
      else if (t != (Type *)0x0) {
        parse_struct_union_body(t,pTVar4);
      }
    } while (cur_token != TOK_RBRACE);
    next_token();
    end_struct_declaration(pTVar4);
  }
  else if (local_6 == (char *)0x0 && local_4 == 0) {
    syntax_error_recover();
    local_e = (Tag *)0x0;
    uStack_c = 0;
  }
  else {
    pTVar4 = lookup_tag((char *)CONCAT22(local_4,local_6));
    local_e = (Tag *)pTVar4;
    uStack_c = (undefined2)((ulong)pTVar4 >> 0x10);
    if (pTVar4 == (Tag *)0x0) {
      pTVar4 = declare_tag((char *)CONCAT22(local_4,local_6),a1);
      local_e = (Tag *)pTVar4;
      uStack_c = (undefined2)((ulong)pTVar4 >> 0x10);
    }
    else if ((char)local_e->kind != a1) {
      error(0x46,local_6,local_4);
    }
  }
  decl_storage_class = wVar1;
  return (Tag *)CONCAT22(uStack_c,local_e);
}


/* ---- parse_struct_union_body @ 27cf:0668  [inferred] ---- */
/* Name inferred from: E142 Structure or union syntax error */

/* Name inferred from: E142 Structure or union syntax error */

int parse_struct_union_body(Type *t,Tag *tag)

{
  int iVar1;
  int iVar2;
  Declarator *d;
  Type *type;
  Member *pMVar3;
  
  while( true ) {
    d = parse_declarator(0);
    if (d == (Declarator *)0x0) {
      return 0;
    }
    type = build_declarator_type(d,t);
    if (cur_token == TOK_COLON) {
      next_token();
      iVar1 = parse_constant_expr(2);
      iVar2 = (int)token_value;
      if (iVar1 == 0) {
        return 0;
      }
      if ((int)token_value == 0) {
        error(0x8e);
      }
    }
    else {
      iVar2 = 0;
    }
    pMVar3 = declare_struct_member
                       ((char *)CONCAT22(decl_name._2_2_,(char *)decl_name),tag,type,iVar2);
    if (cur_token != TOK_COMMA) break;
    next_token();
  }
  if (cur_token == TOK_SEMI) {
    return (int)(Member *)pMVar3;
  }
  iVar2 = syntax_error_recover();
  return iVar2;
}


/* ---- parse_enum_specifier @ 27cf:070b  [verified] ---- */
/* enum [tag] { name [= const], ... } ; E144 Enum syntax error. */

/* enum [tag] { name [= const], ... } ; E144 Enum syntax error. */

Tag * __cdecl16near parse_enum_specifier(void)

{
  long name;
  Token TVar1;
  int iVar2;
  Type *pTVar3;
  Symbol *pSVar4;
  Member *pMVar5;
  Tag *pTVar6;
  int iVar7;
  char *pcVar8;
  char *local_6;
  int local_4;
  
  TVar1 = next_token();
  if (TVar1 == TOK_IDENT) {
    local_4 = (int)((ulong)token_value >> 0x10);
    local_6 = (char *)token_value;
    next_token();
  }
  else {
    local_4 = 0;
    local_6 = (char *)0x0;
  }
  if (cur_token == TOK_LBRACE) {
    pTVar6 = declare_tag((char *)CONCAT22(local_4,local_6),3);
    iVar2 = 0;
    do {
      TVar1 = next_token();
      name = token_value;
      if ((TVar1 == TOK_RBRACE) || (cur_token != TOK_IDENT)) break;
      next_token();
      if (cur_token == TOK_ASSIGN) {
        next_token();
        parse_constant_expr(4);
        iVar2 = (int)token_value;
      }
      if ((Scope *)cur_scope == (Scope *)0x0 && cur_scope._2_2_ == 0) {
        iVar7 = 9;
        pcVar8 = (char *)name;
        pTVar3 = make_tagged_type(0x13,pTVar6,0);
        pSVar4 = check_redeclaration(pcVar8,iVar7,pTVar3,0);
      }
      else {
        iVar7 = 9;
        pcVar8 = (char *)name;
        pTVar3 = make_tagged_type(0x13,pTVar6,0);
        pSVar4 = new_symbol(pcVar8,iVar7,pTVar3,0);
      }
      if (opt_debug_info != 0) {
        pMVar5 = declare_struct_member
                           ((char *)name,pTVar6,(Type *)CONCAT22(type_int._2_2_,(Type *)type_int),0)
        ;
        ((Member *)pMVar5)->offset = iVar2;
      }
      ((Symbol *)pSVar4)->offset = iVar2;
      iVar2 = iVar2 + 1;
    } while (cur_token == TOK_COMMA);
    if (cur_token == TOK_RBRACE) {
      next_token();
      return pTVar6;
    }
  }
  else if (local_6 != (char *)0x0 || local_4 != 0) {
    pTVar6 = lookup_tag((char *)CONCAT22(local_4,local_6));
    if (pTVar6 == (Tag *)0x0) {
      pTVar6 = declare_tag((char *)CONCAT22(local_4,local_6),3);
      return pTVar6;
    }
    return pTVar6;
  }
  syntax_error_recover();
  return (Tag *)0x0;
}


/* ---- syntax_error_recover @ 27cf:0898  [verified] ---- */
/* error(msgno,...) then skips tokens to ';' / '}' / EOF, balancing nested braces and skipping string bodies; ungets the closing '}'. */

/* error(msgno,...) then skips tokens to ';' / '}' / EOF, balancing nested braces and skipping
   string bodies; ungets the closing '}'. */

void __cdecl16far syntax_error_recover(int param_1,undefined2 param_2,undefined2 param_3)

{
  Token TVar1;
  int iVar2;
  
  TVar1 = cur_token;
  cur_line = src_line;
  error(param_1,param_2,param_3);
  if (line_mode == 0) {
    if (TVar1 != TOK_RBRACE) {
      while (((TVar1 != TOK_EOF && (TVar1 != TOK_SEMI)) && (TVar1 != TOK_RBRACE))) {
        if (TVar1 == TOK_LBRACE) {
          iVar2 = 1;
          do {
            while( true ) {
              TVar1 = next_token();
              cur_line = src_line;
              if (TVar1 == TOK_EOF) {
                return;
              }
              if (TVar1 == TOK_RBRACE) break;
              if (TVar1 == TOK_LBRACE) {
                iVar2 = iVar2 + 1;
              }
              else if (TVar1 == TOK_STRING) {
                read_string_literal(0);
              }
            }
            iVar2 = iVar2 + -1;
          } while (0 < iVar2);
        }
        else if (TVar1 == TOK_STRING) {
          read_string_literal(0);
        }
        TVar1 = next_token();
        cur_line = src_line;
      }
      if (TVar1 != TOK_RBRACE) {
        return;
      }
    }
    unget_token();
  }
  else {
    while ((TVar1 != TOK_EOF && (TVar1 != TOK_NEWLINE))) {
      TVar1 = next_token();
    }
  }
  return;
}


/* ---- parse_local_declaration @ 27cf:095d  [verified] ---- */
/* Declaration inside a block (default storage class auto). */

/* Declaration inside a block (default storage class auto). */

void __cdecl16far parse_local_declaration(void)

{
  Type *t;
  
  t = parse_decl_specifiers();
  if (t != (Type *)0x0) {
    if (decl_storage_class == 0) {
      decl_storage_class = 5;
    }
    else if (decl_storage_class == 3) {
      decl_storage_class = 4;
    }
    if (cur_token != TOK_SEMI) {
      parse_declaration(decl_storage_class,t,0);
    }
  }
  return;
}


/* ---- parse_declaration @ 27cf:09a8  [inferred] ---- */
/* Name inferred from: E66 needs type or storage class, E145 Declaration syntax error, E140, E155 */

/* WARNING: Type propagation algorithm not settling */
/* Name inferred from: E66 needs type or storage class, E145 Declaration syntax error, E140, E155 */

int parse_declaration(int a1,Type *t,int a2)

{
  undefined2 uVar1;
  bool bVar2;
  int iVar3;
  Type *pTVar4;
  int iVar5;
  uint uVar6;
  char *pcVar7;
  Declarator *d;
  Type *pTVar8;
  Symbol *sym;
  word local_12;
  Symbol *pSStack_8;
  undefined2 local_6;
  uint local_4;
  
  if (a1 == 10) {
    local_4 = 0x40;
    a1 = 5;
  }
  else {
    local_4 = 0;
  }
  do {
    d = parse_declarator(a2);
    if (d == (Declarator *)0x0) {
      return 0;
    }
    if ((((cur_token == TOK_SEMI) || (cur_token == TOK_COMMA)) || (cur_token == TOK_ASSIGN)) &&
       (((Type *)t == (Type *)0x0 && t._2_2_ == 0 && (iVar3 = is_empty_declarator(d), iVar3 != 0))))
    {
      error(0x42);
    }
    if ((Type *)t == (Type *)0x0 && t._2_2_ == 0) {
      t = type_int;
    }
    pTVar8 = build_declarator_type(d,t);
    pTVar4 = (Type *)pTVar8;
    uVar1 = (undefined2)((ulong)pTVar8 >> 0x10);
    uVar6 = local_4;
    iVar3 = a1;
    if (a1 == 8) {
      if (decl_modifier5 != 0) {
        error(0x9b);
      }
      if (((Scope *)cur_scope != (Scope *)0x0 || cur_scope._2_2_ != 0) && (a2 != 0)) {
        error(0x91);
        cur_scope._2_2_ = 0;
        cur_scope._0_2_ = (Scope *)0x0;
      }
    }
    else {
      if (pTVar4->kind == TK_KIND_11) {
        if ((((Scope *)cur_scope == (Scope *)0x0 && cur_scope._2_2_ == 0) && (a2 != 0)) &&
           (cur_token == TOK_LBRACE)) {
          parse_external_declaration();
        }
        if ((pTVar4->flags & 8) != 0) {
          uVar6 = local_4 | 0x100;
        }
        if ((pTVar4->flags & 7) == 1) {
          uVar6 = uVar6 | 0x80;
        }
        if (((Scope *)cur_scope != (Scope *)0x0 || cur_scope._2_2_ != 0) && (a2 != 0)) {
          iVar3 = parse_function_definition(a1,pTVar8,uVar6);
          return iVar3;
        }
        if (a1 == 4) {
          error(0x8c);
        }
        if (a1 != 3) {
          iVar3 = 2;
        }
        goto LAB_27cf_0bc2;
      }
      if (4 < a1 - 1U) goto LAB_27cf_0bc2;
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((a1 - 1U) * 2 + 0xb26)) {
      case 0x28820:
        if ((decl_modifier5 != 0) || (ds_not_dgroup != 0)) {
          uVar6 = local_4 | 0x100;
        }
        if ((decl_call_conv == 1) || ((decl_call_conv == 0 && (opt_pascal != 0)))) {
          uVar6 = uVar6 | 0x80;
        }
        if (cur_token != TOK_ASSIGN) goto LAB_27cf_0bc2;
        if (a2 == 0) goto LAB_27cf_0d44;
        iVar3 = 1;
        goto LAB_27cf_0ba2;
      case 0x28860:
        if ((decl_call_conv == 1) || ((decl_call_conv == 0 && (opt_pascal != 0)))) {
          uVar6 = local_4 | 0x80;
        }
      }
      if (decl_modifier5 != 0) {
        error(0x9b);
      }
      if (cur_token == TOK_ASSIGN) {
LAB_27cf_0ba2:
        uVar6 = uVar6 | 0x10;
      }
      else {
        iVar5 = type_sizeof(pTVar8);
        if (iVar5 == 0) {
          error(0x5e);
        }
      }
    }
LAB_27cf_0bc2:
    if ((Scope *)cur_scope == (Scope *)0x0 && cur_scope._2_2_ == 0) {
      sym = check_redeclaration((char *)CONCAT22(decl_name._2_2_,(char *)decl_name),iVar3,pTVar8,
                                uVar6);
    }
    else {
      sym = new_symbol((char *)CONCAT22(decl_name._2_2_,(char *)decl_name),iVar3,pTVar8,uVar6);
    }
    pcVar7 = (char *)s_label_word_3420_1148 + 0xb;
    pSStack_8 = (Symbol *)sym;
    local_6 = (undefined2)((ulong)sym >> 0x10);
    if (cur_token == TOK_ASSIGN) {
      if (((iVar3 == 1) || (iVar3 == 3)) || (iVar3 == 4)) {
        if ((((((Type *)pSStack_8->type)->flags & 0x40) == 0) || (opt_merge_strings == 0)) ||
           ((((Type *)pSStack_8->type)->kind != TK_ARRAY ||
            (pTVar8 = pSStack_8->type->base, '\x02' < (char)((Type *)pTVar8)->kind)))) {
          (*(void *)backend.begin_data_segment)((char *)s_label_word_3420_1148 + 0xb);
                    /* WARNING: Load size is inaccurate */
          pcVar7 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a;
          iVar3 = type_alignment((Type *)CONCAT22(*(undefined2 *)((int)&pSStack_8->type + 2),
                                                  pSStack_8->type));
          (*(void *)backend.align)
                    ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,iVar3);
          bVar2 = false;
        }
        else {
          (*(void *)backend.select_segment3)((char *)s_label_word_3420_1148 + 0xb);
          bVar2 = true;
          local_12 = string_pool_size;
        }
        (*(void *)backend.emit_label)(pcVar7,pSStack_8,local_6);
                    /* WARNING: Load size is inaccurate */
        pTVar8 = parse_static_initializer
                           ((Type *)CONCAT22(*(undefined2 *)((int)&pSStack_8->type + 2),
                                             pSStack_8->type));
        if (bVar2) {
          iVar3 = merge_string_literal(local_12);
          pSStack_8->offset = iVar3;
        }
        if (pTVar8 != (Type *)0x0) {
          *(undefined2 *)((int)&pSStack_8->type + 2) = (int)((ulong)pTVar8 >> 0x10);
          *(Type **)&pSStack_8->type = (Type *)pTVar8;
        }
        pSStack_8->flags = pSStack_8->flags | 0x22;
      }
      else if ((iVar3 == 5) || (iVar3 == 10)) {
        parse_local_initializer(sym);
      }
    }
    else if (iVar3 == 4) {
      (*(void *)backend.begin_bss_segment)((char *)s_label_word_3420_1148 + 0xb);
                    /* WARNING: Load size is inaccurate */
      iVar3 = type_alignment((Type *)CONCAT22(*(undefined2 *)((int)&pSStack_8->type + 2),
                                              pSStack_8->type));
      (*(void *)backend.align)((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,iVar3);
      (*(void *)backend.emit_label)
                ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,pSStack_8,local_6);
                    /* WARNING: Load size is inaccurate */
      iVar3 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&pSStack_8->type + 2),
                                           pSStack_8->type));
      (*(void *)backend.define_symbol)
                ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,iVar3);
    }
    if (cur_token != TOK_COMMA) {
      if (cur_token == TOK_SEMI) {
        return 1;
      }
LAB_27cf_0d44:
      syntax_error_recover(0x91);
      return 0;
    }
    next_token();
  } while( true );
}


/* ---- parse_function_definition @ 27cf:0d5d  [inferred] ---- */
/* Name inferred from: W175 Function should return a value, W174 both return forms used */

/* Name inferred from: W175 Function should return a value, W174 both return forms used */

int parse_function_definition(int a1,Type *t,int a2)

{
  void *pvVar1;
  char *pcVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  Symbol *a1_00;
  Type *pTVar6;
  StmtScope *pSVar7;
  undefined2 uStack_10;
  char *local_e;
  int iStack_c;
  StmtScope *local_6;
  int local_4;
  
  pSVar7 = (StmtScope *)CONCAT22(local_4,local_6);
  if (a1 == 2) {
    a1 = 1;
  }
  a1_00 = check_redeclaration((char *)CONCAT22(decl_name._2_2_,(char *)decl_name),a1,t,a2 | 0x10);
  uStack_10 = (undefined2)((ulong)a1_00 >> 0x10);
  func_return_type = ((Symbol *)a1_00)->type->base;
  cur_scope._2_2_ = 0x3420;
  cur_scope._0_2_ = (Scope *)&func_scope;
  DAT_3420_748b = 1;
  cur_func_name._2_2_ = (undefined2)((ulong)a1_00->name >> 0x10);
  cur_func_name._0_2_ = (char *)a1_00->name;
  cur_func = a1_00;
  begin_function_body(decl_file,decl_line);
  if ((*(int *)&((Type *)t)->tag == 0 && *(int *)((int)&((Type *)t)->tag + 2) == 0) &&
     ((char *)decl_params != (char *)0x0 || decl_params._2_2_ != 0)) {
LAB_27cf_0e81:
    if ((cur_token != TOK_EOF) && (cur_token != TOK_LBRACE)) {
      iVar3 = is_decl_specifier_start((uint)cur_token);
      if (iVar3 != 0) goto code_r0x00028af4;
      syntax_error_recover(0x91);
      if (cur_token != TOK_RBRACE) goto LAB_27cf_0e7c;
      unget_token();
    }
    iVar3 = decl_params._2_2_;
    pcVar2 = (char *)decl_params;
    local_e = (char *)decl_params;
    iStack_c = decl_params._2_2_;
    finalize_param_symbols((long)CONCAT22(decl_params._2_2_,(char *)decl_params));
    pTVar6 = ((Symbol *)a1_00)->type;
    pvVar1 = ((Type *)pTVar6)->tag;
    iVar5 = (int)((ulong)pvVar1 >> 0x10);
    pvVar4 = (void *)pvVar1;
    if (pvVar4 != (void *)0x0 || iVar5 != 0) {
      match_old_style_params
                (a1_00,CONCAT22(*(undefined2 *)((int)pvVar4 + 6),*(undefined2 *)((int)pvVar4 + 4)),
                 (void *)CONCAT22(*(undefined2 *)(pcVar2 + 6),*(void **)(pcVar2 + 4)));
    }
  }
  else {
    local_e = (char *)((Type *)t)->tag;
    iStack_c = (int)((ulong)((Type *)t)->tag >> 0x10);
  }
  if (local_e == (char *)0x0 && iStack_c == 0) {
    param_bytes = 0;
  }
  else {
    check_param_names((long)CONCAT22(iStack_c,local_e));
    param_bytes = *(word *)(local_e + 0x12);
  }
  pTVar6 = ((Symbol *)cur_func)->type->base;
  iVar3 = struct_needs_hidden_return((long)pTVar6);
  if (iVar3 != 0) {
    (*(void *)backend.begin_bss_segment)(0x12d6);
    if (separate_bss == 0) {
      func_static_base = data_size;
    }
    else {
      func_static_base = bss_size;
    }
    iVar3 = type_sizeof(pTVar6);
    (*(void *)backend.define_symbol)
              ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,iVar3);
  }
  if (opt_debug_info != 0) {
    pSVar7 = stmt_scope_begin((Scope *)CONCAT22(cur_scope._2_2_,(Scope *)cur_scope));
  }
  iVar3 = parse_compound_statement(1);
  stmt_label((Label *)CONCAT22(return_label._2_2_,(Label *)return_label));
  check_undefined_labels();
  func_type_flags = ((Type *)t)->flags;
  if (iVar3 != 0) {
    if (((Type *)func_return_type)->kind == TK_KIND_F) {
      if (return_kinds == 2) {
        warning(0xae);
      }
    }
    else {
      warning(0xaf);
    }
  }
  local_4 = (int)((ulong)pSVar7 >> 0x10);
  local_6 = (StmtScope *)pSVar7;
  gen_function_body(local_4,(int)local_6,token_file,token_line);
  DAT_3420_748b = 1;
  cur_func_name._2_2_ = 0;
  cur_func_name._0_2_ = (char *)0x0;
  return 1;
code_r0x00028af4:
  pTVar6 = parse_decl_specifiers();
  if (pTVar6 == (Type *)0x0) goto LAB_27cf_0e81;
  if (decl_storage_class != 0) {
    if ((decl_storage_class == 10) || (decl_storage_class == 8)) goto LAB_27cf_0e3b;
    error(0x8c);
  }
  decl_storage_class = 6;
LAB_27cf_0e3b:
  if ((cur_token != TOK_SEMI) &&
     (iVar3 = parse_old_style_param_decls(decl_storage_class,pTVar6), iVar3 == 0)) {
    cur_scope._0_2_ = (Scope *)0x0;
    cur_scope._2_2_ = 0;
    return 0;
  }
LAB_27cf_0e7c:
  next_token();
  goto LAB_27cf_0e81;
}


/* ---- match_old_style_params @ 27cf:0ff0  [inferred] ---- */
/* Name inferred from: E85 Type mismatch in parameter, E42 Mismatched number of parameters in definition */

/* Name inferred from: E85 Type mismatch in parameter, E42 Mismatched number of parameters in
   definition */

void match_old_style_params(Symbol *a1,long a2,void *a3)

{
  Type *pTVar1;
  int iVar2;
  Type *pTVar3;
  undefined2 uVar4;
  Type *a;
  
  do {
    if (((void *)a3 == (void *)0x0 && a3._2_2_ == 0) || ((int)a2 == 0 && a2._2_2_ == 0)) {
      pTVar1 = ((Symbol *)a1)->type;
      if ((((((Type *)pTVar1)->flags & 0x80) == 0) && ((void *)a3 != (void *)0x0 || a3._2_2_ != 0))
         || ((int)a2 != 0 || a2._2_2_ != 0)) {
        error(0x2a);
      }
      return;
    }
    pTVar1 = (Type *)*(undefined4 *)((int)(void *)a3 + 0xc);
    uVar4 = (undefined2)((ulong)pTVar1 >> 0x10);
    pTVar3 = (Type *)pTVar1;
    iVar2 = *(int *)((char)pTVar3->kind * 2 + 0x268);
    if (iVar2 == 0) {
LAB_27cf_1058:
      iVar2 = types_compatible(pTVar1,(Type *)CONCAT22(*(undefined2 *)((int)a2 + 0xe),
                                                       (Type *)*(undefined2 *)((int)a2 + 0xc)),0);
      if (iVar2 == 0) {
LAB_27cf_1075:
        error(0x55,*(undefined2 *)a3);
      }
    }
    else {
      a = basic_type(iVar2,(uint)pTVar3->flags);
      iVar2 = types_compatible(a,(Type *)CONCAT22(*(undefined2 *)((int)a2 + 0xe),
                                                  (Type *)*(undefined2 *)((int)a2 + 0xc)),0);
      if (iVar2 == 0) {
        if (*(char *)((char)pTVar3->kind + 0x292) == '\0') goto LAB_27cf_1058;
        goto LAB_27cf_1075;
      }
    }
    a3 = (void *)*(undefined4 *)((int)(void *)a3 + 4);
    a2 = *(long *)((int)a2 + 4);
  } while( true );
}


/* ---- parse_old_style_param_decls @ 27cf:10e8  [verified] ---- */
/* K&R parameter declarations between ) and {. */

/* K&R parameter declarations between ) and {. */

int parse_old_style_param_decls(int a1,Type *t)

{
  Declarator *d;
  Type *local_a;
  
  while( true ) {
    d = parse_declarator(0);
    if (d == (Declarator *)0x0) {
      return 0;
    }
    local_a = build_declarator_type(d,t);
    if (((Type *)local_a)->kind == TK_KIND_11) {
      local_a = make_pointer_type(local_a,0);
    }
    if (a1 == 8) {
      check_redeclaration((char *)CONCAT22(decl_name._2_2_,(char *)decl_name),8,local_a,0);
    }
    else {
      declare_parameter((long)CONCAT22(decl_params._2_2_,(char *)decl_params),decl_name._2_2_,
                        (int)(char *)decl_name,a1,local_a);
    }
    if (cur_token != TOK_COMMA) break;
    next_token();
  }
  if (cur_token == TOK_SEMI) {
    return 1;
  }
  syntax_error_recover();
  return 0;
}


/* ---- parse_external_declaration @ 27cf:119e  [inferred] ---- */
/* Name inferred from: E146 Function definition out of place */

/* Name inferred from: E146 Function definition out of place */

void __cdecl16far parse_external_declaration(void)

{
  Label *pLVar1;
  
  if ((Scope *)cur_scope == (Scope *)0x0 && cur_scope._2_2_ == 0) {
    setmem(&func_scope,0x40,'\0');
    pLVar1 = new_label();
    DAT_3420_7430 = 0;
    cur_scope._2_2_ = 0x3420;
    cur_scope._0_2_ = (Scope *)&func_scope;
    decl_params._2_2_ = 0;
    decl_params._0_2_ = (char *)0x0;
  }
  else {
    error(0x92);
    pLVar1 = (Label *)CONCAT22(return_label._2_2_,(Label *)return_label);
  }
  return_label._2_2_ = (undefined2)((ulong)pLVar1 >> 0x10);
  return_label._0_2_ = (Label *)pLVar1;
  return;
}

