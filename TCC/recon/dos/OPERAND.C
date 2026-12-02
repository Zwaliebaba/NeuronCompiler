/* operand.c - code-generator operand handling: spilling, addressing modes, loading values into registers
 * (TCC.EXE code segment 14f5). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:4F0A-4F0B, laid out by TCC in identifier-hash order */
unsigned sp_offset;                      /* 4F0A */

int cdecl __abs__(int x);               /* stdlib.h: abs is the in-line function */
#define abs(x) __abs__(x)

IntRange int_kind_limits[8] = {     /* by TypeKind - 1 */
    { -128, 127 },
    { 0, 255 },
    { -32768, 32767 },
    { 0, 65535 },
    { -32768, 32767 },
    { 0, 65535 },
    { 0, 0 },
    { -2147483647, 2147483647 }
};
RegDesc reg_desc[36] = {
    { 0 },
    { "ax", 0x8602, &reg_desc[14], &reg_desc[18], 1 },
    { "dx", 0x8222, &reg_desc[17], &reg_desc[21], 1 },
    { "bx", 0x8663, &reg_desc[15], &reg_desc[19], 1 },
    { "cx", 0x8262, &reg_desc[16], &reg_desc[20], 1 },
    { "si", 0x8270 },
    { "di", 0x8270 },
    { "bx", 0x8100, &reg_desc[3], &reg_desc[10] },
    { "di", 0x8100, &reg_desc[6], &reg_desc[10] },
    { "si", 0x8100, &reg_desc[5], &reg_desc[10] },
    { "es", 0x8800 },
    { "ds", 0x8800 },
    { "cs", 0x8800 },
    { "ss", 0x8800 },
    { "al", 0x8004 },
    { "bl", 0x8004 },
    { "cl", 0x8004 },
    { "dl", 0x8004 },
    { "ah", 0x8004 },
    { "bh", 0x8004 },
    { "ch", 0x8004 },
    { "dh", 0x8004 },
    { "axdx", 0x8008, &reg_desc[1], &reg_desc[2] },
    { "bxcx", 0x8008, &reg_desc[3], &reg_desc[4] },
    { "bp", 0x8200 },
    { "sp", 0x8200 },
    { "_flags", 0 },
    { "f0", 0x8080 },
    { "f1", 0x8080 },
    { "f2", 0x8080 },
    { "f3", 0x8080 },
    { "f4", 0x8080 },
    { "f5", 0x8080 },
    { "f6", 0x8080 },
    { "f7", 0x8080 }
};
char arith_insn_table[47][4] = {      /* by op - OP_ADD: instruction for the word, byte and high-word forms */
    { 0x2f, 0x53, 0x38, 0x00 }, { 0x30, 0x54, 0x3a, 0x00 }, { 0x35, 0x35, 0x00, 0x00 }, { 0x36, 0x37, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x26, 0x26, 0x26, 0x00 }, { 0x28, 0x27, 0x27, 0x00 }, { 0x31, 0x31, 0x31, 0x00 },
    { 0x32, 0x32, 0x32, 0x00 }, { 0x34, 0x34, 0x34, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x2f, 0x53, 0x38, 0x00 },
    { 0x30, 0x54, 0x3a, 0x00 }, { 0x35, 0x35, 0x00, 0x00 }, { 0x36, 0x37, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x26, 0x26, 0x26, 0x00 }, { 0x28, 0x27, 0x27, 0x00 }, { 0x31, 0x31, 0x31, 0x00 }, { 0x32, 0x32, 0x32, 0x00 },
    { 0x34, 0x34, 0x34, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x3b, 0x3b, 0x3b, 0x00 },
    { 0x39, 0x39, 0x39, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x2f, 0x53, 0x38, 0x00 }, { 0x30, 0x54, 0x3a, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x30, 0x2d, 0x3a, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }
};

char reg_need_table[63][14] = {     /* registers needed, by NodeOp and TypeKind - 1 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1 },
    { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

char *long_helpers[5][2] = {
    { "lxmul@", "lxmul@" },
    { "ldiv@", "ludiv@" },
    { "lmod@", "lumod@" },
    { "lxlsh@", "lxlsh@" },
    { "lxrsh@", "lxursh@" }
};
FloatOp float_ops[4] = {
    { I_FADD, I_FADD, "dadd@", "dadd@" },
    { I_FSUB, I_FSUBR, "dsub@", "dsubr@" },
    { I_FMUL, I_FMUL, "dmul@", "dmul@" },
    { I_FDIV, I_FDIVR, "ddiv@", "ddivr@" }
};

/* Saves a register value before reuse: push for integer registers, fstp for 8087 slots. */
void spill_value(Node *n, int class_mask)
{
    register RegDesc near *r;
    int count;

    if (n == 0)
        return;
    if (class_mask & 0x80) {
        count = 0;
        for (r = &reg_desc[9]; r->name != 0; r++)
            if ((r->class_mask & 0x80) && !reg_is_free_tree(r))
                count++;
        fpu_discard(count - 1);
    } else if (class_mask & 0x108) {
        gen_op_r(I_PUSH, reg_hi_half(n));
        gen_op_r(I_PUSH, reg_lo_half(n));
    } else
        gen_op_n(I_PUSH, n);
    n->op = 0x3c;
}

/* Drops an 8087 stack slot (fld/ffree, or a helper call for slot 7). */
void fpu_discard(int slot)
{
    if (slot == 7)
        gen_insn(0xc0, (Node *)I_FDECSP, 0, 0);
    else if (slot != 0) {
        gen_op_r(I_FLD_0A, slot);
        gen_op_r(I_FFREE, slot + 1);
    }
    gen_fpu_stack_transfer(0x1a, 0xe, -10);
}

/* FPU store of a double onto the stack (8 bytes). */
void gen_fpu_push_double(void)
{
    gen_fpu_stack_transfer(8, 0xd, -8);
}

/* FPU long-double transfer through a 10-byte stack slot. */
void gen_fpu_load_ldouble(void)
{
    gen_fpu_stack_transfer(0x19, 0xe, 10);
}

/* Register-to-register move; push/pop when mov cannot be used (segment registers). */
void gen_move_reg(int src, int dst, int tmp)
{
    if (opt_speed && tmp) {
        gen_op_r_r(I_MOV, tmp, src);
        gen_op_r_r(I_MOV, dst, tmp);
    } else {
        gen_op_r(I_PUSH, src);
        gen_op_r(I_POP, dst);
    }
}

/* 1 if the operand's segment register is none or DS. */
int operand_uses_ds(Node *n)
{
    return OPND_SEG(n) == 0 || OPND_SEG(n) == R_DS;
}

static void near gen_switch_table_scan(StmtSwitch *sw, SwitchCase *cases);
static void near gen_switch_binary_search(StmtSwitch *sw, int n, SwitchCase *cases);
static void near gen_switch_jump_table(StmtSwitch *sw, int n, SwitchCase *first, SwitchCase *last);

/* Switch codegen: evaluates the selector, then a search, or a scanned value table when the range is sparse. */
void gen_switch_code(StmtSwitch *sw)
{
    SwitchCase *first;
    SwitchCase *last;

    first = sw->cases;
    last = (SwitchCase *)sw->prev;
    regalloc_free_values();
    gen_value(sw->expr, 1);
    if ((unsigned)(last->value - first->value) <= (unsigned)sw->ncases * 3 || opt_speed || sw->ncases < 4)
        gen_switch_binary_search(sw, sw->ncases, first);
    else
        gen_switch_table_scan(sw, first);
}

/* Switch via a value table scanned with a loop. */
static void near gen_switch_table_scan(StmtSwitch *sw, SwitchCase *cases)
{
    SwitchCase *c;
    Label *table;
    Label *found;
    Label *top;
    int i;

    table = new_label_with_buf();
    found = new_label_with_buf();
    top = new_label_with_buf();
    gen_op_r_i(I_MOV, R_CX, sw->ncases);
    (*backend.emit_switch_lookup)(table);
    code_label(top);
    (*backend.emit_nop_seq)();
    (*backend.emit_cond_jump)(OP_EQ, 3, found);
    gen_op_r(I_INC, R_BX);
    gen_op_r(I_INC, R_BX);
    (*backend.loop)(top);
    code_jump(sw->default_label);
    code_label(found);
    (*backend.emit_switch_indexed)(sw->ncases * 2);
    code_label(table);
    c = cases;
    for (i = 0; i < sw->ncases; i++, cases = cases->next)
        (*backend.emit_word)(cases->value);
    for (i = 0; i < sw->ncases; i++, c = c->next)
        (*backend.emit_code)(c->label);
}

/* Binary search over the sorted case values; up to 3 cases become a compare chain. */
static void near gen_switch_binary_search(StmtSwitch *sw, int n, SwitchCase *cases)
{
    SwitchCase *c;
    SwitchCase *mid;
    Label *l;
    int i;
    int j;

    for (;;) {
        if (n <= 3) {
            for (i = 0; i < n; i++, cases = cases->next) {
                gen_op_r_i(I_CMP, R_AX, cases->value);
                (*backend.emit_cond_jump)(OP_EQ, 3, cases->label);
            }
            code_jump(sw->default_label);
            return;
        }
        i = (unsigned)n >> 1;
        c = cases;
        for (j = 1; j < n; j++, c = c->next)
            if (j - 1 == i)
                mid = c;
        j = c->value - cases->value;
        if ((unsigned)n * 3 >= (unsigned)j) {
            gen_switch_jump_table(sw, n, cases, c);
            return;
        }
        gen_op_r_i(I_CMP, R_AX, mid->value);
        (*backend.emit_cond_jump)(OP_EQ, 3, mid->label);
        l = new_label_with_buf();
        (*backend.emit_cond_jump)(OP_GT, 3, l);
        gen_switch_binary_search(sw, i, cases);
        code_label(l);
        n -= i + 1;
        cases = mid->next;
    }
}

/* Dense switch: sub/cmp/shl, then an indirect jump through a table of labels. */
static void near gen_switch_jump_table(StmtSwitch *sw, int n, SwitchCase *first, SwitchCase *last)
{
    Label *l;
    int v;
    int i;

    if (first->value != 0)
        gen_op_r_i(I_SUB, R_AX, first->value);
    gen_op_r_i(I_CMP, R_AX, last->value - first->value);
    (*backend.emit_cond_jump)(OP_GT, 4, sw->default_label);
    gen_op_r_r(I_MOV, R_BX, R_AX);
    gen_op_r_i(I_SHL, R_BX, 1);
    l = new_label_with_buf();
    (*backend.emit_switch_jump)(l);
    for (i = 0, v = first->value; i < n; i++, first = first->next) {
        while (v < first->value) {
            v++;
            (*backend.emit_code)(sw->default_label);
        }
        (*backend.emit_code)(first->label);
        v++;
    }
}

/* 1 for assignment operators, &&, ||, ?:, calls and OP_34. */
static int near op_has_side_effect(int op)
{
    return op >= OP_ASSIGN && op <= OP_XOR_ASG || op == OP_OROR || op == OP_ANDAND || op == OP_COND
        || op == OP_CALL || op == OP_34;
}

static void near gen_deref_operand(Node *n);

/* Makes a tree addressable as an instruction operand (register, memory or constant), generating code as needed. */
Node *gen_operand(Node *n)
{
    Node *addr;
    Node *add;
    Node *right;
    int mods;

    if (n->kind == TK_STRUCT)
        OPND_SEG(n) = 0;
    if (n->op == OP_LABEL) {
        if (n->kind > TK_UCHAR)
            return n;
    } else if (n->op == OP_08)
        return n;
    else if (n->op == OP_AUTO)
        return n;
    else if (n->op == OP_REGVAR)
        return n;
    else if (n->op == OP_FCONST) {
        gen_expr_node(&n, 0x8080);
        return n;
    } else if (n->op == OP_GLOBAL) {
        if (symbol_is_near(n) && OPND_SEG(n) == 0) {
            addr = get_reg(0x8013, 0x8013, TK_SHORT);
            gen_insn(0xcf, (Node *)I_MOV, addr, n);
            reserve_reg(R_ES);
            gen_op_r_n(I_MOV, R_ES, addr);
            release_operand(addr);
            OPND_SEG(n) = R_ES;
        }
        return n;
    }
    if (n->op != OP_DEREF)
        fatal(0);
    addr = n->u.b.left;
    mods = OPND_FLAGS(addr);
    if (addr->op == OP_ADD) {
        if (addr->u.b.left->op == OP_ADDR && addr->u.b.right->op == OP_ICONST)
            return gen_struct_copy(n, addr->u.b.left->u.b.left, (int)addr->u.b.right->u.ival);
    } else if (addr->op == OP_ADDR)
        return gen_struct_copy(n, addr->u.b.left, 0);
    if (addr->kind == TK_PTR_FAR_B)
        gen_deref_operand(n);
    else {
        OPND_SEG(n) = segreg_for_modifier(mods);
        if (addr->op != OP_ADD) {
            if (addr->op == OP_ICONST)
                return n;
            n->u.b.left = gen_force_word_reg(addr, 0x8011);
        } else {
            add = addr;
            addr = add->u.b.left;
            right = add->u.b.right;
            if (addr->op == OP_LABEL) {
                if (const_operand_class(right))
                    return n;
                if (right->op == OP_ADDR)
                    return n;
                add->u.b.right = addr;
                add->u.b.left = gen_value(right, 0x8001);
            } else if (right->op == OP_LABEL || const_operand_class(right))
                add->u.b.left = gen_value(addr, 0x8001);
            else
                n->u.b.left = gen_value(add, 0x8011);
        }
    }
    OPND_FLAGS(n->u.b.left) = mods;
    return n;
}

/* Operand for an indirection through a far pointer: loads it into ES:reg and folds constant offsets. */
static void near gen_deref_operand(Node *n)
{
    Node *v;
    Node *left;
    Node *right;
    Node *addr;

    OPND_SEG(n) = R_ES;
    addr = n->u.b.left;
    if (addr->op != OP_ADD)
        goto generic;
    left = addr->u.b.left;
    right = addr->u.b.right;
    if (right->op == OP_ICONST) {
        if (type_kind_flags[right->kind - 1] & 0x14) {
            if (left->op != OP_LABEL)
                goto generic;
            addr->u.b.right = gen_value(right, 0x8100);
            return;
        }
        if ((unsigned long)right->u.ival > 0xfff0) {
            if (left->op == OP_LABEL)
                return;
            goto generic;
        }
        addr->u.b.left = gen_value(left, 0x8100);
        return;
    }
    if (right->op == OP_ADDR && symbol_is_near(right->u.b.left)) {
        OPND_SEG(n) = R_ES;
        addr->u.b.left = gen_force_word_reg(left, 0x8011);
        v = get_reg(0x8013, 0x8013, TK_SHORT);
        gen_insn(0xcf, (Node *)I_MOV, v, right->u.b.left);
        reserve_reg(R_ES);
        gen_op_r_n(I_MOV, R_ES, v);
        release_operand(v);
        return;
    }
    if (!const_operand_class(right)) {
        if (right->op == OP_ADDR) {
            if (left->op == OP_LABEL) {
                if (symbol_is_near(right->u.b.left)) {
                    left = get_reg(0x8013, 0x8013, TK_SHORT);
                    gen_insn(0xcf, (Node *)I_MOV, left, right->u.b.left);
                    reserve_reg(R_ES);
                    gen_op_r_n(I_MOV, R_ES, left);
                    release_operand(left);
                    return;
                }
                OPND_SEG(n) = 0;
                return;
            }
        generic:
            n->u.b.left = gen_value(addr, 0x8100);
            return;
        }
        if (left->op == OP_LABEL) {
            addr->u.b.right = left;
            addr->u.b.left = gen_value(right, 0x8100);
            return;
        }
        if (right->op != OP_LABEL)
            goto generic;
        addr->u.b.left = gen_value(left, 0x8100);
        return;
    }
    if (left->op != OP_LABEL) {
        if (left->op != OP_35)
            left = make_node(OP_35, 0, left, 0);
        left->kind = TK_USHORT;
        addr->u.b.left = gen_value(left, 0x8011);
    }
    OPND_SEG(n) = 0;
}

/* 1 if a global symbol is addressable through DS (near data). */
int symbol_is_near(Node *n)
{
    Symbol *sym;

    if (n->op == OP_GLOBAL) {
        sym = n->u.s.sym;
        if (sym != 0 && (sym->segkind == 5 || ds_not_dgroup && (sym->segkind == 4 || sym->sclass == 2)))
            return 1;
    }
    return 0;
}

static int near is_far_operand(Node *n);
static int near operand_classes_combine(int reg, int mask);

/* Puts two operands into compatible locations for a binary instruction. */
void gen_binary_operands(Node **pn1, int mask1, Node **pn2, int mask2)
{
    Node *a;
    Node *b;
    Node *r;

    a = *pn1;
    if (a->op != OP_DEREF) {
        if (a->op != 0x3c)
            return;
        b = *pn2;
        if (is_far_operand(b) && mask1 != -1) {
            if (mask1 & 1)
                mask1 = 0x8012;
            else if (mask1 & 0x100)
                mask1 = 0x8008;
        }
        if (b->op == OP_REGVAR && operand_classes_combine(OPND_REG(b), mask1)) {
            r = get_reg(mask2, mask1 == R_AXDX && OPND_REG(b) != R_AXDX ? R_BX : mask2, b->kind);
            switch (OPND_REG(b)) {
            case R_ESBX:
            case R_ESDI:
            case R_ESSI:
            case R_AXDX:
            case R_BXCX:
                gen_op_nlo_nlo(I_MOV, r, b);
                gen_op_nhi_nhi(I_MOV, r, b);
                break;
            default:
                gen_op_n_n(I_MOV, r, b);
            }
            *pn2 = r;
            release_operand(b);
        }
    }
    *pn1 = gen_value(a, mask1);
}

/* 1 for a dereference or a global already addressed through ES. */
static int near is_far_operand(Node *n)
{
    return n->op == OP_DEREF || n->op == OP_GLOBAL && OPND_SEG(n) == R_ES;
}

/* Whether a value in register reg can stay there for an operand wanted in mask. */
static int near operand_classes_combine(int reg, int mask)
{
    switch (mask) {
    case R_AXDX:
        return reg == R_AX || reg == R_DX || reg == R_AXDX;
    case R_ESBX:
        return reg == R_BX;
    default:
        return reg == mask;
    }
}

/* Operand as is when addressable, else evaluated to a register. */
Node *gen_simple_operand(Node *n, int mask)
{
    switch (n->op) {
    case OP_REGVAR:
        if (OPND_REG(n) == R_FLAGS)
            break;
        return n;
    case OP_LABEL:
        if (n->kind <= TK_UCHAR)
            break;
    case OP_GLOBAL:
    case OP_AUTO:
    case OP_08:
    case OP_DEREF:
        return gen_operand(n);
    }
    return gen_value(n, mask);
}

/* Evaluates to a register unless already a register, a constant or a global's address. */
Node *gen_word_operand(Node *n, int mask)
{
    Node *p;

    p = n;
    switch (p->op) {
    case OP_REGVAR:
        if (OPND_REG(p) == R_FLAGS)
            break;
        return p;
    case OP_LABEL:
        if (p->kind <= TK_UCHAR)
            break;
        return p;
    case OP_ADDR:
        if (p->u.b.left->op != OP_GLOBAL)
            break;
    case OP_ICONST:
        return p;
    }
    return gen_value(p, mask);
}

/* gen_value unless the node is already a word-or-larger register. */
Node *gen_force_word_reg(Node *n, int mask)
{
    Node *p;

    p = n;
    if (p->op == OP_LABEL && p->kind > TK_UCHAR)
        return p;
    return gen_value(p, mask);
}

/* Addressable operand, constant, or value in a register. */
Node *gen_operand_or_value(Node *n, int mask)
{
    switch (n->op) {
    case OP_REGVAR:
        if (OPND_REG(n) == R_FLAGS)
            break;
        return n;
    case OP_LABEL:
        if (n->kind <= TK_UCHAR)
            break;
    case OP_GLOBAL:
    case OP_AUTO:
    case OP_08:
    case OP_DEREF:
        return gen_operand(n);
    case OP_ADDR:
        if (n->u.b.left->op != OP_GLOBAL)
            break;
    case OP_ICONST:
        return n;
    }
    return gen_value(n, mask);
}

/* 1 for an integer constant, 3 for the address of a global, 0 otherwise. */
int const_operand_class(Node *n)
{
    if (n->op == OP_ICONST)
        return 1;
    if (n->op == OP_ADDR && n->u.b.left->op == OP_GLOBAL)
        return 3;
    return 0;
}

/* 1 for OP_REGVAR or OP_LABEL nodes. */
int is_reg_or_label(Node *n)
{
    return n->op == OP_REGVAR || n->op == OP_LABEL;
}

/* Bit-field store: mask, shift, AND/OR into the containing word. keep != -1: the value is the result. */
Node *gen_bitfield_assign(Node *bf, Node *val, int keep)
{
    Node *obj;
    Node *c;
    int m;
    int notmask;

    obj = bf->u.bf.obj;
    if (val->op != OP_ICONST)
        val = gen_value(val, 1);
    obj = gen_operand(obj);
    obj->kind = TK_SHORT;
    if (val->op != OP_ICONST)
        gen_binary_operands(&val, 1, &obj, 0);
    m = (1 << bf->u.bf.width) - 1;
    notmask = ~(m << bf->u.bf.pos);
    c = make_int_const(type_int, notmask);
    if (bf->u.bf.width == 1 && val->op == OP_ICONST) {
        val->u.ival &= 1;
        if (val->u.ival != 0) {
            c->u.ival = 1 << bf->u.bf.pos;
            gen_op_n_n(I_OR, obj, c);
        } else
            gen_op_n_n(I_AND, obj, c);
        release_operand(obj);
        return val;
    }
    gen_op_n_n(I_AND, obj, c);
    if (val->op != OP_ICONST) {
        c->u.ival = m;
        gen_op_r_n(I_AND, R_AX, c);
    } else
        val->u.ival &= m;
    m = bf->u.bf.pos;
    if (keep != -1 && val->op != OP_ICONST)
        gen_op_r(I_PUSH, R_AX);
    if (val->op == OP_ICONST)
        val->u.ival <<= m;
    else
        gen_shift_const(val, I_SHL, m);
    if (val->op != OP_ICONST || val->u.ival != 0)
        gen_op_n_n(I_OR, obj, val);
    release_operand(obj);
    if (keep != -1) {
        if (val->op != OP_ICONST)
            gen_op_r(I_POP, R_AX);
        else
            val->u.ival >>= bf->u.bf.pos;
    }
    return val;
}

/* Bit-field increment/decrement (++, --, +=, -= by one step): read-modify-write of the containing word. */
Node *gen_bitfield_op(Node *n, int keep)
{
    Node *bf;
    Node *obj;
    Node *r;
    int step;
    int mask;

    bf = n->u.b.left;
    obj = bf->u.bf.obj;
    step = 1 << bf->u.bf.pos;
    obj = gen_operand(obj);
    mask = ((1 << bf->u.bf.width) - 1) << bf->u.bf.pos;
    r = get_reg(keep, 0x8073, TK_SHORT);
    gen_op_n_n(I_MOV, r, obj);
    if (keep != -1 && n->op > OP_SUB_ASG)
        gen_op_n(I_PUSH, r);
    if (n->op == OP_POSTINC || n->op == OP_ADD_ASG)
        gen_op_n_i(I_ADD, r, step);
    else
        gen_op_n_i(I_SUB, r, step);
    gen_op_n_i(I_AND, r, mask);
    gen_op_n_i(I_AND, obj, ~mask & 0xffff);
    gen_op_n_n(I_OR, obj, r);
    if (keep == -1)
        return r;
    if (n->op > OP_SUB_ASG)
        gen_op_n(I_POP, r);
    if (bf->kind == TK_SHORT) {
        step = 16 - (bf->u.bf.pos + bf->u.bf.width);
        gen_shift_const(r, I_SHL, step);
        step = 16 - bf->u.bf.width;
        gen_shift_const(r, I_SAR, step);
    } else {
        step = (1 << bf->u.bf.width) - 1;
        gen_shift_const(r, I_SHR, bf->u.bf.pos);
        gen_op_n_i(I_AND, r, step);
    }
    return r;
}

/* Shift by a constant: shift by an immediate (186), repeated shift-by-1 for small counts, else through CL. */
void gen_shift_const(Node *n, int insn, int count)
{
    if (count == 0)
        return;
    if (opt_186)
        gen_op_n_i(insn, n, count);
    else if (count < 4) {
        for (; count > 0; count--)
            gen_op_n_i(insn, n, 1);
    } else {
        gen_op_r_i(I_MOV, R_CL, count);
        gen_op_n_r(insn, n, R_CL);
    }
}

/* Calls the run-time helper for a long multiply, divide, modulus or shift. */
void gen_runtime_helper_call(Node *n)
{
    (*backend.emit_call)(long_helpers[n->op - OP_MUL][n->kind - TK_LONG]);
}

/* Register for the n-th register variable: SI, then DI. */
int reg_var_register(int i)
{
    return i == 0 ? R_SI : R_DI;
}

/* Segment register for a _cs/_ds/_es/_ss pointer modifier. */
int segreg_for_modifier(int mods)
{
    switch (mods & 0xf) {
    case 4:
        return R_DS;
    case 1:
        return R_ES;
    case 3:
        return R_SS;
    case 2:
        return R_CS;
    }
    return 0;
}

/* Nonzero if the instruction that produced the value already set the flags (so no test is needed). */
int flags_set_by_value(Node *n)
{
    if (type_kind_flags[n->kind - 1] & 0x20)
        return 0;
    switch (n->op) {
    case OP_ADD:
    case OP_SUB:
        if (n->u.b.right->op == OP_ICONST && n->u.b.right->u.ival == 1)
            return 4;
    case OP_OR:
    case OP_XOR:
        return 2;
    case OP_ADD_ASG:
    case OP_SUB_ASG:
        if (n->u.b.right->op == OP_ICONST && n->u.b.right->u.ival == 1)
            return 3;
    case OP_AND_ASG:
    case OP_OR_ASG:
    case OP_XOR_ASG:
        return 1;
    }
    return 0;
}

/* Pushes the far address of a global or auto object. */
void gen_push_address(Node *n)
{
    switch (n->op) {
    case OP_AUTO:
    case OP_08:
        OPND_SEG(n) = 0;
        gen_op_r(I_PUSH, R_SS);
        gen_op_r_n(I_LEA, R_AX, n);
        gen_op_r(I_PUSH, R_AX);
        break;
    case OP_GLOBAL:
        if (!symbol_is_near(n)) {
            gen_op_r(I_PUSH, n->u.s.sym->segkind == 1 ? R_CS : R_DS);
            gen_insn(0xe6, (Node *)I_MOV, (Node *)R_AX, n);
            gen_op_r(I_PUSH, R_AX);
            break;
        }
    default:
        gen_insn(0xe7, (Node *)I_MOV, (Node *)R_AX, n);
        gen_op_r(I_PUSH, R_AX);
        gen_insn(0xe6, (Node *)I_MOV, (Node *)R_AX, n);
        gen_op_r(I_PUSH, R_AX);
    }
}

/* Moves a value between the 8087 and a temporary stack slot; size < 0 allocates the slot, size > 0 frees it. */
void gen_fpu_stack_transfer(int insn, int kind, int size)
{
    if (size < 0) {
        gen_op_r_i(I_SUB, R_SP, -size);
        sp_offset += size;
    }
    if (frame_size || param_bytes || opt_std_frame)
        gen_op_n(insn, make_int_leaf(OP_AUTO, basic_type(kind, 0), sp_offset));
    else {
        gen_op_r(I_PUSH, R_BP);
        gen_op_r_r(I_MOV, R_BP, R_SP);
        gen_op_n(insn, make_int_leaf(OP_AUTO, basic_type(kind, 0), 2));
        gen_op_r(I_POP, R_BP);
    }
    gen_op(I_FWAIT);
    if (size > 0) {
        gen_op_r_i(I_ADD, R_SP, size);
        sp_offset += size;
    }
}

/* 8087 arithmetic for + - * /: one operand on the 8087 stack, the other a memory operand if possible. */
Node *gen_float_binop(Node *op, Node *a, Node *b)
{
    Node *x;
    Node *y;
    register FloatOp near *f;
    int rev;

    if (OPND_MODE(op) < 0) {
        x = b;
        y = a;
        rev = 0;
    } else {
        rev = 1;
        x = a;
        y = b;
    }
    f = &float_ops[op->op] - OP_ADD;
    y = gen_value(y, 0x8080);
    if (op->kind != TK_LDOUBLE && (is_simple_operand(x) || x->op == OP_FCONST)) {
        x = gen_operand(x);
        release_operand(x);
        if (y->op != OP_REGVAR) {
            gen_fpu_load_ldouble();
            y = get_reg(0x8080, 0x8080, TK_DOUBLE);
        }
        gen_op_n(rev ? f->rinsn : f->insn, x);
    } else {
        release_operand(gen_value(x, 0x8080));
        if (y->op != OP_REGVAR) {
            gen_fpu_load_ldouble();
            y = get_reg(0x8080, 0x8080, TK_DOUBLE);
            gen_op(rev ? f->insn : f->rinsn);
        } else
            gen_op(rev ? f->rinsn : f->insn);
    }
    return y;
}

/* 8087 code for ++ and -- on floating operands (fld1, fadd or fsubr, fstp). */
Node *gen_float_incdec(Node *n, Node *lv)
{
    Node *r;

    lv = gen_operand(lv);
    r = get_reg(0x8080, 0x8080, n->kind);
    release_operand(get_reg(0x8080, 0x8080, TK_DOUBLE));
    if (n->op == OP_POSTINC || n->op == OP_POSTDEC) {
        release_operand(get_reg(0x8080, 0x8080, TK_DOUBLE));
        gen_op_n(n->kind == TK_FLOAT ? I_FLD_16 : I_FLD, lv);
        gen_op_r(I_FLD_0A, 0);
        gen_op(I_FLD1);
        gen_op(n->op == OP_POSTINC ? I_FADD : I_FSUBR);
        gen_op_n(n->kind == TK_FLOAT ? I_FSTP_17 : I_FSTP, lv);
    } else {
        gen_op_n(n->kind == TK_FLOAT ? I_FLD_16 : I_FLD, lv);
        gen_op(I_FLD1);
        gen_op(n->op == OP_POSTINC ? I_FADD : I_FSUBR);
        gen_op_n(n->kind == TK_FLOAT ? I_FST_18 : I_FST, lv);
    }
    release_operand(lv);
    return r;
}

/* 1 for (x << 16) on a long whose x is an unsigned short or a constant that fits one. */
int is_long_shl16(Node *n, Node *m)
{
    Node *c;

    if (n->op != OP_SHL)
        return 0;
    if (m->op != OP_ICONST && m->op != OP_35)
        return 0;
    c = n->u.b.right;
    if (c->op != OP_ICONST || c->u.ival != 16)
        return 0;
    if (m->op != OP_ICONST || (unsigned long)m->u.ival > 0xffff) {
        m = m->u.b.left;
        if (m->kind == TK_PTR_FAR_B || m->kind != TK_USHORT)
            return 0;
    }
    return 1;
}

/* 1 for (x >> 16) on a long. */
int is_long_shr16(Node *n)
{
    if (n->op != OP_SHR)
        return 0;
    n = n->u.b.right;
    if (n->op != OP_ICONST || n->u.ival != 16)
        return 0;
    return 1;
}

/* Evaluates an operand with gen_value mask 10 (R_ES), through BX first unless it is simple. */
static Node *near gen_into_es(Node *n)
{
    if (is_simple_operand(n))
        return gen_value(n, R_ES);
    return gen_value(gen_value(n, R_BX), R_ES);
}

/* Long multiply of two zero-extended words (x << 16 forms): one mul of the low halves. */
Node *gen_long_helper_op(Node *a, Node *b, int mask)
{
    int r;

    a = a->u.b.left;
    if (a->op != OP_35) {
        r = OPND_MODE(a);
        a = make_node(OP_35, basic_type(TK_USHORT, 0), a, 0);
        OPND_MODE(a) = r;
    } else
        a->kind = TK_USHORT;
    if (b->op == OP_ICONST) {
        b->kind = TK_USHORT;
        if (mask == (int)0x8100) {
            a = gen_into_es(a);
            b = gen_value(b, R_BX);
            gen_binary_operands(&a, R_ES, &b, R_BX);
            r = R_ESBX;
        } else {
            a = gen_value(a, R_DX);
            b = gen_value(b, R_AX);
            gen_binary_operands(&a, R_DX, &b, R_AX);
            r = R_AXDX;
        }
    } else {
        b = b->u.b.left;
        if (abs(OPND_MODE(a)) > abs(OPND_MODE(b))) {
            if (mask == (int)0x8100) {
                a = gen_into_es(a);
                b = gen_value(b, R_BX);
                gen_binary_operands(&a, R_ES, &b, R_BX);
                r = R_ESBX;
            } else {
                a = gen_value(a, R_DX);
                b = gen_value(b, R_AX);
                gen_binary_operands(&a, R_DX, &b, R_AX);
                r = R_AXDX;
            }
        } else if (mask == (int)0x8100) {
            b = gen_value(b, R_BX);
            a = gen_into_es(a);
            gen_binary_operands(&b, R_BX, &a, R_ES);
            r = R_ESBX;
        } else {
            b = gen_value(b, R_AX);
            a = gen_value(a, R_DX);
            gen_binary_operands(&b, R_AX, &a, R_DX);
            r = R_AXDX;
        }
    }
    release_operand(a);
    release_operand(b);
    return get_reg(r, r, TK_ULONG);
}

/* Long to short: the high word of a long operand (x >> 16), as a register half or a word load. */
Node *gen_long_to_int(Node *n, int mask)
{
    Node *v;
    Node *r;

    v = n->u.b.left->u.b.left;
    if (v->op == OP_35) {
        r = v->u.b.left;
        if (r->kind == TK_PTR_FAR_B)
            v = r;
    }
    v = gen_simple_operand(v, 0x8008);
    if (v->op == OP_REGVAR) {
        v = take_hi_half(v);
        v->kind = TK_USHORT;
        return v;
    }
    release_operand(v);
    r = get_reg(mask, 0x8013, TK_USHORT);
    gen_insn(0xcb, (Node *)I_MOV, r, v);
    return r;
}

/* ?: on far pointers: both arms end with their segment in ES, joined by a jump and a label. */
Node *gen_cond_expr(Node *a, Node *b, Label *end, Label *other, int mask)
{
    int seg;

    a = gen_value(a, mask);
    if (OPND_SEG(a) != R_ES) {
        seg = OPND_SEG(a);
        if (seg == 0)
            seg = R_DS;
        gen_move_reg(seg, R_ES, 0);
    }
    code_jump(end);
    code_label(other);
    release_operand(a);
    b = gen_value(b, OPND_REG(a));
    if (OPND_SEG(b) != R_ES) {
        seg = OPND_SEG(b);
        if (seg == 0)
            seg = R_DS;
        reserve_reg(R_ES);
        gen_move_reg(seg, R_ES, 0);
        OPND_SEG(b) = R_ES;
    }
    return b;
}

/* Pushes a double constant, or the 8 bytes of a double in memory, word by word from the top. */
void gen_push_float_const(Node *n)
{
    int *p;
    int w[4];
    int i;

    declare_runtime_helper("FIDRQQ");
    switch (n->op) {
    case OP_FCONST:
        __ld_to_double(n->u.fval, w);
        for (p = &w[3]; p >= w; p--) {
            gen_op_r_i(I_MOV, R_AX, *p);
            gen_op_r(I_PUSH, R_AX);
        }
        break;
    case OP_AUTO:
    case OP_08:
        n->u.s.val += 8;
        n->kind = TK_SHORT;
        for (i = 3; i >= 0; i--) {
            n->u.s.val -= 2;
            gen_op_n(I_PUSH, n);
        }
        break;
    case OP_GLOBAL:
        n->u.s.val += 8;
        n->kind = TK_SHORT;
        gen_operand(n);
        for (i = 3; i >= 0; i--) {
            n->u.s.val -= 2;
            gen_op_n(I_PUSH, n);
        }
        break;
    }
}

/* Stores a double constant, or copies a double in memory, word by word from the top. */
void gen_store_float_const(Node *dst, Node *src)
{
    Node *r;
    int *p;
    int w[4];
    int i;

    declare_runtime_helper("FIDRQQ");
    dst->u.s.val += 8;
    dst->kind = TK_SHORT;
    switch (src->op) {
    case OP_FCONST:
        __ld_to_double(src->u.fval, w);
        p = &w[3];
        gen_operand(dst);
        for (; p >= w; p--) {
            dst->u.s.val -= 2;
            gen_op_n_i(I_MOV, dst, *p);
        }
        break;
    case OP_AUTO:
    case OP_08:
        gen_operand(dst);
        r = get_reg(0x8012, 0x8012, TK_SHORT);
        release_operand(r);
        src->u.s.val += 8;
        src->kind = TK_SHORT;
        for (i = 3; i >= 0; i--) {
            src->u.s.val -= 2;
            gen_op_n_n(I_MOV, r, src);
            dst->u.s.val -= 2;
            gen_op_n_n(I_MOV, dst, r);
        }
        break;
    case OP_GLOBAL:
        r = get_reg(0x8012, 0x8012, TK_SHORT);
        src->u.s.val += 8;
        src->kind = TK_SHORT;
        if (symbol_is_near(src))
            gen_operand(src);
        else
            gen_operand(dst);
        for (i = 3; i >= 0; i--) {
            src->u.s.val -= 2;
            gen_op_n_n(I_MOV, r, src);
            dst->u.s.val -= 2;
            gen_op_n_n(I_MOV, dst, r);
        }
        release_operand(r);
        break;
    }
}

/* Fixes the op of a register operand after allocation: segment registers become op 6, SI and DI op 5. */
void fix_reg_operand_class(Node *n)
{
    Node *r;

    r = n->u.b.left;
    if ((unsigned)OPND_REG(r) >= R_ES && (unsigned)OPND_REG(r) <= R_SS)
        n->op = 6;
    if (OPND_REG(n) == R_DI || OPND_REG(n) == R_SI)
        n->op = OP_LABEL;
}

/* Generates an expression evaluated for its side effects only. */
void gen_expr_root(Node *n)
{
    int fpop;

    fpop = 0;
    if (n != 0) {
        if (n->op == OP_POSTINC)
            n->op = OP_ADD_ASG;
        else if (n->op == OP_POSTDEC)
            n->op = OP_SUB_ASG;
        else if (n->op == OP_CALL && (type_kind_flags[n->kind - 1] & 2))
            fpop = 1;
    }
    for (;;) {
        if (n == 0 || n->op >= OP_GLOBAL && n->op <= OP_VARARGS) {
            release_operand(n);
        done:
            if (fpop)
                gen_op(I_FSTP_13);
            return;
        }
        if (!op_has_side_effect(n->op)) {
            gen_expr_root(n->u.b.left);
            if (n->op != OP_BITFIELD)
                gen_expr_root(n->u.b.right);
            goto done;
        }
        if (!gen_expr_node(&n, -1))
            break;
    }
    fatal(0);
}

/* Type of a pointer difference: long for huge pointers, else int. */
Type *ptrdiff_type(Node *n)
{
    if ((n->type->flags & 0xf) == 6)
        return basic_type(TK_LONG, 0);
    return type_int;
}

/* Emits one initialized data byte: to the OMF data record for the string segment, else through the back end. */
void data_emit_byte(int b)
{
    if (cur_segment == SEG_STRING)
        omf_put_data_byte(b);
    else
        (*backend.emit_byte)(b);
}

/* Records that SI or DI is used, for the register-variable save in the prologue. */
void note_si_di_use(int reg)
{
    if (reg == R_SI && regvar_count < 1)
        regvar_count = 1;
    else if (reg == R_DI)
        regvar_count = 2;
}

/* Declares a run-time helper as an external function (far, or near with opt_near_helpers). */
Symbol *declare_runtime_helper(char *name)
{
    Symbol *sym;

    sym = check_redeclaration(&intern_name(name, 0)->name, 2,
                              make_function_type(type_int, 0, opt_near_helpers ? 0x11 : 9),
                              opt_near_helpers ? 0x80 : 0x180);
    sym->uses = 1;
    return sym;
}

/* Declares a run-time name as an external int. */
void declare_runtime_symbol(char *name)
{
    Symbol *sym;

    sym = check_redeclaration(&intern_name(name, 0)->name, 2, type_int, 0x80);
    sym->uses = 1;
}

/* Reference to the 8087 status word for float compares: flags8087@ in DGROUP, or a word in the data segment. */
Node *ref_flags8087(void)
{
    char *name;
    Symbol *sym;
    Node *ref;

    if (opt_model == 5 || data_grp == 0 || stricmp(data_grp, "dgroup") != 0) {
        if (!flags8087_defined) {
            cur_flags8087_offset = segment_lens[SEG_DATA];
            (*backend.begin_data_segment)();
            (*backend.define_symbol)(2);
            (*backend.begin_code_segment)();
        }
        ref = make_global_ref(type_int, &seg_symbol[SEG_DATA]);
        ref->u.s.val = cur_flags8087_offset;
        ref->type = 0;
    } else {
        name = &intern_name("flags8087@", 0)->name;
        sym = check_redeclaration(name, 2, type_int, 0x80);
        sym->segkind = 2;
        sym->uses = 1;
        ref = make_global_ref(type_int, sym);
        OPND_SEG(ref) = 0;
    }
    return ref;
}
