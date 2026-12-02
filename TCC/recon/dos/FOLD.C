/* fold.c - constant folding of expression trees: hoisting side effects out of compound and
 * post-increment assignments, reassociating chains of one operator, long arithmetic and long double
 * arithmetic on constants (TCC.EXE code segment 2d9f). Reconstructed from the binary; compiles with
 * TCC 2.0 to the same code bytes. */

#include "tcc.h"


static void near reassociate_tree(Node **top, Node **link, Node *n, int mode);
static Node *near fold_rebalance_binary(Node *n, Node *inner, Node *other);

char postop_asg_op[] = { OP_ADD_ASG, OP_SUB_ASG };   /* OP_POSTINC, OP_POSTDEC */

Node *fold_expression(Node *n)
{
    if (n->op == OP_NULL)
        return n;
    reassociate_tree(&n, &n, n, 3);
    return fold_tree(n);
}

/* Moves the side effect of an `x op= y` or `x++` on a simple operand out to the top of the tree:
 * the node becomes a copy of x, and *top becomes (side effect, *top) or (*top, side effect). */
static void near reassociate_tree(Node **top, Node **link, Node *n, int mode)
{
    Node *l;
    Node *t;

    for (;;) {
        l = n->u.b.left;
        switch (n->op) {
        case OP_GLOBAL:
        case OP_ICONST:
        case OP_FCONST:
        case OP_REGVAR:
        case OP_LABEL:
        case OP_AUTO:
        case OP_VARARGS:
        case OP_COND:
        case OP_ANDAND:
        case OP_OROR:
        case OP_CALL:
            return;
        case OP_ADD_ASG:
        case OP_SUB_ASG:
            if (*top != n && (mode & 1) && l->op >= OP_GLOBAL && l->op <= OP_VARARGS) {
                t = make_node(n->op, n->type, l, n->u.b.right);
                *link = arena_alloc(16);
                **link = *l;
                *top = make_node(OP_COMMA, (*top)->type, t, *top);
                return;
            }
            break;
        case OP_POSTINC:
        case OP_POSTDEC:
            if (*top != n && (mode & 2) && l->op >= OP_GLOBAL && l->op <= OP_VARARGS) {
                t = make_node(postop_asg_op[n->op - OP_POSTINC], n->type, l, n->u.b.right);
                *link = arena_alloc(16);
                **link = *l;
                *top = make_node(OP_37, (*top)->type, *top, t);
                return;
            }
            break;
        case OP_BITFIELD:
            reassociate_tree(top, &n->u.b.left, n->u.b.left, mode);
            return;
        case OP_COMMA:
            if (mode & 2)
                reassociate_tree(top, &n->u.b.right, n->u.b.right, 2);
            link = top = &n->u.b.left;
            n = n->u.b.left;
            mode = 3;
            continue;
        }
        if (n->u.b.right != 0)
            reassociate_tree(top, &n->u.b.right, n->u.b.right, mode);
        if (n->u.b.left == 0)
            return;
        link = &n->u.b.left;
        n = n->u.b.left;
    }
}

Node *fold_tree(Node *n)
{
    Type *t;
    Node *l;
    Node *r;
    Node *p;
    Type *type;
    int i;

    if ((char near *)_SP < (char *)stack_limit)
        fatal(6);
    if (n == 0 || n->op == OP_NULL || n->op == OP_35)
        return n;
    if (line_mode_on && n->op == OP_GLOBAL)
        return make_int_const(type_int, 0L);
    if (n->op >= OP_GLOBAL && n->op <= OP_VARARGS)
        return n;
    l = n->u.b.left = fold_tree(n->u.b.left);
    if (n->op == OP_BITFIELD)
        return n;
    r = n->u.b.right = fold_tree(n->u.b.right);
    switch (n->op) {
    case OP_MUL:
        if (l->op == n->op)
            n = fold_rebalance_binary(n, l, r);
        else if (r->op == n->op)
            n = fold_rebalance_binary(n, r, l);
        else if (l->op == OP_ICONST) {
            n->u.b.left = r;
            n->u.b.right = l;
        }
        r = n->u.b.right;
        l = n->u.b.left;
        if (r->op != OP_ICONST)
            break;
        if (r->u.ival > 0) {
            i = log2_exact(r->u.ival);
            if (i == 0)
                return l;
            if (i > 0) {
                r->u.ival = i;
                r->kind = TK_UCHAR;
                n->op = OP_SHL;
            }
        } else if (r->u.ival == 0 && l->op != OP_ICONST) {
            n->op = OP_COMMA;
            return n;
        }
        break;
    case OP_DIV:
        if (r->op == OP_ICONST && r->u.ival > 0) {
            i = log2_exact(r->u.ival);
            if (i == 0)
                return l;
            if (i > 0 && (type_kind_flags[n->kind - 1] & 0x20)) {
                r->u.ival = i;
                r->kind = TK_UCHAR;
                n->op = OP_SHR;
            }
        }
        break;
    case OP_MOD:
        if (r->op == OP_ICONST && r->u.ival > 0) {
            i = log2_exact(r->u.ival);
            if (i == 0) {
                r->u.ival = 0;
                return r;
            }
            if (i > 0 && (type_kind_flags[n->kind - 1] & 0x20)) {
                r->u.ival -= 1;
                n->op = OP_AND;
            }
        }
        break;
    case OP_DEREF:
        optimize_far_pointers(l);
        if (l->op != OP_ADDR)
            return n;
        if (!is_simple_operand(l->u.b.left))
            return n;
        l = l->u.b.left;
        l->type = n->type;
        l->kind = n->kind;
        return l;
    case OP_ADDR:
        if (l->op != OP_DEREF)
            return n;
        return convert_expr(l->u.b.left, n->type, 1, 0, 0);
    case OP_ADD:
        type = n->type;
        if (r->op == OP_ICONST && r->u.ival == 0)
            return convert_expr(l, type, 1, 0, 0);
        if (l->op == OP_ADDR && r->op == OP_ICONST) {
            if (l->u.b.left->op == OP_GLOBAL || l->u.b.left->op == OP_AUTO) {
                p = l->u.b.left;
                p->u.s.val += (int)r->u.ival;
                return l;
            }
            break;
        }
        if (l->op == OP_ICONST || l->op == OP_ADDR) {
            p = r;
            r = l;
            l = p;
        }
        n->u.b.right = r;
        n->u.b.left = l;
    case OP_AND:
    case OP_OR:
        if (l->op == n->op)
            return fold_rebalance_binary(n, l, r);
        if (r->op == n->op)
            return fold_rebalance_binary(n, r, l);
        break;
    case OP_PTRDIFF:
        if (r->op == OP_ICONST && r->u.ival == 0) {
            l->kind = n->kind;
            l->type = n->type;
            return l;
        }
        break;
    case OP_SUB:
        if (r->op != OP_ICONST)
            break;
        if (r->u.ival == 0)
            return l;
        if (l->op == OP_ADDR && (l->u.b.left->op == OP_GLOBAL || l->u.b.left->op == OP_AUTO)) {
            n = l->u.b.left;
            n->u.s.val -= (int)r->u.ival;
            return l;
        }
        r->u.ival = -r->u.ival;
        n->op = OP_ADD;
        if (l->op == OP_ADD)
            return fold_rebalance_binary(n, l, r);
        break;
    case OP_COND:
        if (l->op == OP_ICONST) {
            if (l->u.ival != 0)
                return r->u.b.left;
            return r->u.b.right;
        }
        return n;
    case OP_GT:
    case OP_LT:
    case OP_GE:
    case OP_LE:
        if (l->kind == TK_PTR_FAR_B && (l->type->flags & 0xf) == 5) {
            t = basic_type(TK_UINT, 0);
            n->u.b.left = convert_expr(l, t, 1, 0, 0);
            n->u.b.right = convert_expr(r, t, 1, 0, 0);
            n->type = t;
            n->kind = TK_UINT;
        }
        break;
    case OP_EQ:
    case OP_NE:
        if (r->op == OP_ICONST && r->u.ival == 0) {
            n->u.b.left = l = narrow_expression(l);
            r->kind = l->kind;
        } else if (l->op == OP_ICONST && l->u.ival == 0) {
            n->u.b.right = r = narrow_expression(r);
            l->kind = r->kind;
        }
    }
    return fold_float_binary(n);
}

Node *fold_float_binary(Node *n)
{
    Node *l;
    Node *r;
    long a;
    long b;
    int c;

    l = n->u.b.left;
    r = n->u.b.right;
    if (l->op == OP_FCONST && (r == 0 || r->op == OP_FCONST)) {
        switch (n->op) {
        case OP_EQ:
        case OP_NE:
        case OP_GT:
        case OP_LT:
        case OP_GE:
        case OP_LE:
            c = __ld_cmp(l->u.fval, r->u.fval);
            switch (n->op) {
            case OP_EQ:
                c = c == 0;
                break;
            case OP_NE:
                c = c != 0;
                break;
            case OP_GT:
                c = c > 0;
                break;
            case OP_LT:
                c = c < 0;
                break;
            case OP_GE:
                c = c >= 0;
                break;
            case OP_LE:
                c = c <= 0;
                break;
            }
            l = make_int_const(type_int, c);
            return l;
        case OP_ADD:
            __ld_add(l->u.fval, r->u.fval);
            return l;
        case OP_SUB:
            __ld_sub(l->u.fval, r->u.fval);
            return l;
        case OP_MUL:
            __ld_mul(l->u.fval, r->u.fval);
            return l;
        case OP_DIV:
            __ld_div(l->u.fval, r->u.fval);
            return l;
        case OP_NEG:
            *(int *)(l->u.fval + 8) ^= 0x8000;
            return l;
        default:
            return n;
        }
    }
    if (l->op != OP_ICONST)
        return n;
    if (r != 0 && r->op != OP_ICONST)
        return n;
    a = l->u.ival;
    if (r != 0)
        b = r->u.ival;
    switch (n->op) {
    case OP_ADD:
        a += b;
        break;
    case OP_MUL:
        a *= b;
        break;
    case OP_DIV:
        if (b == 0)
            error(0x3e);
        else if (type_kind_flags[n->kind - 1] & 0x20)
            a = (unsigned long)a / b;
        else
            a /= b;
        break;
    case OP_MOD:
        if (b == 0)
            error(0x3e);
        else if (type_kind_flags[n->kind - 1] & 0x20)
            a = (unsigned long)a % b;
        else
            a %= b;
        break;
    case OP_SHL:
        a <<= b;
        break;
    case OP_SHR:
        if (type_kind_flags[n->kind - 1] & 0x20)
            a = (unsigned long)a >> b;
        else
            a >>= b;
        break;
    case OP_AND:
        a = a & b;
        break;
    case OP_OR:
        a = a | b;
        break;
    case OP_XOR:
        a = a ^ b;
        break;
    case OP_NOT:
        a = !(int)a;
        break;
    case OP_NEG:
        a = -a;
        break;
    case OP_COMPL:
        a = ~a;
        break;
    case OP_EQ:
        a = a == b;
        break;
    case OP_NE:
        a = a != b;
        break;
    case OP_LT:
        if (type_kind_flags[l->kind - 1] & 0x20)
            a = (unsigned long)a < b;
        else
            a = a < b;
        break;
    case OP_GT:
        if (type_kind_flags[l->kind - 1] & 0x20)
            a = (unsigned long)a > b;
        else
            a = a > b;
        break;
    case OP_LE:
        if (type_kind_flags[l->kind - 1] & 0x20)
            a = (unsigned long)a <= b;
        else
            a = a <= b;
        break;
    case OP_GE:
        if (type_kind_flags[l->kind - 1] & 0x20)
            a = (unsigned long)a >= b;
        else
            a = a >= b;
        break;
    case OP_ANDAND:
        a = (int)a && (int)b;
        break;
    case OP_OROR:
        a = (int)a || (int)b;
        break;
    case OP_PTRDIFF:
        if (n->kind == TK_KIND7_SIZE2) {
            a = (int)a - (int)b;
            break;
        }
        if (n->type->flags & 6) {
            a = ((unsigned)(a >> 16) << 12) + (unsigned)a;
            b = ((unsigned)(b >> 16) << 12) + (unsigned)b;
    case OP_SUB:
            a -= b;
        } else
            a = (a & 0xffff) - (b & 0xffff);
        break;
    default:
        return n;
    }
    l->kind = n->kind;
    l->type = n->type;
    l->u.ival = truncate_to_kind(a, l->kind);
    return l;
}

/* n, whose operator is also inner's, has the operands inner and other: moves constants together so
 * that they fold, e.g. (x + 1) + 2 -> x + (1 + 2). */
static Node *near fold_rebalance_binary(Node *n, Node *inner, Node *other)
{
    Node *x;
    Node *ol;
    Node *or;
    int op;

    op = n->op;
    n->u.b.left = inner;
    n->u.b.right = other;
    x = inner->u.b.right;
    if (x->op != OP_ICONST && x->op != OP_ADDR) {
        if (other->op == op && (type_kind_flags[n->kind - 1] & 0x15)) {
            ol = other->u.b.left;
            or = other->u.b.right;
            if ((type_kind_flags[inner->kind - 1] & 0x14) || (type_kind_flags[or->kind - 1] & 0x14)) {
                other->kind = inner->kind;
                other->type = inner->type;
            }
            n->u.b.right = or;
            n->u.b.left = other;
            other->u.b.right = ol;
            other->u.b.left = inner;
        }
    } else if (other->op == OP_ICONST) {
        inner->kind = n->kind;
        inner->type = n->type;
        if (!(type_kind_flags[other->kind - 1] & 0x14)) {
            n->kind = x->kind;
            n->type = x->type;
        }
        n->u.b.left = x;
        inner->u.b.right = n = fold_tree(n);
        return inner;
    } else if (other->op == OP_ADDR) {
        if (x->op != OP_ICONST)
            return n;
        n->u.b.right = x;
        n->u.b.left = other;
        inner->u.b.right = fold_tree(n);
        inner->kind = n->kind;
        inner->type = n->type;
        return inner;
    } else if (other->op != op) {
        if ((type_kind_flags[x->kind - 1] & 0x14) || (type_kind_flags[other->kind - 1] & 0x14)) {
            inner->kind = other->kind;
            inner->type = other->type;
        }
        inner->u.b.right = other;
        n->u.b.right = x;
    } else {
        ol = other->u.b.left;
        or = other->u.b.right;
        if (or->op != OP_ICONST && or->op != OP_ADDR) {
            if (type_kind_flags[x->kind - 1] & 0x14) {
                inner->kind = ol->kind;
                inner->type = ol->type;
            } else if (type_kind_flags[inner->kind - 1] & 0x14) {
                other->kind = inner->kind;
                other->type = inner->type;
            }
            other->u.b.left = inner;
            inner->u.b.right = ol;
            other->u.b.right = or;
            n->u.b.left = other;
            n->u.b.right = x;
        } else {
            if (or->op == OP_ICONST) {
                if (!(type_kind_flags[inner->kind - 1] & 0x14) || (type_kind_flags[x->kind - 1] & 0x14)) {
                    inner->kind = ol->kind;
                    inner->type = ol->type;
                }
                other->u.b.left = x;
            } else {
                if (x->op != OP_ICONST)
                    return n;
                other->u.b.left = or;
                other->u.b.right = x;
            }
            n->u.b.right = fold_tree(other);
            inner->u.b.right = ol;
        }
    }
    return n;
}

/* The shift count if value is a power of two, else -1. */
int log2_exact(unsigned long value)
{
    int i;

    if (value == 0)
        return -1;
    for (i = 0; (value & 1) == 0; i++)
        value >>= 1;
    value >>= 1;
    if (value != 0)
        return -1;
    return i;
}
