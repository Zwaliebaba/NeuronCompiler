/* pp.c - preprocessor directives: #define, #include, #if/#ifdef/#else/#endif, #pragma, #line, #error
 * (TCC.EXE code segment 24e5). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

static void pp_pragma(int c);
static void pp_error(int c);
static void pp_include(int c);
static void pp_define(int c);
static void pp_undef(int c);
static void pp_if(int c);
static void pp_ifdef(int c);
static void pp_ifndef(int c);
static void pp_else(int c);
static void pp_elif(int c);
static void pp_endif(int c);
static void pp_line(int c);
static char* tokbuf_trim_spaces(void);
static int pp_read_identifier(int c);

PpDirective pp_directive_table[12] = {
  {"pragma", 11, 0, pp_pragma},
  {"error", 12, 0, pp_error},
  {"include", 1, 0, pp_include},
  {"define", 2, 0, pp_define},
  {"undef", 3, 0, pp_undef},
  {"if", 7, 0, pp_if},
  {"ifdef", 4, 0, pp_ifdef},
  {"ifndef", 5, 0, pp_ifndef},
  {"else", 8, 0, pp_else},
  {"elif", 10, 0, pp_elif},
  {"endif", 6, 0, pp_endif},
  {"line", 9, 0, pp_line}
};

/* Reads a directive name after '#', looks it up in pp_directive_table and sets pp_directive_code. With
 * execute != 0 it calls the handler with the first character after the name; with 0 (pp_skip_false_group)
 * it only classifies the directive. Unknown name: E38. */
void pp_directive(int execute)
{
  PpDirective* d;
  char* p;
  int c;

  c = pp_skip_space_getc(' ');
  if (c == '\r' || c == EOF_CHAR)
  {
    pp_directive_code = 0;
    return;
  }
  cur_line = src_line;
  p = ident_buf;
  while (isalpha((unsigned char)c))
  {
    *p++ = c;
    c = GETC();
  }
  *p = 0;
  c = pp_skip_space_getc(c);
  for (d = pp_directive_table; d < pp_directive_table + 12; d++)
  {
    if (strcmp(d->name, ident_buf) == 0)
    {
      if (execute)
      {
        cur_line = src_line;
        d->handler(c);
      }
      else
      {
        pp_directive_code = d->code;
        UNGETC();
      }
      return;
    }
  }
  pp_directive_code = 0;
  error(0x26, ident_buf); /* Unknown preprocessor directive: '%s' */
  pp_skip_to_eol(c);
}

/* #pragma warn +xxx / -xxx / .xxx */
static int pragma_warn(int c)
{
  int sign;
  WarningEntry* w;
  int i;

  if (c == '-' || c == '+' || c == '.')
  {
    sign = c;
    c = pp_skip_space_getc(' ');
    if (isalpha((unsigned char)c))
    {
      c = pp_read_identifier(c);
      for (i = 0, w = warning_table; w->code[0] != 0; w++, i++)
      {
        if (w->code[0] == ident_buf[0] && w->code[1] == ident_buf[1] && w->code[2] == ident_buf[2])
        {
          if (sign == '.')
            warning_flags[i] = w->default_on;
          else if (sign == '+')
            warning_flags[i] = 1;
          else
            warning_flags[i] = 0;
        }
      }
      if (w != 0)
        return c;
    }
  }
  error(0x26, "pragma");
  return c;
}

/* #pragma inline: restarts the compile through the assembler path. */
static int pragma_inline(int c)
{
  if (!opt_asm_output)
  {
    if (opt_object_name != 0 && *opt_object_name == ' ')
      opt_object_name = out_file_name;
    longjmp(top_level_jmpbuf, 2);
  }
  return c;
}

/* #pragma saveregs */
static int pragma_saveregs(int c)
{
  saveregs_pending = 1;
  return c;
}

/* #pragma option -v / -v- / -v. */
static int pragma_option(int c)
{
  if (c != '-')
    goto bad;
  c = GETC();
  if (c != 'v')
  bad:
    error(0x26, "pragma");
  else
  {
    c = GETC();
    if (c == '-')
      opt_debug_info = 0;
    else if (c == '.')
      opt_debug_info = saved_options.optDebugInfo;
    else
      opt_debug_info = 1;
  }
  return c;
}

typedef struct PragmaHandler
{
  int (*handler)(int c);
  char* name;
} PragmaHandler;

static void pp_pragma(int c)
{
  PragmaHandler* p;
  PragmaHandler table[5] = {
    {pragma_warn, "warn"},
    {pragma_inline, "inline"},
    {pragma_saveregs, "saveregs"},
    {pragma_option, "option"},
    {0, 0}
  };

  if (isalpha((unsigned char)c))
  {
    c = pp_skip_space_getc(pp_read_identifier(c));
    for (p = table; p->name != 0; p++)
    {
      if (strcmp(ident_buf, p->name) == 0)
      {
        c = p->handler(c);
        break;
      }
    }
  }
  pp_skip_to_eol(c);
}

/* #error: F8 Error directive: %s */
static void pp_error(int c)
{
  tokbuf_ptr = work_buf;
  *tokbuf_ptr = 0;
  while (c != EOF_CHAR && c != '\r')
  {
    tokbuf_putc_escaped(c);
    c = GETC();
  }
  fatal(8, work_buf);
}

static void pp_include(int c)
{
  char* e;
  char* s;
  int delim;

  tokbuf_ptr = work_buf;
  if (c == '<' || c == '"')
  {
    work_buf[0] = 0;
    if (c == '<')
      delim = '>';
    else
      delim = '"';
    do
    {
      tokbuf_putc_escaped(c);
      c = GETC();
    } while (c != EOF_CHAR && c != '\r' && c != delim);
    if (c == delim)
    {
      tokbuf_putc_escaped(c);
      c = ' ';
    }
    tokbuf_ptr = work_buf;
    pp_skip_to_eol(c);
  }
  else
  {
    UNGETC();
    pp_read_line_text(0, 1);
  }
  s = tokbuf_trim_spaces();
  e = s + strlen(s) - 1;
  if (*s != '"' && *s != '<')
  {
    error(0x27); /* Bad file name format in include directive */
    return;
  }
  if ((*s == '"' && *e != '"') || (*s == '<' && *e != '>'))
  {
    error(0x28);
    return;
  }
  delim = *s;
  *e = 0;
  s++;
  if (strlen(s) >= 257)
  {
    error(0x23); /* File name too long */
    return;
  }
  strcpy(ident_buf, s);
  strcpy(work_buf, ident_buf);
  if (!((delim == '"' || ident_buf[1] == ':' || ident_buf[0] == '/' || ident_buf[0] == '\\' || *opt_include_dir == 0)
        && open_source_file(ident_buf))
      && !search_include_paths())
    error(0x29, ident_buf); /* Unable to open include file '%s' */
  backend.write_file_record();
}

/* Trims trailing and leading blanks of the token buffer; returns its first non-blank character. */
static char* tokbuf_trim_spaces(void)
{
  char* p;

  if (work_buf[0] == 0)
    return work_buf;
  for (p = work_buf + strlen(work_buf) - 1; p >= work_buf && (*p == ' ' || *p == '\r' || *p == '\t'); p--);
  if (p > work_buf || *p != ' ')
    p[1] = 0;
  else
    *p = 0;
  for (p = work_buf; *p == ' ' || *p == '\t'; p++);
  return p;
}

static void pp_define(int c)
{
  MacroArg* a;
  MacroArg* tail;
  MacroArg* head;
  char name[OS_PATH_BYTES];
  char* body;
  char* q;
  int n;

  if (!(isalpha((unsigned char)c)) && c != '_')
  {
    error(0x2c); /* Define directive needs an identifier */
    pp_skip_to_eol(c);
    return;
  }
  c = pp_read_identifier(c);
  if (expand_builtin_macro(ident_buf))
    error(0x2c);
  strcpy(name, ident_buf);
  n = -1;
  if (c != '(')
  {
    UNGETC();
    pp_read_line_text(0, 0);
  }
  else
  {
    head = 0;
    n = 0;
    tail = 0;
    c = pp_skip_space_getc(' ');
    if (c == ')')
      pp_read_line_text(0, 0);
    else
    {
      for (;;)
      {
        if (!(isalpha((unsigned char)c)) && c != '_')
        {
          error(0x2d);
          pp_skip_to_eol(c);
          return;
        }
        c = pp_read_identifier(c);
        a = MemoryAlloc(strlen(ident_buf) + sizeof(MacroArg));
        a->next = 0;
        strcpy(&a->text, ident_buf);
        if (tail)
          tail->next = a;
        else
          head = a;
        n++;
        tail = a;
        c = pp_skip_space_getc(c);
        if (c == ')')
          break;
        if (c != ',')
        {
          error(0x2e);
          pp_skip_to_eol(c);
          return;
        }
        c = pp_skip_space_getc(' ');
      }
      c = pp_skip_space_getc(' ');
      UNGETC();
      tokbuf_ptr = work_buf;
      *tokbuf_ptr = 0;
      pp_read_line_text(head, 0);
      do
      {
        tail = head->next;
        head = tail;
      } while (head != 0);
    }
  }
  body = tokbuf_trim_spaces();
  q = body + strlen(body);
  *q++ = ' ';
  *q = 0;
  define_macro(name, body, n);
}

static void pp_undef(int c)
{
  if (!(isalpha((unsigned char)c)) && c != '_')
  {
    error(0x2f); /* Bad undef directive syntax */
    pp_skip_to_eol(c);
    return;
  }
  pp_skip_to_eol(pp_read_identifier(c));
  if (expand_builtin_macro(ident_buf))
    error(0x2f);
  undefine_macro(ident_buf);
}

/* Pushes a conditional-compilation frame. */
static void push_if_state(int state)
{
  IfState* s;

  s = MemoryAlloc(sizeof(IfState));
  s->prev = if_stack;
  s->state = state;
  s->line = src_line - 1;
  if_stack = s;
}

static void pp_if(int c)
{
  UNGETC();
  c = parse_constant_expr(5);
  UNGETC();
  if (c == 0 || token_value == 0)
  {
    pp_skip_false_group(2, 0);
    if (pp_directive_code == 8)
      push_if_state(2);
    else if (pp_directive_code == 10)
      push_if_state(1);
  }
  else
    push_if_state(1);
}

static void pp_ifdef(int c)
{
  if (!(isalpha((unsigned char)c)) && c != '_')
  {
    error(0x31); /* Bad ifdef directive syntax */
    pp_skip_to_eol(c);
    push_if_state(1);
    return;
  }
  pp_skip_to_eol(pp_read_identifier(c));
  if (is_macro_defined(ident_buf))
    push_if_state(1);
  else
  {
    pp_skip_false_group(1, 1);
    if (pp_directive_code == 8)
      push_if_state(2);
  }
}

static void pp_ifndef(int c)
{
  if (!(isalpha((unsigned char)c)) && c != '_')
  {
    error(0x32); /* Bad ifndef directive syntax */
    pp_skip_to_eol(c);
    push_if_state(1);
    return;
  }
  pp_skip_to_eol(pp_read_identifier(c));
  if (!is_macro_defined(ident_buf))
    push_if_state(1);
  else
  {
    pp_skip_false_group(1, 1);
    if (pp_directive_code == 8)
      push_if_state(2);
  }
}

static void pp_else(int c)
{
  IfState* p;

  if (if_stack != 0 && if_stack->state == 1)
  {
    pp_skip_to_eol(c);
    pp_skip_false_group(0, 0);
    p = if_stack;
    if_stack = p->prev;
  }
  else
  {
    pp_skip_to_eol(c);
    error(0x33); /* Misplaced else directive */
  }
}

static void pp_elif(int c)
{
  IfState* p;

  if (if_stack != 0 && if_stack->state == 1)
  {
    pp_skip_to_eol(c);
    do
    {
      pp_skip_false_group(2, 1);
    } while (pp_directive_code == 10 || pp_directive_code == 8);
    p = if_stack;
    if_stack = p->prev;
  }
  else
  {
    pp_skip_to_eol(c);
    error(0x30); /* Misplaced elif directive */
  }
}

static void pp_endif(int c)
{
  IfState* p;

  if (if_stack != 0)
  {
    p = if_stack;
    if_stack = p->prev;
  }
  else
    error(0x34); /* Misplaced endif directive */
  pp_skip_to_eol(c);
}

static void pp_line(int c)
{
  char* e;
  char* s;
  int n;

  tokbuf_ptr = work_buf;
  UNGETC();
  pp_read_line_text(0, 1);
  tokbuf_ptr = work_buf;
  s = tokbuf_trim_spaces();
  for (n = 0; isdigit((unsigned char)*s); s++)
    n = n * 10 + *s - '0';
  while (*s == ' ')
    s++;
  if (*s != 0)
  {
    e = s + strlen(s) - 1;
    if (*s != '"' || *e != '"')
    {
      error(0x27);
      return;
    }
    s++;
    *e = 0;
    if (OsComparePath(cur_file_name, s) != 0)
    {
      cur_file_name = MemoryAlloc(strlen(s) + 1);
      strcpy(cur_file_name, s);
    }
  }
  src_line = n - 1;
}

/* Reads an identifier into ident_buf, truncated to the significant length; returns the next character. */
static int pp_read_identifier(int c)
{
  register char* p; /* far: stays in memory, but 'register' changes the compare */

  p = ident_buf;
  while (isalnum((unsigned char)c) || c == '_' || c == '$')
  {
    if (p < ident_buf + opt_ident_length)
      *p++ = c;
    c = GETC();
  }
  *p = 0;
  return c;
}

/* Skips a false conditional group up to the matching #else/#elif/#endif. */
void pp_skip_false_group(int mode, int taken)
{
  int line;
  register int depth;
  int c;

  line = src_line;
  depth = 0;
  for (;;)
  {
    c = pp_skip_space_getc(GETC());
    if (c == EOF_CHAR)
    {
      error(0x24, line); /* Unexpected end of file in conditional started on line %d */
      return;
    }
    if (c == '#')
    {
      pp_directive(0);
      if (pp_directive_code == 7 || pp_directive_code == 4 || pp_directive_code == 5)
        depth++;
      else if (pp_directive_code == 6)
        depth--;
      else if (pp_directive_code == 8 && depth == 0)
      {
        if (mode == 1)
          depth--;
        else if (mode == 2)
        {
          if (taken == 0)
            depth--;
          else
            mode = 0;
        }
        else
          error(0x33);
      }
      else if (pp_directive_code == 10 && depth == 0)
      {
        if (mode != 2)
          error(0x30);
        else if (taken == 0)
        {
          UNGETC();
          if (parse_constant_expr(5) && token_value)
            break;
          continue;
        }
      }
      c = GETC();
    }
    pp_skip_to_eol(c);
    c = GETC();
    if (depth < 0)
      break;
    if (c == '\r')
      lex_newline();
  }
  UNGETC();
}