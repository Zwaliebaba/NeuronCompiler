/* make.h - shared declarations of MAKE.EXE (MAKE 2.0, Borland 1988), reconstructed.
 * Built with Turbo C 2.0:  tcc -c -mc -p -O -Z -d -a  (compact model: near code, far data; Pascal calls).
 * There are no Turbo C headers in this tree: the run-time library functions are declared here, cdecl,
 * because -p makes every function declared without a calling convention pascal.
 * Addresses are MAKE.EXE's: code 1000:xxxx, data DGROUP (15B4):xxxx. */
#ifndef MAKE_H
#define MAKE_H

#define NULL 0L

/* ---- types */

/* A macro (macros[] hash chains), or an -I directory (the inclibs list). */
typedef struct Macro {
    char flags;                 /* +0: 2 = being expanded */
    char kind;                  /* +1: never used */
    struct Macro *next;         /* +2 */
    char *value;                /* +6: NULL for a macro, whose value follows its name; the directory of an -I entry */
    char name[1];               /* +10: name, NUL, then the value */
} Macro;

/* A command line of a rule. */
typedef struct Cmd {
    struct Cmd *next;           /* +0 */
    void *spare;                /* +4: always NULL */
    char *text;                 /* +8 */
} Cmd;

/* A file extension that has implicit rules (".c.obj:"). */
typedef struct Suffix {
    char *name;                 /* +0: without the dot */
    struct Suffix *next;        /* +4: extlist */
    struct Rule *rules;         /* +8: the implicit rules that make this suffix */
} Suffix;

/* An implicit rule: make a file of one suffix from a file of another. */
typedef struct Rule {
    struct Rule *next;          /* +0 */
    Suffix *src;                /* +4: the source suffix */
    Cmd *cmds;                  /* +8 */
} Rule;

/* An explicit dependency of a target. */
typedef struct Dep {
    struct Dep *next;           /* +0 */
    struct Target *target;      /* +4 */
} Dep;

/* A target or dependency file. */
typedef struct Target {
    char *name;                 /* +00 */
    char *dir;                  /* +04: the <dir> of "<dir>name", or "" */
    Cmd *cmds;                  /* +08 */
    struct Target *next;        /* +0C: targets */
    Dep *deps;                  /* +10 */
    Suffix *suffix;             /* +14: its extension, or NULL */
    char flag;                  /* +18: set to 0, never read */
    char spare;                 /* +19 */
    unsigned long time;         /* +1A: DOS date and time once made, 0 before */
} Target;

/* An open !if, !elif or !else (rules). */
typedef struct IfFrame {
    struct IfFrame *next;       /* +0 */
    int state;                  /* +4: 1 = a branch was taken, 2 = in the else part */
    int line;                   /* +6 */
} IfFrame;

/* A command-line option (util). */
typedef struct Option {
    int letter;
    int kind;                   /* 0: set *flag, 1: option_arg() */
    int *flag;
} Option;

/* ---- run-time library (CC.LIB, C0C.OBJ), cdecl */

typedef void *va_list;
#define va_start(ap, parmN) ((ap) = (va_list)((char *)&(parmN) + sizeof(parmN)))
#define va_arg(ap, type) (*((type *)(ap))++)

struct ffblk {
    char ff_reserved[21];
    char ff_attrib;
    unsigned ff_ftime;
    unsigned ff_fdate;
    long ff_fsize;
    char ff_name[13];
};
struct date {
    int da_year;
    char da_day;
    char da_mon;
};
struct time {
    unsigned char ti_min;
    unsigned char ti_hour;
    unsigned char ti_hund;
    unsigned char ti_sec;
};
struct ftime {
    unsigned ft_tsec : 5;
    unsigned ft_min : 6;
    unsigned ft_hour : 5;
    unsigned ft_day : 5;
    unsigned ft_month : 4;
    unsigned ft_year : 7;
};

/* DIR.H: fnsplit() flags and buffer sizes */
#define WILDCARDS 0x01
#define EXTENSION 0x02
#define FILENAME  0x04
#define DIRECTORY 0x08
#define DRIVE     0x10

#define MAXPATH   80
#define MAXDRIVE  3
#define MAXDIR    66
#define MAXFILE   9
#define MAXEXT    5

void cdecl _exit(int status);                                   /* 1000:0104 (c0) */
void *cdecl malloc(unsigned n);                                 /* 1000:429D */
void *cdecl sbrk(int n);                                        /* 1000:45B5 */
int cdecl _open(char *path, int oflag);                         /* 1000:47B1 */
int cdecl _close(int fd);                                       /* 1000:47FC */
int cdecl _read(int fd, void *buf, unsigned n);                 /* 1000:4820 */
long cdecl lseek(int fd, long offset, int whence);              /* 1000:483E */
int cdecl unlink(char *path);                                   /* 1000:4882 */
char *cdecl strcat(char *dest, char *src);                      /* 1000:489C */
unsigned cdecl strlen(char *s);                                 /* 1000:48DE */
int cdecl strcmp(char *a, char *b);                             /* 1000:48F9 */
char *cdecl strcpy(char *dest, char *src);                      /* 1000:492B */
void cdecl movmem(void *src, void *dest, unsigned n);           /* 1000:497A */
int cdecl _chmod(char *path, int func, ...);                    /* 1000:49ED */
unsigned long cdecl coreleft(void);                             /* 1000:4A0C */
void *cdecl bsearch(void *key, void *base, unsigned nelem, unsigned width,
                    int cdecl (*fcmp)());                       /* 1000:4D43 */
int cdecl findfirst(char *path, struct ffblk *ff, int attrib);  /* 1000:537D */
void cdecl getdate(struct date *d);                             /* 1000:53DE */
void cdecl gettime(struct time *t);                             /* 1000:53F4 */
char *cdecl getenv(char *name);                                 /* 1000:540A */
int cdecl getswitchar(void);                                    /* 1000:547D */
int cdecl spawnve(int mode, char *path, char **argv, char **envp); /* 1000:5A45 */
char *cdecl stpcpy(char *dest, char *src);                      /* 1000:5A8D */
char *cdecl strncpy(char *dest, char *src, unsigned maxlen);    /* 1000:5AC1 */
int cdecl tolower(int c);                                       /* 1000:5AF4 */
int cdecl bdos(int dosfn, unsigned dosdx, ...);                 /* 1000:5B25 */

extern char **cdecl _argv;                                      /* 15B4:006D (c0) */
extern unsigned char cdecl _osmajor;                            /* 15B4:007D (c0) */
extern char cdecl _ctype[];                                     /* 15B4:0B86 */
#define isdigit(c) (_ctype[(c) + 1] & 2)

/* ---- MAKE's functions, by module in link order */

/* expr.c: constant expressions of !if */
int if_expression(char *s);                                     /* 1000:01BC */

/* input.c: macro expansion into Expbuf */
int expand_if(int c);                                           /* 1000:0AB9 */
void expand_rule(int c);                                        /* 1000:0D59 */
void expand_command(char *line, char *target);                  /* 1000:0DC2 */
void unused_0e9a(void);                                         /* 1000:0E9A */
void skip_line(int c);                                          /* 1000:0E9B */
void putch(int c);                                              /* 1000:0FF7 */
void unused_1069(void);                                         /* 1000:1069 */

/* exec.c: file ages, the time of day, running commands */
long getage(char *name);                                        /* 1000:106A */
unsigned long curtime(void);                                    /* 1000:10C4 */
int execute(char *prog, char *args);                            /* 1000:115D */
void env_defines(void);                                         /* 1000:1502 */

/* rules.c: the makefile reader and its ! directives */
void process(char *name);                                       /* 1000:1689 */
void *xmalloc(unsigned n);                                      /* 1000:2336 */

/* macros.c: macros, targets, dependencies, suffixes */
Macro *define(char *name, char *value);                         /* 1000:23F6 */
void undefine(char *name);                                      /* 1000:251B */
void reverse_inclibs(void);                                     /* 1000:25D6 */
void inclib(char *path);                                        /* 1000:2630 */
int isdef(char *name);                                          /* 1000:268C */
Macro *find_macro(void);                                        /* 1000:26FF: looks up Tokenbuf */
Target *definefile(char *name, char *dir);                      /* 1000:2813 */
Rule *defineedepend(Suffix *to, Suffix *from);                  /* 1000:29D0 */
Suffix *defineextension(char *ext);                             /* 1000:2AAF */
void add_dependency(Target *t, char *name, char *dir);          /* 1000:2B8F */
Cmd *newcmd(Cmd *prev, char *text, void *spare);                /* 1000:2C4B */

/* main.c: main, -D/-I/-U/-f, the makefile input buffer */
void cdecl main(int argc, char **argv, char **envp);            /* 1000:2D6B */
void option_arg(char *arg);                                     /* 1000:2F41 */
void define_option(char *s);                                    /* 1000:2FAD */
void usage(void);                                               /* 1000:3005 */
int open_input(char *name);                                     /* 1000:3017 */
long input_tell(void);                                          /* 1000:3054 */
int reopen_input(char *name, long pos);                         /* 1000:3078 */
void close_input(void);                                         /* 1000:30C5 */
void unget_char(int c);                                         /* 1000:30CE */
int get_char(void);                                             /* 1000:3152 */

/* make.c: bring a target up to date */
unsigned long make(Target *t);                                  /* 1000:31E2 */
char *parse_options(int argc, char **argv);                     /* 1000:398A */

/* util.c: the option table */
void option(char *arg);                                         /* 1000:39F9 */
char *strsave(char *s);                                         /* 1000:3A7B */

/* errmsg.c: messages */
void cdecl fatal(char *fmt, ...);                               /* 1000:3AB1 */
void cdecl error(char *fmt, ...);                               /* 1000:3B2F */
void cdecl print(char *fmt, ...);                               /* 1000:3BA9 */

/* vprint.c: MAKE's own printf */
void vprint(char *fmt, va_list ap);                             /* 1000:3BCD */

/* fnsplit.c: MAKE's own fnsplit/fnmerge */
int cdecl fnsplit(char *path, char *drive, char *dir, char *name, char *ext);   /* 1000:3E3C.. */
void cdecl fnmerge(char *path, char *drive, char *dir, char *name, char *ext);

/* ---- MAKE's global data, by module in link order */

/* input.c: the message texts (_DATA 020C-0571) */
extern char errors_in_compile[];        /* 020C */
extern char fatal_str[];                /* 022A */
extern char error_str[];                /* 0230 */
extern char dont_know_how[];            /* 0236 */
extern char unable_to_execute[];        /* 0266 */
extern char bad_arg_msg[];              /* 0284 */
extern char cant_open_makefile[];       /* 02A8 */
extern char e_nomem[];                  /* 02C0 */
extern char e_errdir[];                 /* 02D2 */
extern char args_too_long[];            /* 02E6 */
extern char eof_in_conditional[];       /* 0301 */
extern char e_unknown[];                /* 033A */
extern char e_badinc[];                 /* 0359 */
extern char e_toolong[];                /* 0382 */
extern char e_noend[];                  /* 0394 */
extern char e_noinc[];                  /* 03A7 */
extern char macro_too_long[];           /* 03C8 */
extern char if_too_long[];              /* 03E1 */
extern char command_too_long[];         /* 03F7 */
extern char rule_too_long[];            /* 0408 */
extern char e_badundef[];               /* 041B */
extern char e_else[];                   /* 0436 */
extern char command_syntax[];           /* 044F */
extern char e_elif[];                   /* 0464 */
extern char e_endif[];                  /* 047D */
extern char bad_const_char[];           /* 0497 */
extern char if_syntax[];                /* 04C5 */
extern char bad_octal[];                /* 04EE */
extern char char_const_too_long[];      /* 0502 */
extern char division_by_zero[];         /* 051E */
extern char target_redefined[];         /* 052F */
extern char no_redirection[];           /* 054B */

/* input.c: _BSS 0CDA-16FD */
extern char *Dir;                       /* 0CDA */
extern char *Ext;                       /* 0CDE */
extern char *Fname;                     /* 0CE2 */
extern char *Fpath;                     /* 0CE6: never used */
extern char *Fdrive;                    /* 0CEA */
extern char Expbuf[2048];               /* 0CEE: the expanded line */
extern char *Pullp;                     /* 14EE */
extern char *Putptr;                    /* 14F2 */
extern char Tokenbuf[512];              /* 14F6 */
extern Macro *Curmacro;                 /* 16F6 */
extern char *Overflow;                  /* 16FA */

/* exec.c: _BSS 16FE-17CF */
extern char cmdbuf[128];                /* 16FE */
extern int shell;                       /* 177E */
extern char pathbuf[80];                /* 1780 */

/* rules.c: _DATA 0696, _BSS 17D0-17D5 */
extern int unused_0696;                 /* 0696: never used */
extern IfFrame *ifstack;                /* 0698 */
extern char *curfile;                   /* 17D0 */
extern int directive;                   /* 17D4 */

/* macros.c: _BSS 17D6-2789 */
extern Target *fileend;                 /* 17D6 */
extern Macro *macros[1000];             /* 17DA */
extern Suffix *extlist;                 /* 277A */
extern Macro *inclibs;                  /* 277E */
extern Suffix *lastext;                 /* 2782 */
extern Target *targets;                 /* 2786 */

/* main.c: _DATA 07B2-0A23, _BSS 278A-2B97 */
extern char slash[];                    /* 07B2 */
extern int sig_chars;                   /* 07B4 */
extern char *makefile;                  /* 07B6 */
extern unsigned cdecl _heaplen;         /* 07BA */
extern unsigned cdecl _stklen;          /* 07BC */
extern char usage_text[];               /* 07BE */
extern char **env;                      /* 278A */

/* util.c: _DATA 0AA4, _BSS 2B98-2BA3 */
extern Option options[];                /* 0AA4 */
extern int debug;                       /* 2B98: -= */
extern int help;                        /* 2B9A: -? -h */
extern int deps;                        /* 2B9C: -a */
extern int xflag;                       /* 2B9E: never used */
extern int noexec;                      /* 2BA0: -n */
extern int silent;                      /* 2BA2: -s */

/* errmsg.c: _DATA 0AF8, _BSS 2BA4-2BAD */
extern int error_count;                 /* 0AF8 */
extern int errline;                     /* 2BA4 */
extern char *errfile;                   /* 2BA6 */
extern long unused_2baa;                /* 2BAA: never used */

#endif
