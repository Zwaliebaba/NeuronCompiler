/* printf.c - printf, vprintf: TCC.EXE's own small formatter (33E9:0007, DGROUP 4CC2-4CCC).
 * %s %d %c %x with 'l', to the console through INT 21h function 2. Pascal; printf is cdecl.
 * The same source as MAKE.EXE's vprint, with bdos(2, c) written as register pseudo-variables. */
typedef void *va_list;
#define va_start(ap, parmN) ((ap) = (va_list)((char *)&(parmN) + sizeof(parmN)))
#define va_arg(ap, type) (*((type *)(ap))++)

void __int__(int);
#define PUTC(c) (_DX = (c), _AH = 2, __int__(0x21))

void vprintf(char *fmt, va_list ap);

int cdecl printf(char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vprintf(fmt, ap);
}

void vprintf(char *fmt, va_list ap)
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
                PUTC('\r');
            PUTC(*fmt);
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
                    if (n == 0) {
                        PUTC('0');
                        break;
                    }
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
                    PUTC(c);
                while (*p)
                    PUTC(*p++);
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
                    PUTC(*p++);
                break;
            case 'c':
                PUTC(va_arg(ap, int));
                break;
            case 's':
                p = va_arg(ap, char *);
                while (*p)
                    PUTC(*p++);
                break;
            default:
                return;
            }
        }
        fmt++;
    }
}
