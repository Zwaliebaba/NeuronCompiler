/* asmstmt.c - inline asm statements (TCC.EXE code segment 12d6).
 * Derived from the reconstructed compiler; adapted for the native NCC host build.
 * An asm statement is tokenized with the inline assembler's own keyword table and copied, as text, into
 * asm_text_buf; C identifiers in the operands are replaced by frame offsets, public names or label numbers. */

#include "tcc.h"

/* asm_next_token's token classes; the others are Token values */
#define AT_INSN   0x5e            /* instruction */
#define AT_REP    0x5f            /* rep prefixes */
#define AT_STRING 0x60            /* string instructions */
#define AT_JUMP   0x61            /* jumps, calls and loops */
#define AT_SIZE   0x62            /* word, dword */
#define AT_REG    0x63            /* registers */
#define AT_OTHER  0x64            /* any other character */
#define AT_END    0x65            /* end of the statement */
#define AT_LOCK   0x66            /* lock */
#define AT_DIST   0x67            /* near, far, short */


static void parse_asm_instruction(void);
static void parse_asm_operand(void);
static void asm_operand_symbol(void);
static int parse_asm_prefixes(void);
static void asm_copy_token(void);
static void read_asm_statement(char c);

AsmKeyword asm_keywords[237] = {
  {.name = "$", .token = AT_REG}, {.name = "aaa", .token = AT_INSN}, {.name = "aad", .token = AT_INSN}, {.name = "aam", .token = AT_INSN}, {.name = "aas", .token = AT_INSN},
  {.name = "adc", .token = AT_INSN}, {.name = "add", .token = AT_INSN}, {.name = "ah", .token = AT_REG}, {.name = "al", .token = AT_REG}, {.name = "and", .token = AT_INSN},
  {.name = "ax", .token = AT_REG}, {.name = "bh", .token = AT_REG}, {.name = "bl", .token = AT_REG}, {.name = "bound", .token = AT_INSN}, {.name = "bp", .token = AT_REG}, {.name = "bx", .token = AT_REG},
  {.name = "call", .token = AT_INSN}, {.name = "cbw", .token = AT_INSN}, {.name = "ch", .token = AT_REG}, {.name = "cl", .token = AT_REG}, {.name = "clc", .token = AT_INSN},
  {.name = "cld", .token = AT_INSN}, {.name = "cli", .token = AT_INSN}, {.name = "cmc", .token = AT_INSN}, {.name = "cmp", .token = AT_INSN}, {.name = "cmps", .token = AT_STRING},
  {.name = "cmpsb", .token = AT_STRING}, {.name = "cmpsw", .token = AT_STRING}, {.name = "cs", .token = AT_REG}, {.name = "cwd", .token = AT_INSN}, {.name = "cx", .token = AT_REG},
  {.name = "daa", .token = AT_INSN}, {.name = "das", .token = AT_INSN}, {.name = "db", .token = AT_INSN}, {.name = "dd", .token = AT_INSN}, {.name = "dec", .token = AT_INSN},
  {.name = "dh", .token = AT_REG}, {.name = "di", .token = AT_REG}, {.name = "div", .token = AT_INSN}, {.name = "dl", .token = AT_REG}, {.name = "ds", .token = AT_REG}, {.name = "dw", .token = AT_INSN},
  {.name = "dword", .token = AT_SIZE}, {.name = "dx", .token = AT_REG}, {.name = "enter", .token = AT_INSN}, {.name = "es", .token = AT_REG}, {.name = "extrn", .token = AT_INSN},
  {.name = "f2xm1", .token = AT_INSN}, {.name = "fabs", .token = AT_INSN}, {.name = "fadd", .token = AT_INSN}, {.name = "faddp", .token = AT_INSN}, {.name = "far", .token = AT_DIST},
  {.name = "fbld", .token = AT_INSN}, {.name = "fbstp", .token = AT_INSN}, {.name = "fchs", .token = AT_INSN}, {.name = "fclex", .token = AT_INSN}, {.name = "fcom", .token = AT_INSN},
  {.name = "fcomp", .token = AT_INSN}, {.name = "fcompp", .token = AT_INSN}, {.name = "fdecstp", .token = AT_INSN}, {.name = "fdisi", .token = AT_INSN},
  {.name = "fdiv", .token = AT_INSN}, {.name = "fdivp", .token = AT_INSN}, {.name = "fdivr", .token = AT_INSN}, {.name = "fdivrp", .token = AT_INSN}, {.name = "feni", .token = AT_INSN},
  {.name = "ffree", .token = AT_INSN}, {.name = "fiadd", .token = AT_INSN}, {.name = "ficom", .token = AT_INSN}, {.name = "ficomp", .token = AT_INSN},
  {.name = "fidiv", .token = AT_INSN}, {.name = "fidivr", .token = AT_INSN}, {.name = "fild", .token = AT_INSN}, {.name = "fimul", .token = AT_INSN},
  {.name = "fincstp", .token = AT_INSN}, {.name = "finit", .token = AT_INSN}, {.name = "fist", .token = AT_INSN}, {.name = "fistp", .token = AT_INSN},
  {.name = "fisub", .token = AT_INSN}, {.name = "fisubr", .token = AT_INSN}, {.name = "fld", .token = AT_INSN}, {.name = "fld1", .token = AT_INSN}, {.name = "fldcw", .token = AT_INSN},
  {.name = "fldenv", .token = AT_INSN}, {.name = "fldl2e", .token = AT_INSN}, {.name = "fldl2t", .token = AT_INSN}, {.name = "fldlg2", .token = AT_INSN},
  {.name = "fldln2", .token = AT_INSN}, {.name = "fldpi", .token = AT_INSN}, {.name = "fldz", .token = AT_INSN}, {.name = "fmul", .token = AT_INSN}, {.name = "fmulp", .token = AT_INSN},
  {.name = "fnclex", .token = AT_INSN}, {.name = "fndisi", .token = AT_INSN}, {.name = "fneni", .token = AT_INSN}, {.name = "fninit", .token = AT_INSN},
  {.name = "fnop", .token = AT_INSN}, {.name = "fnsave", .token = AT_INSN}, {.name = "fnstcw", .token = AT_INSN}, {.name = "fnstenv", .token = AT_INSN},
  {.name = "fnstsw", .token = AT_INSN}, {.name = "fpatan", .token = AT_INSN}, {.name = "fprem", .token = AT_INSN}, {.name = "fptan", .token = AT_INSN},
  {.name = "frndint", .token = AT_INSN}, {.name = "frstor", .token = AT_INSN}, {.name = "fsave", .token = AT_INSN}, {.name = "fscale", .token = AT_INSN},
  {.name = "fsqrt", .token = AT_INSN}, {.name = "fst", .token = AT_INSN}, {.name = "fstcw", .token = AT_INSN}, {.name = "fstenv", .token = AT_INSN}, {.name = "fstp", .token = AT_INSN},
  {.name = "fstsw", .token = AT_INSN}, {.name = "fsub", .token = AT_INSN}, {.name = "fsubp", .token = AT_INSN}, {.name = "fsubr", .token = AT_INSN}, {.name = "fsubrp", .token = AT_INSN},
  {.name = "ftst", .token = AT_INSN}, {.name = "fwait", .token = AT_INSN}, {.name = "fxam", .token = AT_INSN}, {.name = "fxch", .token = AT_INSN}, {.name = "fxtract", .token = AT_INSN},
  {.name = "fyl2x", .token = AT_INSN}, {.name = "fyl2xp1", .token = AT_INSN}, {.name = "hlt", .token = AT_INSN}, {.name = "idiv", .token = AT_INSN}, {.name = "imul", .token = AT_INSN},
  {.name = "in", .token = AT_INSN}, {.name = "inc", .token = AT_INSN}, {.name = "ins", .token = AT_STRING}, {.name = "insb", .token = AT_STRING}, {.name = "insw", .token = AT_STRING},
  {.name = "int", .token = AT_INSN}, {.name = "into", .token = AT_INSN}, {.name = "iret", .token = AT_INSN}, {.name = "ja", .token = AT_JUMP}, {.name = "jae", .token = AT_JUMP},
  {.name = "jb", .token = AT_JUMP}, {.name = "jbe", .token = AT_JUMP}, {.name = "jc", .token = AT_JUMP}, {.name = "jcxz", .token = AT_JUMP}, {.name = "je", .token = AT_JUMP},
  {.name = "jg", .token = AT_JUMP}, {.name = "jge", .token = AT_JUMP}, {.name = "jl", .token = AT_JUMP}, {.name = "jle", .token = AT_JUMP}, {.name = "jmp", .token = AT_JUMP},
  {.name = "jna", .token = AT_JUMP}, {.name = "jnae", .token = AT_JUMP}, {.name = "jnb", .token = AT_JUMP}, {.name = "jnbe", .token = AT_JUMP}, {.name = "jnc", .token = AT_JUMP},
  {.name = "jne", .token = AT_JUMP}, {.name = "jng", .token = AT_JUMP}, {.name = "jnge", .token = AT_JUMP}, {.name = "jnl", .token = AT_JUMP}, {.name = "jnle", .token = AT_JUMP},
  {.name = "jno", .token = AT_JUMP}, {.name = "jnp", .token = AT_JUMP}, {.name = "jns", .token = AT_JUMP}, {.name = "jnz", .token = AT_JUMP}, {.name = "jo", .token = AT_JUMP},
  {.name = "jp", .token = AT_JUMP}, {.name = "jpe", .token = AT_JUMP}, {.name = "jpo", .token = AT_JUMP}, {.name = "js", .token = AT_JUMP}, {.name = "jz", .token = AT_JUMP},
  {.name = "lahf", .token = AT_INSN}, {.name = "lds", .token = AT_INSN}, {.name = "lea", .token = AT_INSN}, {.name = "leave", .token = AT_INSN}, {.name = "les", .token = AT_INSN},
  {.name = "lock", .token = AT_LOCK}, {.name = "lods", .token = AT_STRING}, {.name = "lodsb", .token = AT_STRING}, {.name = "lodsw", .token = AT_STRING},
  {.name = "loop", .token = AT_JUMP}, {.name = "loope", .token = AT_JUMP}, {.name = "loopne", .token = AT_JUMP}, {.name = "loopnz", .token = AT_JUMP},
  {.name = "loopz", .token = AT_JUMP}, {.name = "mov", .token = AT_INSN}, {.name = "movs", .token = AT_STRING}, {.name = "movsb", .token = AT_STRING},
  {.name = "movsw", .token = AT_STRING}, {.name = "mul", .token = AT_INSN}, {.name = "near", .token = AT_DIST}, {.name = "neg", .token = AT_INSN}, {.name = "not", .token = AT_INSN},
  {.name = "or", .token = AT_INSN}, {.name = "out", .token = AT_INSN}, {.name = "outs", .token = AT_STRING}, {.name = "outsb", .token = AT_STRING}, {.name = "outsw", .token = AT_STRING},
  {.name = "pop", .token = AT_INSN}, {.name = "popa", .token = AT_INSN}, {.name = "popf", .token = AT_INSN}, {.name = "push", .token = AT_INSN}, {.name = "pusha", .token = AT_INSN},
  {.name = "pushf", .token = AT_INSN}, {.name = "rcl", .token = AT_INSN}, {.name = "rcr", .token = AT_INSN}, {.name = "rep", .token = AT_REP}, {.name = "repe", .token = AT_REP},
  {.name = "repne", .token = AT_REP}, {.name = "repnz", .token = AT_REP}, {.name = "repz", .token = AT_REP}, {.name = "ret", .token = AT_INSN}, {.name = "rol", .token = AT_INSN},
  {.name = "ror", .token = AT_INSN}, {.name = "sahf", .token = AT_INSN}, {.name = "sal", .token = AT_INSN}, {.name = "sar", .token = AT_INSN}, {.name = "sbb", .token = AT_INSN},
  {.name = "scas", .token = AT_STRING}, {.name = "scasb", .token = AT_STRING}, {.name = "scasw", .token = AT_STRING}, {.name = "shl", .token = AT_INSN},
  {.name = "short", .token = AT_DIST}, {.name = "shr", .token = AT_INSN}, {.name = "si", .token = AT_REG}, {.name = "sp", .token = AT_REG}, {.name = "ss", .token = AT_REG},
  {.name = "stc", .token = AT_INSN}, {.name = "std", .token = AT_INSN}, {.name = "sti", .token = AT_INSN}, {.name = "stos", .token = AT_STRING}, {.name = "stosb", .token = AT_STRING},
  {.name = "stosw", .token = AT_STRING}, {.name = "sub", .token = AT_INSN}, {.name = "test", .token = AT_INSN}, {.name = "wait", .token = AT_INSN}, {.name = "word", .token = AT_SIZE},
  {.name = "xchg", .token = AT_INSN}, {.name = "xlat", .token = AT_INSN}, {.name = "xor", .token = AT_INSN},
};

/* 0 for structs of 1, 2 and 4 bytes, which are returned in registers; 1 otherwise. */
int struct_needs_hidden_return(Type* t)
{
  int size;

  if (t->kind != TK_STRUCT)
    return 0;
  size = ((Tag*)t->tag)->size;
  return size > 4 || size == 3;
}

/* bsearch comparator for asm_keywords */
static int asm_keyword_cmp(const void* key, const void* entry)
{
  return OsComparePath(key, ((const AsmKeyword*)entry)->name);
}

int asm_next_token(void)
{
  int hex;
  short c;
  AsmKeyword* kw;

restart:
  tokbuf_ptr = (char*)work_buf;
  c = GETC();
again:
  tokbuf_putc_escaped(c);
  hex = 0;
  switch (c)
  {
  case '\t':
  case '\n':
  case ' ':
    read_asm_statement(c);
    goto restart;
  case '/':
    if (GETC() == '*')
    {
      skip_comment();
      tokbuf_ptr = (char*)work_buf;
      goto restart;
    }
    UNGETC();
    break;
  case '$':
  case '@':
  case '_':
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
    tokbuf_ptr = (char*)work_buf;
    scan_identifier(c);
    work_buf[(unsigned char)opt_ident_length] = 0;
    if ((c = lookup_identifier()) >= 0)
      goto again;
    kw = bsearch(work_buf, asm_keywords, 237, sizeof(AsmKeyword), asm_keyword_cmp);
    if (kw != 0)
      return kw->token;
    return TOK_IDENT;
  case '0':
    c = GETC();
    if (c == 'x' || c == 'X')
      hex = 1;
    else
      UNGETC();
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
    for (;;)
    {
      c = GETC();
      if (!isxdigit(c))
        break;
      tokbuf_putc_escaped(c);
    }
    if (c == '.' || c == 'h' || c == 'H')
      tokbuf_putc_escaped(c);
    else
      UNGETC();
    if (hex)
      tokbuf_putc_escaped('H');
    return TOK_INTCONST;
  case ';':
    return TOK_SEMI;
  case '\r':
    UNGETC();
  case 0x1a:
    return AT_END;
  case '(':
    return TOK_LPAREN;
  case '.':
    return TOK_DOT;
  case '\'':
    do
    {
      c = GETC();
      tokbuf_putc_escaped(c);
    } while (c != '\'');
    return TOK_INTCONST;
  }
  return AT_OTHER;
}

/* asm: needs the assembler; without -B the compile restarts with assembly output (W187). */
void asm_statement(void)
{
  register int flag;

  if (!opt_asm_output)
  {
    if (opt_object_name != 0 && *opt_object_name == ' ')
      opt_object_name = out_file_name;
    warning(0xbb);
    longjmp(top_level_jmpbuf, 2);
  }
  asm_seen = 1;
  flag = 1;
  asm_text_ptr = asm_text_buf;
  line_mode = 1;
  switch (parse_asm_prefixes())
  {
  case 2:
    parse_asm_instruction();
    break;
  case 3:
    warning(0xb9);
    flag = 0;
  case 1:
    read_asm_statement('\t');
  case 4:
    parse_asm_operand();
  }
  read_asm_statement(0);
  stmt_asm_text(asm_text_buf, flag, token_file, token_line);
  tokbuf_ptr = (char*)work_buf;
  line_mode = 0;
}

/* A jump: a C label as its target becomes @<label number>. */
static void parse_asm_instruction(void)
{
  int tok;
  Label* lab;

  read_asm_statement('\t');
  tok = asm_next_token();
  if (tok == AT_DIST)
  {
    asm_copy_token();
    tok = asm_next_token();
  }
  switch (tok)
  {
  case TOK_IDENT:
  case AT_INSN:
  case AT_REP:
  case AT_STRING:
  case AT_JUMP:
  case AT_OTHER:
  case AT_END:
  case AT_LOCK:
  case AT_DIST:
    if (cur_func_name != 0)
    {
      read_asm_statement('@');
      lab = find_goto_label(&intern_name(work_buf, TOK_IDENT)->name);
      lab->refs++;
      sprintf(work_buf, "%d", (int)(lab->id));
    }
  }
  asm_copy_token();
  parse_asm_operand();
}

static void parse_asm_operand(void)
{
  Type* type;
  Tag* tag;
  Member* m;
  int tok;

  for (;;)
  {
    switch (asm_next_token())
    {
    case TOK_SEMI:
    case AT_END:
      return;
    case AT_REG:
      if (OsComparePath(work_buf, "si") == 0 && regvar_level < 1)
        regvar_level = 1;
      if (OsComparePath(work_buf, "di") == 0)
        regvar_level = 2;
      break;
    case TOK_IDENT:
      asm_operand_symbol();
      break;
    case TOK_DOT:
      tok = asm_next_token();
      if (tok == TOK_LPAREN)
      {
        if (!is_decl_specifier_start(next_token()))
        {
          error(0x3b);
          continue;
        }
        type = parse_type_name();
        if (type == 0)
          return;
        if (type->kind == TK_STRUCT)
          tag = type->tag;
        else
        {
          error(0x40);
          tag = 0;
        }
        if (cur_token != TOK_IDENT)
        {
          error(0x73);
          continue;
        }
        strcpy(work_buf, (char*)token_value);
        tok = TOK_IDENT;
      }
      else
        tag = 0;
      switch (tok)
      {
      case TOK_IDENT:
      case AT_INSN:
      case AT_REP:
      case AT_STRING:
      case AT_JUMP:
      case AT_SIZE:
      case AT_REG:
      case AT_OTHER:
      case AT_END:
      case AT_LOCK:
      case AT_DIST:
        m = lookup_struct_member(&intern_name(work_buf, TOK_IDENT)->name, tag, 1);
        if (m != 0)
        {
          work_buf[0] = '+';
          sprintf(work_buf + 1, "%d", (int)(m->offset));
        }
        else
        {
          read_asm_statement('.');
          asm_copy_token();
        }
        break;
      default:
        read_asm_statement('.');
        if (tok == AT_END || tok == TOK_SEMI)
          return;
      }
    }
    asm_copy_token();
  }
}

/* A C identifier in an operand: replaced by its frame offset or public name. */
static void asm_operand_symbol(void)
{
  Symbol* sym;
  uintptr_t v;
  Type* t;
  char* name;
  char* p;

  sym = lookup_symbol(&intern_name(work_buf, TOK_IDENT)->name);
  if (sym == 0)
    return;
  sym->flags |= 3;
  if (!(sym->flags & 0x40))
    sym->flags |= 8;
  sym->uses++;
  work_buf[0] = 0;
  switch ((char)sym->sclass)
  {
  case 1:
  case 3:
    if (sym->type->kind != TK_KIND_11 && data_group_name != 0)
    {
      strcpy(work_buf, data_group_name);
      strcat(work_buf, ":");
    }
  case 2:
    p = (char*)work_buf + strlen(work_buf);
    name = sym->name;
    if (sym->sclass == 3)
    {
    plain:
      strcpy(p, name);
      break;
    }
    if (sym->flags & 0x80)
    {
      while (*name)
        *p++ = toupper(*name++);
      *p++ = 0;
      break;
    }
    if (opt_underscores)
      *p++ = '_';
    goto plain;
  case 4:
    p = (char*)work_buf;
    *p++ = sym->segkind == 2 ? 'd' : 'b';
    *p++ = '@';
    for (t = sym->type; t->kind == TK_ARRAY; t = t->base);
    if (t->kind > TK_UCHAR)
      *p++ = 'w';
    if (sym->offset != 0)
    {
      *p++ = '+';
      sprintf(p, "%d", (int)(sym->offset));
    }
    else
      *p = 0;
    break;
  case 5:
  case 6:
    work_buf[0] = 0x1a;
    v = (uintptr_t)sym;
    for (size_t i = 0; i < sizeof v * 2; i++)
      work_buf[1 + i] = (char)((v >> ((sizeof v * 2 - 1 - i) * 4)) & 0xf) + 'a';
    work_buf[1 + sizeof v * 2] = 0;
    break;
  case 9:
    sprintf(work_buf, "%d", (int)(sym->offset));
    break;
  case 7:
  case 8:
  default:
    error(0x49);
  }
}

/* Prefixes and mnemonic. 1: an instruction with operands, 2: a jump, 3: unknown, 4: a dot. */
static int parse_asm_prefixes(void)
{
  int tok;
  char sep;

  sep = '\t';
  tok = asm_next_token();
  if (tok == AT_LOCK)
  {
    read_asm_statement(sep);
    asm_copy_token();
    tok = asm_next_token();
    sep = ' ';
  }
  if (tok == AT_INSN || tok == AT_STRING)
  {
    read_asm_statement(sep);
    asm_copy_token();
    return 1;
  }
  if (tok == AT_JUMP)
  {
    read_asm_statement(sep);
    asm_copy_token();
    return 2;
  }
  if (tok == AT_REP)
  {
    read_asm_statement(sep);
    asm_copy_token();
    tok = asm_next_token();
    if (tok == AT_STRING)
    {
      asm_copy_token();
      return 1;
    }
    asm_copy_token();
    return 3;
  }
  if (tok == TOK_DOT)
  {
    read_asm_statement(sep);
    asm_copy_token();
    return 4;
  }
  read_asm_statement(sep);
  asm_copy_token();
  return 3;
}

static void asm_copy_token(void)
{
  char* p;

  for (p = (char*)work_buf; *p; p++)
    read_asm_statement(*p);
}

static void read_asm_statement(char c)
{
  if (asm_text_ptr < asm_text_buf + sizeof(asm_text_buf))
    *asm_text_ptr++ = c;
  else if (c == 0)
    error(0x70); /* Assembler statement too long */
}