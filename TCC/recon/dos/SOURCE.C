/* source.c - the stack of input sources: files, macro text, strings (TCC.EXE code segment 25ce).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:502C-503F, laid out by TCC in identifier-hash order */
unsigned char *src_end;                  /* 502C */
struct Source *src_free;                 /* 5030 */
unsigned char *src_ptr;                  /* 5034 */
void *lex_source_5038;                   /* 5038 */
struct Source *cur_file_source;          /* 503C */

static char newline_text[] = "\r";      /* pushed after a file is opened, so that its first line is line 1 */
StringSource string_source = { SRC_STRING };
static char eof_text[2] = { '\r', EOF_CHAR };   /* what a file reads as once _read returns nothing */

/* Makes s the current source and loads src_ptr/src_end from its buffer. */
static void near set_current_source(Source *s)
{
    cur_source = s;
    src_ptr = s->buf + s->pos;
    src_end = s->buf + s->len;
}

/* Pushes a new input source on top of the current one, saving the current read position. */
static void near push_source(Source *s)
{
    if (cur_source != 0)
        cur_source->pos = src_ptr - cur_source->buf;
    s->prev = cur_source;
    cur_source = s;
    src_ptr = s->buf + s->pos;
    src_end = s->buf + s->len;
}

/* Opens a source file and pushes it, saving the includer's file name, line and #if stack. 0 if it cannot be opened. */
int open_source_file(char *name)
{
    Source *s;
    register int fd;

    fd = _open(name, 0);
    if (fd < 0)
        return 0;
    s = mem_alloc(sizeof(Source) + 1024);
    s->handle = fd;
    s->len = 0;
    s->buf = (unsigned char *)(s + 1);
    s->pos = 0;
    s->u.file_name = cur_file_name;
    s->v.f.line = source_line;
    s->if_stack = if_stack;
    push_source(s);
    cur_file_source = s;
    if_stack = 0;
    cur_file_name = xalloc(strlen(name) + 1);
    strcpy(cur_file_name, name);
    source_line = 0;
    push_string_source(newline_text);
    if (opt_line_numbers || opt_debug_info || opt_asm_output) {
        s->v.f.omf_file = src_fileno;
        src_fileno = omf_note_source_open(cur_file_name);
    }
    return 1;
}

/* Closes a file source's handle and frees the record. */
static void near free_source_file(Source *s)
{
    _close(s->handle);
    mem_free(s);
}

/* Not called anywhere in TCC.EXE. */
static int near source_minus_one(void)
{
    return -1;
}

/* Pops the current source. At the end of an included file, restores the includer (mode 0: also reports
 * an unterminated #if). Returns 0 when the main file ends. */
int close_source_file(int mode)
{
    IfState *ifs;
    Source *s;
    Source *prev;

    if (cur_source == 0)
        return 0;
    switch (cur_source->handle) {
    case SRC_STRING:
    case SRC_MACRO:
        set_current_source(cur_source->prev);
        return 1;
    default:
        if (if_stack != 0) {
            if (mode == 0)
                error(0x24, if_stack->line);    /* Unexpected end of file in conditional started on line %d */
            while (if_stack != 0) {
                ifs = if_stack;
                if_stack = ifs->prev;
                mem_free(ifs);
            }
        }
        prev = cur_source->prev;
        if (prev != 0) {
            s = cur_source;
            if_stack = s->if_stack;
            source_line = s->v.f.line;
            if (mode == 0 && (opt_line_numbers || opt_debug_info || opt_asm_output))
                src_fileno = omf_note_source_close(s->v.f.omf_file);
            cur_line_num = source_line;
            cur_file_name = s->u.file_name;
            free_source_file(cur_source);
            cur_file_source = prev;
            set_current_source(prev);
            return 1;
        }
        _close(cur_source->handle);
    }
    return 0;
}

/* Pushes macro text (a macro body, or an argument's text when m is 0) as an input source. While m expands,
 * its name is bound to what it shadows so that it does not expand recursively; source_getc_slow restores it. */
void push_macro_text_source(Macro *m, MacroArg *args, char *text)
{
    Source *s;
    Ident *id;
    char *p;
    register int n;

    if (m != 0) {
        id = (Ident *)(m->name - 10);
        id->binding = m->shadowed;
    }
    if (src_free != 0) {
        s = src_free;
        src_free = s->prev;
    } else {
        s = xalloc(22);
        s->handle = SRC_MACRO;
    }
    s->pos = 0;
    for (p = text, n = 0; *p != 0 && (*p & 0x80) == 0; p++, n++)
        ;
    s->len = n;
    s->v.macro = m;
    s->u.args = args;
    s->buf = (unsigned char *)text;
    push_source(s);
}

/* Pushes a C string as an input source. */
void push_string_source(char *text)
{
    string_source.buf = (unsigned char *)text;
    string_source.pos = 0;
    string_source.len = strlen(text);
    push_source((Source *)&string_source);
}

/* Called by GETC() when the current buffer is used up: reads the next block of a file, or pops a finished
 * source. Macro text holds codes 0x80 and up: an argument number, or one of 0xfc..0xff. */
int source_getc_slow(void)
{
    Ident *id;
    unsigned char *q;
    Source *s;
    MacroArg *p;
    register int c;

    do {
        switch (cur_source->handle) {
        default:
            c = _read(cur_source->handle, cur_source->buf, 1024);
            if (c > 0) {
                cur_source->len = c;
                cur_source->pos = 1;
                src_ptr = cur_source->buf + 1;
                src_end = cur_source->buf + c;
                return *cur_source->buf;
            }
            cur_source->pos = 1;
            cur_source->len = 2;
            cur_source->buf = (unsigned char *)eof_text;
            src_ptr = (unsigned char *)eof_text + 1;
            src_end = (unsigned char *)eof_text + 2;
            return '\r';
        case SRC_MACRO:
            s = cur_source;
            if ((c = *src_end) == 0) {
                p = (MacroArg *)s->v.macro;
                if (p != 0) {
                    id = (Ident *)(((Macro *)p)->name - 10);
                    ((Macro *)p)->shadowed = id->binding;
                    id->binding = (Symbol *)p;
                }
                set_current_source(s->prev);
                for (;;) {
                    p = s->u.args;
                    if (p == 0)
                        break;
                    s->u.args = p->next;
                    mem_free(p);
                }
                s->prev = src_free;
                src_free = s;
            } else {
                q = src_end + 1;
                switch (c) {
                case 0xfd:
                    c = *q++;
                    if ((c & 0x80) == 0 || c >= 0xfc) {
                        error(0x25);
                        q--;
                        c = 0;
                        break;
                    }
                    p = s->u.args;
                    for (c &= 0x7f; c > 1; c--)
                        p = p->next;
                    queued_string = &p->text;
                    c = '"';
                    break;
                case 0xfc:
                    c = 0;
                    cur_no_expand = 1;
                    break;
                case 0xff:
                    c = *q++;
                    break;
                default:
                    c &= 0x7f;
                    p = s->u.args;
                    for (c &= 0x7f; c > 1; c--)
                        p = p->next;
                    push_macro_text_source(0, 0, &p->text);
                case 0xfe:
                    c = 0;
                }
                s->buf = q;
                if (s == cur_source)
                    src_ptr = q;
                while (*q != 0 && (*q & 0x80) == 0)
                    q++;
                s->pos = 0;
                s->len = q - s->buf;
                if (s == cur_source)
                    src_end = q;
                if (c != 0)
                    return c;
            }
            break;
        case SRC_STRING:
            set_current_source(string_source.prev);
            break;
        case SRC_END:
            return EOF_CHAR;
        }
    } while (src_ptr >= src_end);
    return *src_ptr++;
}

/* Copies a quoted string or character constant through emit, the opening quote included. A string left by
 * a stringized macro argument (queued_string) is copied instead. Returns 0 at an unterminated end of line
 * (E111 if report is set). */
int scan_quoted_text(int quote, void (*emit)(char), int report)
{
    char *p;
    register int c;

    emit(quote);
    if (queued_string != 0) {
        for (p = queued_string; *p != 0; p++) {
            if (*p == ' ' && p[1] == 0)
                break;
            emit(*p);
        }
        emit(quote);
        queued_string = 0;
        return 1;
    }
    while ((c = GETC()) != EOF_CHAR && c != '\r') {
        if (c == '\\') {
            c = GETC();
            if (c != '\r')
                emit('\\');
            else {
                c = GETC();
                if (c != '\n')
                    UNGETC();
                lex_newline();
                continue;
            }
        } else if ((char)quote == c) {
            emit(c);
            return 1;
        }
        emit(c);
    }
    if (report)
        error(0x6f);                        /* Unterminated string or character constant */
    UNGETC();
    return 0;
}
