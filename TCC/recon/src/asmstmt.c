/* asmstmt.c - inline asm statements (TCC.EXE code segment 12d6).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes.
 * An asm statement is tokenized with the inline assembler's own keyword table and copied, as text, into
 * asm_text_buf; C identifiers in the operands are replaced by frame offsets, public names or label numbers. */

#include "tcc.h"

/* _BSS 3420:4CFC-4EFF, laid out by TCC in identifier-hash order */
char *asm_text_p;                        /* 4CFC */
char asm_text_buf[480];                  /* 4D00 */
char unused_4ee0_x[32];                  /* 4EE0: unreferenced */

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

#define isxdigit(c) (_ctype[(c) + 1] & 0x12)

static void near parse_asm_instruction(void);
static void near parse_asm_operand(void);
static void near asm_operand_symbol(void);
static int near parse_asm_prefixes(void);
static void near asm_copy_token(void);
static void near read_asm_statement(char c);

AsmKeyword asm_keywords[237] = {
    {"$", AT_REG}, {"aaa", AT_INSN}, {"aad", AT_INSN}, {"aam", AT_INSN}, {"aas", AT_INSN},
    {"adc", AT_INSN}, {"add", AT_INSN}, {"ah", AT_REG}, {"al", AT_REG}, {"and", AT_INSN},
    {"ax", AT_REG}, {"bh", AT_REG}, {"bl", AT_REG}, {"bound", AT_INSN}, {"bp", AT_REG}, {"bx", AT_REG},
    {"call", AT_INSN}, {"cbw", AT_INSN}, {"ch", AT_REG}, {"cl", AT_REG}, {"clc", AT_INSN},
    {"cld", AT_INSN}, {"cli", AT_INSN}, {"cmc", AT_INSN}, {"cmp", AT_INSN}, {"cmps", AT_STRING},
    {"cmpsb", AT_STRING}, {"cmpsw", AT_STRING}, {"cs", AT_REG}, {"cwd", AT_INSN}, {"cx", AT_REG},
    {"daa", AT_INSN}, {"das", AT_INSN}, {"db", AT_INSN}, {"dd", AT_INSN}, {"dec", AT_INSN},
    {"dh", AT_REG}, {"di", AT_REG}, {"div", AT_INSN}, {"dl", AT_REG}, {"ds", AT_REG}, {"dw", AT_INSN},
    {"dword", AT_SIZE}, {"dx", AT_REG}, {"enter", AT_INSN}, {"es", AT_REG}, {"extrn", AT_INSN},
    {"f2xm1", AT_INSN}, {"fabs", AT_INSN}, {"fadd", AT_INSN}, {"faddp", AT_INSN}, {"far", AT_DIST},
    {"fbld", AT_INSN}, {"fbstp", AT_INSN}, {"fchs", AT_INSN}, {"fclex", AT_INSN}, {"fcom", AT_INSN},
    {"fcomp", AT_INSN}, {"fcompp", AT_INSN}, {"fdecstp", AT_INSN}, {"fdisi", AT_INSN},
    {"fdiv", AT_INSN}, {"fdivp", AT_INSN}, {"fdivr", AT_INSN}, {"fdivrp", AT_INSN}, {"feni", AT_INSN},
    {"ffree", AT_INSN}, {"fiadd", AT_INSN}, {"ficom", AT_INSN}, {"ficomp", AT_INSN},
    {"fidiv", AT_INSN}, {"fidivr", AT_INSN}, {"fild", AT_INSN}, {"fimul", AT_INSN},
    {"fincstp", AT_INSN}, {"finit", AT_INSN}, {"fist", AT_INSN}, {"fistp", AT_INSN},
    {"fisub", AT_INSN}, {"fisubr", AT_INSN}, {"fld", AT_INSN}, {"fld1", AT_INSN}, {"fldcw", AT_INSN},
    {"fldenv", AT_INSN}, {"fldl2e", AT_INSN}, {"fldl2t", AT_INSN}, {"fldlg2", AT_INSN},
    {"fldln2", AT_INSN}, {"fldpi", AT_INSN}, {"fldz", AT_INSN}, {"fmul", AT_INSN}, {"fmulp", AT_INSN},
    {"fnclex", AT_INSN}, {"fndisi", AT_INSN}, {"fneni", AT_INSN}, {"fninit", AT_INSN},
    {"fnop", AT_INSN}, {"fnsave", AT_INSN}, {"fnstcw", AT_INSN}, {"fnstenv", AT_INSN},
    {"fnstsw", AT_INSN}, {"fpatan", AT_INSN}, {"fprem", AT_INSN}, {"fptan", AT_INSN},
    {"frndint", AT_INSN}, {"frstor", AT_INSN}, {"fsave", AT_INSN}, {"fscale", AT_INSN},
    {"fsqrt", AT_INSN}, {"fst", AT_INSN}, {"fstcw", AT_INSN}, {"fstenv", AT_INSN}, {"fstp", AT_INSN},
    {"fstsw", AT_INSN}, {"fsub", AT_INSN}, {"fsubp", AT_INSN}, {"fsubr", AT_INSN}, {"fsubrp", AT_INSN},
    {"ftst", AT_INSN}, {"fwait", AT_INSN}, {"fxam", AT_INSN}, {"fxch", AT_INSN}, {"fxtract", AT_INSN},
    {"fyl2x", AT_INSN}, {"fyl2xp1", AT_INSN}, {"hlt", AT_INSN}, {"idiv", AT_INSN}, {"imul", AT_INSN},
    {"in", AT_INSN}, {"inc", AT_INSN}, {"ins", AT_STRING}, {"insb", AT_STRING}, {"insw", AT_STRING},
    {"int", AT_INSN}, {"into", AT_INSN}, {"iret", AT_INSN}, {"ja", AT_JUMP}, {"jae", AT_JUMP},
    {"jb", AT_JUMP}, {"jbe", AT_JUMP}, {"jc", AT_JUMP}, {"jcxz", AT_JUMP}, {"je", AT_JUMP},
    {"jg", AT_JUMP}, {"jge", AT_JUMP}, {"jl", AT_JUMP}, {"jle", AT_JUMP}, {"jmp", AT_JUMP},
    {"jna", AT_JUMP}, {"jnae", AT_JUMP}, {"jnb", AT_JUMP}, {"jnbe", AT_JUMP}, {"jnc", AT_JUMP},
    {"jne", AT_JUMP}, {"jng", AT_JUMP}, {"jnge", AT_JUMP}, {"jnl", AT_JUMP}, {"jnle", AT_JUMP},
    {"jno", AT_JUMP}, {"jnp", AT_JUMP}, {"jns", AT_JUMP}, {"jnz", AT_JUMP}, {"jo", AT_JUMP},
    {"jp", AT_JUMP}, {"jpe", AT_JUMP}, {"jpo", AT_JUMP}, {"js", AT_JUMP}, {"jz", AT_JUMP},
    {"lahf", AT_INSN}, {"lds", AT_INSN}, {"lea", AT_INSN}, {"leave", AT_INSN}, {"les", AT_INSN},
    {"lock", AT_LOCK}, {"lods", AT_STRING}, {"lodsb", AT_STRING}, {"lodsw", AT_STRING},
    {"loop", AT_JUMP}, {"loope", AT_JUMP}, {"loopne", AT_JUMP}, {"loopnz", AT_JUMP},
    {"loopz", AT_JUMP}, {"mov", AT_INSN}, {"movs", AT_STRING}, {"movsb", AT_STRING},
    {"movsw", AT_STRING}, {"mul", AT_INSN}, {"near", AT_DIST}, {"neg", AT_INSN}, {"not", AT_INSN},
    {"or", AT_INSN}, {"out", AT_INSN}, {"outs", AT_STRING}, {"outsb", AT_STRING}, {"outsw", AT_STRING},
    {"pop", AT_INSN}, {"popa", AT_INSN}, {"popf", AT_INSN}, {"push", AT_INSN}, {"pusha", AT_INSN},
    {"pushf", AT_INSN}, {"rcl", AT_INSN}, {"rcr", AT_INSN}, {"rep", AT_REP}, {"repe", AT_REP},
    {"repne", AT_REP}, {"repnz", AT_REP}, {"repz", AT_REP}, {"ret", AT_INSN}, {"rol", AT_INSN},
    {"ror", AT_INSN}, {"sahf", AT_INSN}, {"sal", AT_INSN}, {"sar", AT_INSN}, {"sbb", AT_INSN},
    {"scas", AT_STRING}, {"scasb", AT_STRING}, {"scasw", AT_STRING}, {"shl", AT_INSN},
    {"short", AT_DIST}, {"shr", AT_INSN}, {"si", AT_REG}, {"sp", AT_REG}, {"ss", AT_REG},
    {"stc", AT_INSN}, {"std", AT_INSN}, {"sti", AT_INSN}, {"stos", AT_STRING}, {"stosb", AT_STRING},
    {"stosw", AT_STRING}, {"sub", AT_INSN}, {"test", AT_INSN}, {"wait", AT_INSN}, {"word", AT_SIZE},
    {"xchg", AT_INSN}, {"xlat", AT_INSN}, {"xor", AT_INSN},
};

/* 0 for structs of 1, 2 and 4 bytes, which are returned in registers; 1 otherwise. */
int struct_needs_hidden_return(Type *t)
{
    int size;

    if (t->kind != TK_STRUCT)
        return 0;
    size = ((Tag *)t->tag)->size;
    return size > 4 || size == 3;
}

/* bsearch comparator for asm_keywords */
int asm_keyword_cmp(char *key, AsmKeyword *kw)
{
    return stricmp(key, kw->name);
}

int asm_next_token(void)
{
    int hex;
    short c;
    AsmKeyword *kw;

restart:
    tokbuf_ptr = (char near *)work_buf;
    c = GETC();
again:
    tokbuf_putc_escaped(c);
    hex = 0;
    switch (c) {
    case '\t':
    case '\n':
    case ' ':
        read_asm_statement(c);
        goto restart;
    case '/':
        if (GETC() == '*') {
            skip_comment();
            tokbuf_ptr = (char near *)work_buf;
            goto restart;
        }
        UNGETC();
        break;
    case '$':
    case '@':
    case '_':
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H': case 'I':
    case 'J': case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
    case 'S': case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i':
    case 'j': case 'k': case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
    case 's': case 't': case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
        tokbuf_ptr = (char near *)work_buf;
        scan_identifier(c);
        work_buf[opt_ident_length] = 0;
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
    case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        for (;;) {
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
        do {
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

    if (!opt_asm_output) {
        if (opt_object_name != 0 && *opt_object_name == ' ')
            opt_object_name = out_file_name;
        warning(0xbb);
        longjmp(toplevel_jmpbuf, 2);
    }
    asm_seen = 1;
    flag = 1;
    asm_text_p = asm_text_buf;
    line_mode_on = 1;
    switch (parse_asm_prefixes()) {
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
    tokbuf_ptr = (char near *)work_buf;
    line_mode_on = 0;
}

/* A jump: a C label as its target becomes @<label number>. */
static void near parse_asm_instruction(void)
{
    int tok;
    Label *lab;

    read_asm_statement('\t');
    tok = asm_next_token();
    if (tok == AT_DIST) {
        asm_copy_token();
        tok = asm_next_token();
    }
    switch (tok) {
    case TOK_IDENT:
    case AT_INSN:
    case AT_REP:
    case AT_STRING:
    case AT_JUMP:
    case AT_OTHER:
    case AT_END:
    case AT_LOCK:
    case AT_DIST:
        if (cur_func_name != 0) {
            read_asm_statement('@');
            lab = find_goto_label(&intern_name(work_buf, TOK_IDENT)->name);
            lab->refs++;
            __itoa10_far(lab->id, work_buf);
        }
    }
    asm_copy_token();
    parse_asm_operand();
}

static void near parse_asm_operand(void)
{
    Type *type;
    Tag *tag;
    Member *m;
    int tok;

    for (;;) {
        switch (asm_next_token()) {
        case TOK_SEMI:
        case AT_END:
            return;
        case AT_REG:
            if (stricmp(work_buf, "si") == 0 && regvar_count < 1)
                regvar_count = 1;
            if (stricmp(work_buf, "di") == 0)
                regvar_count = 2;
            break;
        case TOK_IDENT:
            asm_operand_symbol();
            break;
        case TOK_DOT:
            tok = asm_next_token();
            if (tok == TOK_LPAREN) {
                if (!is_decl_specifier_start(next_token())) {
                    error(0x3b);
                    continue;
                }
                type = parse_type_name();
                if (type == 0)
                    return;
                if (type->kind == TK_STRUCT)
                    tag = type->tag;
                else {
                    error(0x40);
                    tag = 0;
                }
                if (cur_token != TOK_IDENT) {
                    error(0x73);
                    continue;
                }
                strcpy(work_buf, (char *)token_value);
                tok = TOK_IDENT;
            } else
                tag = 0;
            switch (tok) {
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
                if (m != 0) {
                    work_buf[0] = '+';
                    __itoa10_far(m->offset, work_buf + 1);
                } else {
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
static void near asm_operand_symbol(void)
{
    Symbol *sym;
    long v;
    Type *t;
    char *name;
    char near *p;

    sym = lookup_symbol(&intern_name(work_buf, TOK_IDENT)->name);
    if (sym == 0)
        return;
    sym->flags |= 3;
    if (!(sym->flags & 0x40))
        sym->flags |= 8;
    sym->uses++;
    work_buf[0] = 0;
    switch ((char)sym->sclass) {
    case 1:
    case 3:
        if (sym->type->kind != TK_KIND_11 && data_grp != 0) {
            strcpy(work_buf, data_grp);
            strcat(work_buf, ":");
        }
    case 2:
        p = (char near *)work_buf + strlen(work_buf);
        name = sym->name;
        if (sym->sclass == 3) {
plain:
            strcpy(p, name);
            break;
        }
        if (sym->flags & 0x80) {
            while (*name)
                *p++ = toupper(*name++);
            *p++ = 0;
            break;
        }
        if (opt_underscores)
            *p++ = '_';
        goto plain;
    case 4:
        p = (char near *)work_buf;
        *p++ = sym->segkind == 2 ? 'd' : 'b';
        *p++ = '@';
        for (t = sym->type; t->kind == TK_ARRAY; t = t->base)
            ;
        if (t->kind > TK_UCHAR)
            *p++ = 'w';
        if (sym->offset != 0) {
            *p++ = '+';
            __itoa10_far(sym->offset, p);
        } else
            *p = 0;
        break;
    case 5:
    case 6:
        work_buf[0] = 0x1a;
        v = (long)sym;
        work_buf[1] = ((char)(v >> 28) & 0xf) + 'a';
        work_buf[2] = ((char)(v >> 24) & 0xf) + 'a';
        work_buf[3] = ((char)(v >> 20) & 0xf) + 'a';
        work_buf[4] = ((char)(v >> 16) & 0xf) + 'a';
        work_buf[5] = ((char)(v >> 12) & 0xf) + 'a';
        work_buf[6] = ((char)(v >> 8) & 0xf) + 'a';
        work_buf[7] = ((char)(v >> 4) & 0xf) + 'a';
        work_buf[8] = ((char)v & 0xf) + 'a';
        work_buf[9] = 0;
        break;
    case 9:
        __itoa10_far(sym->offset, work_buf);
        break;
    case 7:
    case 8:
    default:
        error(0x49);
    }
}

/* Prefixes and mnemonic. 1: an instruction with operands, 2: a jump, 3: unknown, 4: a dot. */
static int near parse_asm_prefixes(void)
{
    int tok;
    char sep;

    sep = '\t';
    tok = asm_next_token();
    if (tok == AT_LOCK) {
        read_asm_statement(sep);
        asm_copy_token();
        tok = asm_next_token();
        sep = ' ';
    }
    if (tok == AT_INSN || tok == AT_STRING) {
        read_asm_statement(sep);
        asm_copy_token();
        return 1;
    }
    if (tok == AT_JUMP) {
        read_asm_statement(sep);
        asm_copy_token();
        return 2;
    }
    if (tok == AT_REP) {
        read_asm_statement(sep);
        asm_copy_token();
        tok = asm_next_token();
        if (tok == AT_STRING) {
            asm_copy_token();
            return 1;
        }
        asm_copy_token();
        return 3;
    }
    if (tok == TOK_DOT) {
        read_asm_statement(sep);
        asm_copy_token();
        return 4;
    }
    read_asm_statement(sep);
    asm_copy_token();
    return 3;
}

static void near asm_copy_token(void)
{
    char near *p;

    for (p = (char near *)work_buf; *p; p++)
        read_asm_statement(*p);
}

static void near read_asm_statement(char c)
{
    if (asm_text_p < asm_text_buf + sizeof(asm_text_buf))
        *asm_text_p++ = c;
    else if (c == 0)
        error(0x70);                    /* Assembler statement too long */
}
