/* initzr.c - module in code segment 2a2e of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- parse_initializer @ 2a2e:000d  [verified] ---- */
/* Recursive initializer parser: braces, string -> char array, array size completion; E149-E151. */

/* Recursive initializer parser: braces, string -> char array, array size completion; E149-E151. */

Type * parse_initializer(Type *type,int p2,int outermost)

{
  Token TVar1;
  uint uVar2;
  uint uVar3;
  Type *pTVar4;
  void *pvVar5;
  int iVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  char *pcVar9;
  bool bVar10;
  Type *pTVar11;
  Node *pNVar12;
  undefined4 local_e;
  uint uStack_8;
  int local_6;
  
  bVar10 = cur_token == TOK_LBRACE;
  if (bVar10) {
    local_6 = 0;
    next_token();
  }
  uVar7 = (undefined2)((ulong)type >> 0x10);
  pTVar4 = (Type *)type;
  uVar2 = (int)(char)pTVar4->kind - 0xf;
  if (uVar2 < 6) {
                    /* WARNING: Switch is manually overridden */
    pcVar9 = (char *)0x2000;
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x4e)) {
    case 0x2a33a:
      if (pTVar4->dim == 0) {
        uStack_8 = 32000;
      }
      else {
        uStack_8 = pTVar4->dim;
      }
      if (((((Type *)type->base)->kind == TK_CHAR) || (((Type *)type->base)->kind == TK_UCHAR)) &&
         (cur_token == TOK_STRING)) {
        uVar2 = 0;
        do {
          read_string_literal(1);
          uVar2 = uVar2 + (int)token_value;
          TVar1 = next_token();
        } while (TVar1 == TOK_STRING);
        local_6 = 1;
        if (pTVar4->dim == 0) {
          data_emit_byte(0);
          uVar2 = uVar2 + 1;
        }
        if (uStack_8 < uVar2) {
          error(0x96);
        }
        if (bVar10) {
          if (cur_token != TOK_RBRACE) goto LAB_2a2e_063f;
LAB_2a2e_01c1:
          next_token();
        }
      }
      else {
        if (bVar10) {
          uVar2 = 0;
          while (cur_token != TOK_RBRACE) {
            if (uStack_8 <= uVar2) {
              error(0x96);
              uStack_8 = 32000;
            }
            local_6 = 1;
                    /* WARNING: Load size is inaccurate */
            pTVar11 = parse_initializer((Type *)CONCAT22(*(undefined2 *)((int)&pTVar4->base + 2),
                                                         type->base),0,0);
            if (pTVar11 == (Type *)0x0) goto LAB_2a2e_064a;
            if ((cur_token != TOK_COMMA) && (cur_token != TOK_RBRACE)) goto LAB_2a2e_063f;
            if (cur_token == TOK_COMMA) {
              next_token();
            }
            uVar2 = uVar2 + 1;
          }
          goto LAB_2a2e_01c1;
        }
        if (outermost != 0) goto LAB_2a2e_063f;
        local_6 = 1;
        uVar2 = 0;
        while (uVar2 < uStack_8) {
                    /* WARNING: Load size is inaccurate */
          pTVar11 = parse_initializer((Type *)CONCAT22(*(undefined2 *)((int)&pTVar4->base + 2),
                                                       type->base),0,0);
          if (pTVar11 == (Type *)0x0) goto LAB_2a2e_064a;
          if (((cur_token != TOK_COMMA) && (cur_token != TOK_SEMI)) && (cur_token != TOK_RBRACE))
          goto LAB_2a2e_063f;
          uVar2 = uVar2 + 1;
          if ((cur_token == TOK_COMMA) && (uVar2 < uStack_8)) {
            next_token();
          }
          if ((cur_token == TOK_RBRACE) || (cur_token == TOK_SEMI)) break;
        }
      }
      if (local_6 == 0) {
        error(0x97);
      }
      if (pTVar4->dim == 0) {
        if (outermost == 0) {
          error(0x5e);
        }
        else {
                    /* WARNING: Load size is inaccurate */
          type = make_array_type(uVar2,(Type *)CONCAT22(*(undefined2 *)((int)&pTVar4->base + 2),
                                                        type->base),(uint)pTVar4->flags);
        }
      }
      else if (uVar2 < (uint)pTVar4->dim) {
                    /* WARNING: Load size is inaccurate */
        iVar6 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)&pTVar4->base + 2),type->base));
        (*(void *)backend.define_symbol)
                  ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,
                   iVar6 * (pTVar4->dim - uVar2));
      }
      break;
    case 0x2a522:
      uVar8 = (undefined2)((ulong)pTVar4->tag >> 0x10);
      pvVar5 = (void *)pTVar4->tag;
      local_e = *(undefined4 *)((int)pvVar5 + 4);
      iVar6 = (int)local_e;
      uVar7 = (undefined2)((ulong)local_e >> 0x10);
      init_bits_value = 0;
      init_bits_pending = 0;
      if (*(char *)((int)pvVar5 + 0x19) != '\x02') {
        if (bVar10) {
          uVar2 = 0;
          while (cur_token != TOK_RBRACE) {
            if ((int)local_e == 0 && local_e._2_2_ == 0) break;
            local_6 = 1;
            if (init_bits_pending != 0) {
              for (; init_offset < *(uint *)((int)local_e + 10); init_offset = init_offset + 1) {
                init_emit_byte(init_bits_value);
                init_bits_value = init_bits_value >> 8;
                uVar2 = uVar2 + 1;
              }
              if (init_bits_value == 0) {
                init_bits_pending = 0;
              }
            }
            uVar3 = type_alignment((Type *)CONCAT22(*(undefined2 *)((int)local_e + 0xe),
                                                    (Type *)*(undefined2 *)((int)local_e + 0xc)));
            if (((opt_word_align != 0) && (1 < (int)uVar3)) && (uVar2 % uVar3 != 0)) {
              (*(void *)backend.align)
                        ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,uVar3);
              uVar2 = uVar2 + (uVar3 - uVar2 % uVar3);
            }
            pTVar11 = parse_initializer((Type *)CONCAT22(*(undefined2 *)((int)local_e + 0xe),
                                                         (Type *)*(undefined2 *)((int)local_e + 0xc)
                                                        ),*(int *)((int)local_e + 10),0);
            if (pTVar11 == (Type *)0x0) goto LAB_2a2e_064a;
            if ((cur_token != TOK_COMMA) && (cur_token != TOK_RBRACE)) goto LAB_2a2e_063f;
            if (cur_token == TOK_COMMA) {
              next_token();
            }
            iVar6 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)local_e + 0xe),
                                                 (Type *)*(undefined2 *)((int)local_e + 0xc)));
            uVar2 = uVar2 + iVar6;
            local_e = *(undefined4 *)((int)local_e + 4);
          }
          if (cur_token != TOK_RBRACE) {
            syntax_error_recover(0x96);
            goto LAB_2a2e_064a;
          }
LAB_2a2e_04dc:
          pcVar9 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x2d0;
          next_token();
        }
        else {
          if (outermost != 0) goto LAB_2a2e_063f;
          local_6 = 1;
          uVar2 = 0;
          while( true ) {
            if ((int)local_e == 0 && local_e._2_2_ == 0) break;
            if (init_bits_pending != 0) {
              for (; *(word *)((int)local_e + 10) != init_offset; init_offset = init_offset + 1) {
                init_emit_byte(init_bits_value);
                init_bits_value = init_bits_value >> 8;
                uVar2 = uVar2 + 1;
              }
              if (init_bits_value == 0) {
                init_bits_pending = 0;
              }
            }
            uVar3 = type_alignment((Type *)CONCAT22(*(undefined2 *)((int)local_e + 0xe),
                                                    (Type *)*(undefined2 *)((int)local_e + 0xc)));
            if (((opt_word_align != 0) && (1 < (int)uVar3)) && (uVar2 % uVar3 != 0)) {
              (*(void *)backend.align)
                        ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a,uVar3);
              uVar2 = uVar2 + (uVar3 - uVar2 % uVar3);
            }
            pTVar11 = parse_initializer((Type *)CONCAT22(*(undefined2 *)((int)local_e + 0xe),
                                                         (Type *)*(undefined2 *)((int)local_e + 0xc)
                                                        ),*(int *)((int)local_e + 10),0);
            if (pTVar11 == (Type *)0x0) goto LAB_2a2e_064a;
            if (((cur_token != TOK_COMMA) && (cur_token != TOK_SEMI)) && (cur_token != TOK_RBRACE))
            goto LAB_2a2e_063f;
            pcVar9 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a;
            iVar6 = type_sizeof((Type *)CONCAT22(*(undefined2 *)((int)local_e + 0xe),
                                                 (Type *)*(undefined2 *)((int)local_e + 0xc)));
            uVar2 = uVar2 + iVar6;
            if ((cur_token == TOK_COMMA) &&
               (*(int *)((int)local_e + 4) != 0 || *(int *)((int)local_e + 6) != 0)) {
              pcVar9 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x2d0;
              next_token();
            }
            if ((cur_token == TOK_SEMI) || (cur_token == TOK_RBRACE)) break;
            local_e = *(undefined4 *)((int)local_e + 4);
          }
        }
LAB_2a2e_04e1:
        if (local_6 == 0) {
          pcVar9 = (char *)0x208b;
          error(0x97);
        }
        if (init_bits_pending != 0) {
          for (; init_bits_value != 0; init_bits_value = init_bits_value >> 8) {
            init_emit_byte(init_bits_value);
            uVar2 = uVar2 + 1;
          }
          init_bits_pending = 0;
        }
        if (uVar2 < *(uint *)((int)pvVar5 + 0x10)) {
          (*(void *)backend.define_symbol)(pcVar9,*(int *)((int)pvVar5 + 0x10) - uVar2);
        }
        break;
      }
      pTVar11 = parse_initializer((Type *)CONCAT22(*(undefined2 *)(iVar6 + 0xe),
                                                   (Type *)*(undefined2 *)(iVar6 + 0xc)),0,0);
      if (pTVar11 == (Type *)0x0) goto LAB_2a2e_064a;
      local_6 = 1;
      if (((cur_token == TOK_COMMA) || (cur_token == TOK_SEMI)) || (cur_token == TOK_RBRACE)) {
        pcVar9 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x4a;
        uVar2 = type_sizeof((Type *)CONCAT22(*(undefined2 *)(iVar6 + 0xe),
                                             (Type *)*(undefined2 *)(iVar6 + 0xc)));
        if (!bVar10) goto LAB_2a2e_04e1;
        if (cur_token == TOK_RBRACE) goto LAB_2a2e_04dc;
      }
      goto LAB_2a2e_063f;
    case 0x2a812:
      pNVar12 = parse_expression(0,0,2);
      if (pNVar12 == (Node *)0x0) goto LAB_2a2e_064a;
                    /* WARNING: Load size is inaccurate */
      pNVar12 = convert_expr(pNVar12,(Type *)CONCAT22(*(undefined2 *)((int)&pTVar4->base + 2),
                                                      type->base),0,0x6b,0xa4);
      if (init_bits_pending == 0) {
        init_bits_value = 0;
      }
      init_bits_pending = 1;
      if (pNVar12->op != OP_ICONST) {
        error(0x95);
      }
      init_bits_value =
           init_bits_value +
           (((1 << (*(byte *)&pTVar4->dim & 0x1f)) - 1U & *(uint *)&((Node *)pNVar12)->left) <<
           ((byte)pTVar4->pad6 & 0x1f));
      init_offset = p2;
      if (!bVar10) break;
      if (cur_token != TOK_RBRACE) goto LAB_2a2e_063f;
LAB_2a2e_0650:
      next_token();
      break;
    case 0x2a8b4:
      error(0x95);
      break;
    case 0x2a8c2:
      goto override_jmp_2a2e_0049_case_4;
    }
LAB_2a2e_0655:
  }
  else {
override_jmp_2a2e_0049_case_4:
    pNVar12 = parse_expression(0,0,2);
    if (pNVar12 != (Node *)0x0) {
      pNVar12 = convert_expr(pNVar12,type,0,0x6b,0xa4);
      if ('\x02' < (char)((Node *)pNVar12)->kind) {
        (*(void *)backend.begin_data_segment)(0x2fbe);
      }
      emit_static_initializer(pNVar12);
      if (!bVar10) goto LAB_2a2e_0655;
      if (cur_token == TOK_RBRACE) goto LAB_2a2e_0650;
LAB_2a2e_063f:
      syntax_error_recover(0x97);
    }
LAB_2a2e_064a:
    type._2_2_ = 0;
    type._0_2_ = (Type *)0x0;
  }
  return (Type *)CONCAT22(type._2_2_,(Type *)type);
}


/* ---- init_emit_byte @ 2a2e:0663  [inferred] ---- */
/* Backend: begin data segment (slot 23), emit byte (slot 12). */

/* Backend: begin data segment (slot 23), emit byte (slot 12). */

void init_emit_byte(int value)

{
  (*(void *)backend.begin_data_segment)
            ((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x410);
  (*(void *)backend.emit_byte)((char *)s_Syntax_is__TCC___options___file__3420_261e + 0x410,value);
  return;
}


/* ---- parse_static_initializer @ 2a2e:0675  [verified] ---- */
/* Skips '=' then parse_initializer(type, 0, 1). */

/* Skips '=' then parse_initializer(type, 0, 1). */

Type * __stdcall16far parse_static_initializer(Type *type)

{
  Type *pTVar1;
  
  if (cur_token == TOK_ASSIGN) {
    next_token();
  }
  pTVar1 = parse_initializer(type,0,1);
  return pTVar1;
}


/* ---- parse_local_initializer @ 2a2e:0698  [verified] ---- */
/* Auto variable initializer: aggregates are emitted as static data and copied (OP_ASSIGN of OP_AUTO from OP_GLOBAL, plus OP_34 for arrays); scalars become an assignment expression statement. */

/* Auto variable initializer: aggregates are emitted as static data and copied (OP_ASSIGN of OP_AUTO
   from OP_GLOBAL, plus OP_34 for arrays); scalars become an assignment expression statement. */

void __stdcall16far parse_local_initializer(Symbol *sym)

{
  Type *t;
  undefined2 uVar1;
  word wVar2;
  word line;
  int iVar3;
  uint uVar4;
  Symbol *pSVar5;
  undefined2 uVar6;
  Node *pNVar7;
  Node *pNVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined4 local_10;
  undefined4 local_8;
  
  line = token_line;
  wVar2 = token_file;
  uVar9 = 0x2e;
  uVar6 = (undefined2)((ulong)sym >> 0x10);
  pSVar5 = (Symbol *)sym;
  t = pSVar5->type;
  uVar1 = (undefined2)((ulong)t >> 0x10);
  if (cur_token == TOK_ASSIGN) {
    uVar9 = 0xee;
    next_token();
  }
  if (((cur_token == TOK_LBRACE) || (cur_token == TOK_STRING)) &&
     ((((Type *)t)->kind == TK_ARRAY || (((Type *)t)->kind == TK_STRUCT)))) {
    (*(void *)backend.begin_data_segment)(uVar9);
    iVar3 = type_alignment(t);
    (*(void *)backend.align)(0x68,(char)iVar3);
    wVar2 = data_size;
    local_8 = parse_static_initializer(t);
    if (local_8 == (Type *)0x0) {
      local_8 = pSVar5->type;
    }
    else {
      *(undefined2 *)((int)&pSVar5->type + 2) = (int)((ulong)local_8 >> 0x10);
      *(Type **)&pSVar5->type = (Type *)local_8;
    }
    pSVar5->flags = pSVar5->flags | 0x32;
    pNVar8 = make_global_ref(local_8,(char *)0x34202f76);
    local_10._2_2_ = (undefined2)((ulong)pNVar8 >> 0x10);
    *(word *)&((Node *)pNVar8)->right = wVar2;
    pNVar7 = make_sym_leaf('\a',local_8,sym);
    pNVar8 = make_node('\x17',local_8,pNVar7,pNVar8);
    if (((Type *)local_8)->kind == TK_ARRAY) {
      uVar11 = (undefined1)type_int._2_2_;
      uVar12 = (undefined1)((uint)type_int._2_2_ >> 8);
      uVar9 = SUB21((Type *)type_int,0);
      uVar10 = (undefined1)((uint)(Type *)type_int >> 8);
      uVar4 = type_sizeof(local_8);
      pNVar7 = make_int_const((Type *)CONCAT13(uVar12,CONCAT12(uVar11,CONCAT11(uVar10,uVar9))),
                              (ulong)uVar4);
      pNVar8 = make_node('4',local_8,pNVar8,pNVar7);
    }
    stmt_expr(pNVar8,'\0',0,'\0',0);
  }
  else {
    if (cur_token == TOK_LBRACE) {
      next_token();
      local_10 = parse_expression(0,0,2);
      if (cur_token == TOK_RBRACE) {
        next_token();
      }
      else {
        syntax_error_recover(0x97);
      }
    }
    else {
      local_10 = parse_expression(0,0,2);
    }
    pNVar8 = make_sym_leaf('\a',t,sym);
    pNVar8 = build_init_assign(pNVar8,local_10);
    stmt_expr(pNVar8,(uchar)wVar2,line,(uchar)token_file,token_line);
  }
  return;
}

