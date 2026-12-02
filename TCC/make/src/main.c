/* main.c - MAKE's entry point, the -D/-I/-U/-f options and the makefile input reader
 * (MAKE.EXE code 1000:2D6B-31E2, data 15B4:07B2-0A24).
 * Reconstructed from the binary; compiles with TCC 2.0 (tcc -c -mc -p -O -Z -d) to the same bytes. */

#include "make.h"

static void read_builtins(char *progname);

char slash[] = "/";                             /* 15b4:07B2 */
int sig_chars = 32;                             /* 15b4:07B4 */
char *makefile = "makefile";                    /* 15b4:07B6 */
unsigned cdecl _heaplen = 0x2000;               /* 15b4:07BA */
unsigned cdecl _stklen = 0x2400;                /* 15b4:07BC */
char usage_text[] =                             /* 15b4:07BE */
    "Syntax: MAKE [options ...] target[s]\n"
    "\n"
    "    -Dsymbol           defines symbol\n"
    "    -Dsymbol=string    defines symbol to string\n"
    "    -Idirectory        names an include directory\n"
    "    -ffilename         uses filename as the makefile\n"
    "    -a                 performs auto-dependancy checks for include files\n"
    "    -n                 prints commands but does not do them\n"
    "    -s                 silent, does not print commands before doing them\n"
    "    -? or -h           prints this message\n";

/* _BSS is laid out in identifier-hash order, ((len<<5) + name[0] + (name[len-1]<<2)) & 0x3ff,
 * so these names are chosen to give the original order. */
char **env;                                     /* 15b4:278A  hash 669 */
static int infile;                              /* 15b4:278E  hash 701 */
static char *in_lim;                            /* 15b4:2790  hash 733 */
static char *in_ptr;                            /* 15b4:2794  hash 753 */
static char in_buffer[1024];                    /* 15b4:2798  hash 849 */

void cdecl main(int argc, char **argv, char **envp)
{
    char *p;
    int i;

    print("MAKE  Version 2.0   Copyright (c) 1987, 1988 Borland International\n");
    env = envp;
    env_defines();
    define("__MAKE__", "1");
    parse_options(argc, argv);
    if (help)
        usage();
    while (argc > 1 && *argv[1] == '-') {
        argc--;
        argv++;
    }
    reverse_inclibs();
    read_builtins(_argv[0]);
    if (!open_input(makefile)) {
        p = malloc(strlen(makefile) + 5);
        strcat(strcpy(p, makefile), ".mak");
        makefile = p;
        if (!open_input(makefile))
            fatal(cant_open_makefile);
    }
    process(makefile);
    print("\nAvailable memory %ld bytes\n\n", coreleft());
    if (error_count) {
        print(errors_in_compile, error_count);
        _exit(1);
    } else {
        if (argc == 1)
            make(targets);
        else
            for (i = 1; i < argc; )
                make(definefile(argv[i++], ""));
        _exit(0);
    }
}

static void read_builtins(char *progname)
{
    char path[80];
    char drive[3];
    char dir[66];

    if (open_input("builtins.mak"))
        process("builtins.mak");
    else if (_osmajor >= 3) {
        fnsplit(progname, drive, dir, NULL, NULL);
        fnmerge(path, drive, dir, "builtins.mak", NULL);
        if (open_input(path))
            process(path);
    }
}

void option_arg(char *p)
{
    switch (*p++) {
    case 'I':
        inclib(strsave(p));
        break;
    case 'D':
        define_option(p);
        break;
    case 'U':
        undefine(p);
        break;
    case 'f':
        makefile = strsave(p);
        break;
    }
}

void define_option(char *s)
{
    char *p;

    for (p = s; *p; p++)
        if (*p == '=') {
            *p = 0;
            define(s, p + 1);
            *p = '=';
            return;
        }
    define(s, "1");
}

void usage(void)
{
    print(usage_text);
    _exit(0);
}

int open_input(char *name)
{
    int fd;

    fd = _open(name, 0);
    if (fd < 0)
        return 0;
    infile = fd;
    in_lim = in_buffer;
    in_ptr = in_buffer;
    return 1;
}

long input_tell(void)
{
    return lseek(infile, 0L, 1) - (in_lim - in_ptr);
}

int reopen_input(char *name, long pos)
{
    int fd;

    fd = _open(name, 0);
    if (fd < 0)
        return 0;
    infile = fd;
    in_lim = in_buffer;
    in_ptr = in_buffer;
    lseek(fd, pos, 0);
    return 1;
}

void close_input(void)
{
    _close(infile);
}

void unget_char(int c)
{
    if (c != -1) {
        in_ptr--;
        if (c == '\n')
            errline--;
    }
}

static int next_char(void)
{
    int c;

    do {
        if (in_ptr >= in_lim) {
            c = _read(infile, in_buffer, 1024);
            if (c <= 0)
                return -1;
            in_lim = in_buffer + c;
            in_ptr = in_buffer;
        }
        c = *in_ptr++;
    } while (c == '\r');
    if (c == '\n')
        errline++;
    else if (c == 0x1a)
        return -1;
    return c;
}

int get_char(void)
{
    int c;

again:
    c = next_char();
    if (c == '\\') {
        c = next_char();
        if (c == '?')
            return c;
        if (c == '\n')
            goto again;
        unget_char(c);
        return '\\';
    }
    if (c == ' ' || c == '\t' || c == '\v' || c == '\f') {
        do
            c = next_char();
        while (c == ' ' || c == '\v' || c == '\f' || c == '\t');
        if (c != '#') {
            unget_char(c);
            return ' ';
        }
        while (c && c != '\n')
            c = next_char();
    } else if (c == '#') {
        while (c && c != '\n' && c != -1)
            c = next_char();
    }
    return c;
}
