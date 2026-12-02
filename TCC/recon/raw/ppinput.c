/* ppinput.c - module in code segment 25ad of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- ppinput_nop @ 25ad:000b  [verified] ---- */
/* Empty function. */

/* Empty function. */

void __stdcall16far ppinput_nop(int a1)

{
  return;
}


/* ---- pp_skip_space_getc @ 25ad:0012  [verified] ---- */
/* Skips blanks and comments, returns the next character. */

/* Skips blanks and comments, returns the next character. */

int __stdcall16far pp_skip_space_getc(int a1)

{
  byte *pbVar1;
  uint uVar2;
  
  do {
    pbVar1 = src_ptr;
    if (a1 == 0x2f) {
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar2 = (uint)*pbVar1;
      }
      else {
        uVar2 = source_getc_slow();
      }
      if (uVar2 != 0x2a) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
        return 0x2f;
      }
      skip_comment();
    }
    else if ((((a1 != 0x20) && (a1 != 10)) && (a1 != 9)) && (a1 != 0xb)) {
      return a1;
    }
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      a1 = (int)*pbVar1;
    }
    else {
      a1 = source_getc_slow();
    }
  } while( true );
}


/* ---- pp_skip_to_eol @ 25ad:008f  [verified] ---- */
/* Skips to end of line (comments and strings respected); counts lines. */

/* Skips to end of line (comments and strings respected); counts lines. */

void __stdcall16far pp_skip_to_eol(int a1)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  char *a2;
  char *pcVar4;
  
  a2 = (char *)0x25ad;
  while( true ) {
    pbVar1 = src_ptr;
    if ((a1 == 0x1a) || (a1 == 0xd)) break;
    if (a1 == 0x2f) {
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar2 = (uint)*pbVar1;
      }
      else {
        a2 = (char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13;
        uVar2 = source_getc_slow();
      }
      if (uVar2 == 0x2a) {
        skip_comment();
        pcVar4 = (char *)0x25ad;
      }
      else {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
        pcVar4 = a2;
      }
    }
    else if (a1 == 0x5c) {
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar2 = (uint)*pbVar1;
      }
      else {
        a2 = (char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13;
        uVar2 = source_getc_slow();
      }
      pcVar4 = a2;
      if (uVar2 == 0xd) {
        lex_newline();
        pcVar4 = (char *)s_Syntax_is__TCC___options___file__3420_261e + 0x2d0;
      }
    }
    else if ((a1 == 0x22) || (pcVar4 = a2, a1 == 0x27)) {
      pcVar4 = (char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13;
      iVar3 = scan_quoted_text(a1,(int)a2,0xb,0);
      if (iVar3 == 0) {
        return;
      }
    }
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      a1 = (int)*pbVar1;
    }
    else {
      pcVar4 = (char *)s_Turbo_C_Version_2_0_Copyright__c_3420_25bb + 0x13;
      a1 = source_getc_slow();
    }
    a2 = pcVar4;
  }
  src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
  return;
}


/* ---- skip_comment @ 25ad:0150  [inferred] ---- */
/* Name inferred from: E57 Unexpected end of file in comment */

/* Name inferred from: E57 Unexpected end of file in comment */

void __cdecl16far skip_comment(void)

{
  byte *pbVar1;
  word wVar2;
  uint uVar3;
  int iVar4;
  
  wVar2 = src_line;
  iVar4 = 0;
LAB_25ad_0160:
  do {
    pbVar1 = src_ptr;
    if ((byte *)src_ptr < (byte *)src_end) {
      src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
      uVar3 = (uint)*pbVar1;
    }
    else {
      uVar3 = source_getc_slow();
    }
    do {
      pbVar1 = src_ptr;
      if (uVar3 == 0x1a) {
        error(0x39,wVar2);
        return;
      }
      if (uVar3 == 0xd) {
        lex_newline();
        goto LAB_25ad_0160;
      }
      if ((uVar3 != 0x2f) || (opt_nested_comments == 0)) {
        if (uVar3 == 0x2a) {
          if ((byte *)src_ptr < (byte *)src_end) {
            src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
            uVar3 = (uint)*pbVar1;
          }
          else {
            uVar3 = source_getc_slow();
          }
          if (uVar3 == 0x2f) {
            iVar4 = iVar4 + -1;
            if (iVar4 < 0) {
              return;
            }
          }
          else {
            src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + -1);
          }
        }
        goto LAB_25ad_0160;
      }
      if ((byte *)src_ptr < (byte *)src_end) {
        src_ptr = (byte *)CONCAT22(src_ptr._2_2_,(byte *)src_ptr + 1);
        uVar3 = (uint)*pbVar1;
      }
      else {
        uVar3 = source_getc_slow();
      }
    } while (uVar3 != 0x2a);
    iVar4 = iVar4 + 1;
  } while( true );
}

