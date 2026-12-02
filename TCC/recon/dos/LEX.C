/* lex.c - the lexer (TCC.EXE code segment 28ee).
 * Reconstructed from the binary; compiles with TCC 2.0 (through TASM, for the inline asm) to the same code bytes.
 * next_token reads characters through char_class_ptr, one of three class tables: C text, the text of a
 * #define/#include/#line (pp_read_line_text) and macro arguments (lex_read_macro_arg_text). A class > 0 is a
 * one-character token; the others select a case of next_token's switch. */

#pragma inline

#include "tcc.h"

#define isdigit(c)  (_ctype[(c) + 1] & 0x02)
#define isxdigit(c) (_ctype[(c) + 1] & 0x12)

static int near scan_number(char c);
static int near convert_number(int radix);
static int near lex_char_constant(void);
static void near tokbuf_putc(char c);
static int near pp_expr_primary(void);
static int near lex_literal_char(char quote);
static void near error_unterminated_literal(void);

char month_names[36] = "JanFebMarAprMayJunJulAugSepOctNovDec";

unsigned char token_flags[108] = {
    0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x08, 0x10, 0x10, 0x10, 0x10, 0x10, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0xa0, 0xa0, 0xc0, 0xc0, 0x80, 0x80, 0x80, 0x80,
    0x04, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x20, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x40, 0xc0, 0x00
};

unsigned char punct_token[10]        = { 0x28, 0x18, 0x19, 0x16, 0x14, 0x17, 0x1b, 0x1a, 0x09, 0x00 };
unsigned char punct_assign_token[10] = { 0x23, 0x0e, 0x0f, 0x0c, 0x0a, 0x0d, 0x11, 0x10, 0x22, 0x00 };
unsigned char punct_double_token[10] = { 0x00, 0x00, 0x21, 0x00, 0x2b, 0x00, 0x00, 0x20, 0x22, 0x00 };

char char_class[3][256] = {
    {
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -9, -9, -9, -9, -20, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -25, -18, -18, -18, -18, -18,
        -9, 0, -12, -18, -18, -1, -2, -14, 1, 2, -3, -4, 8, -15, -16, -5,
        -11, -11, -11, -11, -11, -11, -11, -11, -11, -11, 31, 7, -17, -8, -19, 30,
        -18, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
        -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, 3, -22, 4, -6, -10,
        -18, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
        -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, 5, -7, 6, 41, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
        -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18, -18,
    },
    {
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -9, -26, -26, -20, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -25, -26, -26, -26, -26, -26,
        -26, -26, -31, -29, -26, -26, -26, -31, -26, -26, -26, -26, -26, -26, -26, -30,
        -11, -11, -11, -11, -11, -11, -11, -11, -11, -11, -26, -26, -26, -26, -26, -26,
        -26, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
        -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -26, -28, -26, -26, -10,
        -26, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
        -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
    },
    {
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -9, -26, -26, -20, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -25, -26, -26, -26, -26, -26,
        -26, -26, -27, -26, -26, -26, -26, -27, 1, 2, -26, -26, 8, -26, -26, -30,
        -11, -11, -11, -11, -11, -11, -11, -11, -11, -11, -26, -26, -26, -26, -26, -26,
        -26, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
        -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -26, -32, -26, -26, -10,
        -26, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
        -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
        -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26, -26,
    },
};

void lex_init(void)
{
    char_class_ptr = (char near *)char_class[0];
    tokbuf_ptr = (char near *)work_buf;
    cur_file_source = 0;
    lex_source_5038 = 0;
    macro_source_free = 0;
}

void unget_token(void)
{
    token_pushed_back = 1;
}

unsigned char next_token(void)
{
    short c;
    short cls;
    int c2;

    if (token_pushed_back) {
        token_pushed_back = 0;
        return cur_token;
    }
    for (;;) {
        c = GETC();
again:
        switch (cls = char_class_ptr[c]) {
        case -9:
            continue;
        case -10:
            token_line = src_line;
            token_file = src_file_index;
            scan_identifier(c);
            if (tokbuf_ptr < work_buf + 4095 - opt_ident_length)
                tokbuf_ptr[opt_ident_length] = 0;
            if (char_class_ptr == char_class[1])
                return cur_token = 0x2f;
            if ((c = lookup_identifier()) >= 0)
                goto again;
            ident_is_disabled_macro = c < -1;
            if (char_class_ptr == char_class[2])
                return cur_token = 0x2f;
            token_value = (unsigned long)&cur_ident->name;
            if ((c = cur_ident->value) == 0)
                return cur_token = 0x2f;
            return cur_token = c;
        default:
            token_line = src_line;
            token_file = src_file_index;
            return cur_token = cls;
        case -22:
            c2 = GETC();
            if (c2 == '\r') {
splice:
                lex_newline();
                if (GETC() == '\n')
                    continue;
unget:
                UNGETC();
                continue;
            }
            if (c2 == '?') {
                token_line = src_line;
                token_file = src_file_index;
                return cur_token = 0x1e;
            }
            UNGETC();
        case -18:
            error(0x3a, c, c);
            continue;
        case -25:
            if (close_source_file(0))
                continue;
            return cur_token = 0;
        case -20:
            if (line_mode)
                return cur_token = 0x68;
            lex_newline();
            c = pp_skip_space_getc(' ');
            if (c != '#')
                goto unget;
            pp_directive(1);
            continue;
        case -11:
            token_line = src_line;
            token_file = src_file_index;
            cls = scan_number(c);
            if (char_class_ptr != char_class[0])
                continue;
            return cur_token = convert_number(cls);
        case -5:
            cls = -cls;
            token_line = src_line;
            token_file = src_file_index;
            c2 = GETC();
            if (c2 == '*')
                goto comment;
            if (punct_double_token[5] && c2 == c)
                return cur_token = punct_double_token[5];
            if (c2 == '=')
                return cur_token = punct_assign_token[5];
            UNGETC();
            return cur_token = punct_token[5];
        case -8: case -7: case -6: case -4: case -3: case -2: case -1: case 0:
            cls = -cls;
            token_line = src_line;
            token_file = src_file_index;
            c2 = GETC();
            if (punct_double_token[cls] && c2 == c)
                return cur_token = punct_double_token[cls];
            if (c2 == '=')
                return cur_token = punct_assign_token[cls];
            UNGETC();
            return cur_token = punct_token[cls];
        case -12:
            token_line = src_line;
            token_file = src_file_index;
            return cur_token = 0x32;
        case -14:
            token_line = src_line;
            token_file = src_file_index;
            return cur_token = lex_char_constant();
        case -15:
            token_line = src_line;
            token_file = src_file_index;
            c = GETC();
            if (c == '-')
                return cur_token = 0x2c;
            if (c == '=')
                return cur_token = 0x0b;
            if (c == '>')
                return cur_token = 0x2e;
            UNGETC();
            return cur_token = 0x15;
        case -16:
            token_line = src_line;
            token_file = src_file_index;
            c = GETC();
            if (char_class_ptr[c] == -11) {
                UNGETC();
                cls = scan_number('.');
                return cur_token = convert_number(cls);
            }
            if (c == '.') {
                c = GETC();
                if (c != '.')
                    error(0x45);
                else
                    return cur_token = 0x33;
            }
            UNGETC();
            return cur_token = 0x2d;
        case -17:
            token_line = src_line;
            token_file = src_file_index;
            c = GETC();
            if (c == '=')
                return cur_token = 0x26;
            if (c == '<') {
                c = GETC();
                if (c == '=')
                    return cur_token = 0x12;
                UNGETC();
                return cur_token = 0x1c;
            }
            UNGETC();
            return cur_token = 0x24;
        case -19:
            token_line = src_line;
            token_file = src_file_index;
            c = GETC();
            if (c == '=')
                return cur_token = 0x27;
            if (c == '>') {
                c = GETC();
                if (c == '=')
                    return cur_token = 0x13;
                UNGETC();
                return cur_token = 0x1d;
            }
            UNGETC();
            return cur_token = 0x25;
        case -28:
            c = GETC();
            if (c == '\r')
                goto splice;
            UNGETC();
            tokbuf_putc_escaped('\\');
            continue;
        case -32:
            c = GETC();
            if (c == '\r')
                goto splice;
        case -26:
            tokbuf_putc_escaped(c);
            continue;
        case -30:
            c = GETC();
            if (c == '*') {
comment:
                skip_comment();
                continue;
            }
            UNGETC();
            tokbuf_putc_escaped('/');
            continue;
        case -27:
            if (scan_quoted_text(c, tokbuf_putc_escaped, 1))
                continue;
            return cur_token = 0x68;
        case -31:
            if (scan_quoted_text(c, tokbuf_putc_escaped, 0))
                continue;
            return cur_token = 0x68;
        case -29:
            c = GETC();
            if (c == '#') {
                while (tokbuf_ptr > work_buf && tokbuf_ptr[-1] == ' ')
                    tokbuf_ptr--;
                tokbuf_putc(0xfe);
                pp_skip_space_getc(' ');
            } else {
                tokbuf_putc(0xfd);
                pp_skip_space_getc(c);
            }
            goto unget;
        }
    }
}

/* Reads the rest of a directive line into the token buffer, each parameter name replaced by 0x80 + its
 * number. mode 0 uses the #define/#include class table, otherwise the macro-argument one. */
void pp_read_line_text(struct MacroArg *params, int mode)
{
    int n;

    if (mode)
        char_class_ptr = (char near *)char_class[2];
    else
        char_class_ptr = (char near *)char_class[1];
    *tokbuf_ptr = 0;
    line_mode = 1;
    for (;;) {
        switch (next_token()) {
        case 0x2f:
            if ((n = macro_param_index(params)) != 0)
                tokbuf_putc(n + 0x80);
            else
                tokbuf_ptr += strlen(tokbuf_ptr);
            break;
        case 0x68:
            UNGETC();
        case 0:
            goto done;
        }
    }
done:
    char_class_ptr = (char near *)char_class[0];
    if (tokbuf_ptr >= work_buf + 4095)
        error(0x2b);
    line_mode = 0;
    tokbuf_ptr = (char near *)work_buf;
}

/* Reads one macro argument's text; returns the character that ended it: ',', ')' or EOF_CHAR. */
unsigned char lex_read_macro_arg_text(void)
{
    char near *saved_class;
    char near *start;
    register int depth;
    register int end;

    start = tokbuf_ptr;
    *start = 0;
    saved_class = char_class_ptr;
    char_class_ptr = (char near *)char_class[2];
    depth = 0;
    for (;;) {
        switch (next_token()) {
        case 0x2f:
            if (ident_is_disabled_macro) {
                movmem(tokbuf_ptr, tokbuf_ptr + 1, strlen(tokbuf_ptr) + 1);
                *tokbuf_ptr++ = 0xfc;
            }
            tokbuf_ptr += strlen(tokbuf_ptr);
            break;
        case 1:
            depth++;
            tokbuf_putc_escaped('(');
            break;
        case 2:
            if (depth <= 0) {
                end = ')';
                goto done;
            }
            depth--;
            tokbuf_putc_escaped(')');
            break;
        case 8:
            if (depth > 0)
                tokbuf_putc_escaped(',');
            else {
                end = ',';
                goto done;
            }
            break;
        case 0:
            end = EOF_CHAR;
            goto done;
        }
    }
done:
    if (tokbuf_ptr >= work_buf + 4095)
        error(0x2b);
    char_class_ptr = saved_class;
    tokbuf_ptr = start;
    return end;
}

void lex_newline(void)
{
    src_line++;
}

/* Copies an identifier that starts with c into the token buffer (truncated to its size), leaving
 * tokbuf_ptr where it was. */
void scan_identifier(int c)
{
    asm mov di, tokbuf_ptr
    asm push di
    asm push ds
    asm pop es
    asm mov bx, offset char_class
    asm cld
    asm mov dx, c
store:
    asm cmp di, offset work_buf + 4095
    asm jnc fetch
    asm mov al, dl
    asm stosb
fetch:
    asm mov cx, word ptr src_end
    asm lds si, src_ptr
    asm sub cx, si
    asm jcxz refill
next:
    asm lodsb
    asm xor ah, ah
    asm mov dx, ax
    asm xlat byte ptr es:[bx]
    asm cmp al, 0f6h
    asm jnz notalpha
digit:
    asm cmp di, offset work_buf + 4095
    asm jnc skip
    asm mov al, dl
    asm stosb
skip:
    asm loop next
refill:
    asm push bx
    asm push cx
    asm push es
    asm pop ds
    source_getc_slow();
    asm push ds
    asm pop es
    asm pop cx
    asm pop bx
    asm cld
    asm mov dx, ax
    asm xlat
    asm cmp al, 0f6h
    asm jz store
    asm cmp al, 0f5h
    asm jz store
    asm mov si, word ptr src_ptr
    asm jmp short done
notalpha:
    asm cmp al, 0f5h
    asm jz digit
done:
    asm push es
    asm pop ds
    asm dec si
    asm mov word ptr src_ptr, si
    asm xor al, al
    asm stosb
    asm pop tokbuf_ptr
}

/* Looks up the identifier in the token buffer. Returns the next character when a macro was expanded
 * (next_token rescans it), -1 for a disabled macro and -2 for an ordinary identifier (in cur_ident).
 * The built-in macros return the first character of their expansion. */
int lookup_identifier(void)
{
    int noexp;

    noexp = no_expand_next;
    no_expand_next = 0;
    if (noexp) {
        cur_ident = intern_name(tokbuf_ptr, 0);
        return -2;
    }
    switch (expand_builtin_macro(tokbuf_ptr)) {
    case 2:
        pending_string = cur_file_name;
        return '"';
    case 3:
        __itoa10_far(src_line, ident_buf);
        push_string_source(ident_buf + 1);
        return ident_buf[0];
    case 1:
        return '1';
    case 4:
        movmem(month_names + (compile_date.da_mon - 1) * 3, ident_buf, 3);
        ident_buf[3] = ' ';
        ident_buf[4] = compile_date.da_day / 10 + '0';
        ident_buf[5] = compile_date.da_day % 10 + '0';
        ident_buf[6] = ' ';
        __itoa10_far(compile_date.da_year, ident_buf + 7);
        pending_string = ident_buf;
        return '"';
    case 5:
        ident_buf[0] = compile_time.ti_hour / 10 + '0';
        ident_buf[1] = compile_time.ti_hour % 10 + '0';
        ident_buf[2] = ':';
        ident_buf[3] = compile_time.ti_min / 10 + '0';
        ident_buf[4] = compile_time.ti_min % 10 + '0';
        ident_buf[5] = ':';
        ident_buf[6] = compile_time.ti_sec / 10 + '0';
        ident_buf[7] = compile_time.ti_sec % 10 + '0';
        ident_buf[8] = 0;
        pending_string = ident_buf;
        return '"';
    }
    if (line_mode && strcmp(tokbuf_ptr, "defined") == 0)
        return pp_expr_primary();
    if (lookup_macro_for_token()) {
        if (expand_macro_call() == 0)
            return -1;
        return GETC();
    }
    return -2;
}

/* defined name / defined(name) in #if: returns '1' or '0' as the expansion. */
static int near pp_expr_primary(void)
{
    short c;
    int paren;
    char near *name;

    c = pp_skip_space_getc(' ');
    if (c == EOF_CHAR) {
        error(0x3b);
        return '0';
    }
    if (c == '(') {
        paren = 1;
        c = pp_skip_space_getc(' ');
        if (c == EOF_CHAR) {
            error(0x3b);
            return '0';
        }
    } else
        paren = 0;
    if (char_class[0][c] != -10) {
        error(0x3b);
        return '0';
    }
    name = tokbuf_ptr;
    scan_identifier(c);
    tokbuf_ptr = name;
    if (paren && (c = pp_skip_space_getc(' ')) != ')') {
        error(0x3b);
        UNGETC();
    }
    if (is_macro_defined(name))
        return '1';
    return '0';
}

/* Copies a number that starts with c into the token buffer. Returns its radix (8, 10, 16), or 0 for a
 * floating constant; token_num_kind gets the kind its suffixes give. */
static int near scan_number(char c)
{
    int seen_dot;
    int seen_exp;
    int radix;

    seen_dot = 0;
    seen_exp = 0;
    if (c == '0') {
        tokbuf_putc_escaped('0');
        c = GETC();
        if (c == 'x' || c == 'X') {
            tokbuf_putc_escaped(c);
            c = GETC();
            radix = 16;
        } else
            radix = 8;
    } else
        radix = 10;
    for (;;) {
        switch (c) {
        case '8': case '9':
            if (radix == 8 && char_class_ptr == char_class[0]) {
                error(0x3c);
                break;
            }
            tokbuf_putc_escaped(c);
            break;
        case '.':
            if (char_class_ptr == char_class[0]) {
                if (seen_dot)
                    error(0x66);
                if (seen_exp)
                    error(0x67);
            }
            seen_dot = 1;
            radix = 0;
            tokbuf_putc_escaped(c);
            break;
        case 'e': case 'E':
            if (radix == 16) {
                tokbuf_putc_escaped(c);
                break;
            }
            if (char_class_ptr == char_class[0] && seen_exp)
                error(0x68);
            seen_exp = 1;
            radix = 0;
            tokbuf_putc_escaped(c);
            c = GETC();
            if (c == '-' || c == '+') {
                tokbuf_putc_escaped(c);
                c = GETC();
            }
            if (char_class[0][c] != -11)
                goto bad_exponent;
        case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7':
digit:
            tokbuf_putc_escaped(c);
            break;
bad_exponent:
            if (char_class_ptr == char_class[0])
                error(0x69);
            UNGETC();
            token_num_kind = 0xd;
            return 0;
        case 'a': case 'b': case 'c': case 'd':
        case 'A': case 'B': case 'C': case 'D':
            if (radix == 16)
                goto digit;
            UNGETC();
            token_num_kind = 5;
            return radix;
        case 'f': case 'F':
            tokbuf_putc_escaped(c);
            if (radix == 16)
                break;
            token_num_kind = 0xc;
            return 0;
        case 'l': case 'L':
            tokbuf_putc_escaped(c);
            if (seen_dot || seen_exp) {
                token_num_kind = 0xe;
                return 0;
            }
            token_num_kind = 8;
            c = GETC();
            if (c == 'u' || c == 'U')
                goto unsigned_long;
unget:
            UNGETC();
            return radix;
        case 'u': case 'U':
            if (seen_dot || seen_exp) {
                UNGETC();
                token_num_kind = 0xd;
                return 0;
            }
            tokbuf_putc_escaped(c);
            token_num_kind = 6;
            c = GETC();
            if (c != 'l' && c != 'L')
                goto unget;
unsigned_long:
            token_num_kind = 9;
            tokbuf_putc_escaped(c);
            return radix;
        default:
            if (seen_dot || seen_exp) {
                UNGETC();
                token_num_kind = 0xd;
                return 0;
            }
            UNGETC();
            token_num_kind = 5;
            return radix;
        }
        c = GETC();
    }
}

/* Converts the number in the token buffer; radix 0 is a floating constant. Integer constants get the
 * smallest kind that holds them (W169 when that makes them long). Returns the token. */
static int near convert_number(int radix)
{
    int c;
    char near *p;

    tokbuf_ptr = (char near *)work_buf;
    if (radix == 0) {
        __ld_scan(work_buf, &token_value);
        return '1';
    }
    token_value = 0;
    if (radix == 16)
        p = (char near *)work_buf + 2;
    else
        p = (char near *)work_buf;
    for (; *p; p++) {
        c = tolower(*p);
        if (c == 'l' || c == 'u')
            break;
        if (char_class[0][c] == -10)
            c += 10 - 'a';
        else
            c -= '0';
        token_value = token_value * radix + c;
    }
    c = token_num_kind;
    switch (token_num_kind) {
    case 5:
        if (radix == 10) {
            if (token_value > int_kind_limits[7].max)
                goto make_long;
            if (token_value > int_kind_limits[4].max)
                token_num_kind = 8;
        } else {
            if (token_value > int_kind_limits[7].max)
                goto make_long;
            if (token_value > int_kind_limits[5].max)
                token_num_kind = 8;
            else if (token_value > int_kind_limits[4].max)
                token_num_kind = 6;
        }
        break;
    case 6:
        if (token_value <= int_kind_limits[5].max)
            break;
        goto make_long;
    case 8:
        if (token_value > int_kind_limits[7].max)
make_long:
            token_num_kind = 9;
        break;
    }
    if (token_num_kind >= 8 && c < 8)
        warning(0xa9);
    return '0';
}

/* A character constant of up to two characters. */
static int near lex_char_constant(void)
{
    int ch;
    union {
        long l;
        int i;
        char c[2];
    } v;
    int n;

    v.i = 0;
    for (n = 0; (ch = lex_literal_char('\'')) != -1; n++)
        if (n < 2)
            v.c[n] = ch;
    if (n > 2)
        error(0x6e);
    if (n == 1) {
        if (opt_unsigned_char)
            v.l = (unsigned char)v.c[0];
        else
            v.l = v.c[0];
    }
    token_value = truncate_to_kind(v.i, 5);
    token_num_kind = 5;
    return '0';
}

/* One character of a character or string constant, escapes decoded; -1 at the closing quote. */
static int near lex_literal_char(char quote)
{
    int count;
    register int c;
    int v;

again:
    c = GETC();
    if (c == EOF_CHAR || c == '\r') {
        error_unterminated_literal();
        return -1;
    }
    if (c == quote)
        return -1;
    if (c == '\n')
        goto again;
    if (c != '\\')
        return c;
    c = GETC();
    switch (c) {
    case EOF_CHAR:
        error_unterminated_literal();
        return -1;
    case 'a':
        return 7;
    case 't':
        return 9;
    case 'n':
        return 10;
    case 'b':
        return 8;
    case 'r':
        return 13;
    case 'f':
        return 12;
    case 'v':
        return 11;
    case 'x':
        c = GETC();
        if (!isxdigit(c)) {
            UNGETC();
            return 'x';
        }
        v = 0;
        count = 1;
        for (;;) {
            v <<= 4;
            if (isdigit(c))
                v += c - '0';
            else
                v += tolower(c) - 'a' + 10;
            if (v > int_kind_limits[1].max) {
                cur_line = src_line;
                error(0x93);
                v = 0;
            }
            c = GETC();
            if (!isxdigit(c)) {
                UNGETC();
                if (count > 2)
                    warning(0xc0);
                return v;
            }
            count++;
        }
    case '\r':
        lex_newline();
        goto again;
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7':
        v = 0;
        count = 0;
        for (;;) {
            v = v * 8 + c - '0';
            if (v > int_kind_limits[1].max) {
                cur_line = src_line;
                error(0x93);
                v = 0;
            }
            c = GETC();
            if (c < '0' || c > '7') {
                UNGETC();
                if (count > 3)
                    warning(0xc0);
                return v;
            }
            count++;
        }
    default:
        return c;
    }
}

static void near error_unterminated_literal(void)
{
    error(0x6f);
}

/* The text of a string literal: from pending_string (__FILE__, __DATE__, __TIME__) or the source. Its
 * length goes to token_value; emit sends the bytes to the data segment. */
void read_string_literal(int emit)
{
    unsigned char *p;
    int c;

    *(int *)&token_value = 0;
    if (pending_string) {
        for (p = (unsigned char *)pending_string; *p; p++)
            if (*p != 0xfc) {
                (*(int *)&token_value)++;
                if (emit)
                    data_emit_byte(*p);
            }
        pending_string = 0;
    } else {
        while ((c = lex_literal_char('"')) != -1) {
            (*(int *)&token_value)++;
            if (emit)
                data_emit_byte(c);
        }
    }
}

static void near tokbuf_putc(char c)
{
    if (tokbuf_ptr < work_buf + 4095)
        *tokbuf_ptr++ = c;
    *tokbuf_ptr = 0;
}

/* Appends c to the token buffer; a byte >= 0x80 is preceded by 0xff. */
void tokbuf_putc_escaped(char c)
{
    if (tokbuf_ptr < work_buf + 4094) {
        if (c & 0x80)
            *tokbuf_ptr++ = 0xff;
        *tokbuf_ptr++ = c;
    }
    *tokbuf_ptr = 0;
}
