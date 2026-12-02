/* expand.c - preprocessor macro invocation: argument collection, built-in macros (TCC.EXE code segment 2493).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:501C-5021, laid out by TCC in identifier-hash order */
char near *tokbuf_ptr;                   /* 501C */
struct Ident *current_ident;             /* 501E */

static void near macro_arg_count_error(char *name);

/* Expands the macro bound to current_ident: for a function-like macro, reads the argument list and pushes the
 * body as an input source with the arguments. Returns 0 if a function-like macro name is not followed by '('. */
int expand_macro_call(void)
{
    Macro *m;
    MacroArg *a;
    MacroArg *head;
    MacroArg *tail;
    char *s;
    char c;
    char *p;
    register int n;

    m = (Macro *)current_ident->binding;
    if (m->nparams == -1) {
        push_macro_text_source(m, 0, &m->body);
        return 1;
    }
    head = 0;
    tail = 0;
    do {
        c = pp_skip_space_getc(' ');
        if (line_mode_on)
            break;
    } while (c == '\r');
    if (c != '(') {
        UNGETC();
        return 0;
    }
    n = m->nparams;
    s = tokbuf_ptr;
    c = lex_read_macro_arg_text();
    while (*s == ' ')
        s++;
    if (*s == 0 && c == ')') {
        if (n)
            macro_arg_count_error(m->name);
        push_macro_text_source(m, 0, &m->body);
        return 1;
    }
    for (;;) {
        p = s + strlen(s) - 1;
        while (p >= s && *p == ' ')
            p--;
        p[1] = 0;
        if (n == 0) {
            macro_arg_count_error(m->name);
            return 1;
        }
        a = mem_alloc(strlen(s) + sizeof(MacroArg));
        strcpy(&a->text, s);
        if (tail)
            tail->next = a;
        else
            head = a;
        a->next = 0;
        tail = a;
        n--;
        if (c != ',')
            break;
        s = tokbuf_ptr;
        c = lex_read_macro_arg_text();
        while (*s == ' ')
            s++;
    }
    if (n)
        macro_arg_count_error(m->name);
    push_macro_text_source(m, head, &m->body);
    return 1;
}

/* E56 Wrong number of arguments in call of '%s' */
static void near macro_arg_count_error(char *name)
{
    error(0x38, name);
}

/* Recognizes the predefined macros: 1 __STDC__ (only with -A), 2 __FILE__, 3 __LINE__, 4 __DATE__,
 * 5 __TIME__; 0 for any other name. */
int expand_builtin_macro(char *name)
{
    if (name[0] == '_' && name[1] == '_') {
        name += 2;
        if (strcmp(name, "STDC__") == 0 && opt_keywords)
            return 1;
        if (strcmp(name, "FILE__") == 0)
            return 2;
        if (strcmp(name, "LINE__") == 0)
            return 3;
        if (strcmp(name, "DATE__") == 0)
            return 4;
        if (strcmp(name, "TIME__") == 0)
            return 5;
    }
    return 0;
}
