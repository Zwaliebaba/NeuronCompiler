/* ppinput.c - preprocessor input: white space, comments, rest of line (TCC.EXE code segment 25ad).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* Character sink that discards: passed to scan_quoted_text to skip a quoted string. */
void ppinput_nop(char c)
{
}

/* Skips blanks and comments starting with c; returns the first other character. */
int pp_skip_space_getc(register int c)
{
    for (;;) {
        if (c == '/') {
            if (GETC() == '*')
                skip_comment();
            else {
                UNGETC();
                return '/';
            }
        } else if (c != ' ' && c != '\n' && c != '\t' && c != '\v')
            break;
        c = GETC();
    }
    return c;
}

/* Skips to the end of the line, starting with c: comments and quoted strings may not end it. */
void pp_skip_to_eol(short c)
{
    while (c != EOF_CHAR && c != '\r') {
        if (c == '/') {
            if (GETC() == '*')
                skip_comment();
            else
                UNGETC();
        } else if (c == '\\') {
            if (GETC() == '\r')
                lex_newline();
        } else if (c == '"' || c == '\'') {
            if (scan_quoted_text(c, ppinput_nop, 0) == 0)
                return;
        }
        c = GETC();
    }
    UNGETC();
}

/* Skips a comment whose opening slash-star has been read. With -C, comments nest. */
void skip_comment(void)
{
    int line;
    register int c, depth;

    line = source_line;
    depth = 0;
    for (;;) {
        c = GETC();
again:
        if (c == EOF_CHAR) {
            error(0x39, line);              /* Unexpected end of file in comment started on line %d */
            return;
        }
        if (c == '\r')
            lex_newline();
        else if (c == '/' && opt_nested_comments) {
            if ((c = GETC()) == '*')
                depth++;
            else
                goto again;
        } else if (c == '*') {
            if (GETC() == '/') {
                depth--;
                if (depth < 0)
                    return;
            } else
                UNGETC();
        }
    }
}
