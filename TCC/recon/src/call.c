/* call.c - code generation for function calls: pushing the arguments, the call instruction and the
 * stack cleanup (TCC.EXE code segment 2d2e). Reconstructed from the binary; compiles with TCC 2.0 to
 * the same code bytes. */

#include "tcc.h"

static int near gen_push_args(Node *n, int conv);
static void near gen_call_insn(Node *fn, int nbytes, int kind);
static int near arg_stack_size(Node *n);
static void near gen_push_arg(Node *n);

/* Function call: inline intrinsics first; otherwise push the arguments, call, and take the result
 * in the register its kind returns in. */
Node *gen_call(Node *n)
{
    int conv;
    int nbytes;
    Node *r;
    register int reg;
    register int flags;

    n = gen_inline_function(n);
    if (n->op != OP_CALL)
        return n;
    spill_all_registers();
    flags = OPND_FLAGS(n->u.b.left);
    conv = flags & 7;
    if (n->u.b.right != 0)
        nbytes = gen_push_args(n->u.b.right, conv);
    else
        nbytes = 0;
    gen_call_insn(n->u.b.left, nbytes, n->kind);
    switch (n->kind) {
    default:
        return get_reg(R_AX, R_AX, n->kind);
    case TK_FLOAT:
    case TK_DOUBLE:
    case TK_LDOUBLE:
        return get_reg(0x8080, 0x8080, TK_DOUBLE);
    case TK_STRUCT:
        if (flags & 8)
            reg = R_AXDX;
        else
            reg = R_AX;
        return get_reg(reg, reg, n->kind);
    case TK_LONG:
    case TK_ULONG:
        return get_reg(R_AXDX, R_AXDX, n->kind);
    case TK_PTR_FAR_B:
        r = get_reg(R_AXDX, R_AXDX, n->kind);
        break;
    case TK_KIND7_SIZE2:
    case TK_PTR_NEAR_A:
        r = get_reg(R_AX, R_AX, n->kind);
        break;
    }
    OPND_FLAGS(r) = OPND_FLAGS(n);
    return r;
}

/* Walks the OP_ARGLIST chain, pushing right to left, or left to right for conv 1; returns the bytes pushed. */
static int near gen_push_args(Node *n, int conv)
{
    int size;

    if (n->op == OP_ARGLIST) {
        size = arg_stack_size(n->u.b.right);
        if (conv != 1)
            gen_push_arg(n->u.b.right);
        size += gen_push_args(n->u.b.left, conv);
        if (conv == 1)
            gen_push_arg(n->u.b.right);
        n->u.b.right = 0;
        n->u.b.left = 0;
    } else {
        size = arg_stack_size(n);
        gen_push_arg(n);
    }
    if (size & 1)
        size++;
    return size;
}

/* Emits the call (direct, or through a pointer; interrupt functions push the flags first) and the
 * stack cleanup. */
static void near gen_call_insn(Node *fn, int nbytes, int kind)
{
    Label *label;
    int saved;
    int sp;
    int is_far;
    int flags;

    flags = OPND_FLAGS(fn);
    if (flags & 8)
        is_far = 1;
    else
        is_far = 0;
    if (fn->op == OP_DEREF) {
        if ((flags & 7) == 3)
            gen_op(I_PUSHF);
        fn = fn->u.b.left;
        fn = gen_simple_operand(fn, fn->kind == TK_PTR_FAR_B ? 0x8108 : 0x8013);
        release_operand(fn);
        if (is_far && fn->kind != TK_PTR_FAR_B)
            gen_op_r(I_PUSH, R_CS);
        if (fn->kind == TK_PTR_FAR_B && fn->op == OP_REGVAR) {
            sp = sp_offset;
            label = new_label_with_buf();
            gen_op_r(I_PUSH, R_CS);
            (*backend.emit_mov_reg_offset)(R_CX, label);
            gen_op_r(I_PUSH, R_CX);
            gen_op_nhi(I_PUSH, fn);
            gen_op_nlo(I_PUSH, fn);
            gen_op(I_RET_3D);
            code_label(label);
            sp_offset = sp;
        } else
            gen_op_n(I_CALL_44, fn);
    } else {
        if ((flags & 7) == 3)
            gen_op(I_PUSHF);
        gen_op_n(I_CALL, fn);
    }
    sp_offset += nbytes;
    if ((flags & 7) == 1)
        return;
    if ((saved = sp_offset) == 0 && (frame_size != 0 || param_bytes != 0)) {
        if (opt_speed || nbytes > 2 || kind == TK_DOUBLE)
            gen_op_r_r(I_MOV, R_SP, R_BP);
        else if (nbytes != 0)
            gen_op_r(I_POP, R_CX);
    } else if (opt_speed || kind == TK_DOUBLE) {
        if (nbytes > 2)
            gen_op_r_i(I_ADD, R_SP, nbytes);
        else if (nbytes > 0) {
            gen_op_r(I_INC, R_SP);
            gen_op_r(I_INC, R_SP);
        }
    } else {
        if (nbytes > 4)
            gen_op_r_i(I_ADD, R_SP, nbytes);
        else if (nbytes > 2) {
            gen_op_r(I_POP, R_CX);
            gen_op_r(I_POP, R_CX);
        } else if (nbytes > 0)
            gen_op_r(I_POP, R_CX);
    }
    sp_offset = saved;
}

/* Stack bytes for one argument: the struct size, or the type size rounded up to 2. */
static int near arg_stack_size(Node *n)
{
    int size;

    if (n->kind == TK_STRUCT)
        return ((Tag *)n->type->tag)->size;
    size = type_size[n->kind];
    if (size == 1)
        size = 2;
    return size;
}

/* Pushes an argument; constants become long. */
void gen_push_arg_int(Node *n)
{
    if (n->op == OP_ICONST)
        n->kind = TK_LONG;
    gen_push_arg(n);
}

/* Pushes one argument, dispatching on its kind. */
static void near gen_push_arg(Node *n)
{
    int reg;

again:
    switch (n->kind) {
    case TK_PTR_FAR_B:
        if (n->op == OP_ADDR) {
            gen_push_address(n->u.b.left);
            return;
        }
    case TK_LONG:
    case TK_ULONG:
        if (n->op == OP_ICONST && n->u.ival == 0) {
            reg = regtrack_forget_flags();
            if (reg != 0) {
                gen_op_r(I_PUSH, reg);
                gen_op_r(I_PUSH, reg);
                return;
            }
            if (!opt_186) {
                n = get_reg(0x8002, 0x8002, TK_SHORT);
                release_operand(n);
                reg = OPND_REG(n);
                gen_op_r_i(I_MOV, reg, 0);
                gen_op_r(I_PUSH, reg);
                gen_op_r(I_PUSH, reg);
                return;
            }
        } else if (n->op == OP_35 && n->u.b.left->kind == TK_KIND7_SIZE2) {
            n = n->u.b.left;
            reg = segreg_for_modifier(OPND_FLAGS(n));
            gen_op_r(I_PUSH, reg);
            goto push_word;
        }
        if (!opt_186 || n->op != OP_ICONST)
            n = gen_simple_operand(n, 0x8008);
    push_long:
        release_operand(n);
        gen_op_nhi(I_PUSH, n);
        gen_op_nlo(I_PUSH, n);
        return;
    case TK_SHORT:
    case TK_USHORT:
    case TK_KIND7_SIZE2:
    case TK_PTR_NEAR_A:
    push_word:
        if (!opt_186 || n->op != OP_ICONST)
            n = gen_simple_operand(n, 0x8013);
        release_operand(n);
        gen_op_n(I_PUSH, n);
        return;
    case TK_CHAR:
    case TK_UCHAR:
        if (n->op == OP_DEREF && n->u.b.left->kind == TK_PTR_FAR_B)
            n = gen_value(n, 0x8006);
        else if (!opt_186 || n->op != OP_ICONST)
            n = gen_simple_operand(n, 0x8006);
        release_operand(n);
        n->kind = TK_SHORT;
        gen_op_n(I_PUSH, n);
        return;
    case TK_FLOAT:
        n = gen_value(n, 0x8088);
        if (node_in_reg_class(n, 0x8080)) {
            release_operand(n);
            gen_fpu_stack_transfer(I_FSTP_17, TK_FLOAT, -4);
            return;
        }
        n->kind = TK_LONG;
        goto push_long;
    case TK_LDOUBLE:
        release_operand(gen_value(n, 0x8080));
        fpu_discard(0);
        return;
    case TK_DOUBLE:
        if (n->op >= 1 && n->op <= 9) {
            gen_push_float_const(n);
            return;
        }
        release_operand(gen_value(n, 0x8080));
        gen_fpu_push_double();
        return;
    case TK_STRUCT:
        if (gen_struct_arg_copy(n))
            goto again;
        return;
    }
}
