/* insn.c - instruction emission and register-content tracking (TCC.EXE code segment 104e).
 * Reconstructed from the binary; compiles with TCC 2.0 (through TASM, for the inline asm) to the same code bytes. */

#pragma inline

#include "tcc.h"

/* _BSS 3420:4CCE-4CF3, laid out by TCC in identifier-hash order */
RegLoc regtrack_lookup;                  /* 4CCE */
InsnOperand insn_dst;                    /* 4CD6 */
InsnOperand insn_source;                 /* 4CE0 */
char unused_4cea_x[10];                  /* 4CEA: unreferenced */

#define LOWORD(n)  (((int *)&(n)->u)[0])   /* low word of an OP_ICONST's value */
#define HIWORD(n)  (((int *)&(n)->u)[1])   /* high word */
#define LOC_EQ(a, b) ((a).kind == (b).kind && (a).aux == (b).aux && (a).sym == (b).sym)

static int near regtrack_find_location(void);
static void near regtrack_forget_block(int size);
static void near insn_operand_effects(InsnOperand near *d, int mode, Node *v);
static void near operand_collect_regs(InsnOperand near *d, Node *n);
static int near regtrack_set_location(int mode, Node *v);

RegTrack regtrack[26] = {
    { 0 },
    { &regtrack[0], &regtrack[0] },     /* AX */
    { &regtrack[0], &regtrack[0] },     /* DX */
    { &regtrack[7], &regtrack[0] },     /* BX */
    { &regtrack[0], &regtrack[0] },     /* CX */
    { &regtrack[9], &regtrack[0] },     /* SI */
    { &regtrack[8], &regtrack[0] },     /* DI */
    { &regtrack[0], &regtrack[3] },     /* ES:BX */
    { &regtrack[0], &regtrack[6] },     /* ES:DI */
    { &regtrack[0], &regtrack[5] },     /* ES:SI */
    { &regtrack[0], &regtrack[0] },     /* ES */
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] },
    { &regtrack[0], &regtrack[0] }
};

/* Forgets what registers AX..SS hold. */
void regtrack_reset(void)
{
    register RegTrack *p;

    for (p = &regtrack[R_AX]; p <= &regtrack[R_SS]; p++) {
        p->loc1.kind = 0;
        p->loc2.kind = 0;
    }
}

/* A store of size bytes to regtrack_lookup: registers that held the old value no longer do. */
void regtrack_forget_location(int size)
{
    int again;

    if (size <= 2 && regtrack_lookup.kind != 2) {
        again = 1;
        regtrack_lookup.aux--;
    } else
        again = 0;
top:
    if (LOC_EQ(regtrack_lookup, regtrack[R_ES].loc1))
        regtrack[R_ES].loc1.kind = 0;
    if (LOC_EQ(regtrack_lookup, regtrack[R_ES].loc2))
        regtrack[R_ES].loc2.kind = 0;
    asm cld
    asm mov ax, ds
    asm mov es, ax
    asm xor dl, dl
    asm mov bx, offset regtrack + 8ch
    asm mov si, offset regtrack + 18h
next_reg:
    asm mov ax, si
    asm mov di, offset regtrack_lookup
    asm mov cx, 4
    asm repe cmpsw
    asm mov si, ax
    asm jnz loc2
    asm mov [si], dl
loc2:
    asm add si, 8
    asm mov ax, si
    asm mov di, offset regtrack_lookup
    asm mov cx, 4
    asm repe cmpsw
    asm mov si, ax
    asm jnz done
    asm mov [si], dl
done:
    asm add si, 0ch
    asm cmp si, bx
    asm jb next_reg
    if (again) {
        again = 0;
        regtrack_lookup.aux++;
        goto top;
    }
}

/* The register AX..DI that holds the value at regtrack_lookup, 0 if none. */
static int near regtrack_find_location(void)
{
    asm cld
    asm mov ax, ds
    asm mov es, ax
    asm mov dx, 1
    asm mov bx, offset regtrack + 8ch
    asm mov si, offset regtrack + 18h
next_reg:
    asm mov ax, si
    asm mov di, offset regtrack_lookup
    asm mov cx, 4
    asm repe cmpsw
    asm mov si, ax
    asm jnz loc2
    goto found;
loc2:
    asm add si, 8
    asm mov ax, si
    asm mov di, offset regtrack_lookup
    asm mov cx, 4
    asm repe cmpsw
    asm mov si, ax
    asm jnz next
found:
    return _DX;
next:
    asm inc dx
    asm add si, 0ch
    asm cmp si, bx
    asm jb next_reg
    return 0;
}

/* The register that holds the constant 0, 0 if none. */
int regtrack_find_zero(void)
{
    regtrack_lookup.aux = 0;
    regtrack_lookup.sym = 0;
    regtrack_lookup.kind = 2;
    return regtrack_find_location();
}

/* Emits one instruction. form = [mode:2][dst:3][src:3]. With mode 0xC0 insn is an Insn; otherwise it is an
 * operator Node whose op picks the mnemonic from arith_insn_table (mode 0x40, 0x00 or 0x80).
 * dst: 8 node register, 0x10/0x18 low/high half, 0x20 register number, else a memory operand node.
 * src: 1 node register, 2/3 low/high half, 4 constant, 5 register number, 7 address of a symbol. */
void gen_insn(unsigned form, Node *insn, Node *dst, Node *src)
{
    int op;
    int mode;
    int dmode;
    int dreg;
    int size;
    int found;
    char *e;
    register RegTrack near *rt;
    int smode;

    mode = form & 0xc0;
    dmode = form & 0x38;
    smode = form & 7;
    size = 5;
    if (mode != 0xc0) {
        if (insn->kind <= 2)
            size = 1;
        e = arith_insn_table[insn->op - OP_ADD];
        if (mode == 0x40)
            op = e[0];
        else if (mode == 0)
            op = e[1];
        else
            op = e[2];
    } else {
        op = (int)insn;
        if (dmode <= 0x18) {
            size = dst->kind;
            if (op == I_CALL && (OPND_FLAGS(dst) & 8))
                size = 0x13;
            else if (op == I_CALL_44 && dst->kind == 0xb)
                size = 0xc;
        } else if (smode <= 3)
            size = src->kind;
    }
    dreg = 0;
    if (dmode != 0) {
        if (dmode <= 0x18) {
            if (dst->op == 4 || dst->op == 5 || dst->op == 6) {
                dreg = OPND_REG(dst);
                if (dmode == 8)
                    dst = (Node *)(unsigned)OPND_REG(dst);
                else if (dmode == 0x18)
                    dst = (Node *)reg_hi_half(dst);
                else if (dmode == 0x10)
                    dst = (Node *)reg_lo_half(dst);
                dmode = 0x20;
                if ((int)dst <= 6 || (int)dst == 10)
                    dreg = (int)dst;
            }
        } else if (dmode == 0x20)
            dreg = (int)dst;
    }
    if (smode != 0) {
        if (smode == 3 && src->op == OP_ADDR) {
            smode = 7;
            src = src->u.b.left;
        }
        if (smode == 7) {
            if (!symbol_is_near(src)) {
                smode = 5;
                if (src->kind == 0x11)
                    src = (Node *)R_CS;
                else
                    src = (Node *)R_DS;
            }
        } else if (smode <= 3) {
            if (src->op == 4 || src->op == 5 || src->op == 6) {
                if (smode == 1)
                    src = (Node *)(unsigned)OPND_REG(src);
                else if (smode == 3)
                    src = (Node *)reg_hi_half(src);
                else if (smode == 2)
                    src = (Node *)reg_lo_half(src);
                smode = 5;
            } else if (src->op == OP_ICONST) {
                if (smode == 3)
                    src = (Node *)HIWORD(src);
                else if (smode != 4)
                    src = (Node *)LOWORD(src);
                smode = 4;
            }
        }
    }
    if (opt_reg_reuse) {
        if (size > 2) {
            switch (op) {
            case I_LES:
                if ((int)dst == R_ESBX)
                    dst = (Node *)R_BX;
                else if ((int)dst == R_ESSI)
                    dst = (Node *)R_SI;
                else if ((int)dst == R_ESDI)
                    dst = (Node *)R_DI;
                if (regtrack_set_location(3, src)
                    && (LOC_EQ(regtrack_lookup, regtrack[R_ES].loc1) || LOC_EQ(regtrack_lookup, regtrack[R_ES].loc2))) {
                    op = I_MOV;
                    goto reuse_src;
                }
                regtrack[R_ES].loc2.kind = 0;
                regtrack[R_ES].loc1.kind = regtrack_lookup.kind;
                regtrack[R_ES].loc1.aux = regtrack_lookup.aux;
                regtrack[R_ES].loc1.sym = regtrack_lookup.sym;
                regtrack_set_location(smode, src);
                rt = &regtrack[(int)dst];
                rt->loc2.kind = 0;
                rt->loc1.kind = regtrack_lookup.kind;
                rt->loc1.aux = regtrack_lookup.aux;
                rt->loc1.sym = regtrack_lookup.sym;
                break;
            case I_PUSH:
            case I_CMP:
            case I_TEST:
                if (regtrack_set_location(dmode, dst) && (found = regtrack_find_location()) != 0) {
                    dmode = 0x20;
                    dst = (Node *)found;
                }
            case I_MOV:
            case I_ADD:
            case I_SUB:
            case I_AND:
            case I_OR:
            case I_ADC:
            case I_SBB:
            case 0x53:
            case 0x54:
            reuse_src:
                if (regtrack_set_location(smode, src) && (found = regtrack_find_location()) != 0) {
                    smode = 5;
                    src = (Node *)found;
                }
                break;
            }
        }
        switch (op) {
        case I_CALL:
        case I_CALL_44:
            regtrack_reset();
            break;
        case I_CWD:
            regtrack[R_DX].loc1.kind = 0;
            regtrack[R_DX].loc2.kind = 0;
            break;
        case I_MUL:
        case I_DIV:
        case I_IDIV:
            regtrack[R_DX].loc1.kind = 0;
            regtrack[R_DX].loc2.kind = 0;
        case I_IN:
        case I_CBW:
        case I_SAHF:
            regtrack[R_AX].loc1.kind = 0;
            regtrack[R_AX].loc2.kind = 0;
            break;
        case I_FSTP:
        case I_FST:
            if (regtrack_set_location(dmode, dst))
                regtrack_forget_block(8);
            break;
        case I_FSTP_17:
        case I_FST_18:
            if (regtrack_set_location(dmode, dst))
                regtrack_forget_block(4);
            break;
        case I_FSTP_1A:
            if (regtrack_set_location(dmode, dst))
                regtrack_forget_block(10);
            break;
        case I_MOV:
            if (dmode != 0x20) {
                if (regtrack_set_location(dmode, dst)) {
                    if (smode == 5) {
                        rt = &regtrack[(int)src];
                        if (LOC_EQ(rt->loc1, regtrack_lookup))
                            return;
                        if (LOC_EQ(rt->loc2, regtrack_lookup))
                            return;
                        regtrack_forget_location(size);
                        rt->loc2.kind = regtrack_lookup.kind;
                        rt->loc2.aux = regtrack_lookup.aux;
                        rt->loc2.sym = regtrack_lookup.sym;
                    } else
                        regtrack_forget_location(size);
                }
            } else {
                if (smode == 5 && dst == src)
                    return;
                rt = &regtrack[dreg];
                rt->loc1.kind = 0;
                rt->loc2.kind = 0;
                rt->outer->loc1.kind = 0;
                rt->outer->loc2.kind = 0;
                rt->inner->loc1.kind = 0;
                rt->inner->loc2.kind = 0;
                if (size == 1)
                    break;
                if (smode == 5) {
                    rt->loc1.kind = regtrack[(int)src].loc1.kind;
                    rt->loc1.aux = regtrack[(int)src].loc1.aux;
                    rt->loc1.sym = regtrack[(int)src].loc1.sym;
                    rt->loc2.kind = regtrack[(int)src].loc2.kind;
                    rt->loc2.aux = regtrack[(int)src].loc2.aux;
                    rt->loc2.sym = regtrack[(int)src].loc2.sym;
                } else {
                    regtrack_set_location(smode, src);
                    rt->loc1.kind = regtrack_lookup.kind;
                    rt->loc1.aux = regtrack_lookup.aux;
                    rt->loc1.sym = regtrack_lookup.sym;
                }
            }
            break;
        case I_SHL:
        case I_SHR:
        case I_SAR:
        case I_RCL:
        case I_RCR:
        case I_POP:
        case I_DEC:
        case I_INC:
        case I_ADD:
        case I_SUB:
        case I_AND:
        case I_OR:
        case I_XOR:
        case I_ADC:
        case I_NOT:
        case I_SBB:
        case I_NEG:
        case I_LEA:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
            if (dmode != 0x20) {
                if (regtrack_set_location(dmode, dst))
                    regtrack_forget_location(size);
            } else {
                rt = &regtrack[dreg];
                rt->loc1.kind = 0;
                rt->loc2.kind = 0;
                rt->outer->loc1.kind = 0;
                rt->outer->loc2.kind = 0;
                rt->inner->loc1.kind = 0;
                rt->inner->loc2.kind = 0;
            }
            break;
        }
    }
    switch (op) {
    case I_PUSH:
        sp_offset -= 2;
        break;
    case I_POP:
        sp_offset += 2;
        break;
    case 0x50:
        size = 1;
        op = I_CMP;
    case I_CMP:
        if (dmode == 0x20 && smode == 4 && src == 0) {
            op = I_OR;
            smode = 5;
            src = dst;
        }
        break;
    case 0x51:
        size = 1;
        op = I_MOV;
    case I_MOV:
        if (dmode == 0x20 && smode == 5 && dst == src)
            return;
        if (dmode == 0x20 && smode == 4 && size != 1 && src == 0) {
            op = I_XOR;
            src = dst;
            smode = 5;
        }
        break;
    case 0x52:
        size = 1;
        op = I_XOR;
        break;
    case 0x55:
        size = 1;
        op = I_TEST;
        break;
    case I_ADD:
        if (smode == 4) {
            if ((int)src == 1) {
                smode = 0;
                op = I_INC;
            } else if ((int)src == 2 && dmode == 0x20 && dst != (Node *)R_SP && size > 2) {
                insn_operand_effects(&insn_dst, dmode, dst);
                insn_source.kind = 0;
                backend.emit_insn(I_INC, size);
                backend.emit_insn(I_INC, size);
                return;
            } else if ((int)src == -1) {
                smode = 0;
                op = I_DEC;
            }
        }
        break;
    case I_SUB:
        if (op == I_SUB && smode == 4) {    /* the redundant op test is in the binary */
            if ((int)src == 1) {
                smode = 0;
                op = I_DEC;
            } else if ((int)src == 2 && dmode == 0x20 && dst != (Node *)R_SP && size > 2) {
                insn_operand_effects(&insn_dst, dmode, dst);
                insn_source.kind = 0;
                backend.emit_insn(I_DEC, size);
                backend.emit_insn(I_DEC, size);
                return;
            } else if ((int)src == -1) {
                smode = 0;
                op = I_INC;
            }
        }
        break;
    case 0x53:
        op = I_ADD;
        break;
    case 0x54:
        op = I_SUB;
    }
    insn_operand_effects(&insn_dst, dmode, dst);
    insn_operand_effects(&insn_source, smode, src);
    backend.emit_insn(op, size);
}

/* A store of size bytes from regtrack_lookup on: forgets it word by word. */
static void near regtrack_forget_block(int size)
{
    do {
        regtrack_forget_location(5);
        size -= 2;
        regtrack_lookup.aux += 2;
    } while (size > 0);
}

/* Describes one operand for backend.emit_insn. */
static void near insn_operand_effects(InsnOperand near *d, int mode, Node *v)
{
    int seg;

    setmem(d, 10, 0);
    switch (mode) {
    case 5:
    case 0x20:
        d->kind = 1;
        d->reg = (int)v;
        break;
    case 4:
        d->kind = 4;
        d->value = (int)v;
        break;
    case 6:
        d->kind = 2;
        d->value = OPND_REG(v);
        d->sym = v->u.s.sym;
        break;
    case 7:
        d->kind = 3;
        d->sym = v->u.s.sym;
        break;
    case 3:
    case 0x18:
        d->value = 2;
    case 1:
    case 2:
    case 8:
    case 0x10:
        if ((seg = OPND_SEG(v)) != 0 && seg != R_DS)
            d->b1 = seg;
        switch (v->op) {
        case OP_ICONST:
            d->kind = 4;
            if (mode == 3 || mode == 0x18)
                d->value = HIWORD(v);
            else
                d->value = LOWORD(v);
            return;
        case OP_GLOBAL:
            d->sym = v->u.s.sym;
            d->value += v->u.s.val;
            break;
        case OP_AUTO:
        case OP_08:
            d->value += v->u.s.val;
            d->reg = R_BP;
            d->b1 = 0;
            break;
        case OP_ADDR:
            d->kind = 2;
            v = v->u.b.left;
            d->value += v->u.s.val;
            d->sym = v->u.s.sym;
            return;
        case OP_DEREF:
            operand_collect_regs(d, v->u.b.left);
        }
        d->kind = 5;
    }
}

/* Adds the registers and displacement of an address expression to the operand. */
static void near operand_collect_regs(InsnOperand near *d, Node *n)
{
    switch (n->op) {
    case OP_ICONST:
        d->value += LOWORD(n);
        break;
    case OP_REGVAR:
    case OP_LABEL:
        switch (OPND_REG(n)) {
        case R_BX:
        case R_ESBX:
            d->reg = R_BX;
            break;
        case R_SI:
        case R_ESSI:
            d->b2 = R_SI;
            break;
        case R_DI:
        case R_ESDI:
            d->b2 = R_DI;
            break;
        }
        break;
    case OP_ADDR:
        n = n->u.b.left;
        d->value += n->u.s.val;
        if (n->op == OP_GLOBAL)
            d->sym = n->u.s.sym;
        else
            d->reg = R_BP;
        break;
    case OP_ADD:
        operand_collect_regs(d, n->u.b.left);
        operand_collect_regs(d, n->u.b.right);
        break;
    }
}

/* Sets regtrack_lookup to the location an operand names; 0 if it names none. */
static int near regtrack_set_location(int mode, Node *v)
{
    regtrack_lookup.kind = 0;
    switch (mode) {
    case 0:
    case 5:
    case 6:
    case 7:
    case 0x20:
        return 0;
    case 4:
        regtrack_lookup.aux = (int)v;
        regtrack_lookup.sym = 0;
        regtrack_lookup.kind = 2;
        return 1;
    default:
        if (OPND_FLAGS(v) & 0x80)
            return 0;
        switch (regtrack_lookup.kind = v->op) {
        case OP_GLOBAL:
        case OP_AUTO:
        case OP_08:
            regtrack_lookup.aux = v->u.s.val;
            regtrack_lookup.sym = v->u.s.sym;
            if (mode == 3 || mode == 0x18)
                regtrack_lookup.aux += 2;
            return 1;
        }
    }
    regtrack_lookup.kind = 0;
    return 0;
}

void gen_op(int insn)
{
    gen_insn(0xc0, (Node *)insn, 0, 0);
}

void gen_op_r(int insn, int reg)
{
    gen_insn(0xe0, (Node *)insn, (Node *)reg, 0);
}

void gen_op_n(int insn, Node *dst)
{
    gen_insn(0xc8, (Node *)insn, dst, 0);
}

void gen_op_r_r(int insn, int dst, int src)
{
    gen_insn(0xe5, (Node *)insn, (Node *)dst, (Node *)src);
}

void gen_op_r_n(int insn, int dst, Node *src)
{
    gen_insn(0xe1, (Node *)insn, (Node *)dst, src);
}

void gen_op_r_nhi(int insn, int dst, Node *src)
{
    gen_insn(0xe3, (Node *)insn, (Node *)dst, src);
}

void gen_op_nlo_nlo(int insn, Node *dst, Node *src)
{
    gen_insn(0xd2, (Node *)insn, dst, src);
}

void gen_op_nlo(int insn, Node *dst)
{
    gen_insn(0xd0, (Node *)insn, dst, 0);
}

void gen_op_nhi(int insn, Node *dst)
{
    gen_insn(0xd8, (Node *)insn, dst, 0);
}

void gen_op_nhi_nhi(int insn, Node *dst, Node *src)
{
    gen_insn(0xdb, (Node *)insn, dst, src);
}

void gen_arith(Node *opnode, Node *dst, Node *src)
{
    gen_insn(0x49, opnode, dst, src);
}

void gen_op_r_nlo(int insn, int dst, Node *src)
{
    gen_insn(0xe2, (Node *)insn, (Node *)dst, src);
}

void gen_op_r_i(int insn, int dst, int imm)
{
    gen_insn(0xe4, (Node *)insn, (Node *)dst, (Node *)imm);
}

void gen_op_n_r(int insn, Node *dst, int src)
{
    gen_insn(0xcd, (Node *)insn, dst, (Node *)src);
}

void gen_op_n_n(int insn, Node *dst, Node *src)
{
    gen_insn(0xc9, (Node *)insn, dst, src);
}

void gen_op_n_i(int insn, Node *dst, int imm)
{
    gen_insn(0xcc, (Node *)insn, dst, (Node *)imm);
}
