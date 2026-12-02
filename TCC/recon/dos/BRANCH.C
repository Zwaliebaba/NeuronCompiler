/* branch.c - code generation for conditions: compare-and-branch, tests against zero
 * (TCC.EXE code segment 2b7c). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

int cdecl __abs__(int x);               /* stdlib.h: abs is the in-line function */
#define abs(x) __abs__(x)

static void near gen_test_zero(Node *n);
static void near gen_long_compare_branch(int op, Node *a, Node *b, Label *target);
static int near gen_compare(int op, Node *a, Node *b);
static int near simplify_bit_test(int op, Node *n);

/* Branches to target when cond is true. */
void gen_branch_true(Node *cond, Label *target)
{
    Node *t;
    Node *a;
    Node *b;
    int op;
    int kind;

    op = cond->op;
    switch (op) {
    case OP_EQ:
    case OP_NE:
    case OP_GT:
    case OP_LT:
    case OP_GE:
    case OP_LE:
        a = cond->u.b.left;
        b = cond->u.b.right;
        if (a->op == OP_ICONST || (OPND_MODE(cond) > 0 && a->op != OP_REGVAR)) {
            t = a;
            a = b;
            b = t;
            op = swap_relop(op);
        }
        kind = a->kind;
        if (kind == 8 || kind == 9 || (kind == 11 && (OPND_FLAGS(a) & 0xf) != 6))
            gen_long_compare_branch(op, a, b, target);
        else {
            op = gen_compare(op, a, b);
            (*backend.emit_cond_jump)(op, kind, target);
        }
        break;
    default:
        gen_test_zero(cond);
        (*backend.emit_cond_jump)(OP_NE, cond->kind, target);
    }
}

/* Branches to target when cond is false. */
void gen_branch_false(Node *cond, Label *target)
{
    switch (cond->op) {
    case OP_EQ:
    case OP_NE:
    case OP_GT:
    case OP_LT:
    case OP_GE:
    case OP_LE:
        cond->op = invert_relop(cond->op);
        gen_branch_true(cond, target);
        break;
    default:
        gen_test_zero(cond);
        (*backend.emit_cond_jump)(OP_EQ, cond->kind, target);
    }
}

/* Sets the flags from a value: test/cmp/or for integers, ftst/fstsw/sahf for floating point. */
static void near gen_test_zero(Node *n)
{
    Node *v;
    Node *r;
    Node *left;
    Node *right;
    int op;

    switch (n->kind) {
    case 8:
    case 9:
    case 11:
        v = gen_simple_operand(n, 0x8008);
        if (v->op == OP_REGVAR)
            gen_insn(0xda, (Node *)I_OR, (Node *)v, (Node *)v);
        else {
            r = get_reg(0x8012, 0x8012, 3);
            release_operand(r);
            gen_insn(0xca, (Node *)I_MOV, (Node *)r, (Node *)v);
            gen_insn(0xcb, (Node *)I_OR, (Node *)r, (Node *)v);
        }
        release_operand(v);
        break;
    case 3:
    case 4:
    case 7:
        op = n->op;
        if (op == OP_AND) {
            right = n->u.b.right;
            left = n->u.b.left;
            if (OPND_MODE(n) < 0) {
                right = gen_word_operand(right, 0x8013);
                left = gen_simple_operand(left, 0x8013);
                gen_binary_operands(&right, 0x8013, &left, 0x8013);
            } else {
                left = gen_word_operand(left, 0x8013);
                right = gen_simple_operand(right, 0x8013);
                gen_binary_operands(&left, 0x8013, &right, 0x8013);
                n = left;
                left = right;
                right = n;
            }
            gen_op_n_n(I_TEST, left, right);
            release_operand(left);
            release_operand(right);
        } else {
            op = flags_set_by_value(n);
            if (op == 0) {
                n = gen_simple_operand(n, 0x8013);
                gen_op_n_i(I_CMP, n, 0);
                release_operand(n);
            } else if (op == 1 || op == 3)
                gen_expr_root(n);
            else
                gen_expr_discard(n);
        }
        break;
    case 1:
    case 2:
        op = n->op;
        if (op == OP_AND) {
            right = n->u.b.right;
            left = n->u.b.left;
            if (OPND_MODE(n) < 0) {
                right = gen_word_operand(right, 0x8002);
                left = gen_simple_operand(left, 0x8002);
                gen_binary_operands(&right, 0x8002, &left, 0x8002);
            } else {
                left = gen_word_operand(left, 0x8002);
                right = gen_simple_operand(right, 0x8002);
                gen_binary_operands(&left, 0x8002, &right, 0x8002);
                n = left;
                left = right;
                right = n;
            }
            gen_op_nlo_nlo(0x55, left, right);
            release_operand(left);
            release_operand(right);
        } else {
            op = flags_set_by_value(n);
            if (op == 0) {
                n = gen_simple_operand(n, 0x8002);
                gen_insn(0xd4, (Node *)0x50, (Node *)n, 0);
                release_operand(n);
            } else if (op == 1 || op == 3)
                gen_expr_root(n);
            else
                gen_expr_discard(n);
        }
        break;
    case 12:
    case 13:
    case 14:
        release_operand(gen_value(n, 0x8080));
        gen_op(I_FTST);
        v = ref_flags8087();
        gen_op_n(I_FSTSW, v);
        gen_op(I_FSTP_13);
        v->kind = 1;
        OPND_REG(v)++;
        gen_op_r_n(0x51, R_AH, v);
        gen_op(I_SAHF);
    }
}

/* 32-bit compare and branch: the high words decide unless they are equal, then the low words (unsigned). */
static void near gen_long_compare_branch(int op, Node *a, Node *b, Label *target)
{
    Label *skip;
    int kind;

    kind = a->kind;
    if (b->op == OP_ICONST) {
        if (b->u.ival == 0 && (op == OP_EQ || op == OP_NE)) {
            gen_test_zero(a);
            (*backend.emit_cond_jump)(op, 9, target);
            return;
        }
        a = gen_simple_operand(a, 0x8008);
    } else {
        a = gen_value(a, 0x8008);
        b = gen_simple_operand(b, 0x8008);
        gen_binary_operands(&a, 0x8008, &b, 0x8008);
    }
    skip = new_label_with_buf();
    release_operand(a);
    release_operand(b);
    gen_op_nhi_nhi(I_CMP, a, b);
    switch (op) {
    case OP_GT:
    case OP_LT:
        (*backend.emit_cond_jump)(op, kind, target);
    case OP_EQ:
        (*backend.emit_cond_jump)(OP_NE, kind, skip);
        break;
    case OP_NE:
        (*backend.emit_cond_jump)(op, kind, target);
        break;
    case OP_LE:
        (*backend.emit_cond_jump)(OP_LT, kind, target);
        (*backend.emit_cond_jump)(OP_GT, kind, skip);
        break;
    case OP_GE:
        (*backend.emit_cond_jump)(OP_GT, kind, target);
        (*backend.emit_cond_jump)(OP_LT, kind, skip);
    }
    gen_op_nlo_nlo(I_CMP, a, b);
    (*backend.emit_cond_jump)(op, 9, target);
    code_label(skip);
}

/* Emits the compare for a relational node; returns the condition to branch on. */
static int near gen_compare(int op, Node *a, Node *b)
{
    Node *f;

    switch (a->kind) {
    case 3:
    case 4:
    case 7:
        if (const_operand_class(b)) {
            if (b->op == OP_ICONST && b->u.ival == 0) {
                if (a->op == OP_AND && a->u.b.left->op == OP_REGVAR && OPND_REG(a->u.b.left) == R_FLAGS)
                    op = simplify_bit_test(op, a);
                else
                    gen_test_zero(a);
                break;
            }
            a = gen_simple_operand(a, 0x8013);
        } else {
            a = gen_force_word_reg(a, 0x8013);
            b = gen_simple_operand(b, 0x8013);
            gen_binary_operands(&a, 0x8013, &b, 0x8013);
        }
        gen_op_n_n(I_CMP, a, b);
        release_operand(a);
        release_operand(b);
        break;
    case 1:
    case 2:
        if (const_operand_class(b)) {
            if (b->op == OP_ICONST && b->u.ival == 0) {
                gen_test_zero(a);
                break;
            }
            a = gen_simple_operand(a, 0x8002);
        } else {
            a = gen_value(a, 0x8002);
            b = gen_simple_operand(b, 0x8002);
            gen_binary_operands(&a, 0x8002, &b, 0x8002);
        }
        gen_op_nlo_nlo(0x50, a, b);
        release_operand(b);
        release_operand(a);
        break;
    case 12:
    case 13:
        if (is_simple_operand(b)) {
            a = gen_value(a, 0x8080);
            b = gen_operand(b);
            release_operand(b);
            if (a->op != OP_REGVAR)
                gen_fpu_load_ldouble();
            else
                release_operand(a);
            gen_op_n(I_FCOMP, b);
            f = ref_flags8087();
            gen_op_n(I_FSTSW, f);
            gen_op(I_FWAIT);
            f->kind = 1;
            OPND_REG(f)++;
            gen_op_r_n(0x51, R_AH, f);
            gen_op(I_SAHF);
            break;
        }
    case 14:
        b = gen_value(b, 0x8080);
        release_operand(gen_value(a, 0x8080));
        if (b->op != OP_REGVAR) {
            gen_fpu_load_ldouble();
            op = swap_relop(op);
        } else
            release_operand(b);
        gen_op(I_FCOMPP);
        f = ref_flags8087();
        gen_op_n(I_FSTSW, f);
        gen_op(I_FWAIT);
        f->kind = 1;
        OPND_REG(f)++;
        gen_op_r_n(0x51, R_AH, f);
        gen_op(I_SAHF);
        break;
    case 11:
        if (abs(OPND_MODE(a)) > abs(OPND_MODE(b))) {
            a = gen_value(a, 0x16);
            b = gen_value(b, 0x17);
            gen_binary_operands(&a, 0x16, &b, 0x17);
        } else {
            b = gen_value(b, 0x17);
            a = gen_value(a, 0x16);
            gen_binary_operands(&b, 0x17, &a, 0x16);
        }
        release_operand(a);
        release_operand(b);
        (*backend.emit_call)("pcmp@");
    }
    return op;
}

/* (x & 2^k) ==/!= 0 on the flags register: a single flag test; returns the new condition. */
static int near simplify_bit_test(int op, Node *n)
{
    Node *r;
    int bit;

    if (op == OP_EQ || op == OP_NE) {
        r = n->u.b.right;
        if (r->op == OP_ICONST) {
            bit = log2_exact(r->u.ival);
            if (bit >= 0) {
                switch (bit) {
                case 0:
                    return op == OP_EQ ? 0x26 : 0x25;
                case 2:
                    return op == OP_EQ ? 0x2d : 0x2c;
                case 6:
                    return op == OP_EQ ? 0x23 : 0x22;
                case 7:
                    return op == OP_EQ ? 0x2b : 0x2a;
                case 11:
                    return op == OP_EQ ? 0x29 : 0x28;
                }
            }
        }
    }
    gen_test_zero(n);
    return op;
}
