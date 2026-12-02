/* errmsg.c - MAKE.EXE fatal/error messages with file and line, print() (1000:3AB1-3BCD, DGROUP 0AF8-0B07, _BSS 2BA4-2BAD). */
#include "make.h"

int error_count = 0;            /* 0AF8 */

/* _BSS 2BA4-2BAD, in TCC's identifier-hash order: errline and errfile tie (729) and keep their
 * declaration order; unused_2baa (857) follows. The names are not MAKE's own. */
int errline;                    /* 2BA4: the line being read */
char *errfile;                  /* 2BA6: the file being read, for messages */
long unused_2baa;               /* 2BAA: never used */

void cdecl fatal(char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    print(fatal_str);
    if (errfile)
        print(" %s", errfile);
    if (errline)
        print(" %d", errline);
    print(": ");
    vprint(fmt, ap);
    print("\n");
    _exit(1);
}

void cdecl error(char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    error_count++;
    print(error_str);
    if (errfile)
        print(" %s", errfile);
    if (errline)
        print(" %d", errline);
    print(": ");
    vprint(fmt, ap);
    print("\n");
}

void cdecl print(char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vprint(fmt, ap);
}
