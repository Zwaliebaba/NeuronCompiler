/* asmout.c - the assembler-text back end used with -S and -B (TCC.EXE code segment 136b).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes.
 * Writes the .ASM file: segment and group directives, data as db/dw, and each instruction as text.
 * Text written while the code segment is open (asm_open_segment == SEG_CODE) goes into the code queue
 * through code_byte, so that it stays in order with the queued jumps and labels. */

#include "tcc.h"

/* _BSS 3420:4F00-4F09, laid out by TCC in identifier-hash order */
unsigned asm_open_segment;               /* 4F00 */
struct OmfSource *asm_code_offs;         /* 4F02 */
char unused_4f06_x[4];                   /* 4F06: unreferenced */

static void near asm_putc(char c);
static void near asm_put_int(int v);
static void near asm_put_signed_offset(int v);
static void near asm_close_segment(void);
static void near asm_write_header_record(void);
static void near asm_write_operand(InsnOperand near *op, int width);
static void near asm_put_segment_override(Symbol *sym);
static void near asm_write_text(char *s);
static void near asm_write_int(int v);
static void near asm_write_uint_rec(unsigned v);
static void near asm_put_symbol_name(Symbol *sym);

Backend asm_backend = {
    asm_slot00_begin_proc,
    asm_slot01_define_symbol,
    asm_slot02_emit_code,
    asm_begin_proc,
    asm_end_module,
    asm_slot05_inline_text,
    asm_emit_switch_jump,
    asm_emit_switch_lookup,
    asm_emit_code_item,
    asm_slot09_emit_nop_seq,
    asm_slot10_emit_word,
    asm_emit_switch_indexed,
    asm_emit_byte,
    asm_slot13_end_function,
    asm_slot14_loop,
    asm_begin_segment,
    asm_emit_call,
    asm_emit_insn,
    asm_emit_label,
    asm_slot19_align,
    asm_emit_cond_jump,
    asm_begin_bss_segment,
    asm_select_segment3,
    asm_begin_data_segment,
    asm_emit_load_ds,
    asm_emit_mov_reg_offset,
    asm_write_file_record,
};

char *asm_insn_names[80] = {
    "FLD", "FCHS", "FADD", "FSUB", "FMUL", "FDIV", "FCOMPP", "FTST",
    "FSTP", "FST", "FLD", "FSUBR", "FDIVR", "FFREE", "FDECSP", "FLDZ",
    "FILD", "FISTP", "FSTSW", "FSTP\tst(0)", "FILD", "FISTP", "FLD", "FSTP",
    "FST", "FLD", "FSTP", "FLD1", "FCOMP", "FXCH\tst(1)", "int", "in",
    "out", "dd", "dw", "call", "mov", "ret", "shl", "shr",
    "sar", "rcl", "rcr", "pop", "push", "dec", "inc", "add",
    "sub", "and", "or", "cmp", "xor", "mul", "div", "idiv",
    "adc", "not", "sbb", "neg", "test", "ret", "enter", "leave",
    "lea", "les", "cwd", "cbw", "call", "int", "iret", "pushf",
    "cli", "sti", "clc", "stc", "lahf", "sahf", "FWAIT", "popf",
};

/* Writes a byte as two hex digits. */
static void near asm_put_hex_byte(int v)
{
    int d;

    d = v >> 4;
    d &= 0xf;
    asm_putc(d < 10 ? d + '0' : d + '7');
    d = v & 0xf;
    asm_putc(d < 10 ? d + '0' : d + '7');
}

static void near asm_puts(char *s)
{
    while (*s)
        asm_putc(*s++);
}

/* Writes the bytes of a debug record (work_buf + 1, len - 1 bytes) as ?debug C lines. */
void asm_debug_record(int len)
{
    int saved;
    register int i;
    char near *p;

    saved = asm_open_segment;
    asm_open_segment = -1;
    p = work_buf + 1;
    asm_puts("\t?debug\tC ");
    for (;;) {
        i = 0;
        do {
            asm_put_hex_byte(*p);
            i++;
            p++;
            len--;
            if (len <= 1)
                goto done;
        } while (i < 20);
        asm_puts("+\n\t?debug\tC ");
    }
done:
    asm_puts("\n");
    asm_open_segment = saved;
}

char near *asm_jcc_text[16] = {
    "\tjo\t@", "\tjno\t@", "\tjb\t@", "\tjae\t@", "\tje\t@", "\tjne\t@", "\tjbe\t@", "\tja\t@",
    "\tjs\t@", "\tjns\t@", "\tjp\t@", "\tjnp\t@", "\tjl\t@", "\tjge\t@", "\tjle\t@", "\tjg\t@",
};

AsmSegGroup asm_seg_groups[5] = {
    { 0, 0, 0 },
    { &code_grp, 1, &code_seg_name },
    { &data_grp, 2, &data_seg_name },
    { 0, 0, 0 },
    { &bss_group_name, 0, &bss_seg_name },
};

/* Backend slot 8: writes one item of the code queue. */
void asm_emit_code_item(CodeItem *item)
{
    struct OmfSource *os;
    int saved;
    char near *p;
    int n;

    saved = asm_open_segment;
    asm_open_segment = -1;
    switch (item->kind) {
    case 9:
        switch (item->sub) {
        case 0x0d:
            asm_puts("\t?debug\tB\n");
            break;
        case 0x0e:
            omf_write_scope_debug(item->u.arg);
            asm_puts("\t?debug\tE\n");
            break;
        case 0x0c:
            os = omf_find_source(item->u.pos.file);
            if (opt_debug_info && asm_code_offs != os) {
                omf_write_file_info(os);
                asm_code_offs = os;
            }
            if (!opt_line_numbers && !opt_debug_info)
                asm_putc(';');
            asm_puts("\t?debug\tL ");
            asm_put_int(item->u.pos.line);
            asm_putc('\n');
            break;
        }
        break;
    case 8:
        p = (char near *)item->u.bytes;
        for (n = item->nbytes; n > 0; n--) {
            if (*p == '\n')
                out_putc('\r');
            out_putc(*p++);
            if (p >= work_buf + sizeof(work_buf))
                p = (char near *)work_buf;
        }
        break;
    case 1:
    case 7:
        asm_write_text("\tjmp\t@");
        asm_write_int(item->u.label->id);
        asm_write_text("\n");
        break;
    case 2:
        out_putc('@');
        asm_write_int(item->u.label->id);
        asm_write_text(":\n");
        break;
    case 3:
    case 5:
        asm_write_text(asm_jcc_text[((item->sub - 0x70) & ~1) + !(item->sub & 1)]);
        asm_write_int(lbl_number);
        asm_write_text("\n\tjmp\t@");
        asm_write_int(item->u.label->id);
        asm_write_text("\n@");
        asm_write_int(lbl_number++);
        asm_write_text(":\n");
        break;
    case 4:
        asm_write_text(asm_jcc_text[item->sub - 0x70]);
        asm_write_int(item->u.label->id);
        asm_write_text("\n");
        break;
    case 6:
        asm_write_text("\tjmp\tshort @");
        asm_write_int(item->u.label->id);
        asm_write_text("\n");
        break;
    }
    asm_open_segment = saved;
}

static void near asm_putc(char c)
{
    if (asm_open_segment != SEG_CODE) {
        if (c == '\n')
            out_putc('\r');
        out_putc(c);
    } else
        code_byte(c);
}

static void near asm_put_signed_offset(int v)
{
    if (v > 0)
        asm_putc('+');
    asm_put_int(v);
}

static void near asm_put_int(int v)
{
    char buf[8];

    __itoa10_far(v, buf);
    asm_puts(buf);
}

void asm_slot13_end_function(Scope *scope, void *info)
{
    obj_slot13_end_function(scope, info);
}

void asm_begin_file(char *src_name)
{
    int first;
    int j;
    int i;

    backend = asm_backend;
    if (opt_object_name != 0 && !opt_via_asm) {
        if (*opt_object_name == ' ') {
            error(0x21);
            exit(1);
        }
        out_file_name = opt_object_name;
        opt_object_name = " ";
    } else
        strcat(out_file_name, ".asm");
    if (out_create(out_file_name) < 0)
        fatal(5, out_file_name);
    if (opt_186 == 1)
        asm_write_text("\t.186\n");
    asm_write_text("\tifndef\t??version\n?debug\tmacro\n\tendm\n\tendif\n\t?debug\tS \"");
    asm_write_text(cur_file_name);
    asm_write_text("\"\n");
    asm_open_segment = 0;
    asm_begin_segment();
    if (bss_split)
        asm_seg_groups[SEG_BSS].segdef = 3;
    else {
        bss_group_name = 0;
        bss_seg_name = data_seg_name;
        asm_seg_groups[SEG_BSS].segdef = 0;
    }
    asm_seg_groups[SEG_CODE].segdef = 1;
    asm_seg_groups[SEG_DATA].segdef = 2;
    for (i = 1; i <= 4; i++) {
        if (asm_seg_groups[i].segdef == 0)
            continue;
        if (*asm_seg_groups[i].group_name == 0)
            continue;
        asm_write_text(*asm_seg_groups[i].group_name);
        asm_write_text("\tgroup\t");
        first = 0;
        for (j = i; j <= 4; j++) {
            if (asm_seg_groups[j].segdef == 0)
                continue;
            if (strcmp(*asm_seg_groups[i].group_name, *asm_seg_groups[j].group_name) != 0)
                continue;
            if (first)
                asm_write_text(",");
            asm_write_text(*asm_seg_groups[j].seg_name);
            first = 1;
            asm_seg_groups[j].segdef = 0;
        }
        asm_write_text("\n");
    }
    asm_write_text("\tassume\tcs:");
    asm_write_text(code_grp != 0 ? code_grp : code_seg_name);
    asm_write_text(",ds:");
    asm_write_text(data_grp != 0 ? data_grp : data_seg_name);
    if (!is_far_data) {
        asm_write_text(",ss:");
        asm_write_text(data_grp != 0 ? data_grp : data_seg_name);
    }
    asm_write_text("\n");
    asm_begin_data_segment();
    asm_write_text("d@\tlabel\tbyte\n");
    asm_write_text("d@w\tlabel\tword\n");
    asm_begin_bss_segment();
    asm_write_text("b@\tlabel\tbyte\n");
    asm_write_text("b@w\tlabel\tword\n");
    asm_code_offs = 0;
}

void asm_begin_data_segment(void)
{
    cur_segment = SEG_DATA;
    if (asm_open_segment != SEG_DATA) {
        asm_close_segment();
        asm_write_text(data_seg_name);
        asm_write_text("\tsegment word public ");
        if (*data_class) {
            out_putc('\'');
            asm_write_text(data_class);
            out_putc('\'');
        }
        asm_write_text("\n");
        asm_open_segment = SEG_DATA;
    }
}

void asm_select_segment3(void)
{
    cur_segment = SEG_STRING;
}

void asm_begin_bss_segment(void)
{
    if (bss_split == 0)
        asm_begin_data_segment();
    else {
        cur_segment = SEG_BSS;
        if (asm_open_segment != SEG_BSS) {
            asm_close_segment();
            asm_write_text(bss_seg_name);
            asm_write_text("\tsegment word public ");
            if (*bss_class) {
                out_putc('\'');
                asm_write_text(bss_class);
                out_putc('\'');
            }
            asm_write_text("\n");
            asm_open_segment = SEG_BSS;
        }
    }
}

void asm_begin_segment(void)
{
    cur_segment = SEG_CODE;
    if (asm_open_segment != SEG_CODE) {
        asm_close_segment();
        asm_write_text(code_seg_name);
        asm_write_text("\tsegment\tbyte public ");
        if (*code_class) {
            out_putc('\'');
            asm_write_text(code_class);
            out_putc('\'');
        }
        asm_write_text("\n");
        asm_open_segment = SEG_CODE;
    }
}

static void near asm_close_segment(void)
{
    switch (asm_open_segment) {
    case SEG_CODE:
        asm_write_text(code_seg_name);
        asm_write_text("\tends\n");
        break;
    case SEG_DATA:
        asm_write_text(data_seg_name);
        asm_write_text("\tends\n");
        break;
    case SEG_BSS:
        asm_write_text(bss_seg_name);
        asm_write_text("\tends\n");
        break;
    }
    asm_open_segment = 0;
}

/* Backend slot 5: the text of an asm statement. A 0x1a byte is followed by a Symbol's far address,
 * as 8 letters 'a'..'p', and stands for that local variable. */
void asm_slot05_inline_text(char *text, char flag)
{
    char *p;
    Symbol *sym;
    long v;
    int i;

    for (p = text; (_ctype[*p + 1] & 1) && *p != 0; p++)
        ;
    if (*p == 0 || *p == '\r')
        return;
    regtrack_reset();
    while (*text != 0) {
        if (*text == 0x1a) {
            text++;
            v = 0;
            for (i = 0; i < 8; i++) {
                v = (v << 4) + *text - 'a';
                text++;
            }
            sym = (Symbol *)v;
            if (sym->flags & 0x80)
                asm_puts(reg_desc[reg_var_register(sym->uses)].name);
            else {
                i = sym->offset;
                asm_puts("[bp");
                if (i == 0)
                    asm_putc('+');
                asm_put_signed_offset(i);
                asm_putc(']');
            }
        } else {
            asm_putc(*text);
            text++;
        }
    }
    asm_putc('\n');
    if (flag)
        pending_code_size += 6;
    else
        pending_code_size = 0x101;
}

char near *asm_size_names[20] = {
    "byte", "byte", "word", "word", "word", "word", "word", "word", "word", "word",
    "dword", "dword", "qword", "qword", "word", 0, "far", "word", "word", "word",
};

char asm_jcc_signed[12] = { 0x74, 0x75, 0x7f, 0x7c, 0x7d, 0x7e, 0x70, 0x71, 0x78, 0x79, 0x7a, 0x7b };
char asm_jcc_unsigned[12] = { 0x74, 0x75, 0x77, 0x72, 0x73, 0x76, 0x70, 0x71, 0x78, 0x79, 0x7a, 0x7b };

/* TypeKind of a symbol, arrays replaced by their element type. */
static int near label_target_kind(Symbol *sym)
{
    Type *t;

    for (t = sym->type; t->kind == TK_ARRAY; t = t->base)
        ;
    return t->kind;
}

/* Backend slot 4. */
void asm_end_module(void)
{
    char *p;
    Symbol *sym;

    asm_close_segment();
    asm_puts("\t?debug\tC E9\n");
    asm_begin_data_segment();
    asm_write_text("s@\tlabel\tbyte\n");
    omf_dump_blocks_as_db();
    asm_close_segment();
    for (sym = global_scope.symbols; sym != 0; sym = sym->next)
        if (sym->sclass == 2 && sym->segkind != SEG_CODE && sym->uses != 0) {
            asm_write_text("\textrn\t");
            asm_put_symbol_name(sym);
            out_putc(':');
            asm_write_text(asm_size_names[label_target_kind(sym) - 1]);
            asm_write_text("\n");
        }
    asm_begin_segment();
    if (need_dgroup_reference)
        asm_puts("\textrn\tDGROUP@:word\n");
    for (sym = global_scope.symbols; sym != 0; sym = sym->next)
        if (sym->segkind == SEG_CODE && sym->sclass == 2 && sym->uses != 0) {
            asm_puts("\textrn\t");
            asm_put_symbol_name(sym);
            asm_puts(":near\n");
        }
    code_flush_bytes();
    code_flush_all();
    asm_close_segment();
    if (float_used)
        asm_write_text("\textrn\t__turboFloat:word\n");
    for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
        if (sym->sclass == 1) {
            asm_write_text("\tpublic\t");
            asm_put_symbol_name(sym);
            asm_write_text("\n");
        }
        if (sym->segkind == SEG_STRING) {
            asm_put_symbol_name(sym);
            asm_write_text("\tequ\ts@+");
            asm_write_int(sym->offset);
            asm_write_text("\n");
        }
        if (sym->sclass == 3) {
            if (sym->flags & 0x80) {
                for (p = sym->name; *p != 0; p++)
                    if (_ctype[*p + 1] & 8)
                        break;
                if (*p == 0)
                    continue;
            } else if (!opt_underscores)
                continue;
            sym->sclass = 1;
            asm_put_symbol_name(sym);
            asm_write_text("\tequ\t");
            sym->sclass = 3;
            asm_put_symbol_name(sym);
            asm_write_text("\n");
        }
    }
    if (opt_debug_info)
        asm_write_header_record();
    asm_write_text("\tend\n\x1a");
}

static void near asm_write_header_record(void)
{
    Symbol *sym;
    unsigned char flags;

    asm_puts("\t?debug\tC ");
    asm_put_hex_byte(0xea);
    asm_puts("01");
    asm_put_hex_byte((char)opt_underscores << 3 | opt_model);
    asm_puts("\n");
    omf_write_global_debug();
    for (sym = global_scope.symbols; sym != 0; sym = sym->next)
        if (sym->sclass == 3 && sym->type->kind == TK_KIND_11) {
            flags = 0;
            if (sym->flags & 0x40)
                flags |= (sym->type->flags & 7) == 3 ? 0x98 : 0x18;
            asm_puts("\t?debug\tF ");
            asm_puts(sym->name);
            asm_putc(' ');
            asm_put_int(sym->type->rank);
            asm_putc(' ');
            asm_put_int(flags);
            asm_puts("\n");
        }
}

/* Backend slot 12. */
void asm_emit_byte(char c)
{
    asm_puts("\tdb\t");
    asm_put_int(c & 0xff);
    asm_putc('\n');
    if (cur_segment != SEG_CODE) {
        if (segment_lens[cur_segment] == 0xffff)
            fatal(0x1f);
        segment_lens[cur_segment]++;
    } else
        pending_code_size++;
}

void asm_slot10_emit_word(int w)
{
    asm_puts("\tdw\t");
    asm_put_int(w);
    asm_putc('\n');
    pending_code_size += 2;
    segment_lens[cur_segment] += 2;
}

void asm_slot01_define_symbol(unsigned n)
{
    if (cur_segment == SEG_STRING) {
        for (; n > 0; n--)
            data_emit_byte(0);
    } else {
        asm_write_text("\tdb\t");
        asm_write_uint_rec(n);
        asm_write_text(cur_segment == SEG_BSS ? " dup (?)\n" : " dup (0)\n");
        segment_lens[cur_segment] += n;
    }
}

void asm_slot19_align(int align)
{
    if (opt_word_align && (segment_lens[cur_segment] & 1)) {
        asm_write_text("\tdb\t1 dup (?)\n");
        segment_lens[cur_segment]++;
    }
}

void asm_emit_label(Symbol *sym)
{
    sym->segkind = cur_segment;
    if (sym->sclass != 4) {
        if (sym->segkind != SEG_STRING) {
            asm_put_symbol_name(sym);
            asm_write_text("\tlabel\t");
            asm_write_text(asm_size_names[label_target_kind(sym) - 1]);
            asm_write_text("\n");
        }
    } else
        sym->offset = segment_lens[cur_segment];
}

void asm_begin_proc(Symbol *sym)
{
    code_flush_bytes();
    code_flush_all();
    asm_put_symbol_name(sym);
    if (func_flags & 8)
        asm_puts("\tproc\tfar\n");
    else
        asm_puts("\tproc\tnear\n");
    if (opt_debug_info)
        code_marker_d(&outer_func_scope);
}

/* Backend slot 0: ends the function. */
void asm_slot00_begin_proc(void)
{
    if (opt_debug_info)
        asm_puts("\t?debug\tE\n");
    asm_put_symbol_name(cur_func);
    asm_puts("\tendp\n");
    code_flush_bytes();
    code_flush_all();
}

void asm_emit_cond_jump(int relop, int kind, Label *label)
{
    char *tbl;

    switch (kind) {
    case 2:
    case 4:
    case 6:
    case 7:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
        tbl = asm_jcc_unsigned;
        break;
    default:
        tbl = asm_jcc_signed;
    }
    code_flush_bytes();
    code_cond_jump(label, tbl[relop - OP_EQ]);
    code_resolve_and_emit();
}

void asm_emit_switch_jump(Label *label)
{
    asm_puts("\tjmp\tword ptr cs:@");
    asm_put_int(label->id);
    asm_puts("[bx]\n@");
    asm_put_int(label->id);
    asm_puts("\tlabel\tword\n");
    pending_code_size += 4;
}

void asm_slot02_emit_code(Label *label)
{
    asm_puts("\tdw\t");
    if (code_grp != 0) {
        asm_puts(code_grp);
        asm_putc(':');
    }
    asm_putc('@');
    asm_put_int(label->id);
    asm_putc('\n');
    pending_code_size += 2;
}

void asm_emit_switch_lookup(Label *label)
{
    asm_puts("\tmov\tbx,offset ");
    if (code_grp != 0)
        asm_puts(code_grp);
    asm_putc('@');
    asm_put_int(label->id);
    asm_putc('\n');
    pending_code_size += 4;
}

void asm_slot14_loop(Label *label)
{
    asm_puts("\tloop\t@");
    asm_put_int(label->id);
    asm_putc('\n');
    pending_code_size += 2;
}

void asm_slot09_emit_nop_seq(void)
{
    asm_puts("\tcmp\tcs:[bx],ax\n");
    pending_code_size += 4;
}

void asm_emit_load_ds(int reg)
{
    if (opt_model == 0) {
        asm_puts("\tmov\tds,cs:DGROUP@\n");
        need_dgroup_reference = 1;
    } else {
        asm_puts("\tmov\t");
        asm_puts(reg_desc[reg].name);
        asm_puts(",");
        asm_puts(data_grp != 0 ? data_grp : data_seg_name);
        asm_puts("\n\tmov\tds,");
        asm_puts(reg_desc[reg].name);
        asm_puts("\n");
    }
}

void asm_emit_mov_reg_offset(int reg, Label *label)
{
    asm_puts("\tmov\t");
    asm_puts(reg_desc[reg].name);
    asm_puts(",offset ");
    if (code_grp != 0) {
        asm_puts(code_grp);
        asm_putc(':');
    }
    asm_putc('@');
    asm_put_int(label->id);
    asm_putc('\n');
}

void asm_emit_switch_indexed(int disp)
{
    asm_puts("\tjmp\tword ptr cs:[bx");
    asm_put_signed_offset(disp);
    asm_puts("]\n");
    pending_code_size += 4;
}

/* Backend slot 26: the source file's name and time stamp as a ?debug C E9 record. */
void asm_write_file_record(void)
{
    int saved;
    int i;
    long ts;
    char *p;
    int len;

    len = strlen(cur_file_name);
    saved = asm_open_segment;
    asm_open_segment = -1;
    asm_puts("\t?debug\tC ");
    asm_put_hex_byte(0xe9);
    ts = get_file_timestamp(cur_file_name);
    asm_put_hex_byte(((char *)&ts)[0]);
    asm_put_hex_byte(((char *)&ts)[1]);
    asm_put_hex_byte(((char *)&ts)[2]);
    asm_put_hex_byte(((char *)&ts)[3]);
    asm_put_hex_byte(len);
    p = cur_file_name;
    for (;;) {
        i = 0;
        do {
            asm_put_hex_byte(*p);
            p++;
            if (*p == 0)
                goto done;
            i++;
        } while (i <= 20);
        asm_puts("+\n\t?debug\tC ");
    }
done:
    asm_puts("\n");
    asm_open_segment = saved;
}

/* Backend slot 17: one instruction, with its operands in insn_dst and insn_source. */
void asm_emit_insn(int insn, int form)
{
    Symbol *sym;
    int v;

    asm_putc('\t');
    if (insn == I_MUL && insn_dst.kind == 4)
        asm_putc('i');
    else if (insn == I_CALL && form == 0x13) {
        sym = insn_dst.sym;
        if (opt_model == 0 || (sym != 0 && sym->sclass != 2)) {
            asm_puts("push\tcs\n\tcall\t");
            asm_write_operand(&insn_dst, 0x11);
            asm_putc('\n');
            pending_code_size += 4;
            return;
        }
    } else if (insn == I_PUSH && insn_dst.kind == 4) {
        v = insn_dst.value;
        if (v <= 0x7f && v >= -0x80) {
            asm_puts("db\t");
            asm_put_int(0x6a);
            asm_puts("\t; push immediate\n");
            asm_puts("\tdb\t");
            asm_put_int(v & 0xff);
            asm_puts("\n");
        add2:
            pending_code_size += 2;
            return;
        }
        asm_puts("db\t");
        asm_put_int(0x68);
        asm_puts("\t; push immediate\n");
        asm_slot10_emit_word(v);
        pending_code_size += 3;
        return;
    } else if (insn == I_RET_3D && !(func_flags & 8)) {
        asm_puts("db\t0cbh\n");
        pending_code_size++;
    }
    asm_puts(asm_insn_names[insn]);
    asm_putc('\t');
    switch (insn) {
    case I_RET:
    case I_RET_3D:
        if (insn_source.kind != 0)
            asm_put_int(insn_source.value);
        goto newline;
    case I_DD:
    case I_DW:
        if (insn_dst.kind != 4)
            asm_put_segment_override(insn_dst.sym);
        asm_write_operand(&insn_dst, 0);
        v = insn == I_DD ? 4 : 2;
        pending_code_size += v;
        segment_lens[cur_segment] += v;
        goto newline;
    case I_FLD_0A:
    case I_FFREE:
        asm_puts("st(");
        asm_put_int(insn_dst.value);
        asm_puts(")\n");
        pending_code_size += 3;
        return;
    case I_FILD:
    case I_FISTP:
    put_d:
        asm_putc('d');
        break;
    case I_FLD:
    case I_FSTP:
    case I_FST:
        if (form != 0x0c)
            break;
        goto put_d;
    case I_ENTER:
        asm_put_int(insn_source.value);
        asm_puts(",0\n");
        pending_code_size += 4;
        return;
    case I_INT_45:
        asm_put_int(insn_dst.value);
        goto add2;
    case I_MUL:
        if (insn_dst.kind == 4)
            asm_puts("ax,ax,");
    }
    asm_write_operand(&insn_dst, form);
    if (insn_source.kind != 0) {
        asm_putc(',');
        if (insn == I_LES)
            asm_putc('d');
        asm_write_operand(&insn_source, form);
    }
    switch (insn) {
    case I_CALL:
        pending_code_size++;
        if (form == 0x13)
            pending_code_size += 2;
        break;
    case I_POP:
    case I_PUSH:
    case I_DEC:
    case I_INC:
        if (insn_dst.kind == 1) {
            pending_code_size++;
            break;
        }
    case I_MOV:
    case I_SHL:
    case I_SHR:
    case I_SAR:
    case I_RCL:
    case I_RCR:
    case I_ADD:
    case I_SUB:
    case I_AND:
    case I_OR:
    case I_CMP:
    case I_XOR:
    case I_MUL:
    case I_DIV:
    case I_IDIV:
    case I_ADC:
    case I_NOT:
    case I_SBB:
    case I_NEG:
    case I_TEST:
    case I_LEA:
    case I_LES:
    case I_CALL_44:
        if (insn_source.kind == 4 && insn_dst.kind == 1 && (insn_dst.reg == R_AX || insn_dst.reg == R_AL))
            pending_code_size++;
        else
            pending_code_size += 2;
        break;
    case I_RET:
    case I_RET_3D:
    case I_LEAVE:
    case I_CWD:
    case I_CBW:
    case I_IRET:
    case I_PUSHF:
    case I_CLI:
    case I_STI:
    case I_CLC:
    case I_STC:
    case I_LAHF:
    case I_SAHF:
        pending_code_size++;
        break;
    case I_FLD:
    case I_FCHS:
    case I_FADD:
    case I_FSUB:
    case I_FMUL:
    case I_FDIV:
    case I_FCOMPP:
    case I_FTST:
    case I_FSTP:
    case I_FST:
    case I_FSUBR:
    case I_FDIVR:
    case I_FDECSP:
    case I_FLDZ:
    case I_FILD:
    case I_FISTP:
    case I_FSTSW:
    case I_FILD_14:
    case I_FISTP_15:
    case I_FLD_16:
    case I_FSTP_17:
    case I_FST_18:
    case I_FLD_19:
    case I_FSTP_1A:
        pending_code_size += 3;
        break;
    case I_FSTP_13:
    case I_FLD1:
    case I_FCOMP:
    case I_FXCH:
    case I_INT:
    case I_IN:
    case I_OUT:
    case I_FWAIT:
        pending_code_size += 2;
    }
newline:
    asm_putc('\n');
}

/* Backend slot 16: a call of a run-time helper. */
void asm_emit_call(char *name)
{
    strupr(name);
    declare_runtime_helper(name);
    regtrack_reset();
    pending_code_size += 5;
    if (opt_model == 0)
        asm_puts("\tpush\tcs\n\tcall\tnear ptr ");
    else if (opt_near_helpers)
        asm_puts("\tcall\tnear ptr ");
    else
        asm_puts("\tcall\tfar ptr ");
    asm_puts(name);
    asm_putc('\n');
}

static void near asm_write_operand(InsnOperand near *op, int width)
{
    int plus;

    plus = 0;
    switch (op->kind) {
    case 1:
        asm_puts(reg_desc[op->reg].name);
        break;
    case 4:
        asm_put_int(op->value);
        if (width <= 2)
            pending_code_size++;
        else
            pending_code_size += 2;
        break;
    case 2:
        asm_puts("offset ");
        asm_put_segment_override(op->sym);
        if (op->sym != 0) {
            asm_put_symbol_name(op->sym);
            plus = 1;
        }
        pending_code_size += 2;
        goto disp;
    case 3:
        asm_puts("seg ");
        asm_put_segment_override(op->sym);
        if (op->sym != 0)
            asm_put_symbol_name(op->sym);
        pending_code_size += 2;
        break;
    case 5:
        if (width != 0) {
            switch (width) {
            case 1:
            case 2:
                asm_puts("byte");
                break;
            case 13:
                asm_puts("qword");
                break;
            case 12:
                asm_puts("dword");
                break;
            case 14:
                asm_puts("tbyte");
                break;
            case 19:
                asm_puts("far");
                break;
            case 17:
                asm_puts("near");
                break;
            default:
                asm_puts("word");
            }
            asm_puts(" ptr ");
        }
        if (op->b1 != 0) {
            asm_puts(reg_desc[op->b1].name);
            asm_putc(':');
            pending_code_size++;
        } else
            asm_put_segment_override(op->sym);
        if (op->sym != 0) {
            asm_put_symbol_name(op->sym);
            plus = 1;
            pending_code_size += 2;
        } else if (op->reg == 0 && op->b2 == 0) {
            asm_putc('[');
            asm_put_int(op->value);
            asm_putc(']');
            pending_code_size += 2;
            break;
        } else if (op->value < -0x80 || op->value > 0x7f)
            pending_code_size += 2;
        else if (op->value != 0)
            pending_code_size++;
        if (op->reg != 0 || op->b2 != 0) {
            asm_putc('[');
            plus = 0;
            if (op->reg != 0) {
                asm_puts(reg_desc[op->reg].name);
                plus = 1;
            }
            if (op->b2 != 0) {
                if (plus)
                    asm_putc('+');
                asm_puts(reg_desc[op->b2].name);
                plus = 1;
            }
            if (op->value != 0) {
                if (plus && op->value > 0)
                    asm_putc('+');
                asm_put_int(op->value);
            }
            asm_putc(']');
            break;
        }
    disp:
        if (op->value != 0) {
            if (plus && op->value > 0)
                asm_putc('+');
            asm_put_int(op->value);
        }
    }
}

static void near asm_put_segment_override(Symbol *sym)
{
    if (sym == 0)
        return;
    if (sym->type->kind != TK_KIND_11) {
        if (sym->sclass == 2 && ds_not_dgroup)
            return;
        if (sym->segkind == SEG_BSS && bss_group_name != 0)
            asm_puts(bss_group_name);
        else if ((sym->segkind == SEG_DATA || sym->segkind == SEG_STRING) && data_grp != 0)
            asm_puts(data_grp);
        else
            return;
    } else {
        if (code_grp == 0)
            return;
        asm_puts(code_grp);
    }
    asm_putc(':');
}

void asm_write_db_byte(unsigned char b)
{
    asm_write_text("\tdb\t");
    asm_write_int(b);
    asm_write_text("\n");
}

static void near asm_write_text(char *s)
{
    while (*s) {
        if (*s == '\n')
            out_putc('\r');
        out_putc(*s++);
    }
}

static void near asm_write_int(int v)
{
    if (v == 0)
        out_putc('0');
    else {
        if (v < 0) {
            out_putc('-');
            v = -v;
        }
        asm_write_uint_rec(v);
    }
}

static void near asm_write_uint_rec(unsigned v)
{
    if (v != 0) {
        asm_write_uint_rec(v / 10);
        out_putc(v % 10 + '0');
    }
}

static void near asm_put_symbol_name(Symbol *sym)
{
    char *p;

    if (sym->sclass != 3) {
        if (sym->flags & 0x80) {
            for (p = sym->name; *p; p++)
                asm_putc(toupper(*p));
            return;
        }
        if (opt_underscores)
            asm_putc('_');
    }
    asm_puts(sym->name);
}
