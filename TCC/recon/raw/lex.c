/* lex.c - module in code segment 28ee of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- lex_init @ 28ee:0000  [verified] ---- */
/* Called by begin_compile: char_class_ptr = char_class, resets input pointers. */

/* Called by begin_compile: char_class_ptr = char_class, resets input pointers. */

void __cdecl16far lex_init(void)

{
  char_class_ptr = (undefined *)&char_class;
  tokbuf_ptr = (char *)work_buf;
  cur_file_source._2_2_ = 0;
  cur_file_source._0_2_ = (Source *)0x0;
  DAT_3420_503a = 0;
  warning_enabled = 0;
  macro_source_free._2_2_ = 0;
  macro_source_free._0_2_ = (Source *)0x0;
  return;
}


/* ---- unget_token @ 28ee:0031  [verified] ---- */
/* Sets token_pushed_back so next_token returns cur_token again. */

/* Sets token_pushed_back so next_token returns cur_token again. */

void __cdecl16far unget_token(void)

{
  token_pushed_back = 1;
  return;
}


/* ---- next_token @ 28ee:0037  [verified] ---- */
/* Returns the next token code. Honors unget_token(); reads chars from src_ptr..src_end (refill via srcfile_25ce_0418); dispatches on char_class[ch]: >0 = single-char token code, -32..0 = lex_class_jumptable. */

/* WARNING: Removing unreachable block (ram,0x0002915f) */
/* Returns the next token code. Honors unget_token(); reads chars from src_ptr..src_end (refill via
   srcfile_25ce_0418); dispatches on char_class[ch]: >0 = single-char token code, -32..0 =
   lex_class_jumptable. */

Token __cdecl16far next_token(void)

{
  Token TVar1;
  word wVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  uint local_6;
  int local_4;
  
  if (token_pushed_back != '\0') {
    token_pushed_back = 0;
    return cur_token;
  }
lex_case_space:
  pbVar3 = src_ptr;
  if ((byte *)src_ptr < (byte *)src_end) {
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
    local_6 = (uint)*pbVar3;
  }
  else {
    local_6 = source_getc_slow();
  }
LAB_28ee_0070:
  pbVar3 = src_ptr;
  TVar1 = char_class_ptr[local_6];
  uVar4 = (int)(char)TVar1 + 0x20;
  if (0x20 < uVar4) {
LAB_28ee_06e0:
    cur_token = TVar1;
    token_file = src_file_index;
    token_line = src_line;
    return TVar1;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar4 * 2 + 0x91)) {
  case 0x28f30:
    goto lex_case_space;
  case 0x28fb3:
    goto lex_case_ident;
  case 0x2905b:
    goto LAB_28ee_06e0;
  case 0x29070:
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 != 0xd) {
      if (uVar4 == 0x3f) {
        cur_token = TOK_QUESTION;
        token_file = src_file_index;
        token_line = src_line;
        return TOK_QUESTION;
      }
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      goto lex_case_illegal;
    }
    break;
  case 0x290e4:
lex_case_illegal:
    error(0x3a,local_6,local_6);
    goto lex_case_space;
  case 0x290f9:
    iVar5 = close_source_file(0);
    if (iVar5 == 0) {
      cur_token = TOK_EOF;
      return TOK_EOF;
    }
    goto lex_case_space;
  case 0x29110:
    if (line_mode != 0) {
      cur_token = TOK_NEWLINE;
      return TOK_NEWLINE;
    }
    lex_newline();
    iVar5 = pp_skip_space_getc(0x20);
    if (iVar5 != 0x23) goto LAB_28ee_01e0;
    pp_directive(1);
    goto lex_case_space;
  case 0x2913c:
    token_line = src_line;
    token_file = src_file_index;
    local_4 = scan_number((uchar)local_6);
    if (char_class_ptr == (undefined *)&char_class) goto LAB_28ee_0438;
    goto lex_case_space;
  case 0x2916c:
    token_line = src_line;
    token_file = src_file_index;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 != 0x2a) {
      if ((punct_double_token[5] != '\0') && (uVar4 == local_6)) {
        cur_token = punct_double_token[5];
        return punct_double_token[5];
      }
      if (uVar4 == 0x3d) {
        cur_token = punct_assign_token[5];
        return punct_assign_token[5];
      }
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      cur_token = punct_token[5];
      return punct_token[5];
    }
    goto LAB_28ee_0627;
  case 0x291d9:
    iVar5 = -(int)(char)TVar1;
    token_line = src_line;
    token_file = src_file_index;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if ((((uchar *)punct_double_token)[iVar5] != '\0') && (uVar4 == local_6)) {
      cur_token = ((uchar *)punct_double_token)[iVar5];
      return ((uchar *)punct_double_token)[iVar5];
    }
    if (uVar4 == 0x3d) {
      cur_token = ((uchar *)punct_assign_token)[iVar5];
      return ((uchar *)punct_assign_token)[iVar5];
    }
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    cur_token = ((uchar *)punct_token)[iVar5];
    return ((uchar *)punct_token)[iVar5];
  case 0x2924a:
    cur_token = TOK_STRING;
    token_file = src_file_index;
    token_line = src_line;
    return TOK_STRING;
  case 0x2925e:
    token_line = src_line;
    token_file = src_file_index;
    cur_token = lex_char_constant();
    return cur_token;
  case 0x29273:
    token_line = src_line;
    token_file = src_file_index;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 == 0x2d) {
      cur_token = TOK_DEC;
      return TOK_DEC;
    }
    if (uVar4 == 0x3d) {
      cur_token = TOK_SUB_ASSIGN;
      return TOK_SUB_ASSIGN;
    }
    if (uVar4 == 0x3e) {
      cur_token = TOK_ARROW;
      return TOK_ARROW;
    }
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    cur_token = TOK_MINUS;
    return TOK_MINUS;
  case 0x292d4:
    token_line = src_line;
    token_file = src_file_index;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    pbVar3 = src_ptr;
    if (char_class_ptr[uVar4] != -0xb) {
      if (uVar4 == 0x2e) {
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          uVar4 = (uint)*pbVar3;
        }
        else {
          uVar4 = source_getc_slow();
        }
        if (uVar4 == 0x2e) {
          cur_token = TOK_ELLIPSIS;
          return TOK_ELLIPSIS;
        }
        error(0x45);
      }
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      cur_token = TOK_DOT;
      return TOK_DOT;
    }
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    local_4 = scan_number('.');
LAB_28ee_0438:
    cur_token = convert_number(local_4);
    return cur_token;
  case 0x29370:
    token_line = src_line;
    token_file = src_file_index;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    pbVar3 = src_ptr;
    if (uVar4 == 0x3d) {
      cur_token = TOK_LE;
      return TOK_LE;
    }
    if (uVar4 != 0x3c) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      cur_token = TOK_LT;
      return TOK_LT;
    }
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 == 0x3d) {
      cur_token = TOK_SHL_ASSIGN;
      return TOK_SHL_ASSIGN;
    }
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    cur_token = TOK_SHL;
    return TOK_SHL;
  case 0x293f4:
    token_line = src_line;
    token_file = src_file_index;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    pbVar3 = src_ptr;
    if (uVar4 == 0x3d) {
      cur_token = TOK_GE;
      return TOK_GE;
    }
    if (uVar4 != 0x3e) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      cur_token = TOK_GT;
      return TOK_GT;
    }
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 == 0x3d) {
      cur_token = TOK_SHR_ASSIGN;
      return TOK_SHR_ASSIGN;
    }
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    cur_token = TOK_SHR;
    return TOK_SHR;
  case 0x29478:
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 != 0xd) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      tokbuf_putc_escaped('\\');
      goto lex_case_space;
    }
    break;
  case 0x294af:
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      local_6 = (uint)*pbVar3;
    }
    else {
      local_6 = source_getc_slow();
    }
    if (local_6 != 0xd) goto override_jmp_28ee_008c_case_6;
    break;
  case 0x294d7:
override_jmp_28ee_008c_case_6:
    tokbuf_putc_escaped((uchar)local_6);
    goto lex_case_space;
  case 0x294e2:
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 == 0x2a) {
LAB_28ee_0627:
      skip_comment();
    }
    else {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      tokbuf_putc_escaped('/');
    }
    goto lex_case_space;
  case 0x2951e:
    iVar5 = scan_quoted_text(local_6,0x28ee,0x13d5,1);
    goto joined_r0x00029550;
  case 0x2953b:
    iVar5 = scan_quoted_text(local_6,0x28ee,0x13d5,0);
joined_r0x00029550:
    if (iVar5 == 0) {
      cur_token = TOK_NEWLINE;
      return TOK_NEWLINE;
    }
    goto lex_case_space;
  case 0x2955c:
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar4 = (uint)*pbVar3;
    }
    else {
      uVar4 = source_getc_slow();
    }
    if (uVar4 == 0x23) {
      for (; ((char *)work_buf < tokbuf_ptr && (tokbuf_ptr[-1] == ' '));
          tokbuf_ptr = tokbuf_ptr + -1) {
      }
      tokbuf_putc(0xfe);
      pp_skip_space_getc(0x20);
    }
    else {
      tokbuf_putc(0xfd);
      pp_skip_space_getc(uVar4);
    }
    goto LAB_28ee_01e0;
  }
  lex_newline();
  pbVar3 = src_ptr;
  if ((byte *)src_ptr < (byte *)src_end) {
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
    uVar4 = (uint)*pbVar3;
  }
  else {
    uVar4 = source_getc_slow();
  }
  if (uVar4 != 10) {
LAB_28ee_01e0:
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
  }
  goto lex_case_space;
lex_case_ident:
  token_line = src_line;
  token_file = src_file_index;
  scan_identifier((uchar)local_6);
  if (tokbuf_ptr < (char *)work_buf + 0xfff + -(int)(char)opt_ident_length) {
    tokbuf_ptr[(char)opt_ident_length] = '\0';
  }
  if (char_class_ptr == (undefined *)0x31ac) {
    cur_token = TOK_IDENT;
    return TOK_IDENT;
  }
  local_6 = lookup_identifier();
  if ((int)local_6 < 0) {
    ident_is_disabled_macro = (int)local_6 < -1;
    if (char_class_ptr != (undefined *)0x32ac) {
      token_value._2_2_ = (undefined2)((ulong)cur_ident >> 0x10);
      token_value._0_2_ = &((Ident *)cur_ident)->name;
      wVar2 = ((Ident *)cur_ident)->value;
      if (wVar2 != 0) {
        local_6._0_1_ = (Token)wVar2;
        cur_token = (Token)local_6;
        return (Token)local_6;
      }
    }
    cur_token = TOK_IDENT;
    return TOK_IDENT;
  }
  goto LAB_28ee_0070;
}


/* ---- pp_read_line_text @ 28ee:06e5  [inferred] ---- */
/* Reads the rest of the directive line into the token buffer (work_buf) with line_mode set, replacing each parameter name by its index (macro_param_index). Used by #define, #include and #line. mode selects the character-class table (0 = 3420:31AC, else 32AC). Error E43 if longer than 4 KB. */

/* Reads the rest of the directive line into the token buffer (work_buf) with line_mode set,
   replacing each parameter name by its index (macro_param_index). Used by #define, #include and
   #line. mode selects the character-class table (0 = 3420:31AC, else 32AC). Error E43 if longer
   than 4 KB. */

void __stdcall16far pp_read_line_text(MacroArg *params,int mode)

{
  Token TVar1;
  int iVar2;
  uint uVar3;
  
  if (mode == 0) {
    char_class_ptr = (undefined *)0x31ac;
  }
  else {
    char_class_ptr = (undefined *)0x32ac;
  }
  *tokbuf_ptr = '\0';
  line_mode = 1;
  do {
    while( true ) {
      TVar1 = next_token();
      if (TVar1 == TOK_EOF) goto LAB_28ee_0750;
      if (TVar1 != TOK_IDENT) break;
      iVar2 = macro_param_index(params);
      if (iVar2 == 0) {
        uVar3 = strlen((char *)CONCAT22(0x3420,tokbuf_ptr));
        tokbuf_ptr = tokbuf_ptr + uVar3;
      }
      else {
        tokbuf_putc((char)iVar2 + 0x80);
      }
    }
  } while (TVar1 != TOK_NEWLINE);
  src_ptr._0_2_ = (byte *)src_ptr + -1;
LAB_28ee_0750:
  char_class_ptr = (undefined *)&char_class;
  if ((char *)work_buf + 0xffe < tokbuf_ptr) {
    error(0x2b);
  }
  line_mode = 0;
  tokbuf_ptr = (char *)work_buf;
  return;
}


/* ---- lex_read_macro_arg_text @ 28ee:077f  [inferred] ---- */
/* Reads raw text for macro processing with the macro char class table (3420:32AC); E43 Macro expansion too long. */

/* Reads raw text for macro processing with the macro char class table (3420:32AC); E43 Macro
   expansion too long. */

uchar __cdecl16far lex_read_macro_arg_text(void)

{
  char *pcVar1;
  undefined2 uVar2;
  Token TVar3;
  uint uVar4;
  int iVar5;
  uchar uVar6;
  char *dest;
  char *src;
  
  pcVar1 = tokbuf_ptr;
  *tokbuf_ptr = '\0';
  uVar2 = char_class_ptr;
  char_class_ptr = 0x32ac;
  iVar5 = 0;
  do {
    while (TVar3 = next_token(), TVar3 != TOK_RPAREN) {
      if (TVar3 < TOK_LBRACKET) {
        if (TVar3 == TOK_EOF) {
          uVar6 = '\x1a';
LAB_28ee_083c:
          if ((char *)work_buf + 0xffe < tokbuf_ptr) {
            error(0x2b);
          }
          char_class_ptr = uVar2;
          tokbuf_ptr = pcVar1;
          return uVar6;
        }
        if (TVar3 == TOK_LPAREN) {
          iVar5 = iVar5 + 1;
          tokbuf_putc_escaped('(');
        }
      }
      else if (TVar3 == TOK_COMMA) {
        if (iVar5 < 1) {
          uVar6 = ',';
          goto LAB_28ee_083c;
        }
        tokbuf_putc_escaped(',');
      }
      else if (TVar3 == TOK_IDENT) {
        if (ident_is_disabled_macro != '\0') {
          src = (char *)CONCAT22(0x3420,tokbuf_ptr);
          dest = (char *)CONCAT22(0x3420,tokbuf_ptr + 1);
          uVar4 = strlen((char *)CONCAT22(0x3420,tokbuf_ptr));
          movmem(src,dest,uVar4 + 1);
          *tokbuf_ptr = -4;
          tokbuf_ptr = tokbuf_ptr + 1;
        }
        uVar4 = strlen((char *)CONCAT22(0x3420,tokbuf_ptr));
        tokbuf_ptr = tokbuf_ptr + uVar4;
      }
    }
    if (iVar5 < 1) {
      uVar6 = ')';
      goto LAB_28ee_083c;
    }
    iVar5 = iVar5 + -1;
    tokbuf_putc_escaped(')');
  } while( true );
}


/* ---- lex_newline @ 28ee:0869  [verified] ---- */
/* Increments the source line counter (3420:74A4). */

/* Increments the source line counter (3420:74A4). */

void __cdecl16far lex_newline(void)

{
  src_line = src_line + 1;
  return;
}


/* ---- scan_identifier @ 28ee:086e  [] ---- */
/* Copies an identifier into the token buffer (3420:50FE...). */

/* Copies an identifier into the token buffer (3420:50FE...). */

int __stdcall16far scan_identifier(uchar a1)

{
  byte *pbVar1;
  byte *pbVar2;
  ulong uVar3;
  char *pcVar4;
  char cVar5;
  uint uVar6;
  int iVar7;
  byte *pbVar8;
  byte *pbVar9;
  
  pcVar4 = tokbuf_ptr;
  _a1 = (uint)a1;
  pbVar9 = (byte *)tokbuf_ptr;
  do {
    if (pbVar9 < (char *)work_buf + 0xfff) {
      pbVar1 = pbVar9;
      pbVar9 = pbVar9 + 1;
      *pbVar1 = (byte)_a1;
    }
    uVar3 = (ulong)src_ptr >> 0x10;
    pbVar8 = (byte *)src_ptr;
    for (iVar7 = (int)(byte *)src_end - (int)pbVar8; iVar7 != 0; iVar7 = iVar7 + -1) {
      pbVar1 = pbVar8;
      pbVar8 = pbVar8 + 1;
      uVar6 = 0;
      if ((*(char *)ZEXT24((undefined *)&char_class + *pbVar1) != -10) &&
         (*(char *)ZEXT24((undefined *)&char_class + *pbVar1) != -0xb)) goto LAB_28ee_08cf;
      if (pbVar9 < (char *)work_buf + 0xfff) {
        pbVar2 = pbVar9;
        pbVar9 = pbVar9 + 1;
        *pbVar2 = *pbVar1;
      }
    }
    _a1 = source_getc_slow();
    cVar5 = *(char *)ZEXT24((undefined *)&char_class + (_a1 & 0xff));
    uVar6 = CONCAT11((char)(_a1 >> 8),cVar5);
  } while ((cVar5 == -10) || (cVar5 == -0xb));
  pbVar8 = (byte *)src_ptr;
LAB_28ee_08cf:
  src_ptr = (byte *)CONCAT22(src_ptr._2_2_,pbVar8 + -1);
  *pbVar9 = 0;
  tokbuf_ptr = pcVar4;
  return uVar6 & 0xff00;
}


/* ---- lookup_identifier @ 28ee:08e3  [] ---- */
/* Built-in macro / macro / keyword lookup for the scanned identifier; <0 => symbol entry in 3420:501E (keyword token at +8). */

/* Built-in macro / macro / keyword lookup for the scanned identifier; <0 => symbol entry in
   3420:501E (keyword token at +8). */

int __cdecl16far lookup_identifier(void)

{
  byte *pbVar1;
  uchar uVar2;
  int iVar3;
  uint uVar4;
  Ident *pIVar5;
  
  uVar2 = no_expand_next;
  no_expand_next = '\0';
  if (uVar2 != '\0') {
    pIVar5 = intern_name((char *)CONCAT22(0x3420,tokbuf_ptr),0);
LAB_28ee_0a82:
    uVar4 = 0xfffe;
    goto LAB_28ee_0a85;
  }
  iVar3 = expand_builtin_macro((char *)CONCAT22(0x3420,tokbuf_ptr));
  pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
  if (4 < iVar3 - 1U) {
    if (line_mode != 0) {
      iVar3 = strcmp((char *)CONCAT22(0x3420,tokbuf_ptr),s_defined_3420_33ac);
      if (iVar3 == 0) {
        uVar4 = pp_expr_primary();
        pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
        goto LAB_28ee_0a85;
      }
    }
    iVar3 = lookup_macro_for_token();
    pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
    if (iVar3 != 0) {
      iVar3 = expand_macro_call();
      pbVar1 = src_ptr;
      pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
      if (iVar3 == 0) {
        uVar4 = 0xffff;
      }
      else {
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          uVar4 = (uint)*pbVar1;
        }
        else {
          uVar4 = source_getc_slow();
        }
        pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
      }
      goto LAB_28ee_0a85;
    }
    goto LAB_28ee_0a82;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)((iVar3 - 1U) * 2 + 0x926)) {
  case 170000:
    pending_string._2_2_ = (undefined2)((ulong)cur_file_name >> 0x10);
    pending_string._0_2_ = (char *)cur_file_name;
    goto LAB_28ee_0a28;
  case 0x2981f:
    __itoa10_far();
    push_string_source(ident_buf + 1);
    pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
    uVar4 = (uint)ident_buf[0];
    goto LAB_28ee_0a85;
  case 0x2983e:
    uVar4 = 0x31;
    goto LAB_28ee_0a85;
  case 0x29844:
    movmem((char *)CONCAT22(0x3420,(char *)s__JanFebMarAprMayJunJulAugSepOctN_3420_2ffd + 1 +
                                   (compile_date.da_mon + -1) * 3),ident_buf,3);
    ident_buf[3] = ' ';
    ident_buf[4] = compile_date.da_day / '\n' + '0';
    ident_buf[5] = compile_date.da_day % '\n' + '0';
    ident_buf[6] = ' ';
    __itoa10_far();
    break;
  case 0x29898:
    ident_buf[0] = compile_time.ti_hour / 10 + 0x30;
    ident_buf[1] = compile_time.ti_hour % 10 + 0x30;
    ident_buf[2] = ':';
    ident_buf[3] = compile_time.ti_min / 10 + 0x30;
    ident_buf[4] = compile_time.ti_min % 10 + 0x30;
    ident_buf[5] = ':';
    ident_buf[6] = compile_time.ti_sec / 10 + 0x30;
    ident_buf[7] = compile_time.ti_sec % 10 + 0x30;
    ident_buf[8] = '\0';
  }
  pending_string._2_2_ = 0x3420;
  pending_string._0_2_ = (char *)ident_buf;
LAB_28ee_0a28:
  pIVar5 = (Ident *)CONCAT22(cur_ident._2_2_,(Ident *)cur_ident);
  uVar4 = 0x22;
LAB_28ee_0a85:
  cur_ident._2_2_ = (undefined2)((ulong)pIVar5 >> 0x10);
  cur_ident._0_2_ = (Ident *)pIVar5;
  return uVar4;
}


/* ---- pp_expr_primary @ 28ee:0a87  [inferred] ---- */
/* Name inferred from: E59 Expression syntax (in #if) */

/* Name inferred from: E59 Expression syntax (in #if) */

int __cdecl16near pp_expr_primary(void)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  int local_4;
  
  local_4 = pp_skip_space_getc(0x20);
  if (local_4 != 0x1a) {
    if (local_4 == 0x28) {
      bVar1 = true;
      local_4 = pp_skip_space_getc(0x20);
      if (local_4 == 0x1a) goto LAB_28ee_0ac7;
    }
    else {
      bVar1 = false;
    }
    pcVar2 = tokbuf_ptr;
    if (((undefined *)&char_class)[local_4] == -10) {
      scan_identifier((uchar)local_4);
      tokbuf_ptr = pcVar2;
      if ((bVar1) && (iVar3 = pp_skip_space_getc(0x20), iVar3 != 0x29)) {
        error(0x3b);
        src_ptr._0_2_ = (byte *)src_ptr + -1;
      }
      iVar3 = is_macro_defined((char *)CONCAT22(0x3420,pcVar2));
      if (iVar3 == 0) {
        return 0x30;
      }
      return 0x31;
    }
  }
LAB_28ee_0ac7:
  error(0x3b);
  return 0x30;
}


/* ---- scan_number @ 28ee:0b20  [] ---- */
/* Copies a numeric literal into the token buffer and returns its radix (8/10/16, 0 for floating). */

/* WARNING: Removing unreachable block (ram,0x00029b38) */
/* WARNING: Removing unreachable block (ram,0x00029c38) */
/* Copies a numeric literal into the token buffer and returns its radix (8/10/16, 0 for floating).
    */

int scan_number(uchar a1)

{
  bool bVar1;
  bool bVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  
  bVar2 = false;
  bVar1 = false;
  if (a1 == '0') {
    tokbuf_putc_escaped('0');
    pbVar3 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      a1 = *pbVar3;
    }
    else {
      iVar4 = source_getc_slow();
      a1 = (uchar)iVar4;
    }
    if ((a1 == 0x78) || (a1 == 0x58)) {
      tokbuf_putc_escaped(a1);
      pbVar3 = src_ptr;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        a1 = *pbVar3;
      }
      else {
        iVar4 = source_getc_slow();
        a1 = (uchar)iVar4;
      }
      iVar4 = 0x10;
    }
    else {
      iVar4 = 8;
    }
  }
  else {
    iVar4 = 10;
  }
  while ((int)(char)a1 - 0x2eU < 0x48) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(((int)(char)a1 - 0x2eU) * 2 + 0xbb2)) {
    case 0x29b22:
      if ((iVar4 != 8) || (char_class_ptr != (undefined *)&char_class)) break;
      error(0x3c);
      goto LAB_28ee_0e54;
    case 0x29b50:
      if (char_class_ptr == (undefined *)&char_class) {
        if (bVar2) {
          error(0x66);
        }
        if (bVar1) {
          error(0x67);
        }
      }
      bVar2 = true;
      iVar4 = 0;
      break;
    case 0x29b8c:
      if (iVar4 != 0x10) {
        if ((char_class_ptr == (undefined *)&char_class) && (bVar1)) {
          error(0x68);
        }
        bVar1 = true;
        iVar4 = 0;
        tokbuf_putc_escaped(a1);
        pbVar3 = src_ptr;
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          a1 = *pbVar3;
        }
        else {
          iVar5 = source_getc_slow();
          a1 = (uchar)iVar5;
        }
        if ((a1 == 0x2d) || (a1 == 0x2b)) {
          tokbuf_putc_escaped(a1);
          pbVar3 = src_ptr;
          if ((byte *)src_ptr < (byte *)src_end) {
            src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
            a1 = *pbVar3;
          }
          else {
            iVar5 = source_getc_slow();
            a1 = (uchar)iVar5;
          }
        }
        if (((undefined *)&char_class)[(char)a1] != -0xb) {
          if (char_class_ptr == (undefined *)&char_class) {
            error(0x69);
          }
          goto LAB_28ee_0e3a;
        }
      }
      break;
    case 0x29c50:
      if (iVar4 != 0x10) goto LAB_28ee_0e47;
      break;
    case 0x29c58:
      tokbuf_putc_escaped(a1);
      if (iVar4 == 0x10) goto LAB_28ee_0e54;
      token_num_kind = 0xc;
      goto LAB_28ee_0e43;
    case 0x29c70:
      tokbuf_putc_escaped(a1);
      pbVar3 = src_ptr;
      if ((!bVar2) && (!bVar1)) {
        token_num_kind = 8;
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          a1 = *pbVar3;
        }
        else {
          iVar5 = source_getc_slow();
          a1 = (uchar)iVar5;
        }
        if ((a1 == 0x75) || (a1 == 0x55)) goto LAB_28ee_0e21;
        goto LAB_28ee_0dd9;
      }
      token_num_kind = 0xe;
      goto LAB_28ee_0e43;
    case 0x29cc0:
      if ((bVar2) || (bVar1)) goto LAB_28ee_0e3a;
      tokbuf_putc_escaped(a1);
      pbVar3 = src_ptr;
      token_num_kind = 6;
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        a1 = *pbVar3;
      }
      else {
        iVar5 = source_getc_slow();
        a1 = (uchar)iVar5;
      }
      if ((a1 == 0x6c) || (a1 == 0x4c)) {
LAB_28ee_0e21:
        token_num_kind = 9;
        tokbuf_putc_escaped(a1);
      }
      else {
LAB_28ee_0dd9:
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
      }
      goto LAB_28ee_0e75;
    case 0x29d10:
      goto override_jmp_28ee_0bad_case_1;
    }
    tokbuf_putc_escaped(a1);
LAB_28ee_0e54:
    pbVar3 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      a1 = *pbVar3;
    }
    else {
      iVar5 = source_getc_slow();
      a1 = (uchar)iVar5;
    }
  }
override_jmp_28ee_0bad_case_1:
  if ((bVar2) || (bVar1)) {
LAB_28ee_0e3a:
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    token_num_kind = 0xd;
LAB_28ee_0e43:
    iVar4 = 0;
  }
  else {
LAB_28ee_0e47:
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
    token_num_kind = 5;
  }
LAB_28ee_0e75:
  return iVar4;
}


/* ---- convert_number @ 28ee:0e7d  [verified] ---- */
/* Converts the scanned digits (buffer 3420:50FE) in the given radix; radix 0 = floating (__ld_scan). Returns TOK_INTCONST or TOK_FLOATCONST; W169 Constant is long. Verified. */

/* WARNING: Type propagation algorithm not settling */
/* Converts the scanned digits (buffer 3420:50FE) in the given radix; radix 0 = floating
   (__ld_scan). Returns TOK_INTCONST or TOK_FLOATCONST; W169 Constant is long. Verified. */

uchar convert_number(int a1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  
  tokbuf_ptr = (char *)work_buf;
  if (a1 == 0) {
    __ld_scan((long *)&token_value,0x3420,(char *)work_buf,0x3420);
    return '1';
  }
  token_value._2_2_ = 0;
  token_value._0_2_ = 0;
  if (a1 == 0x10) {
    pcVar5 = (char *)work_buf + 2;
  }
  else {
    pcVar5 = (char *)work_buf;
  }
  while (((*pcVar5 != '\0' && (iVar2 = tolower((int)*pcVar5), iVar2 != 0x6c)) && (iVar2 != 0x75))) {
    if (((undefined *)&char_class)[iVar2] == -10) {
      uVar4 = iVar2 - 0x57;
    }
    else {
      uVar4 = iVar2 - 0x30;
    }
    iVar2 = a1 >> 0xf;
    uVar3 = F_LXMUL_();
    token_value._0_2_ = uVar3 + uVar4;
    token_value._2_2_ = iVar2 + ((int)uVar4 >> 0xf) + (uint)CARRY2(uVar3,uVar4);
    pcVar5 = pcVar5 + 1;
  }
  bVar1 = token_num_kind;
  if (token_num_kind == 5) {
    if (a1 == 10) {
      if ((token_value._2_2_ <= int_kind_limits[7].max._2_2_) &&
         ((token_value._2_2_ != int_kind_limits[7].max._2_2_ ||
          ((uint)token_value <= (uint)int_kind_limits[7].max)))) {
        if ((token_value._2_2_ < int_kind_limits[4].max._2_2_) ||
           ((token_value._2_2_ <= int_kind_limits[4].max._2_2_ &&
            ((uint)token_value <= (uint)int_kind_limits[4].max)))) goto LAB_28ee_0ff1;
LAB_28ee_0f9d:
        token_num_kind = 8;
        goto LAB_28ee_0ff1;
      }
    }
    else if ((token_value._2_2_ <= int_kind_limits[7].max._2_2_) &&
            ((token_value._2_2_ != int_kind_limits[7].max._2_2_ ||
             ((uint)token_value <= (uint)int_kind_limits[7].max)))) {
      if ((token_value._2_2_ < int_kind_limits[5].max._2_2_) ||
         ((token_value._2_2_ <= int_kind_limits[5].max._2_2_ &&
          ((uint)token_value <= (uint)int_kind_limits[5].max)))) {
        if ((int_kind_limits[4].max._2_2_ <= token_value._2_2_) &&
           ((int_kind_limits[4].max._2_2_ < token_value._2_2_ ||
            ((uint)int_kind_limits[4].max < (uint)token_value)))) {
          token_num_kind = 6;
        }
        goto LAB_28ee_0ff1;
      }
      goto LAB_28ee_0f9d;
    }
  }
  else {
    uVar4 = (uint)int_kind_limits[5].max;
    uVar3 = int_kind_limits[5].max._2_2_;
    if ((((token_num_kind != 6) &&
         (uVar4 = (uint)int_kind_limits[7].max, uVar3 = int_kind_limits[7].max._2_2_,
         token_num_kind != 8)) || (token_value._2_2_ < uVar3)) ||
       ((token_value._2_2_ <= uVar3 && ((uint)token_value <= uVar4)))) goto LAB_28ee_0ff1;
  }
  token_num_kind = 9;
LAB_28ee_0ff1:
  if (('\a' < (char)token_num_kind) && ((char)bVar1 < '\b')) {
    warning(0xa9);
  }
  return '0';
}


/* ---- lex_char_constant @ 28ee:1011  [verified] ---- */
/* Reads a character constant (up to 2 chars) -> TOK_INTCONST. E110 Character constant too long. Verified. */

/* Reads a character constant (up to 2 chars) -> TOK_INTCONST. E110 Character constant too long.
   Verified. */

uchar __cdecl16near lex_char_constant(void)

{
  int iVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 local_8;
  uint local_6;
  int local_4;
  
  local_6 = 0;
  iVar2 = 0;
  while( true ) {
    iVar1 = lex_literal_char('\'');
    if (iVar1 == -1) break;
    if (iVar2 < 2) {
      local_8 = (undefined1)iVar1;
      *(undefined1 *)((int)&local_6 + iVar2) = local_8;
    }
    iVar2 = iVar2 + 1;
  }
  if (2 < iVar2) {
    error(0x6e);
  }
  if (iVar2 == 1) {
    if (opt_unsigned_char == 0) {
      local_6 = (uint)(char)local_6;
      local_4 = (int)local_6 >> 0xf;
    }
    else {
      local_6 = local_6 & 0xff;
      local_4 = 0;
    }
  }
  token_value = truncate_to_kind((void *)(long)(int)local_6,5);
  token_num_kind = 5;
  return '0';
}


/* ---- lex_literal_char @ 28ee:1094  [verified] ---- */
/* Reads one character or escape sequence inside a '...' or "..." literal (arg = closing quote); returns -1 at the quote. E147 / W192 for too-large escapes. Verified via lex_char_constant. */

/* WARNING: Switch with 1 destination removed at 0x0002a030 */
/* Reads one character or escape sequence inside a '...' or "..." literal (arg = closing quote);
   returns -1 at the quote. E147 / W192 for too-large escapes. Verified via lex_char_constant. */

int lex_literal_char(uchar a1)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int local_4;
  
LAB_28ee_109c:
  do {
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar2 = (uint)*pbVar1;
    }
    else {
      uVar2 = source_getc_slow();
    }
    pbVar1 = src_ptr;
    if ((uVar2 == 0x1a) || (uVar2 == 0xd)) goto LAB_28ee_11a1;
    if ((int)(char)a1 == uVar2) {
      return -1;
    }
  } while (uVar2 == 10);
  if (uVar2 != 0x5c) {
    return uVar2;
  }
  if ((byte *)src_ptr < (byte *)src_end) {
    src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
    uVar2 = (uint)*pbVar1;
  }
  else {
    uVar2 = source_getc_slow();
  }
  pbVar1 = src_ptr;
  if (uVar2 != 0x37) {
    if (0x37 < (int)uVar2) {
      if (0x17 < uVar2 - 0x61) {
LAB_28ee_1317:
        return uVar2;
      }
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((uVar2 - 0x61) * 2 + 0x1171)) {
      case 0x2a08a:
        return 7;
      case 0x2a090:
        return 9;
      case 0x2a096:
        return 10;
      case 0x2a09c:
        return 8;
      case 0x2a0a2:
        return 0xd;
      case 0x2a0a8:
        return 0xc;
      case 0x2a0ae:
        return 0xb;
      case 0x2a0b4:
        if ((byte *)src_ptr < (byte *)src_end) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
          uVar2 = (uint)*pbVar1;
        }
        else {
          uVar2 = source_getc_slow();
        }
        if ((((undefined *)&_ctype_plus1)[uVar2] & 0x12) == 0) {
          src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
          return 0x78;
        }
        uVar4 = 0;
        local_4 = 1;
        while( true ) {
          if ((((undefined *)&_ctype_plus1)[uVar2] & 2) == 0) {
            iVar3 = tolower(uVar2);
            iVar3 = iVar3 + -0x57;
          }
          else {
            iVar3 = uVar2 - 0x30;
          }
          uVar4 = uVar4 * 0x10 + iVar3;
          if ((int_kind_limits[1].max._2_2_ <= (int)uVar4 >> 0xf) &&
             ((int_kind_limits[1].max._2_2_ < (int)uVar4 >> 0xf ||
              ((uint)int_kind_limits[1].max < uVar4)))) {
            cur_line = src_line;
            error(0x93);
            uVar4 = 0;
          }
          pbVar1 = src_ptr;
          if ((byte *)src_ptr < (byte *)src_end) {
            src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
            uVar2 = (uint)*pbVar1;
          }
          else {
            uVar2 = source_getc_slow();
          }
          if ((((undefined *)&_ctype_plus1)[uVar2] & 0x12) == 0) break;
          local_4 = local_4 + 1;
        }
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
        if (local_4 < 3) {
          return uVar4;
        }
        break;
      case 0x2a1f5:
        goto LAB_28ee_1317;
      }
      goto LAB_28ee_1301;
    }
    if (uVar2 != 0x32) {
      if ((int)uVar2 < 0x33) {
        if (uVar2 != 0x30) {
          if ((int)uVar2 < 0x31) {
            if (uVar2 != 0xd) {
              if (uVar2 != 0x1a) {
                return uVar2;
              }
LAB_28ee_11a1:
              error_unterminated_literal();
              return -1;
            }
            lex_newline();
            goto LAB_28ee_109c;
          }
          if (uVar2 != 0x31) {
            return uVar2;
          }
        }
      }
      else if (3 < uVar2 - 0x33) {
        return uVar2;
      }
    }
  }
  uVar4 = 0;
  local_4 = 0;
  while( true ) {
    uVar4 = (uVar4 * 8 + uVar2) - 0x30;
    if ((int_kind_limits[1].max._2_2_ <= (int)uVar4 >> 0xf) &&
       ((int_kind_limits[1].max._2_2_ < (int)uVar4 >> 0xf || ((uint)int_kind_limits[1].max < uVar4))
       )) {
      cur_line = src_line;
      error(0x93);
      uVar4 = 0;
    }
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar2 = (uint)*pbVar1;
    }
    else {
      uVar2 = source_getc_slow();
    }
    if (((int)uVar2 < 0x30) || (0x37 < (int)uVar2)) break;
    local_4 = local_4 + 1;
  }
  src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
  if (local_4 < 4) {
    return uVar4;
  }
LAB_28ee_1301:
  warning(0xc0);
  return uVar4;
}


/* ---- error_unterminated_literal @ 28ee:131f  [inferred] ---- */
/* E111 Unterminated string or character constant. */

/* E111 Unterminated string or character constant. */

void __cdecl16near error_unterminated_literal(void)

{
  error(0x6f);
  return;
}


/* ---- read_string_literal @ 28ee:132b  [] ---- */
/* Reads the body of a string literal via lex_literal_char. */

/* Reads the body of a string literal via lex_literal_char. */

void __stdcall16far read_string_literal(int a1)

{
  int a1_00;
  byte *local_6;
  
  token_value._0_2_ = 0;
  if (pending_string == (char *)0x0) {
    while( true ) {
      a1_00 = lex_literal_char('\"');
      if (a1_00 == -1) break;
      token_value._0_2_ = (int)token_value + 1;
      if (a1 != 0) {
        data_emit_byte(a1_00);
      }
    }
  }
  else {
    local_6 = (byte *)pending_string;
    while (*local_6 != 0) {
      if ((*local_6 != 0xfc) && (token_value._0_2_ = (int)token_value + 1, a1 != 0)) {
        data_emit_byte((uint)*local_6);
      }
      local_6 = (byte *)CONCAT22(local_6._2_2_,(byte *)local_6 + 1);
    }
    pending_string = (char *)0x0;
  }
  return;
}


/* ---- tokbuf_putc @ 28ee:13ac  [verified] ---- */
/* Appends a byte to the token buffer and NUL-terminates it. */

/* Appends a byte to the token buffer and NUL-terminates it. */

void tokbuf_putc(uchar a1)

{
  if (tokbuf_ptr < (char *)work_buf + 0xfff) {
    *tokbuf_ptr = a1;
    tokbuf_ptr = tokbuf_ptr + 1;
  }
  *tokbuf_ptr = '\0';
  return;
}


/* ---- tokbuf_putc_escaped @ 28ee:13d5  [verified] ---- */
/* Appends a byte to the token buffer, prefixing bytes >= 0x80 with 0xFF. */

/* Appends a byte to the token buffer, prefixing bytes >= 0x80 with 0xFF. */

void __stdcall16far tokbuf_putc_escaped(uchar a1)

{
  if (tokbuf_ptr < (char *)work_buf + 0xffe) {
    if ((a1 & 0x80) != 0) {
      *tokbuf_ptr = -1;
      tokbuf_ptr = tokbuf_ptr + 1;
    }
    *tokbuf_ptr = a1;
    tokbuf_ptr = tokbuf_ptr + 1;
  }
  *tokbuf_ptr = '\0';
  return;
}

