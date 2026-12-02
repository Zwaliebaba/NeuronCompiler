/* input.c - macro expansion of makefile lines ($(NAME), $d(NAME), $* $< $: $. $&) into Expbuf.
 * Also defines MAKE's message texts (DGROUP 020C-0571). */
#include "make.h"

/* The message arrays and the _BSS buffers below are used by the other modules (see make.h). */

char errors_in_compile[] = "*** %d errors in compile ***\n";
char fatal_str[] = "Fatal";
char error_str[] = "Error";
char dont_know_how[] = "'%s' does not exist - don't know how to make it";
char unable_to_execute[] = "Unable to execute command: %s";
char bad_arg_msg[] = "Incorrect command line argument: %s";
char cant_open_makefile[] = "Unable to open makefile";
char e_nomem[] = "Not enough memory";
char e_errdir[] = "Error directive: %s";
char args_too_long[] = "Command arguments too long";
char eof_in_conditional[] = "Unexpected end of file in conditional started at line %d";
char e_unknown[] = "Unknown preprocessor statement";
char e_badinc[] = "Bad filename format in include statement";
char e_toolong[] = "Filename too long";
char e_noend[] = "No filename ending";
char e_noinc[] = "Unable to open include file '%s'";
char macro_too_long[] = "Macro expansion too long";
char if_too_long[] = "If statement too long";
char command_too_long[] = "Command too long";
char rule_too_long[] = "Rule line too long";
char e_badundef[] = "Bad undef statement syntax";
char e_else[] = "Misplaced else statement";
char command_syntax[] = "Command syntax error";
char e_elif[] = "Misplaced elif statement";
char e_endif[] = "Misplaced endif statement";
char bad_const_char[] = "Illegal character in constant expression '%c'";
char if_syntax[] = "Expression syntax error in !if statement";
char bad_octal[] = "Illegal octal digit";
char char_const_too_long[] = "Character constant too long";
char division_by_zero[] = "Division by zero";
char target_redefined[] = "Redefinition of target '%s'";
char no_redirection[] = "Command line redirection not supported";

/* _BSS 15B4:0CDA-16FD. TCC allocates tentative definitions in identifier-hash order
 * (h = (len*32 + first + 4*last) & 0x3ff, see TCC ident.c), so these names were chosen to give the
 * original layout: Dir 0CDA, Ext 0CDE, Fname 0CE2, Fpath 0CE6 (never used), Fdrive 0CEA, Expbuf 0CEE,
 * Pullp 14EE, Putptr 14F2, Tokenbuf 14F6, Curmacro 16F6, Overflow 16FA. The real names are unknown. */
char *Dir;
char *Ext;
char *Fname;
char *Fpath;
char *Fdrive;
char Expbuf[2048];
char *Pullp;
char *Putptr;
char Tokenbuf[512];
Macro *Curmacro;
char *Overflow;

static int nextc(void);
static int get_name(int (*get)(void));
static int defined_test(int (*get)(void));
static void flush_token(void);
static void expand_macro(int defd, int special);

int expand_if(int c)
{
    Overflow = if_too_long;
    Putptr = Expbuf;
    *Putptr = 0;
    while (c != -1 && c != '\n') {
        if (c == '$') {
            c = get_char();
            if (c == '(') {
                c = get_name(get_char);
                if (c == -1)
                    break;
                if (Curmacro)
                    expand_macro(1, 0);
                else
                    putch('0');
            } else if (c == 'd') {
                c = get_char();
                if (c != '(') {
                    putch('$');
                    putch('d');
                    continue;
                }
                if (defined_test(get_char) == -1)
                    break;
            } else {
                putch('$');
                continue;
            }
        } else
            putch(c);
        c = get_char();
    }
    return 1;
}

static int special_macro(int c)
{
    if (c == '*')
        fnmerge(Tokenbuf, Fdrive, Dir, Fname, NULL);
    else if (c == '<')
        fnmerge(Tokenbuf, Fdrive, Dir, Fname, Ext);
    else if (c == ':')
        fnmerge(Tokenbuf, Fdrive, Dir, NULL, NULL);
    else if (c == '.')
        fnmerge(Tokenbuf, NULL, NULL, Fname, Ext);
    else if (c == '&')
        strcpy(Tokenbuf, Fname);
    else
        return 1;
    flush_token();
    return 0;
}

static void expand_macro(int defd, int special)
{
    Macro *m;
    char *save;
    int c;

    if (Curmacro) {
        m = Curmacro;
        save = Pullp;
        Pullp = m->name + strlen(m->name) + 1;
        if (debug)
            print("Pullp = %s", Pullp);
        m->flags |= 2;
        c = nextc();
        while (c != -1) {
            if (c == '$') {
                c = nextc();
                if (c == '(') {
                    c = get_name(nextc);
                    if (c == -1)
                        break;
                    expand_macro(defd, 0);
                } else if (defd && c == 'd') {
                    c = nextc();
                    if (c != '(') {
                        putch('$');
                        putch('d');
                        continue;
                    }
                    if (defined_test(nextc) == -1)
                        break;
                } else if (!special || special_macro(c)) {
                    putch('$');
                    continue;
                }
            } else
                putch(c);
            c = nextc();
        }
        m->flags &= ~2;
        Pullp = save;
    }
}

void expand_rule(int c)
{
    Overflow = rule_too_long;
    Putptr = Expbuf;
    Expbuf[0] = 0;
    while (c != -1 && c != '\n') {
        if (c == '$') {
            c = get_char();
            if (c == '(') {
                c = get_name(get_char);
                if (c == -1)
                    break;
                expand_macro(0, 0);
            } else {
                putch('$');
                continue;
            }
        } else
            putch(c);
        c = get_char();
    }
}

void expand_command(char *line, char *target)
{
    char drive[3];
    char dir[66];
    char name[9];
    char ext[5];
    int c;

    Fdrive = drive;
    Dir = dir;
    Fname = name;
    Ext = ext;
    Overflow = command_too_long;
    fnsplit(target, drive, dir, name, ext);
    Pullp = line;
    Putptr = Expbuf;
    Expbuf[0] = 0;
    c = nextc();
    while (c != -1) {
        if (c == '$') {
            c = nextc();
            if (c == '(') {
                c = get_name(nextc);
                if (c == -1)
                    break;
                expand_macro(0, 1);
            } else if (special_macro(c)) {
                putch('$');
                continue;
            }
        } else
            putch(c);
        c = nextc();
    }
}

/* 1000:0E9A: an empty function (a lone RET), referenced nowhere */
void unused_0e9a(void)
{
}

void skip_line(int c)
{
    while (c != -1 && c != '\n')
        c = get_char();
}

static int get_name(int (*get)(void))
{
    char *p;
    short c;

    p = Tokenbuf;
    while ((c = (*get)()) == ' ')
        ;
    for (;;) {
        if (c == -1 || c == '\n') {
            *p = 0;
            flush_token();
            return -1;
        }
        if (c == ')')
            break;
        *p++ = c;
        c = (*get)();
    }
    p--;
    while (p >= Tokenbuf && *p == ' ')
        ;
    *++p = 0;
    Curmacro = find_macro();
    return ')';
}

static void flush_token(void)
{
    char *p;

    for (p = Tokenbuf; *p; p++)
        putch(*p);
}

static int defined_test(int (*get)(void))
{
    char *p;
    short c;

    p = Tokenbuf;
    while ((c = (*get)()) == ' ')
        ;
    for (;;) {
        if (c == -1 || c == '\n') {
            *p = 0;
            flush_token();
            return -1;
        }
        if (c == ')')
            break;
        *p++ = c;
        c = (*get)();
    }
    do
        p--;
    while (p >= Tokenbuf && *p == ' ');
    *++p = 0;
    if (isdef(Tokenbuf))
        putch('1');
    else
        putch('0');
    return ')';
}

void putch(int c)
{
    if (Putptr < Expbuf + sizeof Expbuf)
        *Putptr++ = c;
    else if (Putptr == Expbuf + sizeof Expbuf)
        error(Overflow);
    *Putptr = 0;
}

static int nextc(void)
{
    char c;

    c = *Pullp;
    if (c != 0) {
        Pullp++;
        return c;
    }
    return -1;
}

/* 1000:1069: an empty function (a lone RET), referenced nowhere */
void unused_1069(void)
{
}
