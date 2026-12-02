/* rules.c - makefile reader: rule lines, command lines, and the ! directives
 * (!include, !if/!elif/!else/!endif, !undef, !error).
 * MAKE.EXE code 1000:1576-23F6, data 15B4:0696-073F, _BSS 17D0-17D5. Reconstructed from the binary.
 * One source file: control's `return "";` reuses the NUL of "process(%s)\n" (-d merges within a module). */

#include "make.h"

int unused_0696 = 0;             /* 0696: never used */
IfFrame *ifstack = 0;           /* 0698 */

/* _BSS 17D0-17D5, in TCC's identifier-hash order: curfile (727) 17D0, directive (792) 17D4 */
char *curfile;                  /* 17D0: the file being read, reopened after an !include */
int directive;                  /* 17D4: the last ! directive parsed */

static int parsecntrl(void);
static void control(void);
static int isblank(int c);
static Cmd *interpcmd(Cmd *last);
static void interprule(void);
static void macroorrule(void);
static Target *target(char *s);
static Cmd *getcmds(void);
static void do_include(int c);
static void do_if(int c);
static void do_undef(int c);
static void do_else(int c);
static void do_error(short c);
static void do_endif(int c);
static void do_elif(int c);
static char *trim(void);
static int getname(short c);
static char *incname(char *s);

/* Skip a false !if/!elif/!else part up to the directive that ends it. */
static void skip(int mode, int done)
{
    int startline = errline;
    int depth = 0;
    int c;

    do {
        do
            c = get_char();
        while (c == ' ');
        if (c == -1) {
            error(eof_in_conditional, startline);
            return;
        }
        if (c == '!') {
            c = parsecntrl();
            if (directive == 7 || directive == 4 || directive == 5)
                depth++;
            else if (directive == 6)
                depth--;
            else if (directive == 8 && depth == 0) {
                if (mode == 1)
                    depth--;
                else if (mode == 2) {
                    if (done == 0)
                        depth--;
                    else
                        mode = 0;
                } else
                    error(e_else);
            } else if (directive == 10 && depth == 0) {
                if (mode != 2)
                    error(e_elif);
                else if (done == 0) {
                    if (expand_if(c) && if_expression(Expbuf))
                        return;
                    continue;
                }
            }
        }
        skip_line(c);
    } while (depth >= 0);
}

static int skipws(int c)
{
    while (c == ' ')
        c = get_char();
    return c;
}

static void skipline(int c)
{
    while (c != -1 && c != '\n')
        c = get_char();
}

void process(char *name)
{
    char *saveerr;
    int saveline;
    IfFrame *saveif;
    int c;
    int blank;

    if (debug)
        print("process(%s)\n", name);
    saveerr = errfile;
    saveline = errline;
    saveif = ifstack;
    ifstack = 0;
    errfile = curfile = name;
    errline = 1;
    for (;;) {
        blank = 0;
        for (;;) {
            c = get_char();
            if (!isblank(c))
                break;
            blank = 1;
        }
        Putptr = Expbuf;
        if (c == '!') {
            control();
            continue;
        }
        if (c == -1) {
            if (ifstack) {
                error(eof_in_conditional, ifstack->line);
                break;
            }
            goto done;
        }
        if (c == '\n')
            continue;
        expand_rule(c);
        if (blank)
            error(command_syntax);
        else
            interprule();
    }
    while (ifstack)
        ifstack = ifstack->next;
done:
    ifstack = saveif;
    close_input();
    errline = saveline;
    errfile = saveerr;
}

static void interprule(void)
{
    char *to;
    char *from;
    Rule *t;
    char *p;

    if (Expbuf[0] == ' ') {
        interpcmd(0);
        return;
    }
    if (debug)
        print("interprule: %s\n", Expbuf);
    if (Expbuf[0] == '.' && Expbuf[1] != '.' && Expbuf[1] != '/' && Expbuf[1] != '\\') {
        from = Expbuf + 1;
        for (p = from; *p != '.' && *p; p++)
            ;
        if (*p == 0) {
            error(command_syntax);
            return;
        }
        *p++ = 0;
        to = p;
        for (; *p != ':' && *p; p++)
            ;
        if (*p == 0) {
            error(command_syntax);
            return;
        }
        *p++ = 0;
        while (*p == ' ')
            p++;
        if (*p != 0) {
            error(command_syntax);
            return;
        }
        for (p = from; *p != ' ' && *p; p++)
            ;
        *p = 0;
        for (p = to; *p != ' ' && *p; p++)
            ;
        *p = 0;
        t = defineedepend(defineextension(strsave(to)), defineextension(strsave(from)));
        t->cmds = getcmds();
    } else
        macroorrule();
}

static void macroorrule(void)
{
    char *name;
    char *p;

    for (p = Expbuf; *p; p++)
        if (*p == '=' || *p == ' ' || *p == ':' && (p[1] == ' ' || p[1] == 0))
            break;
    if (p - Expbuf == 0)
        error(command_syntax);
    else {
        while (*p == ' ')
            p++;
        if (*p == '=') {
            name = Expbuf;
            *p = 0;
            if (p[-1] == ' ')
                p[-1] = 0;
            if (p[1] == ' ')
                p++;
            define(name, p + 1);
        } else
            target(Expbuf);
    }
}

static Target *target(char *s)
{
    char *dep;
    Target *t;
    Target *r;
    char *path;
    char *p;

    for (p = s; *p; p++)
        if (*p == ' ' || *p == ':' && (p[1] == ' ' || p[1] == 0))
            break;
    if (p - s == 0) {
        error(command_syntax);
        return 0;
    }
    while (*p == ' ')
        *p++ = 0;
    if (*p != ':') {
        path = incname(s);
        t = definefile(strsave(s), strsave(path));
        if (t->cmds || t->deps)
            error(target_redefined, s);
        r = target(p);
        if (r == 0)
            return 0;
        t->cmds = r->cmds;
        t->deps = r->deps;
        return r;
    }
    *p++ = 0;
    if (debug)
        print("target = '%s'\n", s);
    path = incname(s);
    t = definefile(strsave(s), strsave(path));
    if (t->cmds || t->deps)
        error(target_redefined, s);
    while (*p == ' ')
        p++;
    if (*p)
        do {
            dep = p;
            while (*p && *p != ' ')
                p++;
            while (*p == ' ')
                *p++ = 0;
            path = incname(dep);
            add_dependency(t, strsave(dep), strsave(path));
        } while (*p);
    t->cmds = getcmds();
    return t;
}

static Cmd *getcmds(void)
{
    Cmd *first;
    Cmd *last;
    int c;

    first = 0;
    last = 0;
    for (;;) {
        do
            c = get_char();
        while (c == '\n');
        if (!isblank(c))
            break;
        c = get_char();
        Putptr = Expbuf;
        if (c == '!') {
            control();
            continue;
        }
        if (c == -1)
            break;
        if (c == '\n')
            continue;
        Putptr = Expbuf;
        Expbuf[0] = 0;
        while (c != -1 && c != '\n') {
            putch(c);
            c = get_char();
        }
        last = interpcmd(last);
        if (first == 0)
            first = last;
    }
    unget_char(c);
    return first;
}

static int isblank(int c)
{
    return c == ' ' || c == '\t';
}

static Cmd *interpcmd(Cmd *last)
{
    char *p;
    char *q;

    if (debug)
        print("interpcmd: %s\n", Expbuf);
    for (p = Expbuf; *p == ' '; p++)
        ;
    q = p;
    if (debug)
        print("xcmd = '%s'\n", q);
    q = strsave(q);
    return newcmd(last, q, 0);
}

static void control(void)
{
    int c;

    if (debug)
        print("control()\n");
    c = parsecntrl();
    switch (directive) {
    case 0:
        skipline(c);
        break;
    case 1:
        do_include(c);
        break;
    case 7:
        do_if(c);
        break;
    case 3:
        do_undef(c);
        break;
    case 8:
        do_else(c);
        break;
    case 12:
        do_error(c);
        break;
    case 6:
        do_endif(c);
        break;
    case 10:
        do_elif(c);
        break;
    }
}

static int parsecntrl(void)
{
    char *p;
    register int c;

    if (debug)
        print("parsecntrl()\n");
    c = skipws(' ');
    if (c == '\n')
        directive = 0;
    else {
        for (p = Tokenbuf; _ctype[c + 1] & 0xc; c = get_char())
            *p++ = c;
        *p = 0;
        c = skipws(c);
        if (strcmp("include", Tokenbuf) == 0)
            directive = 1;
        else if (strcmp("undef", Tokenbuf) == 0)
            directive = 3;
        else if (strcmp("elif", Tokenbuf) == 0)
            directive = 10;
        else if (strcmp("if", Tokenbuf) == 0)
            directive = 7;
        else if (strcmp("endif", Tokenbuf) == 0)
            directive = 6;
        else if (strcmp("else", Tokenbuf) == 0)
            directive = 8;
        else if (strcmp("error", Tokenbuf) == 0)
            directive = 12;
        else {
            directive = 0;
            error(e_unknown);
            skipline(c);
            c = -1;
        }
    }
    return c;
}

static void do_error(short c)
{
    char *p;

    for (p = Expbuf; c != -1 && c != '\n'; c = get_char())
        *p++ = c;
    *p = 0;
    fatal(e_errdir, Expbuf);
}

static void do_include(int c)
{
    char *savefile;
    char *name;
    char *end;
    Macro *dir;
    long savepos;
    int ok;

    if (expand_if(c) == 0)
        return;
    name = trim();
    if (debug)
        print("Expanded to: '%s'\n", name);
    end = name + strlen(name) - 1;
    if (*name != '"' && *name != '<') {
        error(e_badinc);
        return;
    }
    if ((*name == '"' && *end != '"') || (*name == '<' && *end != '>')) {
        error(e_noend);
        return;
    }
    *end = 0;
    name++;
    if (strlen(name) >= 0x200) {
        error(e_toolong);
        return;
    }
    strcpy(Tokenbuf, name);
    if (debug)
        print("opening %s\n", Tokenbuf);
    savefile = curfile;
    savepos = input_tell();
    close_input();
    ok = open_input(Tokenbuf);
    for (dir = inclibs; dir != 0 && !ok; dir = dir->next) {
        strcpy(Expbuf, dir->value);
        strcat(Expbuf, Tokenbuf);
        ok = open_input(Expbuf);
        if (debug)
            print("opening %s\n", Expbuf);
    }
    if (!ok)
        error(e_noinc, Tokenbuf);
    else {
        name = xmalloc(strlen(Tokenbuf) + 1);
        strcpy(name, Tokenbuf);
        process(name);
    }
    curfile = savefile;
    reopen_input(curfile, savepos);
}

static char *trim(void)
{
    char *p;

    p = Expbuf + strlen(Expbuf) - 1;
    while (p > Expbuf && *p == ' ')
        p--;
    if (p > Expbuf || *p != ' ')
        p[1] = 0;
    else
        *p = 0;
    for (p = Expbuf; *p == ' '; p++)
        ;
    return p;
}

static void do_undef(int c)
{
    if (!(_ctype[c + 1] & 0xc) && c != '_') {
        error(e_badundef);
        skipline(c);
    } else {
        skipline(getname(c));
        undefine(Tokenbuf);
    }
}

static void pushif(int state)
{
    IfFrame *f;

    f = (IfFrame *)xmalloc(sizeof(IfFrame));
    f->next = ifstack;
    f->state = state;
    f->line = errline - 1;
    ifstack = f;
}

static void do_if(int c)
{
    if (expand_if(c) && if_expression(Expbuf))
        pushif(1);
    else {
        skip(2, 0);
        if (directive == 8)
            pushif(2);
        else if (directive == 10)
            pushif(1);
    }
}

static void do_else(int c)
{
    skipline(c);
    if (ifstack != 0 && ifstack->state == 1) {
        skip(0, 0);
        ifstack = ifstack->next;
    } else
        error(e_else);
}

static void do_elif(int c)
{
    skipline(c);
    if (ifstack != 0 && ifstack->state == 1) {
        while (directive == 10 || directive == 8)
            skip(2, 1);
        ifstack = ifstack->next;
    } else
        error(e_elif);
}

static void do_endif(int c)
{
    skipline(c);
    if (ifstack != 0)
        ifstack = ifstack->next;
    else
        error(e_endif);
}

static int getname(short c)
{
    register char *p;

    for (p = Tokenbuf; (_ctype[c + 1] & 0xc) || (_ctype[c + 1] & 2) || c == '_' || c == '$'; c = get_char())
        if (p < Tokenbuf + sig_chars)
            *p++ = c;
    *p = 0;
    return c;
}

void *xmalloc(unsigned n)
{
    char *p;

    p = sbrk(n);
    if ((int)p == -1)
        fatal(e_nomem);
    return p;
}

/* "<dir>name" -> the directory part, or "" */
static char *incname(char *s)
{
    char *end;
    char *p;

    if (*s == 0)
        return "";
    end = s + strlen(s) - 1;
    if (*end == '>')
        for (p = end - 1; p >= s; p--)
            if (*p == '<') {
                if (end[-1] == ':' || end[-1] == '\\' || end[-1] == '/')
                    *end = 0;
                else
                    *end = '\\';
                *p = 0;
                return p + 1;
            }
    return "";
}
