/* message.c - error, warning and fatal diagnostics (TCC.EXE code segment 208b).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */

#include "tcc.h"

int error_count = 0;
int message_count = 0;

static void report_message(char* kind, va_list args, int msgno)
{
  fprintf(stderr, "diagnostic %d: %s %s %d %s %s\n", msgno, kind, cur_file_name ? cur_file_name : "", cur_line, msg_table[msgno] ? msg_table[msgno] : "<missing>", cur_func_name ? cur_func_name : "");
  fputs(kind, stdout);
  if (cur_file_name)
    printf(" %s", cur_file_name);
  if (cur_line)
    printf(" %d", cur_line);
  printf(": ");
  va_list copy;
  va_copy(copy, args);
  vprintf(msg_table[msgno], copy);
  va_end(copy);
  fprintf(stderr, "rendered\n");
  if (cur_func_name)
    printf(in_function_fmt, cur_func_name);
  printf("\n");
  fprintf(stderr, "returned\n");
}

void fatal(int msgno, ...)
{
  va_list ap;
  register int n = msgno;

  va_start(ap, msgno);
  report_message(n < 4 ? fatal_str : error_str, ap, n);
  va_end(ap);
  error_count++;
  message_count++;
  longjmp(top_level_jmpbuf, n < 4 ? 4 : 1);
}

void error(int msgno, ...)
{
  va_list ap;
  va_start(ap, msgno);
  MessageErrorV(msgno, ap);
  va_end(ap);
}

void warning(int msgno, ...)
{
  va_list ap;

  if (warning_flags[msgno - 0xa2])
  {
    va_start(ap, msgno);
    report_message(warning_str, ap, msgno);
    va_end(ap);
    message_count++;
    if (max_warnings && max_warnings <= message_count - error_count)
    {
      report_message(error_str, ap, MSG_TOO_MANY);
      error_count++;
      longjmp(top_level_jmpbuf, 1);
    }
  }
}
void MessageErrorV(int _message, va_list _arguments)
{
  report_message(error_str, _arguments, _message);
  error_count++;
  message_count++;
  fprintf(stderr, "errors %d max %d warnings %d max %d\n", error_count, max_errors, message_count, max_warnings);
  if ((max_errors && max_errors <= error_count) || (max_warnings && max_warnings <= message_count))
  {
    report_message(error_str, _arguments, MSG_TOO_MANY);
    longjmp(top_level_jmpbuf, 1);
  }
}
