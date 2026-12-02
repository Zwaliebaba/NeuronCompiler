/* staticinit.c - static initializer values (TCC.EXE code segment 102e).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* Emits the value of one static initializer: an integer, floating or address constant. */
void emit_static_initializer(Node *n)
{
    float f;
    double d;
    Node *p;
    int i;

    if (n->op == OP_ICONST) {
        switch (n->kind) {
        case TK_CHAR:
        case TK_UCHAR:
            data_emit_byte((int)n->u.ival & 0xff);
            break;
        case TK_SHORT:
        case TK_USHORT:
        case TK_INT:
        case TK_UINT:
        case TK_KIND7_SIZE2:
        case TK_ENUM:
            (*backend.emit_word)((int)n->u.ival);
            break;
        case TK_LONG:
        case TK_ULONG:
        case TK_PTR_FAR_B:
            (*backend.emit_word)((int)n->u.ival);
            (*backend.emit_word)((int)(n->u.ival >> 16));
            break;
        }
    } else if (n->op == OP_FCONST) {
        switch (n->kind) {
        case TK_FLOAT:
            __ld_to_float(n->u.fval, &f);
            for (i = 0; i < 4; i++)
                (*backend.emit_byte)(((char *)&f)[i]);
            break;
        case TK_DOUBLE:
            __ld_to_double(n->u.fval, &d);
            for (i = 0; i < 8; i++)
                (*backend.emit_byte)(((char *)&d)[i]);
            break;
        case TK_LDOUBLE:
            for (i = 0; i < 10; i++)
                (*backend.emit_byte)(n->u.fval[i]);
            break;
        }
    } else {
        for (p = n; p->op == OP_35; p = p->u.b.left)
            ;
        if (p->op == OP_ADDR && (p->op != OP_ADDR || p->u.b.left->op == OP_GLOBAL)) {
            if (p->op == OP_ADDR) {
                mark_expr_uses(p);
                lower_tree(&p);
                ((char *)p->u.b.left)[4] = 0;
                switch (n->kind) {
                case TK_SHORT:
                case TK_USHORT:
                case TK_INT:
                case TK_UINT:
                case TK_KIND7_SIZE2:
                case TK_ENUM:
                    gen_op_n(I_DW, p->u.b.left);
                    break;
                case TK_LONG:
                case TK_ULONG:
                case TK_PTR_FAR_B:
                    gen_op_n(I_DD, p->u.b.left);
                    break;
                default:
                    error(0x95);            /* Illegal initialization */
                }
            }
        } else
            error(0x95);
    }
}
