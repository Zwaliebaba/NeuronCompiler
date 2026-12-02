/* structgn.c - code generation for struct values: pushing, copying and retyping small structs
 * (TCC.EXE code segment 26f0). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

static void near retype_struct_tree(Node *n, int kind);

int small_struct_kind[4] = { TK_UCHAR, TK_USHORT, 0, TK_ULONG };

/* Pushes a struct argument: structs of 1, 2 or 4 bytes become scalars, others are copied with scopy@. */
Node *gen_push_struct(Node *n, int reg)
{
    int seg;
    Node *left;
    Node *right;
    int size;

    left = n->u.b.left;
    right = n->u.b.right;
    size = ((Tag *)left->type->tag)->size;
    switch (size) {
    case 1:
    case 2:
    case 4:
        retype_struct_tree(n, small_struct_kind[size - 1]);
        return n;
    }
    spill_all_registers();
    left = gen_value(left, 0x801b);
    if (reg != -1) {
        seg = OPND_SEG(left);
        if (seg == R_ES)
            gen_op_r(I_PUSH, R_ES);
        OPND_SEG(left) = 0;
        gen_op_n(I_PUSH, left);
        OPND_SEG(left) = seg;
    }
    if (OPND_SEG(left))
        gen_op_r(I_PUSH, OPND_SEG(left));
    else
        gen_op_r(I_PUSH, R_DS);
    OPND_SEG(left) = 0;
    gen_op_n(I_PUSH, left);
    release_operand(left);
    right = gen_value(right, 0x801b);
    if (OPND_REG(right) == R_AXDX) {
        gen_op_r(I_PUSH, R_DX);
        gen_op_r(I_PUSH, R_AX);
    } else {
        if (OPND_SEG(right))
            gen_op_r(I_PUSH, OPND_SEG(right));
        else
            gen_op_r(I_PUSH, R_DS);
        OPND_SEG(right) = 0;
        gen_op_n(I_PUSH, right);
    }
    gen_op_r_i(I_MOV, R_CX, size);
    release_operand(right);
    (*backend.emit_call)("scopy@");
    sp_offset += 8;
    if (reg != -1) {
        n = get_reg(reg, 0x8011, R_DS);
        gen_op_n(I_POP, n);
        if (seg == R_ES)
            gen_op_r(I_POP, R_ES);
        OPND_SEG(n) = seg;
        return n;
    }
    return 0;
}

/* Gives the struct-typed nodes of a tree the scalar kind of a 1, 2 or 4 byte struct. */
static void near retype_struct_tree(Node *n, int kind)
{
    if (n != 0 && n->kind == TK_STRUCT) {
        n->kind = kind;
        OPND_MODE(n) = 0;
        OPND_SEG(n) = 0;
        OPND_FLAGS(n) = 0;
        if (!is_simple_operand(n) && n->op != OP_CALL) {
            if (n->op != OP_COMMA)
                retype_struct_tree(n->u.b.left, kind);
            if (n->op != OP_37)
                retype_struct_tree(n->u.b.right, kind);
        }
    }
}

/* Struct assignment: a block copy, or a register load for a struct of 1, 2 or 4 bytes. */
Node *gen_struct_copy(Node *dst, Node *src, int how)
{
    Node *v;
    unsigned size;

    v = gen_call(src);
    size = type_sizeof(src->type);
    if (size == 3 || size > 4) {
        release_operand(v);
        gen_op_r_r(I_MOV, R_BX, R_AX);
        if (OPND_FLAGS(src->u.b.left) & 8) {
            v = get_reg(R_ESBX, R_ESBX, TK_PTR_FAR_B);
            gen_op_r_r(I_MOV, R_ES, R_DX);
            OPND_SEG(dst) = R_ES;
        } else {
            v = get_reg(R_BX, R_BX, TK_KIND7_SIZE2);
            OPND_SEG(dst) = 0;
        }
        if (how == 0)
            dst->u.b.left = v;
        else
            dst->u.b.left->u.b.left = v;
        return dst;
    }
    switch (dst->kind) {
    case TK_PTR_FAR_B:
        OPND_FLAGS(v) = OPND_FLAGS(dst);
    case TK_INT:
    case TK_UINT:
    case TK_LONG:
    case TK_ULONG:
    case TK_PTR_NEAR_A:
    default:
        v->kind = dst->kind;
        return v;
    case TK_SHORT:
    case TK_USHORT:
    case TK_KIND7_SIZE2:
        release_operand(v);
        switch (how) {
        case 1:
            gen_op_r_r(I_MOV, R_AL, R_AH);
            gen_op_r_r(I_MOV, R_AH, R_DL);
        default:
            return get_reg(R_AX, R_AX, dst->kind);
        case 2:
            return get_reg(R_DX, R_DX, dst->kind);
        }
    case TK_CHAR:
    case TK_UCHAR:
        release_operand(v);
        switch (how) {
        default:
            return get_reg(R_AL, R_AL, dst->kind);
        case 1:
            return get_reg(R_AH, R_AH, dst->kind);
        case 2:
            return get_reg(R_DL, R_DL, dst->kind);
        case 3:
            return get_reg(R_DH, R_DH, dst->kind);
        }
    }
}

/* Pushes a struct call argument with spush@; returns 1 when a 1, 2 or 4 byte struct was retyped instead. */
int gen_struct_arg_copy(Node *n)
{
    unsigned size;

    size = ((Tag *)n->type->tag)->size;
    switch (size) {
    case 1:
    case 2:
    case 4:
        retype_struct_tree(n, small_struct_kind[size - 1]);
        return 1;
    }
    n = gen_value(n, 0x801b);
    release_operand(n);
    if (OPND_REG(n) != R_AXDX) {
        if (OPND_SEG(n))
            gen_op_r_r(I_MOV, R_DX, OPND_SEG(n));
        else
            gen_op_r_r(I_MOV, R_DX, R_DS);
        OPND_SEG(n) = 0;
        gen_op_r_n(I_MOV, R_AX, n);
    }
    if (size & 1)
        size++;
    gen_op_r_i(I_MOV, R_CX, size);
    (*backend.emit_call)("spush@");
    sp_offset -= size;
    return 0;
}

void retype_small_struct(Node *n, int size)
{
    retype_struct_tree(n, small_struct_kind[size - 1]);
}
