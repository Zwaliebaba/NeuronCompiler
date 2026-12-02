/* asmstmt.c - module in code segment 12d6 of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- struct_needs_hidden_return @ 12d6:000a  [inferred] ---- */
/* 0 for struct sizes 1, 2 and 4 (returned in registers), 1 otherwise. */

/* 0 for struct sizes 1, 2 and 4 (returned in registers), 1 otherwise. */

int __stdcall16far struct_needs_hidden_return(long a1)

{
  undefined4 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)a1 >> 0x10);
  if (*(char *)((int)a1 + 4) == '\x12') {
    uVar1 = *(undefined4 *)((int)a1 + 8);
    iVar2 = *(int *)((int)uVar1 + 0x10);
    if ((iVar2 < 5) && (iVar2 != 3)) {
      iVar2 = 0;
    }
    else {
      iVar2 = 1;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}


/* ---- asm_keyword_cmp @ 12d6:003d  [verified] ---- */
/* bsearch comparator: stricmp against the inline-asm keyword table. */

/* bsearch comparator: stricmp against the inline-asm keyword table. */

void __stdcall16far asm_keyword_cmp(void *a1,void *a2)

{
  stricmp(a1,(char *)CONCAT22(0x3420,*(char **)a2));
  return;
}


/* ---- asm_next_token @ 12d6:0056  [verified] ---- */
/* Inline-assembler tokenizer: identifiers are looked up in the sorted keyword table (3420:0A28...) with bsearch. */

/* Inline-assembler tokenizer: identifiers are looked up in the sorted keyword table (3420:0A28...)
   with bsearch. */

int __cdecl16far asm_next_token(void)

{
  bool bVar1;
  byte *pbVar2;
  uint uVar3;
  void *pvVar4;
  uchar a1;
  uint local_8;
  
LAB_12d6_005d:
  pbVar2 = src_ptr;
  tokbuf_ptr = (char *)work_buf;
  if ((byte *)src_ptr < (byte *)src_end) {
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
    local_8 = (uint)*pbVar2;
  }
  else {
    local_8 = source_getc_slow();
  }
  do {
    a1 = (uchar)local_8;
    tokbuf_putc_escaped(a1);
    pbVar2 = src_ptr;
    bVar1 = false;
    if (0x71 < local_8 - 9) {
      return 100;
    }
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((local_8 - 9) * 2 + 0xa4)) {
    case 0x12ee8:
      goto override_jmp_12d6_009f_case_0;
    case 0x12ef1:
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar3 = (uint)*pbVar2;
      }
      else {
        uVar3 = source_getc_slow();
      }
      if (uVar3 != 0x2a) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
        return 100;
      }
      skip_comment();
      goto LAB_12d6_005d;
    case 0x12f28:
      tokbuf_ptr = (char *)work_buf;
      scan_identifier(a1);
      ((char *)work_buf)[(char)opt_ident_length] = '\0';
      local_8 = lookup_identifier();
      if ((int)local_8 < 0) {
        pvVar4 = bsearch(work_buf,(void *)0x342002fc,0xed,4,next_token + 6);
        if (pvVar4 == (void *)0x0) {
          return 0x2f;
        }
        return (uint)*(byte *)((int)(void *)pvVar4 + 2);
      }
      break;
    case 0x12f88:
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar3 = (uint)*pbVar2;
      }
      else {
        uVar3 = source_getc_slow();
      }
      if ((uVar3 == 0x78) || (uVar3 == 0x58)) {
        bVar1 = true;
      }
      else {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      }
    case 0x12fbb:
      goto override_jmp_12d6_009f_case_40;
    case 0x1301a:
      return 7;
    case 0x1301f:
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    case 0x13023:
      return 0x65;
    case 0x13028:
      return 1;
    case 0x1302d:
      return 0x2d;
    case 0x13032:
      goto override_jmp_12d6_009f_case_30;
    case 0x13063:
      return 100;
    }
  } while( true );
override_jmp_12d6_009f_case_0:
  read_asm_statement(a1);
  goto LAB_12d6_005d;
override_jmp_12d6_009f_case_30:
  do {
    pbVar2 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar3 = (uint)*pbVar2;
    }
    else {
      uVar3 = source_getc_slow();
    }
    tokbuf_putc_escaped((uchar)uVar3);
  } while (uVar3 != 0x27);
  return 0x30;
override_jmp_12d6_009f_case_40:
  while( true ) {
    pbVar2 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar3 = (uint)*pbVar2;
    }
    else {
      uVar3 = source_getc_slow();
    }
    if ((((undefined *)&_ctype_plus1)[uVar3] & 0x12) == 0) break;
    tokbuf_putc_escaped((uchar)uVar3);
  }
  if (((uVar3 == 0x2e) || (uVar3 == 0x68)) || (uVar3 == 0x48)) {
    tokbuf_putc_escaped((uchar)uVar3);
  }
  else {
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
  }
  if (bVar1) {
    tokbuf_putc_escaped('H');
  }
  return 0x30;
}


/* ---- asm_statement @ 12d6:030b  [inferred] ---- */
/* Name inferred from: W187 Restarting compile using assembly (inline asm forces -B) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Name inferred from: W187 Restarting compile using assembly (inline asm forces -B) */

void __cdecl16far asm_statement(void)

{
  int iVar1;
  uchar a2;
  uchar uVar2;
  
  if (opt_asm_output == 0) {
    if ((opt_object_name != (char *)0x0) && (*opt_object_name == ' ')) {
      opt_object_name = out_file_name;
    }
    warning(0xbb);
    longjmp(2,(undefined *)&top_level_jmpbuf);
  }
  _asm_seen = 1;
  uVar2 = '\x01';
  a2 = '\x01';
  asm_text_ptr._2_2_ = 0x3420;
  asm_text_ptr._0_2_ = (char *)&asm_text_buf;
  line_mode = 1;
  iVar1 = parse_asm_prefixes();
  if (iVar1 - 1U < 4) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((iVar1 - 1U) * 2 + 0x375)) {
    case 0x130dd:
      parse_asm_instruction();
      break;
    case 0x130e2:
      warning(0xb9);
      uVar2 = '\0';
    case 0x130ef:
      read_asm_statement('\t');
    case 0x130f5:
      a2 = uVar2;
      parse_asm_operand();
    }
  }
  read_asm_statement('\0');
  stmt_asm_text(&asm_text_buf,a2,(uchar)token_file,token_line);
  tokbuf_ptr = (char *)work_buf;
  line_mode = 0;
  return;
}


/* ---- parse_asm_instruction @ 12d6:03be  [inferred] ---- */
/* One inline asm instruction: optional label, prefixes, mnemonic, operands. */

/* WARNING: Switch with 1 destination removed at 0x0001316e */
/* One inline asm instruction: optional label, prefixes, mnemonic, operands. */

void __cdecl16near parse_asm_instruction(void)

{
  int *piVar1;
  undefined2 uVar2;
  int iVar3;
  Ident *pIVar4;
  Label *pLVar5;
  
  read_asm_statement('\t');
  iVar3 = asm_next_token();
  if (iVar3 == 0x67) {
    asm_copy_token();
    iVar3 = asm_next_token();
  }
  if (iVar3 != 0x61) {
    if (iVar3 < 0x62) {
      if (iVar3 != 0x5f) {
        if (iVar3 < 0x60) {
          if ((iVar3 != 0x2f) && (iVar3 != 0x5e)) goto LAB_12d6_045f;
        }
        else if (iVar3 != 0x60) goto LAB_12d6_045f;
      }
    }
    else if (3 < iVar3 - 100U) goto LAB_12d6_045f;
  }
  if ((char *)cur_func_name != (char *)0x0 || cur_func_name._2_2_ != 0) {
    read_asm_statement('@');
    pIVar4 = intern_name(work_buf,0x2f);
    pLVar5 = find_goto_label((char *)CONCAT22((int)((ulong)pIVar4 >> 0x10),&((Ident *)pIVar4)->name)
                            );
    uVar2 = (undefined2)((ulong)pLVar5 >> 0x10);
    piVar1 = &((Label *)pLVar5)->refs;
    *piVar1 = *piVar1 + 1;
    __itoa10_far((char *)work_buf,0x3420,((Label *)pLVar5)->id);
  }
LAB_12d6_045f:
  asm_copy_token();
  parse_asm_operand();
  return;
}


/* ---- parse_asm_operand @ 12d6:046a  [inferred] ---- */
/* Name inferred from: E59 Expression syntax, E64, E115 Invalid use of dot */

/* WARNING: Switch with 1 destination removed at 0x00013314 */
/* Name inferred from: E59 Expression syntax, E64, E115 Invalid use of dot */

int __cdecl16near parse_asm_operand(void)

{
  Tag *pTVar1;
  Token TVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined2 uVar6;
  Type *pTVar7;
  Ident *pIVar8;
  Member *pMVar9;
  Tag *local_a;
  undefined2 local_8;
  
  do {
    while (iVar3 = asm_next_token(), iVar3 == 0x2f) {
      asm_operand_symbol();
LAB_12d6_0622:
      asm_copy_token();
    }
    if (0x2f < iVar3) {
      if (iVar3 == 99) {
        iVar3 = stricmp(work_buf,(char *)0x342007ae);
        if ((iVar3 == 0) && ((char)regvar_level < '\x01')) {
          regvar_level = 1;
        }
        iVar3 = stricmp(work_buf,(char *)0x34200739);
        if (iVar3 == 0) {
          regvar_level = 2;
        }
      }
      else if (iVar3 == 0x65) {
        return 0x65;
      }
      goto LAB_12d6_0622;
    }
    if (iVar3 == 7) {
      return 7;
    }
    if (iVar3 != 0x2d) goto LAB_12d6_0622;
    uVar4 = asm_next_token();
    if (uVar4 != 1) {
      local_8 = 0;
      local_a = (Tag *)0x0;
LAB_12d6_057f:
      if (uVar4 != 0x62) {
        if ((int)uVar4 < 99) {
          if (uVar4 != 0x5f) {
            uVar5 = uVar4;
            if ((int)uVar4 < 0x60) {
              if ((uVar4 != 0x2f) && (uVar4 != 0x5e)) {
LAB_12d6_0612:
                iVar3 = CONCAT11((char)(uVar5 >> 8),0x2e);
                read_asm_statement('.');
                if (uVar4 == 0x65) {
                  return iVar3;
                }
                if (uVar4 == 7) {
                  return iVar3;
                }
                goto LAB_12d6_0622;
              }
            }
            else if ((uVar4 != 0x60) && (uVar4 != 0x61)) goto LAB_12d6_0612;
          }
        }
        else {
          uVar5 = uVar4 - 99;
          if (4 < uVar4 - 99) goto LAB_12d6_0612;
        }
      }
      pIVar8 = intern_name(work_buf,0x2f);
      pMVar9 = lookup_struct_member
                         ((char *)CONCAT22((int)((ulong)pIVar8 >> 0x10),&((Ident *)pIVar8)->name),
                          (Tag *)CONCAT22(local_8,local_a),1);
      if (pMVar9 == (Member *)0x0) {
        read_asm_statement('.');
        asm_copy_token();
      }
      else {
        work_buf[0] = '+';
        __itoa10_far();
      }
      goto LAB_12d6_0622;
    }
    TVar2 = next_token();
    iVar3 = is_decl_specifier_start((uint)TVar2);
    if (iVar3 == 0) {
      error(0x3b);
    }
    else {
      pTVar7 = parse_type_name();
      uVar6 = (undefined2)((ulong)pTVar7 >> 0x10);
      if (pTVar7 == (Type *)0x0) {
        return 0;
      }
      if (((Type *)pTVar7)->kind == TK_STRUCT) {
        pTVar1 = ((Type *)pTVar7)->tag;
        local_8 = (undefined2)((ulong)pTVar1 >> 0x10);
        local_a = (Tag *)pTVar1;
      }
      else {
        error(0x40);
        local_8 = 0;
        local_a = (Tag *)0x0;
      }
      if (cur_token == TOK_IDENT) {
        strcpy(work_buf,(char *)CONCAT22(token_value._2_2_,(char *)token_value));
        uVar4 = 0x2f;
        goto LAB_12d6_057f;
      }
      error(0x73);
    }
  } while( true );
}


/* ---- asm_operand_symbol @ 12d6:062d  [verified] ---- */
/* C identifier inside an asm operand: replaced by its frame offset or public name. */

/* C identifier inside an asm operand: replaced by its frame offset or public name. */

void __cdecl16near asm_operand_symbol(void)

{
  Type *pTVar1;
  undefined2 uVar2;
  char *pcVar3;
  byte bVar4;
  Symbol *pSVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  undefined2 uVar9;
  Ident *pIVar10;
  Symbol *pSVar11;
  byte bStack_e;
  char *local_6;
  
  pIVar10 = intern_name(work_buf,0x2f);
  pSVar11 = lookup_symbol((char *)CONCAT22((int)((ulong)pIVar10 >> 0x10),&((Ident *)pIVar10)->name))
  ;
  pSVar5 = (Symbol *)pSVar11;
  uVar2 = (undefined2)((ulong)pSVar11 >> 0x10);
  if (pSVar11 == (Symbol *)0x0) {
    return;
  }
  pSVar5->flags = pSVar5->flags | 3;
  if ((pSVar5->flags & 0x40) == 0) {
    pSVar5->flags = pSVar5->flags | 8;
  }
  pSVar5->uses = pSVar5->uses + 1;
  work_buf[0] = '\0';
  uVar6 = (int)(char)pSVar5->sclass - 1;
  if (8 < uVar6) {
override_jmp_12d6_068b_case_6:
    error(0x49);
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar6 * 2 + 0x690)) {
  case 0x13402:
    if ((((Type *)pSVar5->type)->kind != TK_KIND_11) &&
       ((char *)data_group_name != (char *)0x0 || data_group_name._2_2_ != 0)) {
      strcpy(work_buf,(char *)CONCAT22(data_group_name._2_2_,(char *)data_group_name));
      strcat(work_buf,(char *)0x34200b0e);
    }
  case 0x1343a:
    uVar6 = strlen(work_buf);
    pcVar8 = (char *)work_buf + uVar6;
    local_6 = pSVar11->name;
    if (pSVar5->sclass != 3) {
      if ((pSVar5->flags & 0x80) != 0) {
        while (pcVar3 = local_6, *local_6 != '\0') {
          local_6 = (char *)CONCAT22(local_6._2_2_,(char *)local_6 + 1);
          iVar7 = toupper((int)*pcVar3);
          *pcVar8 = (char)iVar7;
          pcVar8 = pcVar8 + 1;
        }
        *pcVar8 = '\0';
        return;
      }
      if (opt_underscores != 0) {
        *pcVar8 = '_';
        pcVar8 = (char *)work_buf + 1 + uVar6;
      }
    }
    strcpy((char *)CONCAT22(0x3420,pcVar8),local_6);
    break;
  case 0x134ac:
    if (pSVar5->segkind == 2) {
      work_buf[0] = 'd';
    }
    else {
      work_buf[0] = 'b';
    }
    work_buf[1] = '@';
    pcVar8 = (char *)work_buf + 2;
    pTVar1 = pSVar5->type;
    while( true ) {
      uVar9 = (undefined2)((ulong)pTVar1 >> 0x10);
      if (((Type *)pTVar1)->kind != TK_ARRAY) break;
      pTVar1 = pTVar1->base;
    }
    if ('\x02' < (char)((Type *)pTVar1)->kind) {
      work_buf[2] = 'w';
      pcVar8 = (char *)work_buf + 3;
    }
    if (pSVar5->offset == 0) {
      *pcVar8 = '\0';
    }
    else {
      *pcVar8 = '+';
      __itoa10_far();
    }
    break;
  case 0x13518:
    work_buf[0] = '\x1a';
    bVar4 = F_LXRSH_();
    work_buf[1] = (bVar4 & 0xf) + 0x61;
    bVar4 = F_LXRSH_();
    work_buf[2] = (bVar4 & 0xf) + 0x61;
    bVar4 = F_LXRSH_();
    work_buf[3] = (bVar4 & 0xf) + 0x61;
    work_buf[4] = ((byte)((ulong)pSVar11 >> 0x10) & 0xf) + 0x61;
    bVar4 = F_LXRSH_();
    work_buf[5] = (bVar4 & 0xf) + 0x61;
    bVar4 = F_LXRSH_();
    work_buf[6] = (bVar4 & 0xf) + 0x61;
    bVar4 = F_LXRSH_();
    work_buf[7] = (bVar4 & 0xf) + 0x61;
    bStack_e = (byte)pSVar11;
    work_buf[8] = (bStack_e & 0xf) + 0x61;
    work_buf[9] = '\0';
    break;
  case 0x135b6:
    __itoa10_far();
    break;
  case 0x135c9:
    goto override_jmp_12d6_068b_case_6;
  }
  return;
}


/* ---- parse_asm_prefixes @ 12d6:0879  [inferred] ---- */
/* Inline asm prefixes (rep/lock/segment overrides). */

/* Inline asm prefixes (rep/lock/segment overrides). */

int __cdecl16near parse_asm_prefixes(void)

{
  int iVar1;
  uchar local_3;
  
  local_3 = '\t';
  iVar1 = asm_next_token();
  if (iVar1 == 0x66) {
    read_asm_statement('\t');
    asm_copy_token();
    iVar1 = asm_next_token();
    local_3 = ' ';
  }
  if ((iVar1 == 0x5e) || (iVar1 == 0x60)) {
    read_asm_statement(local_3);
LAB_12d6_08e0:
    asm_copy_token();
    iVar1 = 1;
  }
  else {
    if (iVar1 == 0x61) {
      read_asm_statement(local_3);
      asm_copy_token();
      return 2;
    }
    if (iVar1 == 0x5f) {
      read_asm_statement(local_3);
      asm_copy_token();
      iVar1 = asm_next_token();
      if (iVar1 == 0x60) goto LAB_12d6_08e0;
    }
    else {
      if (iVar1 == 0x2d) {
        read_asm_statement(local_3);
        asm_copy_token();
        return 4;
      }
      read_asm_statement(local_3);
    }
    asm_copy_token();
    iVar1 = 3;
  }
  return iVar1;
}


/* ---- asm_copy_token @ 12d6:090c  [verified] ---- */
/* Copies the token buffer into the asm statement text. */

/* Copies the token buffer into the asm statement text. */

void __cdecl16near asm_copy_token(void)

{
  char *pcVar1;
  
  for (pcVar1 = (char *)work_buf; *pcVar1 != '\0'; pcVar1 = pcVar1 + 1) {
    read_asm_statement((uchar)*(undefined2 *)pcVar1);
  }
  return;
}


/* ---- read_asm_statement @ 12d6:091f  [inferred] ---- */
/* Name inferred from: E112 Assembler statement too long */

/* Name inferred from: E112 Assembler statement too long */

void read_asm_statement(uchar a1)

{
  if ((char *)asm_text_ptr < (char *)0x4ee0) {
    *asm_text_ptr = a1;
    asm_text_ptr = (char *)CONCAT22(asm_text_ptr._2_2_,(char *)asm_text_ptr + 1);
  }
  else if (a1 == '\0') {
    error(0x70);
  }
  return;
}

