/* message.c - error, warning and fatal diagnostics (TCC.EXE code segment 208b).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code and data bytes. */

#include "tcc.h"

int error_count = 0;
int message_count = 0;

static void near report_message(char *kind, va_list args, int msgno)
{
    printf(kind);
    if (cur_file_name)
        printf(" %s", cur_file_name);
    if (cur_line)
        printf(" %d", cur_line);
    printf(": ");
    vprintf(msg_table[msgno], args);
    if (cur_func_name)
        printf(in_function_fmt, cur_func_name);
    printf("\n");
}

void cdecl fatal(int msgno, ...)
{
    va_list ap;
    register int n = msgno;

    va_start(ap, msgno);
    report_message(n < 4 ? fatal_str : error_str, ap, n);
    error_count++;
    message_count++;
    longjmp(top_level_jmpbuf, n < 4 ? 4 : 1);
}

void cdecl error(int msgno, ...)
{
    va_list ap;

    va_start(ap, msgno);
    report_message(error_str, ap, msgno);
    error_count++;
    message_count++;
    if ((max_errors && max_errors <= error_count) || (max_warnings && max_warnings <= message_count)) {
        report_message(error_str, ap, MSG_TOO_MANY);
        longjmp(top_level_jmpbuf, 1);
    }
}

void cdecl warning(int msgno, ...)
{
    va_list ap;

    if (warning_flags[msgno - 0xa2]) {
        va_start(ap, msgno);
        report_message(warning_str, ap, msgno);
        message_count++;
        if (max_warnings && max_warnings <= message_count - error_count) {
            report_message(error_str, ap, MSG_TOO_MANY);
            error_count++;
            longjmp(top_level_jmpbuf, 1);
        }
    }
}
