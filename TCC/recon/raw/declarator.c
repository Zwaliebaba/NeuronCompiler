/* declarator.c - module in code segment 2ab5 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- parse_declarator @ 2ab5:000f  [verified] ---- */
/* Named declarator; records the declarator's position. */

/* Named declarator; records the declarator's position. */

Declarator * __stdcall16far parse_declarator(int mode)

{
  Declarator *pDVar1;
  
  pDVar1 = parse_declarator_rec(mode,1);
  if (pDVar1 == (Declarator *)0x0) {
    pDVar1 = (Declarator *)0x0;
  }
  else {
    decl_name._2_2_ = (undefined2)((ulong)declarator_name >> 0x10);
    decl_name._0_2_ = (char *)declarator_name;
    decl_line = declarator_line;
    decl_file = declarator_file;
  }
  return pDVar1;
}


/* ---- parse_param_declarator @ 2ab5:0053  [verified] ---- */
/* Declarator in a parameter list (named or abstract). */

/* Declarator in a parameter list (named or abstract). */

Declarator * __cdecl16far parse_param_declarator(void)

{
  Declarator *pDVar1;
  
  pDVar1 = parse_declarator_rec(0,0);
  if (pDVar1 == (Declarator *)0x0) {
    pDVar1 = (Declarator *)0x0;
  }
  else {
    param_name._2_2_ = (undefined2)((ulong)declarator_name >> 0x10);
    param_name._0_2_ = (char *)declarator_name;
  }
  return pDVar1;
}


/* ---- parse_abstract_declarator @ 2ab5:0086  [verified] ---- */
/* Abstract declarator (type names in casts/sizeof). */

/* Abstract declarator (type names in casts/sizeof). */

Declarator * __cdecl16far parse_abstract_declarator(void)

{
  Declarator *pDVar1;
  
  pDVar1 = parse_declarator_rec(0,-1);
  return pDVar1;
}


/* ---- parse_type_modifiers @ 2ab5:0091  [verified] ---- */
/* near/far/huge/cdecl/pascal/interrupt/_cs.._ss; E155 Conflicting type modifiers. */

/* near/far/huge/cdecl/pascal/interrupt/_cs.._ss; E155 Conflicting type modifiers. */

int __cdecl16near parse_type_modifiers(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_6;
  uint local_4;
  
  local_6 = 0;
  local_4 = 0;
  do {
    uVar2 = 0;
    uVar3 = 0;
    uVar1 = (uint)cur_token;
    if (uVar1 == 0x4d) {
      uVar2 = 4;
    }
    else if (uVar1 < 0x4e) {
      if (7 < uVar1 - 0x45) {
override_jmp_2ab5_00c2_case_2:
        if (((local_4 != 0) && (local_6 != 0)) && (local_6 < 2)) {
          error(0x9b);
        }
        return local_4 | local_6;
      }
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((uVar1 - 0x45) * 2 + 199)) {
      case 0x2ac46:
        uVar3 = 0x100;
        break;
      case 0x2ac4b:
        uVar3 = 0x300;
        break;
      case 0x2ac50:
        uVar2 = 2;
        break;
      case 0x2ac64:
        uVar2 = 7;
        break;
      case 0x2ac69:
        uVar2 = 5;
        break;
      case 0x2ac73:
        goto override_jmp_2ab5_00c2_case_2;
      }
    }
    else if (uVar1 == 0x69) {
      uVar3 = 0x400;
    }
    else if (uVar1 < 0x6a) {
      if (uVar1 == 0x4e) {
        uVar2 = 1;
      }
      else {
        if (uVar1 != 0x4f) goto override_jmp_2ab5_00c2_case_2;
        uVar2 = 3;
      }
    }
    else {
      if (uVar1 != 0x6a) goto override_jmp_2ab5_00c2_case_2;
      uVar2 = 6;
    }
    if (uVar3 != 0) {
      if (local_4 != 0) {
        error(0x9b);
      }
      local_4 = uVar3;
    }
    if (uVar2 != 0) {
      if (local_6 != 0) {
        error(0x9b);
      }
      local_6 = uVar2;
    }
    next_token();
    cur_line = src_line;
  } while( true );
}


/* ---- parse_declarator_rec @ 2ab5:018c  [verified] ---- */
/* Recursive declarator: * [modifiers], ( declarator ), [size], (params). */

/* Recursive declarator: * [modifiers], ( declarator ), [size], (params). */

Declarator * parse_declarator_rec(int mode,int outer)

{
  char *pcVar1;
  word wVar2;
  word wVar3;
  uint modifiers;
  int iVar4;
  Declarator *pDVar5;
  undefined1 auStack_12 [6];
  char *local_c;
  
  if (auStack_12 + -6 < (undefined1 *)0x78fc) {
    fatal(6);
  }
  modifiers = parse_type_modifiers();
  if (cur_token == TOK_STAR) {
    next_token();
    iVar4 = parse_cv_qualifiers();
    pDVar5 = parse_declarator_rec(mode,outer);
    if (pDVar5 == (Declarator *)0x0) {
      return (Declarator *)0x0;
    }
    pDVar5 = new_declarator_node('\a',0,(uchar)iVar4,pDVar5,(char *)0x0,modifiers);
    return pDVar5;
  }
  declarator_name = (char *)0x0;
  if (cur_token == TOK_LPAREN) {
    next_token();
    if (cur_token == TOK_RPAREN) {
      if (0 < outer) {
LAB_2ab5_027b:
        syntax_error_recover(0x91);
        return (Declarator *)0x0;
      }
      pDVar5 = new_declarator_node('\x11',0,'\0',(Declarator *)0x0,(char *)0x0,modifiers);
      modifiers = 0;
    }
    else {
      pDVar5 = parse_declarator_rec(mode,outer);
      if (pDVar5 == (Declarator *)0x0) {
        return (Declarator *)0x0;
      }
    }
    next_token();
  }
  else {
    if ((cur_token == TOK_IDENT) && (-1 < outer)) {
      declarator_name = (char *)token_value;
      declarator_line = token_line;
      declarator_file = token_file;
      next_token();
    }
    else if (0 < outer) goto LAB_2ab5_027b;
    pDVar5 = new_declarator_node('\0',0,'\0',(Declarator *)0x0,(char *)0x0,modifiers);
  }
  cur_line = src_line;
  if ((((cur_token != TOK_LPAREN) && (cur_token != TOK_LBRACKET)) && ((modifiers & 0xff) != 0)) &&
     (((modifiers & 0xff) != 7 && ((modifiers & 0xff) != 5)))) {
    error(0x9b);
  }
  while ((cur_token == TOK_LPAREN || (cur_token == TOK_LBRACKET))) {
    if (cur_token == TOK_LBRACKET) {
      if ((((modifiers & 0xff) != 0) && ((modifiers & 0xff) != 7)) && ((modifiers & 0xff) != 5)) {
        error(0x9b);
      }
      next_token();
      pcVar1 = declarator_name;
      if (cur_token == TOK_RBRACKET) {
        pDVar5 = new_declarator_node('\x10',0,'\0',pDVar5,(char *)0x0,modifiers);
      }
      else {
        iVar4 = parse_constant_expr(1);
        if (iVar4 == 0) {
          return (Declarator *)0x0;
        }
        declarator_name = pcVar1;
        if (((token_value._2_2_ < int_kind_limits[5].min._2_2_) ||
            ((token_value._2_2_ == int_kind_limits[5].min._2_2_ &&
             ((uint)token_value < (uint)int_kind_limits[5].min)))) ||
           ((int_kind_limits[5].max._2_2_ <= token_value._2_2_ &&
            ((int_kind_limits[5].max._2_2_ < token_value._2_2_ ||
             ((uint)int_kind_limits[5].max < (uint)token_value)))))) {
          error(0x62);
        }
        pDVar5 = new_declarator_node('\x10',(uint)token_value,'\0',pDVar5,(char *)0x0,0);
        unget_token();
      }
    }
    else {
      next_token();
      wVar3 = declarator_file;
      wVar2 = declarator_line;
      pcVar1 = declarator_name;
      local_c = (char *)parse_param_list(mode);
      if (local_c == (char *)0x0) {
        declarator_name = pcVar1;
        declarator_line = wVar2;
        declarator_file = wVar3;
        return (Declarator *)0x0;
      }
      declarator_name = pcVar1;
      declarator_line = wVar2;
      declarator_file = wVar3;
      if (local_c == (char *)0x34205094) {
        mode = 0;
        local_c = (char *)0x0;
      }
      else if (((char *)local_c)[0x18] != '\0') {
        if (((modifiers & 0xff00) != 0x400) && ((modifiers & 0xff00) != 0)) {
          error(0x9b);
        }
        modifiers = modifiers | 0x8000;
      }
      pDVar5 = new_declarator_node('\x11',0,'\0',pDVar5,local_c,modifiers);
    }
    next_token();
    cur_line = src_line;
  }
  return pDVar5;
}


/* ---- parse_param_list @ 2ab5:0498  [verified] ---- */
/* Prototype or identifier list; E146 Function definition out of place, E148 Argument list syntax error. */

/* Prototype or identifier list; E146 Function definition out of place, E148 Argument list syntax
   error. */

long parse_param_list(int a1)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  void *pvVar4;
  undefined2 uVar5;
  int *piVar6;
  void *a1_00;
  Type *base;
  Declarator *d;
  char *a1_01;
  
  if (cur_token == TOK_RPAREN) {
LAB_2ab5_06f7:
    pvVar4 = (void *)0x5094;
    uVar5 = 0x3420;
  }
  else {
    iVar2 = is_decl_specifier_start((uint)cur_token);
    if (iVar2 == 0) {
      if (a1 == 0) {
        syntax_error_recover();
      }
      else {
        parse_external_declaration();
        a1_01 = arena_alloc(0x1a);
        pcVar3 = (char *)a1_01;
        uVar5 = (undefined2)((ulong)a1_01 >> 0x10);
        (pcVar3 + 6)[0] = '\0';
        (pcVar3 + 6)[1] = '\0';
        (pcVar3 + 4)[0] = '\0';
        (pcVar3 + 4)[1] = '\0';
        (pcVar3 + 0x16)[0] = '\0';
        (pcVar3 + 0x16)[1] = '\0';
        (pcVar3 + 0x14)[0] = '\0';
        (pcVar3 + 0x14)[1] = '\0';
        pcVar3[0x18] = '\0';
        (pcVar3 + 0x12)[0] = '\0';
        (pcVar3 + 0x12)[1] = '\0';
        (pcVar3 + 0x10)[0] = '\0';
        (pcVar3 + 0x10)[1] = '\0';
        while (cur_token == TOK_IDENT) {
          declare_prototype_param((long)a1_01,token_value._2_2_,(int)token_value,(Type *)0x0,0,'\a')
          ;
          next_token();
          if (cur_token == TOK_RPAREN) {
            decl_params._0_2_ = pcVar3;
            decl_params._2_2_ = uVar5;
            goto LAB_2ab5_06f7;
          }
          if (cur_token != TOK_COMMA) {
            syntax_error_recover();
            goto LAB_2ab5_06d3;
          }
          next_token();
        }
        syntax_error_recover();
LAB_2ab5_06d3:
        cur_scope._2_2_ = 0;
        cur_scope._0_2_ = (Scope *)0x0;
      }
    }
    else {
      a1_00 = xalloc(0x1a);
      pvVar4 = (void *)a1_00;
      uVar5 = (undefined2)((ulong)a1_00 >> 0x10);
      *(undefined2 *)((int)pvVar4 + 6) = 0;
      *(undefined2 *)((int)pvVar4 + 4) = 0;
      *(undefined2 *)((int)pvVar4 + 0x16) = 0;
      *(undefined2 *)((int)pvVar4 + 0x14) = 0;
      *(undefined1 *)((int)pvVar4 + 0x18) = 0;
      *(undefined2 *)((int)pvVar4 + 0x12) = 0;
      *(undefined2 *)((int)pvVar4 + 0x10) = 0;
      do {
        base = parse_decl_specifiers();
        if (base == (Type *)0x0) goto LAB_2ab5_06df;
        if (decl_storage_class == 0) {
LAB_2ab5_0528:
          decl_storage_class = 6;
        }
        else if (decl_storage_class != 10) {
          error(0x8c);
          goto LAB_2ab5_0528;
        }
        if ((cur_token == TOK_COMMA) || (cur_token == TOK_RPAREN)) {
          param_name._2_2_ = 0;
          param_name._0_2_ = (char *)0x0;
        }
        else {
          d = parse_param_declarator();
          if (d == (Declarator *)0x0) goto LAB_2ab5_06df;
          base = build_declarator_type(d,base);
        }
        declare_prototype_param
                  ((long)a1_00,param_name._2_2_,(int)(char *)param_name,base,decl_storage_class,
                   '\x06');
        if (cur_token != TOK_COMMA) {
LAB_2ab5_05c7:
          if (cur_token == TOK_RPAREN) {
            piVar1 = (int *)*(undefined4 *)((int)pvVar4 + 4);
            iVar2 = (int)((ulong)piVar1 >> 0x10);
            piVar6 = (int *)piVar1;
            if ((((piVar6 != (int *)0x0 || iVar2 != 0) &&
                 (*(char *)((int)*(undefined4 *)(piVar6 + 6) + 4) == '\x0f')) &&
                (piVar6[2] == 0 && piVar6[3] == 0)) && (*piVar1 == 0 && piVar6[1] == 0)) {
              *(undefined2 *)((int)pvVar4 + 6) = 0;
              *(undefined2 *)((int)pvVar4 + 4) = 0;
            }
            goto LAB_2ab5_06fc;
          }
          break;
        }
        next_token();
        if (cur_token == TOK_ELLIPSIS) {
          next_token();
          *(undefined1 *)((int)pvVar4 + 0x18) = 1;
          goto LAB_2ab5_05c7;
        }
        iVar2 = is_decl_specifier_start((uint)cur_token);
      } while (iVar2 != 0);
      syntax_error_recover();
    }
LAB_2ab5_06df:
    uVar5 = 0;
    pvVar4 = (void *)0x0;
  }
LAB_2ab5_06fc:
  return CONCAT22(uVar5,pvVar4);
}


/* ---- parse_cv_qualifiers @ 2ab5:0702  [verified] ---- */
/* const/volatile after '*'; E155 on duplicates. */

/* const/volatile after '*'; E155 on duplicates. */

int __cdecl16near parse_cv_qualifiers(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (cur_token == TOK_CONST) {
      if ((uVar1 & 0x40) != 0) {
        error(0x9b);
      }
      uVar1 = uVar1 | 0x40;
    }
    else {
      if (cur_token != TOK_VOLATILE) {
        return uVar1;
      }
      if ((uVar1 & 0x80) != 0) {
        error(0x9b);
      }
      uVar1 = uVar1 | 0x80;
    }
    next_token();
  } while( true );
}


/* ---- new_declarator_node @ 2ab5:0751  [verified] ---- */
/* 14-byte declarator chain node (free list 3420:7448). */

/* 14-byte declarator chain node (free list 3420:7448). */

Declarator *
new_declarator_node(uchar kind,int dim,uchar quals,Declarator *next,char *params,int modifiers)

{
  Declarator *pDVar1;
  undefined2 uVar2;
  Declarator *local_6;
  
  if (declarator_free == (Declarator *)0x0) {
    local_6 = xalloc(0xe);
  }
  else {
    local_6 = declarator_free;
    declarator_free = ((Declarator *)declarator_free)->next;
  }
  uVar2 = (undefined2)((ulong)local_6 >> 0x10);
  pDVar1 = (Declarator *)local_6;
  local_6->kind = kind;
  *(undefined2 *)((int)&pDVar1->params + 2) = params._2_2_;
  *(char **)&pDVar1->params = (char *)params;
  pDVar1->dim = dim;
  pDVar1->quals = quals;
  *(undefined2 *)((int)&pDVar1->next + 2) = next._2_2_;
  *(Declarator **)&pDVar1->next = (Declarator *)next;
  pDVar1->modifiers = modifiers;
  return local_6;
}


/* ---- build_declarator_type @ 2ab5:07cc  [verified] ---- */
/* Applies a declarator chain to a base type (pointer/array/function). */

/* Applies a declarator chain to a base type (pointer/array/function). */

Type * __stdcall16far build_declarator_type(Declarator *d,Type *base)

{
  Declarator *pDVar1;
  uint uVar2;
  Declarator *pDVar3;
  uint a3;
  int iStack_6;
  
  decl_call_conv = 0;
  decl_modifier5 = 0;
  while( true ) {
    if ((Declarator *)d == (Declarator *)0x0 && d._2_2_ == 0) break;
    pDVar1 = ((Declarator *)d)->next;
    pDVar3 = (Declarator *)pDVar1;
    iStack_6 = (int)((ulong)pDVar1 >> 0x10);
    if (d->kind == 0x10) {
      base = make_array_type(((Declarator *)d)->dim,base,(int)(char)((Declarator *)d)->quals);
    }
    else if (d->kind == 0x11) {
      uVar2 = ((Declarator *)d)->modifiers;
      if ((pDVar3 != (Declarator *)0x0 || iStack_6 != 0) && (pDVar1->kind == 7)) {
        if (uVar2 == 0) {
          uVar2 = pDVar3->modifiers;
        }
        else if (pDVar3->modifiers == 0) {
          pDVar3->modifiers = uVar2;
        }
      }
      a3 = uVar2 >> 8;
      uVar2 = uVar2 & 0xff;
      if (uVar2 == 5) {
        a3 = a3 | 8;
      }
      else if (uVar2 == 6) {
        a3 = a3 | 0x28;
      }
      else if (uVar2 == 7) {
        a3 = a3 | 0x10;
      }
      base = make_function_type(base,*(int *)((int)&((Declarator *)d)->params + 2),
                                *(int *)&((Declarator *)d)->params,a3);
    }
    else if (d->kind == 7) {
      if (((((Declarator *)d)->modifiers & 0xff00) != 0) && (((Type *)base)->kind != TK_KIND_11)) {
        error(0x9b);
      }
      base = make_pointer_type(base,(int)(char)((Declarator *)d)->quals |
                                    ((Declarator *)d)->modifiers & 0xff);
    }
    else {
      decl_call_conv = (int)((Declarator *)d)->modifiers >> 8 & 0xff;
      if ((((Declarator *)d)->modifiers & 0xff) == 5) {
        decl_modifier5 = 5;
      }
    }
    *(int *)((int)&((Declarator *)d)->next + 2) = declarator_free._2_2_;
    *(Declarator **)&((Declarator *)d)->next = (Declarator *)declarator_free;
    declarator_free._2_2_ = d._2_2_;
    declarator_free._0_2_ = (Declarator *)d;
    d = pDVar1;
  }
  return base;
}


/* ---- is_empty_declarator @ 2ab5:0949  [verified] ---- */
/* 1 if the declarator kind byte is 0. */

/* 1 if the declarator kind byte is 0. */

int __stdcall16far is_empty_declarator(Declarator *d)

{
  return (uint)(d->kind == 0);
}

