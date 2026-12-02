/* message.c - module in code segment 208b of TCC.EXE (raw Ghidra output) */

#include "../src/tcc.h"

/* ---- report_message @ 208b:0001  [] ---- */
/* Prints 'Kind file line: <msg_table[msgno]> in function f'. Message table: near pointers at 3420:33F6. */

/* Prints 'Kind file line: <msg_table[msgno]> in function f'. Message table: near pointers at
   3420:33F6. */

void report_message(char *kind,void *args,int msgno)

{
  printf(kind);
  if ((int)cur_file_name != 0 || cur_file_name._2_2_ != 0) {
    printf((char *)0x34202ddc,(int)cur_file_name,cur_file_name._2_2_);
  }
  if (cur_line != 0) {
    printf((char *)0x34202de0,cur_line);
  }
  printf((char *)0x34202de4);
  __vprinter((char *)CONCAT22(0x3420,*(char **)((undefined *)&msg_table + msgno * 2)),args);
  if ((char *)cur_func_name != (char *)0x0 || cur_func_name._2_2_ != 0) {
    printf(s_in_function__s_3420_33d8,(char *)cur_func_name,cur_func_name._2_2_);
  }
  printf((char *)0x34202de7);
  return;
}


/* ---- fatal @ 208b:0093  [] ---- */
/* msgno < 4 -> 'Fatal'. Bumps counters, longjmp(top_level_jmpbuf, 4 or 1). */

/* msgno < 4 -> 'Fatal'. Bumps counters, longjmp(top_level_jmpbuf, 4 or 1). */

void __cdecl16far fatal(int msgno,...)

{
  char *pcVar1;
  undefined2 unaff_SS;
  undefined1 uStack0006;
  
  if (msgno < 4) {
    pcVar1 = (char *)s_Fatal_3420_33d2;
  }
  else {
    pcVar1 = (char *)s_Error_3420_33f0;
  }
  report_message((char *)CONCAT22(0x3420,pcVar1),(undefined1 *)CONCAT22(unaff_SS,&uStack0006),msgno)
  ;
  error_count = error_count + 1;
  message_count = message_count + 1;
  longjmp();
  return;
}


/* ---- error @ 208b:00e8  [] ---- */
/* Error; aborts via longjmp after -j limit (byte at 2404). */

/* Error; aborts via longjmp after -j limit (byte at 2404). */

void __cdecl16far error(int msgno,...)

{
  undefined2 unaff_SS;
  undefined1 uStack0006;
  
  report_message(s_Error_3420_33f0,(undefined1 *)CONCAT22(unaff_SS,&uStack0006),msgno);
  error_count = error_count + 1;
  message_count = message_count + 1;
  if (((max_errors != 0) && ((int)(uint)max_errors <= error_count)) ||
     ((max_warnings != 0 && ((int)(uint)max_warnings <= message_count)))) {
    report_message(s_Error_3420_33f0,(undefined1 *)CONCAT22(unaff_SS,&uStack0006),0xa1);
    longjmp();
  }
  return;
}


/* ---- warning @ 208b:015a  [] ---- */
/* Warning if enabled in warning_enabled[msgno]; aborts after -g limit (byte at 2405). */

/* Warning if enabled in warning_enabled[msgno]; aborts after -g limit (byte at 2405). */

void __cdecl16far warning(int msgno,...)

{
  undefined2 unaff_SS;
  undefined1 uStack0006;
  
  if (*(char *)((int)(undefined2 *)&warning_enabled + msgno) != '\0') {
    report_message(s_Warning_3420_33e8,(undefined1 *)CONCAT22(unaff_SS,&uStack0006),msgno);
    message_count = message_count + 1;
    if ((max_warnings != 0) && ((int)(uint)max_warnings <= message_count - error_count)) {
      report_message(s_Error_3420_33f0,(undefined1 *)CONCAT22(unaff_SS,&uStack0006),0xa1);
      error_count = error_count + 1;
      longjmp();
    }
  }
  return;
}

