/* objout.c - the object-file back end: encodes instructions and data into the OMF writer's records
 * (TCC.EXE code segment 177a). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:4F0C-4F0D, laid out by TCC in identifier-hash order */
unsigned frame_reg_noted;                /* 4F0C */

#define DST ((InsnOperand near *)&insn_dst)
#define SRC ((InsnOperand near *)&insn_source)

static void near obj_add_fixup(char kind, void *target);
static void near obj_note_frame_reg(InsnOperand near *op);
static int near segreg_prefix(int reg);
static int near obj_encode_short_form(int insn, int form);
static void near obj_put_immediate(int form, int nohigh);
static void near obj_put_modrm(InsnOperand near *op, int reg);

Backend obj_backend = {
    obj_slot00_begin_proc,
    obj_slot01_define_symbol,
    obj_slot02_emit_code,
    obj_begin_proc,
    obj_end_module,
    (void (*)(char *, char))obj_slot05_inline_text,
    obj_emit_switch_jump,
    obj_emit_switch_lookup,
    obj_emit_code_item,
    obj_slot09_emit_nop_seq,
    obj_slot10_emit_word,
    obj_emit_switch_indexed,
    obj_emit_byte,
    obj_slot13_end_function,
    obj_slot14_loop,
    obj_begin_segment,
    obj_emit_call,
    obj_emit_insn,
    obj_emit_label,
    obj_slot19_align,
    obj_emit_cond_jump,
    obj_begin_bss_segment,
    obj_select_segment3,
    obj_begin_data_segment,
    obj_emit_load_ds,
    obj_emit_reg_op_fixup,
    omf_write_source_comment,
};

FpInsn fp_insns[30] = {
    { 0x0000, 0xdd, 0x00 },       /* I_FLD */
    { 0xe0d9, 0x00, 0x00 },       /* I_FCHS */
    { 0xc1de, 0xdc, 0x00 },       /* I_FADD */
    { 0xe9de, 0xdc, 0x20 },       /* I_FSUB */
    { 0xc9de, 0xdc, 0x08 },       /* I_FMUL */
    { 0xf9de, 0xdc, 0x30 },       /* I_FDIV */
    { 0xd9de, 0x00, 0x00 },       /* I_FCOMPP */
    { 0xe4d9, 0x00, 0x00 },       /* I_FTST */
    { 0x0000, 0xdd, 0x18 },       /* I_FSTP */
    { 0x0000, 0xdd, 0x10 },       /* I_FST */
    { 0xc0d9, 0x00, 0x00 },       /* I_FLD_0A */
    { 0xe1de, 0xdc, 0x28 },       /* I_FSUBR */
    { 0xf1de, 0xdc, 0x38 },       /* I_FDIVR */
    { 0xc0dd, 0x00, 0x00 },       /* I_FFREE */
    { 0xf6d9, 0x00, 0x00 },       /* I_FDECSP */
    { 0xeed9, 0x00, 0x00 },       /* I_FLDZ */
    { 0x0000, 0xdb, 0x00 },       /* I_FILD */
    { 0x0000, 0xdb, 0x18 },       /* I_FISTP */
    { 0x0000, 0xdd, 0x38 },       /* I_FSTSW */
    { 0xd8dd, 0x00, 0x00 },       /* I_FSTP_13 */
    { 0x0000, 0xdf, 0x28 },       /* I_FILD_14 */
    { 0x0000, 0xdf, 0x38 },       /* I_FISTP_15 */
    { 0x0000, 0xd9, 0x00 },       /* I_FLD_16 */
    { 0x0000, 0xd9, 0x18 },       /* I_FSTP_17 */
    { 0x0000, 0xd9, 0x10 },       /* I_FST_18 */
    { 0x0000, 0xdb, 0x28 },       /* I_FLD_19 */
    { 0x0000, 0xdb, 0x38 },       /* I_FSTP_1A */
    { 0xe8d9, 0x00, 0x00 },       /* I_FLD1 */
    { 0x0000, 0xdc, 0x18 },       /* I_FCOMP */
    { 0xc9d9, 0x00, 0x00 },       /* I_FXCH */
};

/* Indexed by Insn - I_ADD: the ModR/M reg field of the group instructions, the opcode of the others. */
char insn_code[33] = {
    0x00, 0x28, 0x20, 0x08, 0x38, 0x30,     /* ADD SUB AND OR CMP XOR */
    0x20, 0x30, 0x38, 0x10, 0x10, 0x18,     /* MUL DIV IDIV ADC NOT SBB */
    0x18, 0x84, 0xcb, 0xc8, 0xc9, 0x8d,     /* NEG TEST RET_3D ENTER LEAVE LEA */
    0xc4, 0x99, 0x98, 0xff, 0xcd, 0xcf,     /* LES CWD CBW CALL_44 INT_45 IRET */
    0x9c, 0xfa, 0xfb, 0xf8, 0xf9, 0x9f,     /* PUSHF CLI STI CLC STC LAHF */
    0x9e, 0x9b, 0x9d,                       /* SAHF FWAIT POPF */
};

/* The 3-bit register number of each Reg. */
char reg_code[26] = {
    0, 0, 2, 3, 1, 6, 7, 3, 7, 6, 0, 0, 0,
    0, 0, 3, 1, 2, 4, 7, 5, 6, 0, 0, 5, 4,
};

/* Jcc opcodes by relational operator (OP_EQ ...). */
char jcc_signed[12] = { 0x74, 0x75, 0x7f, 0x7c, 0x7d, 0x7e, 0x70, 0x71, 0x78, 0x79, 0x7a, 0x7b };
char jcc_unsigned[12] = { 0x74, 0x75, 0x77, 0x72, 0x73, 0x76, 0x70, 0x71, 0x78, 0x79, 0x7a, 0x7b };

/* Backend slot 8: writes one item of the code queue. */
void obj_emit_code_item(CodeItem *item)
{
    char near *p;
    int n;

    switch (item->kind) {
    case 9:
        switch (item->sub) {
        case 0x0d:
            omf_write_comment_e5();
            break;
        case 0x0e:
            omf_write_scope_debug(item->u.arg);
            break;
        case 1:
            omf_add_fixup_entry(item->sub, item->u.label->user_next);
            break;
        case 0x0c:
            omf_add_line_number(item->u.pos.file, item->u.pos.line);
            break;
        default:
            omf_add_fixup_entry(item->sub, (Node *)item->u.arg);
        }
        break;
    case 8:
        p = (char near *)item->u.bytes;
        for (n = item->nbytes; n > 0; n--) {
            omf_put_data_byte(*p++);
            if (p >= work_buf + sizeof(work_buf))
                p = (char near *)work_buf;
        }
        break;
    case 3:
    case 5:
        omf_put_data_byte((item->sub & 0xfe) + !(item->sub & 1));
        omf_put_data_byte(3);
    case 1:
    case 7:
        omf_put_data_byte(0xe9);
        omf_add_fixup_kind3(item->u.label->user_next);
        omf_put_data_byte(0);
        omf_put_data_byte(0);
        break;
    case 2:
        *(unsigned *)item->u.label->user_next = segment_lens[SEG_CODE];
        break;
    case 4:
        omf_put_data_byte(item->sub);
        omf_add_fixup_kind5(item->u.label->user_next);
        omf_put_data_byte(0);
        break;
    case 6:
        omf_put_data_byte(0xeb);
        omf_add_fixup_kind5(item->u.label->user_next);
        omf_put_data_byte(0);
        break;
    }
}

static void near obj_put_code_byte(char c)
{
    if (cur_segment != SEG_CODE)
        omf_put_data_byte(c);
    else {
        code_byte(c);
        pending_code_size++;
    }
}

void obj_emit_byte(char c)
{
    obj_put_code_byte(c);
}

static void near obj_put_code_word(int w)
{
    obj_put_code_byte(w & 0xff);
    obj_put_code_byte(w >> 8);
}

static void near obj_put_fixup_offset(void *target)
{
    obj_add_fixup(1, target);
    obj_put_code_word(0);
}

static void near obj_fixup_kind1(void *target)
{
    obj_add_fixup(1, target);
}

static void near obj_fixup_kind2(void *target)
{
    obj_add_fixup(2, target);
}

static void near obj_fixup_kind7(void *target)
{
    obj_add_fixup(7, target);
}

static void near obj_fixup_kind6(void *target)
{
    obj_add_fixup(6, target);
}

static void near obj_fixup_kind4(void *target)
{
    obj_add_fixup(4, target);
}

static void near obj_add_fixup(char kind, void *target)
{
    if (cur_segment != SEG_CODE)
        omf_add_fixup_entry(kind, target);
    else
        code_marker(kind, target);
}

void obj_begin_file(char *obj_name)
{
    backend = obj_backend;
    if (opt_object_name != 0) {
        if (*opt_object_name == ' ') {
            error(0x21);
            exit(1);
        }
        out_file_name = opt_object_name;
        opt_object_name = " ";
    } else
        strcat(out_file_name, ".obj");
    if (out_create(out_file_name) < 0)
        fatal(5, out_file_name);
    obj_write_header(obj_name);
}

void obj_begin_data_segment(void)
{
    cur_segment = SEG_DATA;
}

void obj_select_segment3(void)
{
    cur_segment = SEG_STRING;
}

void obj_begin_bss_segment(void)
{
    if (bss_split == 0)
        obj_begin_data_segment();
    else
        cur_segment = SEG_BSS;
}

void obj_begin_segment(void)
{
    cur_segment = SEG_CODE;
}

/* Never called: inline asm text needs -S and the assembler. */
void obj_slot05_inline_text(char *text)
{
}

void obj_end_module_stub(void)
{
    obj_end_module();
}

void obj_slot10_emit_word(int w)
{
    obj_put_code_byte(w & 0xff);
    obj_put_code_byte((unsigned)w >> 8);
}

void obj_slot01_define_symbol(unsigned n)
{
    if (cur_segment == SEG_BSS) {
        if ((long)segment_lens[SEG_BSS] + n >= 0xffffL)
            fatal(0x1f);
        segment_lens[SEG_BSS] += n;
    } else if (cur_segment == SEG_STRING) {
        for (; n > 0; n--)
            data_emit_byte(0);
    } else {
        for (; n > 0; n--)
            omf_put_data_byte(0);
    }
}

void obj_slot19_align(int align)
{
    if (opt_word_align != 0 && align > 1 && (segment_lens[cur_segment] & 1))
        omf_put_data_byte(0);
}

void obj_emit_label(Symbol *sym)
{
    sym->offset = segment_lens[cur_segment];
    sym->segkind = cur_segment;
}

void obj_begin_proc(Symbol *sym)
{
    code_flush_bytes();
    code_flush_all();
    cur_segment = SEG_CODE;
    sym->offset = segment_lens[SEG_CODE];
    sym->segkind = SEG_CODE;
    if (opt_debug_info != 0)
        code_marker_d(&outer_func_scope);
    code_resolve_and_emit();
}

void obj_emit_cond_jump(int relop, int kind, Label *label)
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
        tbl = jcc_unsigned;
        break;
    default:
        tbl = jcc_signed;
    }
    code_flush_bytes();
    code_cond_jump(label, tbl[relop - OP_EQ]);
    code_resolve_and_emit();
}

void obj_emit_switch_jump(Label *label)
{
    obj_put_code_byte(0x2e);
    obj_put_code_byte(0xff);
    obj_put_code_byte(0xa7);
    obj_put_fixup_offset(label);
    code_label(label);
}

void obj_slot02_emit_code(void *target)
{
    obj_put_fixup_offset(target);
}

void obj_emit_switch_lookup(void *target)
{
    obj_put_code_byte(0xbb);
    obj_put_fixup_offset(target);
}

void obj_slot14_loop(int a, int b)
{
    obj_put_code_byte(0xe2);
    obj_put_code_byte(0xf7);
}

void obj_slot09_emit_nop_seq(void)
{
    obj_put_code_byte(0x2e);
    obj_put_code_byte(0x3b);
    obj_put_code_byte(0x07);
}

void obj_emit_load_ds(int reg)
{
    if (opt_model == 0) {
        obj_put_code_byte(0x2e);
        obj_put_code_byte(0x8e);
        obj_put_code_byte(0x1e);
        obj_fixup_kind2(declare_runtime_helper("DGROUP@"));
        obj_slot10_emit_word(0);
    } else {
        obj_put_code_byte(reg == R_BP ? 0xbd : 0xb8);
        obj_add_fixup(10, 0);
        obj_slot10_emit_word(0);
        gen_op_r_r(I_MOV, R_DS, reg);
    }
}

void obj_emit_reg_op_fixup(int reg, void *target)
{
    obj_put_code_byte(reg_code[reg] + 0xb8);
    obj_put_fixup_offset(target);
}

void obj_emit_switch_indexed(unsigned disp)
{
    obj_put_code_byte(0x2e);
    obj_put_code_byte(0xff);
    if (disp < 0x80) {
        obj_put_code_byte(0x67);
        obj_put_code_byte(disp);
    } else {
        obj_put_code_byte(0xa7);
        obj_put_code_word(disp);
    }
}

static void near obj_fixup_helper(char near *name)
{
    obj_add_fixup(11, declare_runtime_helper(name));
}

/* Backend slot 17: encodes one instruction from insn_dst and insn_source. */
void obj_emit_insn(int insn, int form)
{
    int r;
    Symbol *target;
    int op;
    char esc;

    frame_reg_noted = 0;
    obj_note_frame_reg(DST);
    obj_note_frame_reg(SRC);
    esc = fp_insns[insn].esc;
    if (insn == I_FWAIT) {
        obj_fixup_helper((char near *)"FIWRQQ");
        obj_slot10_emit_word(0x9b90);
        return;
    }
    if (insn > I_FXCH && frame_reg_noted != 0)
        obj_put_code_byte(segreg_prefix(frame_reg_noted) + 0x26);
    if (insn >= I_ENTER)
        obj_put_code_byte(insn_code[insn - I_ADD]);
    switch (insn) {
    case I_INT:
        if (insn_dst.value == 3)
            obj_put_code_byte(0xcc);
        else {
            obj_put_code_byte(0xcd);
            obj_put_code_byte(insn_dst.value);
        }
        break;
    case I_IN:
        if (insn_source.kind == 4) {
            obj_put_code_byte(0xe4);
            obj_put_code_byte(insn_source.value);
        } else
            obj_put_code_byte(0xec);
        break;
    case I_OUT:
        if (insn_dst.kind != 1) {
            obj_put_code_byte(0xe6);
            obj_put_code_byte(insn_dst.value);
        } else
            obj_put_code_byte(0xee);
        break;
    case I_FADD:
    case I_FSUB:
    case I_FMUL:
    case I_FDIV:
    case I_FSUBR:
    case I_FDIVR:
    case I_FCOMP:
        if (form == 0x0c)
            esc = 0xd8;
    case I_FLD:
    case I_FCHS:
    case I_FCOMPP:
    case I_FTST:
    case I_FSTP:
    case I_FST:
    case I_FLD_0A:
    case I_FFREE:
    case I_FDECSP:
    case I_FLDZ:
    case I_FILD:
    case I_FISTP:
    case I_FSTSW:
    case I_FSTP_13:
    case I_FILD_14:
    case I_FISTP_15:
    case I_FLD_16:
    case I_FSTP_17:
    case I_FST_18:
    case I_FLD_19:
    case I_FSTP_1A:
    case I_FLD1:
    case I_FXCH:
        switch (frame_reg_noted) {
        case R_DS:
            obj_fixup_helper((char near *)"FIARQQ");
            obj_put_code_byte(0x9b);
            obj_fixup_helper((char near *)"FJARQQ");
            obj_put_code_byte(0x3e);
            break;
        case R_ES:
            obj_fixup_helper((char near *)"FIERQQ");
            obj_put_code_byte(0x9b);
            obj_put_code_byte(0x26);
            break;
        case R_SS:
            obj_fixup_helper((char near *)"FISRQQ");
            obj_put_code_byte(0x9b);
            obj_fixup_helper((char near *)"FJSRQQ");
            obj_put_code_byte(0x36);
            break;
        case R_CS:
            obj_fixup_helper((char near *)"FICRQQ");
            obj_put_code_byte(0x9b);
            obj_fixup_helper((char near *)"FJCRQQ");
            obj_put_code_byte(0x2e);
            break;
        default:
            obj_fixup_helper((char near *)"FIDRQQ");
            obj_put_code_byte(0x9b);
        }
        if (insn_dst.kind == 0)
            obj_slot10_emit_word(fp_insns[insn].opcode);
        else if (insn_dst.kind == 1)
            obj_slot10_emit_word(fp_insns[insn].opcode + (insn_dst.reg << 8));
        else {
            obj_put_code_byte(esc);
            obj_put_modrm(DST, fp_insns[insn].modrm);
        }
        break;
    case I_ENTER:
        obj_slot10_emit_word(insn_source.value);
        obj_put_code_byte(0);
        break;
    case I_DEC:
        if (insn_dst.kind == 1) {
            r = reg_code[insn_dst.reg];
            if (insn_dst.reg >= R_AL && insn_dst.reg <= R_DH) {
                obj_put_code_byte(0xfe);
                obj_put_code_byte(r + 0xc8);
            } else
                obj_put_code_byte(r + 0x48);
        } else {
            obj_put_code_byte(form <= 2 ? 0xfe : 0xff);
            obj_put_modrm(DST, 8);
        }
        break;
    case I_INC:
        if (insn_dst.kind == 1) {
            r = reg_code[insn_dst.reg];
            if (insn_dst.reg >= R_AL && insn_dst.reg <= R_DH) {
                obj_put_code_byte(0xfe);
                obj_put_code_byte(r + 0xc0);
            } else
                obj_put_code_byte(r + 0x40);
        } else {
            obj_put_code_byte(form <= 2 ? 0xfe : 0xff);
            obj_put_modrm(DST, 0);
        }
        break;
    case I_POP:
        if (insn_dst.kind == 1) {
            if (segreg_prefix(insn_dst.reg) >= 0)
                obj_put_code_byte(segreg_prefix(insn_dst.reg) + 7);
            else
                obj_put_code_byte(reg_code[insn_dst.reg] + 0x58);
        } else {
            obj_put_code_byte(0x8f);
            obj_put_modrm(DST, 0);
        }
        break;
    case I_PUSH:
        if (insn_dst.kind == 1) {
            if (segreg_prefix(insn_dst.reg) >= 0)
                obj_put_code_byte(segreg_prefix(insn_dst.reg) + 6);
            else
                obj_put_code_byte(reg_code[insn_dst.reg] + 0x50);
        } else if (insn_dst.kind == 4) {
            op = insn_dst.value;
            if (op <= 0x7f && op >= -0x80) {
                obj_put_code_byte(0x6a);
            imm_byte:
                obj_put_code_byte(op & 0xff);
            } else {
                obj_put_code_byte(0x68);
            imm_word:
                obj_slot10_emit_word(op);
            }
        } else {
            obj_put_code_byte(0xff);
            obj_put_modrm(DST, 0x30);
        }
        break;
    case I_MUL:
    case I_DIV:
    case I_IDIV:
    case I_NOT:
    case I_NEG:
        if (insn_dst.kind == 4) {
            op = insn_dst.value;
            if (op <= 0x7f && op >= -0x80) {
                obj_put_code_byte(0x6b);
                obj_put_code_byte(0xc0);
                goto imm_byte;
            } else {
                obj_put_code_byte(0x69);
                obj_put_code_byte(0xc0);
                goto imm_word;
            }
        } else {
            obj_put_code_byte(form > 2 ? 0xf7 : 0xf6);
            obj_put_modrm(DST, insn_code[insn - I_ADD]);
        }
        break;
    case I_MOV:
        if (insn_source.kind == 4 || insn_source.kind == 2 || insn_source.kind == 3) {
            if (insn_dst.kind == 1) {
                op = reg_code[insn_dst.reg] + 0xb0;
                if (form > 2)
                    op += 8;
                obj_put_code_byte(op);
            } else {
                op = 0xc6;
                if (form > 2)
                    op++;
                obj_put_code_byte(op);
                obj_put_modrm(DST, 0);
            }
            op = 0;
            obj_put_immediate(form, op);
            break;
        }
        op = 0x88;
        if (form > 2)
            op++;
        if (insn_dst.kind == 1) {
            r = segreg_prefix(insn_dst.reg);
            if (r >= 0) {
                obj_put_code_byte(0x8e);
                obj_put_modrm(SRC, r);
                break;
            }
            if (insn_source.kind == 1) {
                r = segreg_prefix(insn_source.reg);
                if (r >= 0) {
                    obj_put_code_byte(0x8c);
                    obj_put_modrm(DST, r);
                    break;
                }
            }
            if ((insn_dst.reg == R_AX || insn_dst.reg == R_AL) && insn_source.kind != 1 && insn_source.reg == 0
                && insn_source.b2 == 0) {
                op = 0x9a;
                if (form > 2)
                    op++;
                obj_put_modrm(SRC, op);
                break;
            }
            op += 2;
            r = reg_code[insn_dst.reg] << 3;
            obj_put_code_byte(op);
            obj_put_modrm(SRC, r);
            break;
        }
        r = segreg_prefix(insn_source.reg);
        if (r >= 0) {
            obj_put_code_byte(0x8c);
            obj_put_modrm(DST, r);
            break;
        }
        if ((insn_source.reg == R_AX || insn_source.reg == R_AL) && insn_dst.reg == 0 && insn_dst.b2 == 0) {
            op = 0x9c;
            if (form > 2)
                op++;
            obj_put_modrm(DST, op);
            break;
        }
        r = reg_code[insn_source.reg] << 3;
        insn_source = insn_dst;
        obj_put_code_byte(op);
        obj_put_modrm(SRC, r);
        break;
    case I_ADD:
    case I_SUB:
    case I_AND:
    case I_OR:
    case I_CMP:
    case I_XOR:
    case I_ADC:
    case I_SBB:
    case I_TEST:
        if (obj_encode_short_form(insn, form))
            break;
        op = insn_code[insn - I_ADD];
        if (form > 2)
            op++;
        if (insn_dst.kind == 1) {
            if (insn != I_TEST)
                op += 2;
            r = reg_code[insn_dst.reg] << 3;
        } else {
            r = reg_code[insn_source.reg] << 3;
            insn_source = insn_dst;
        }
        obj_put_code_byte(op);
        obj_put_modrm(SRC, r);
        break;
    case I_LEA:
    case I_LES:
        obj_put_modrm(SRC, reg_code[insn_dst.reg] << 3);
        break;
    case I_SHL:
    case I_SHR:
    case I_SAR:
    case I_RCL:
    case I_RCR:
        if (insn_source.kind == 4 && insn_source.value != 1) {
            op = 0xc0;
            if (form > 2)
                op++;
        } else {
            op = 0xd0;
            if (form > 2)
                op++;
            if (insn_source.kind != 4)
                op += 2;
        }
        obj_put_code_byte(op);
        if (insn == I_SHL)
            r = 0x20;
        else if (insn == I_SHR)
            r = 0x28;
        else if (insn == I_RCL)
            r = 0x10;
        else if (insn == I_RCR)
            r = 0x18;
        else
            r = 0x38;
        obj_put_modrm(DST, r);
        if (insn_source.kind == 4 && insn_source.value != 1)
            obj_put_code_byte(insn_source.value & 0xff);
        break;
    case I_RET_3D:
        if (insn_source.kind != 0) {
            obj_put_code_byte(0xca);
            obj_slot10_emit_word(insn_source.value);
        } else
            obj_put_code_byte(0xcb);
        break;
    case I_RET:
        if (insn_source.kind != 0) {
            obj_put_code_byte(0xc2);
            obj_slot10_emit_word(insn_source.value);
        } else
            obj_put_code_byte(0xc3);
        break;
    case I_CALL_44:
        if (insn_dst.kind == 1)
            obj_put_code_byte(reg_code[insn_dst.reg] + 0xd0);
        else {
            if (form == 0x0c)
                op = 0x18;
            else
                op = 0x10;
            obj_put_modrm(DST, op);
        }
        break;
    case I_CALL:
        target = insn_dst.sym;
        if (form == 0x13) {
            if (opt_model == 0 || target->sclass != 2)
                obj_put_code_byte(0x0e);
            else {
                obj_put_code_byte(0x9a);
                obj_fixup_kind7(target);
                obj_put_code_word(0);
                obj_put_code_word(0);
                break;
            }
        }
        obj_put_code_byte(0xe8);
        obj_fixup_kind6(target);
        obj_put_code_word(0);
        break;
    case I_DW:
        insn_source = insn_dst;
        obj_put_immediate(5, 0);
        break;
    case I_DD:
        obj_fixup_kind7(insn_dst.sym);
        obj_put_code_word(insn_dst.value);
        obj_put_code_word(0);
        break;
    }
}

/* Notes the segment override register of a memory operand; the first one counts. */
static void near obj_note_frame_reg(InsnOperand near *op)
{
    if (op->kind == 5 && frame_reg_noted == 0)
        frame_reg_noted = op->b1;
}

/* The segment register's number shifted into bits 3-4, or -1 if reg is not a segment register. */
static int near segreg_prefix(int reg)
{
    switch (reg) {
    case R_ES:
        return 0;
    case R_SS:
        return 0x10;
    case R_DS:
        return 0x18;
    case R_CS:
        return 8;
    }
    return -1;
}

/* Encodes an ALU instruction with an immediate source in its short forms. Returns 0 if src is no immediate. */
static int near obj_encode_short_form(int insn, int form)
{
    int sz;
    int op;

    switch (insn_source.kind) {
    case 2:
    case 3:
    case 4:
        if (insn_source.kind == 4) {
            sz = insn_source.value & 0xff80;
            if (form > 2 && (sz == 0 || sz == -0x80))
                sz = 2;
            else
                sz = 0;
            if (insn == I_AND || insn == I_OR || insn == I_TEST || insn == I_XOR)
                sz = 0;
        } else
            sz = 0;
        if (insn_dst.kind == 1 && (insn_dst.reg == R_AX || insn_dst.reg == R_AL)) {
            switch (insn) {
            case I_ADD:
                sz = 0x04;
                break;
            case I_SUB:
                sz = 0x2c;
                break;
            case I_ADC:
                sz = 0x14;
                break;
            case I_SBB:
                sz = 0x1c;
                break;
            case I_CMP:
                sz = 0x3c;
                break;
            case I_AND:
                sz = 0x24;
                break;
            case I_OR:
                sz = 0x0c;
                break;
            case I_TEST:
                sz = 0xa8;
                break;
            case I_XOR:
                sz = 0x34;
            }
            if (form > 2)
                sz++;
            obj_put_code_byte(sz);
            sz = 0;
        } else {
            op = (insn == I_TEST ? 0xf6 : 0x80) + sz;
            if (form > 2)
                op++;
            obj_put_code_byte(op);
            switch (insn) {
            case I_SUB:
                op = 0x28;
                break;
            case I_ADC:
                op = 0x10;
                break;
            case I_SBB:
                op = 0x18;
                break;
            case I_CMP:
                op = 0x38;
                break;
            case I_AND:
                op = 0x20;
                break;
            case I_OR:
                op = 0x08;
                break;
            case I_ADD:
            case I_TEST:
                op = 0;
                break;
            case I_XOR:
                op = 0x30;
            }
            obj_put_modrm(DST, op);
        }
        obj_put_immediate(form, sz);
        return 1;
    }
    return 0;
}

/* Writes the immediate of insn_source: a byte, or a word unless nohigh; with a fixup for an address. */
static void near obj_put_immediate(int form, int nohigh)
{
    switch (insn_source.kind) {
    case 4:
        obj_put_code_byte(insn_source.value & 0xff);
        if (form > 2 && nohigh == 0)
            obj_put_code_byte(insn_source.value >> 8);
        break;
    case 5:
        if (insn_source.sym == 0)
            goto word;
    case 2:
        obj_fixup_kind2(insn_source.sym);
    word:
        obj_put_code_word(insn_source.value);
        break;
    default:
        obj_fixup_kind4(insn_source.sym);
        obj_put_code_word(0);
    }
}

/* Backend slot 16: calls the run-time helper name. */
void obj_emit_call(char *name)
{
    Symbol *target;

    target = declare_runtime_helper(name);
    regtrack_reset();
    if (opt_near_helpers) {
    near_call:
        obj_put_code_byte(0xe8);
        obj_fixup_kind6(target);
    } else if (opt_model == 0) {
        obj_put_code_byte(0x0e);
        goto near_call;
    } else {
        obj_put_code_byte(0x9a);
        obj_fixup_kind7(target);
        obj_put_code_word(0);
    }
    obj_put_code_word(0);
}

/* Writes the ModR/M byte for operand op with reg in its reg field, and the displacement. */
static void near obj_put_modrm(InsnOperand near *op, int reg)
{
    int mod;

    if (op->kind == 1)
        obj_put_code_byte(reg_code[op->reg] + reg + 0xc0);
    else {
        if (op->reg == 0 && op->b2 == 0) {
            reg += 6;
            mod = 0x80;
        } else {
            if (op->sym != 0 || op->value > 0x7f || op->value < -0x80)
                mod = 0x80;
            else if (op->value != 0 || (op->reg == R_BP && op->b2 == 0))
                mod = 0x40;
            else
                mod = 0;
            reg |= mod;
            if (op->b2 == 6)
                reg |= 1;
            if (op->reg == R_BP)
                reg |= 2;
            if (op->b2 == 0 || op->reg == 0) {
                reg |= 4;
                if (op->reg == R_BX)
                    reg |= 3;
            }
        }
        obj_put_code_byte(reg);
        if (mod == 0x80) {
            if (op->sym != 0)
                obj_fixup_kind2(op->sym);
            obj_put_code_word(op->value);
        } else if (mod == 0x40)
            obj_put_code_byte(op->value);
    }
}
