/* intrin.c - in-line intrinsics __int__, __abs__, __cli__, __sti__, __outportb__, __inportb__, __emit__
 * (TCC.EXE code segment 171d). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

int cdecl __abs__(int x);               /* stdlib.h: abs is the in-line function */
#define abs(x) __abs__(x)

/* Operand nodes reuse the bytes of the type pointer (offsets 2..4). */
#define NODE_BYTE(n, i) (((char *)(n))[i])

static void near intrin_emit_args(Node *n);
static void near gen_emit_intrinsic(Node *n);

Intrinsic intrinsics[8] = {
    { "__int__",      3, 1,  { 3 } },
    { "__abs__",      3, 1,  { 3 } },
    { "__cli__",      3, 0 },
    { "__sti__",      3, 0 },
    { "__outportb__", 3, 2,  { 3, 2 } },
    { "__inportb__",  2, 1,  { 3 } },
    { "__emit__",     3, -1 },
};

/* Generates the code of a call n whose function is an intrinsic. Returns the node holding the result. */
Node *gen_inline_function(Node *n)
{
    Label *lab;
    Node *f;
    Node *args;
    Node *argv[4];
    Symbol *s;
    Intrinsic *p;
    int i;
    int j;

    if (n->u.b.left->op == OP_GLOBAL) {
        f = n->u.b.left;
        s = f->u.s.sym;
        if (s->sclass == 13) {
            p = &intrinsics[s->offset];
            args = n->u.b.right;
            i = p->nparams;
            if (n->kind != p->ret_kind)
                goto bad;
            if (args != 0 && i >= 0) {
                for (j = i; args->op == OP_ARGLIST; args = args->u.b.left) {
                    if (j <= 0)
                        goto bad;
                    if (args->u.b.right->kind != p->param_kinds[j - 1])
                        goto bad;
                    argv[j - 1] = args->u.b.right;
                    j--;
                }
                if (j <= 0)
                    goto bad;
                if (args->kind != p->param_kinds[0])
                    goto bad;
                argv[0] = args;
            } else if (i > 0)
                goto bad;
            switch (s->offset) {
            case 1:                                 /* __abs__ */
                args = gen_value(argv[0], 0x8013);
                if (args->u.s.val == 1 && reg_is_free(2)) {
                    gen_op(I_CWD);
                    gen_op_r_r(I_XOR, 1, 2);
                    gen_op_r_r(I_SUB, 1, 2);
                } else {
                    lab = new_label_with_buf();
                    gen_op_n_n(I_OR, args, args);
                    (*backend.emit_cond_jump)(0x26, 5, lab);
                    gen_op_n(I_NEG, args);
                    code_label(lab);
                }
                return args;
            case 2:                                 /* __cli__ */
                gen_op(I_CLI);
                return f;
            case 3:                                 /* __sti__ */
                gen_op(I_STI);
                return f;
            case 4:                                 /* __outportb__ */
                if (abs(NODE_BYTE(argv[0], 2)) > abs(NODE_BYTE(argv[1], 2))) {
                    if (argv[0]->op != OP_ICONST || (unsigned)argv[0]->u.ival > 0xff)
                        argv[0] = gen_value(argv[0], 2);
                    release_operand(gen_value(argv[1], 1));
                    if (argv[0]->op == 0x3c)
                        gen_op_r(I_POP, 2);
                } else {
                    argv[1] = gen_value(argv[1], 1);
                    if (argv[0]->op != OP_ICONST || (unsigned)argv[0]->u.ival > 0xff) {
                        argv[0] = gen_value(argv[0], 2);
                        if (argv[1]->op == 0x3c)
                            gen_op_r(I_POP, 1);
                    }
                }
                release_operand(argv[0]);
                release_operand(argv[1]);
                gen_op_n_r(I_OUT, argv[0], 14);
                return f;
            case 5:                                 /* __inportb__ */
                if (argv[0]->op != OP_ICONST || (unsigned long)argv[0]->u.ival > 0xff) {
                    argv[0] = gen_value(argv[0], 2);
                    release_operand(argv[0]);
                }
                n = get_reg(1, 1, 1);
                gen_insn(0xd1, (Node *)0x1f, (Node *)n, (Node *)argv[0]);
                return n;
            case 0:                                 /* __int__ */
                spill_all_registers();
                if (argv[0]->op == OP_ICONST) {
                    if ((unsigned)argv[0]->u.ival > 0xff)
                        goto bad;
                    gen_op_n(I_INT, argv[0]);
                } else {
                    release_operand(gen_value(argv[0], 3));
                    release_operand(get_reg(4, 4, 5));
                    args = get_reg(7, 7, 11);
                    NODE_BYTE(args, 3) = 5;
                    gen_op_r_i(I_SHL, 3, 1);
                    gen_op_r_i(I_SHL, 3, 1);
                    gen_op_r_r(I_XOR, 4, 4);
                    gen_op_r_r(I_MOV, 10, 4);
                    gen_op(I_PUSHF);
                    args = make_node(OP_DEREF, type_int, args, 0);
                    args->kind = TK_PTR_FAR_B;
                    NODE_BYTE(args, 3) = 5;
                    NODE_BYTE(args, 4) = 10;
                    gen_op_n(I_CALL_44, args);
                }
                regtrack_reset();
                return f;
            case 6:                                 /* __emit__ */
                intrin_emit_args(args);
                return f;
            }
        bad:
            fatal(2);
        }
    }
    return n;
}

/* __emit__: emits each argument as bytes in the code. */
static void near intrin_emit_args(Node *n)
{
    Node *a;

    if (n->op == OP_ARGLIST) {
        intrin_emit_args(n->u.b.left);
        n = n->u.b.right;
    }
    if (n->kind == TK_SHORT && n->op == OP_ICONST && n->u.ival >= 0 && n->u.ival <= 255)
        n->kind = TK_CHAR;
    if (n->op == OP_ADDR) {
        a = n->u.b.left;
        if (a->op == OP_AUTO || a->op == OP_08) {
            if (a->u.s.val < -128 || a->u.s.val > 127)
                (*backend.emit_word)(a->u.s.val);
            else
                (*backend.emit_byte)(a->u.s.val);
            return;
        }
    }
    emit_static_initializer(n);
}

/* Checks the arguments of a call to the intrinsic with the given index. */
void expand_intrinsic_call(int index, Node *n)
{
    if (index == 6) {
        if (n == 0)
            error(0x51, "__emit__");                /* E81 Too few parameters in call to '%s' */
        gen_emit_intrinsic(n);
    }
}

/* E141 Illegal parameter to '__emit__' unless every argument is a constant or an address. */
static void near gen_emit_intrinsic(Node *n)
{
    if (n->op == OP_ARGLIST) {
        gen_emit_intrinsic(n->u.b.left);
        n = n->u.b.right;
    }
    for (;;) {
        switch (n->op) {
        case OP_ICONST:
        case OP_FCONST:
        case OP_ADDR:
            return;
        case OP_35:
            n = n->u.b.left;
            break;
        default:
            error(0x8d);
        }
    }
}
