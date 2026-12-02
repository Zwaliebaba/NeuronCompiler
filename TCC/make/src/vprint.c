/* vprint.c - MAKE.EXE's own small printf: %s %d %c %x, 'l' modifier, to the console via bdos(2) (1000:3BCD-3E3C, DGROUP 0B08-0B13). */
#include "make.h"

void vprint(char *fmt, va_list ap)
{
    unsigned long u;
    long n;
    char buf[12];
    char *p;
    int c;
    register int lflag;

    while (*fmt) {
        if (*fmt != '%') {
            if (*fmt == '\n')
                bdos(2, '\r');
            bdos(2, *fmt);
        } else {
            lflag = 0;
            fmt++;
            p = buf + 12;
            *--p = 0;
            if (*fmt == 'l') {
                fmt++;
                lflag = 1;
            }
            switch (*fmt) {
            case 'd':
                if (lflag)
                    n = va_arg(ap, long);
                else
                    n = va_arg(ap, int);
                if (n == 0x80000000L) {
                    p = "2147483648";
                    c = '-';
                } else {
                    if (n < 0) {
                        c = 1;
                        n = -n;
                    } else
                        c = 0;
                    while (n) {
                        *--p = n % 10 + '0';
                        n /= 10;
                    }
                    if (c)
                        c = '-';
                    else
                        c = 0;
                }
                if (c)
                    bdos(2, c);
                while (*p)
                    bdos(2, *p++);
                break;
            case 'x':
                if (lflag)
                    u = va_arg(ap, unsigned long);
                else
                    u = va_arg(ap, unsigned);
                while (u) {
                    --p;
                    c = u & 0xf;
                    if (c > 9)
                        c += 'a' - 10;
                    else
                        c += '0';
                    *p = c;
                    u >>= 4;
                }
                while (*p)
                    bdos(2, *p++);
                break;
            case 'c':
                bdos(2, va_arg(ap, int));
                break;
            case 's':
                p = va_arg(ap, char *);
                while (*p)
                    bdos(2, *p++);
                break;
            default:
                return;
            }
        }
        fmt++;
    }
}
