/* util.c - MAKE.EXE command-line option table and lookup (1000:39CC-3AB1, DGROUP 0AA4-0AF7, _BSS 2B98-2BA3). */
#include "make.h"

/* The option flags (_BSS 2B98-2BA3). TCC lays out _BSS in identifier-hash order,
 * ((len<<5) + name[0] + (name[len-1]<<2)) & 0x3ff: debug 672, help 680, deps 688, xflag 692, noexec 698,
 * silent 771 give the original layout. Only debug, noexec and silent are MAKE's own names (debug strings,
 * make.c); the others are chosen for the hash order. */
int debug;                      /* 2B98: -= (undocumented): trace MAKE's internals */
int help;                       /* 2B9A: -? -h, or a bad option: print the usage */
int deps;                       /* 2B9C: -a: check the dependencies recorded in .OBJ files */
int xflag;                      /* 2B9E: never used */
int noexec;                     /* 2BA0: -n */
int silent;                     /* 2BA2: -s */

static int cdecl option_cmp(char *key, char *opt)
{
    if (*key < *opt)
        return -1;
    if (*key > *opt)
        return 1;
    return 0;
}

Option options[] = {
    { '=', 0, &debug },
    { '?', 0, &help },
    { 'D', 1, 0 },
    { 'I', 1, 0 },
    { 'U', 1, 0 },
    { 'a', 0, &deps },
    { 'f', 1, 0 },
    { 'h', 0, &help },
    { 'n', 0, &noexec },
    { 's', 0, &silent },
};

void option(char *arg)
{
    Option *o;

    o = bsearch(arg, options, 10, 8, option_cmp);
    if (o == 0) {
        print(bad_arg_msg, arg - 1);
        print("\n\n");
        help = 1;
    } else
        switch (o->kind) {
        case 0:
            *o->flag = 1;
            break;
        case 1:
            option_arg(arg);
            break;
        }
}

char *strsave(char *s)
{
    char *p;

    p = xmalloc(strlen(s) + 1);
    strcpy(p, s);
    return p;
}
