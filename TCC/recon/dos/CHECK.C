/* check.c - semantic checking of expressions: operand checks, type checking and conversions, the usual
 * arithmetic conversions, building operator, index, member and call nodes (TCC.EXE code segment 2fbe).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:752E-752F, laid out by TCC in identifier-hash order */
unsigned arg_number;                     /* 752E */

static Node *near make_array_address(Type *elem, Node *n);
static Node *near check_pointer_compare(Node *n, Type *t);
static Node *near pointer_scale(Node *n);
static Node *near scale_index(Node *n, Node *other);
static Node *near promote_argument(Node *n);
static Node *near promote_operand(Node *n);
static int near is_register_object(Node *n);
static void near check_constant_comparison(Node *n, short kind);
static Node *near make_add_node(Type *t, Node *a, Node *b);
static int near struct_has_const_member(Type *t, int mask);
static void near error_incompatible_conversion(void);
static int near pointer_kinds_compatible(Type *a, Type *b);
static int near pointer_targets_compatible(Type *a, Type *b, int strict);
static Node *near check_too_few_args(char ellipsis, Member *params, Node *args, char *name);
static void near retype_far_to_near(Node *n, Type *t);
static int near far_ptr_segment_known(Node *n);

/* Properties of the operators OP_ADD .. OP_OROR, indexed by op - OP_ADD: 0x8000 needs a modifiable lvalue,
 * 0x10 cleared when an operand is a pointer, the low byte is the mask tested against op_kind_mask. */
int op_flags[39] = {
    0x2190, 0x2090, 0x2010, 0x2010, 0x2000, 0x2006, 0x0006, 0x4000, 0x4000, 0x4000,
    0x81d1, 0x8091, 0x8091, 0x8011, 0x8011, 0x8001, 0x8003, 0x8003, 0x8001, 0x8001,
    0x8001, 0x0198, 0x0198, 0x0198, 0x0198, 0x0198, 0x0198, 0x4010, 0x4000, 0x0190,
    0x0180, 0x01d0, 0x0000, 0x8090, 0x8090, 0x01f0, 0x41f0, 0x0190, 0x0190
};

/* Indexed by TypeKind - 7: the op_flags bits an operand of that kind allows (0 = any), and the error
 * reported otherwise. */
unsigned char op_kind_mask[14] = { 0x80, 0, 0, 0, 0x80, 0x10, 0x10, 0x10, 0x20, 0x80, 0x80, 0x40, 0, 0 };
int op_kind_msg[12] = { 0x5b, 0, 0, 0x5b, 0x5b, 0x4b, 0x4b, 0x4b, 0x40, 0x5b, 0x5b, 0x4c };

unsigned char op_tbl_4ab0[66] = {
    0x00, 0x01, 0x03, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x30, 0x30, 0x00, 0x00, 0x00, 0x10, 0x00, 0x30, 0x30,
    0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x20, 0x30, 0x00, 0x00, 0x00, 0x02, 0x00,
    0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
char op_tbl_4af2[66] = {
    0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xc0, 0xc0,
    0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xc0, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x80, 0xc0, 0x00, 0x00, 0x00, 0x02, 0x00,
    0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* Reports an operand whose kind the operator does not accept; 1 if it did. */
static int near check_operand_allowed(Node *n, int mask)
{
    int k;

    k = n->kind;
    if (k >= 7 && op_kind_mask[k - 7] != 0 && (mask & op_kind_mask[k - 7]) == 0) {
        error(op_kind_msg[k - 7]);
        return 1;
    }
    return 0;
}

/* The expression for an identifier. */
Node *expr_identifier(char *name)
{
    Node *n;
    Type *type;
    Symbol *sym;

    sym = lookup_symbol(name);
    if (sym == 0) {
        if (line_mode_on)
            return make_int_const(type_int, 0L);
        error(0x48, name);
        if (cur_func_name == 0)
            return new_null_node();
        sym = new_symbol(name, 5, type_int, 0);
        sym->flags = 0x23;
    }
    type = sym->type;
    switch ((char)sym->sclass) {
    case 11:
        n = make_sym_leaf(OP_REGVAR, type, sym);
        n->u.s.val = sym->offset;
        note_si_di_use(n->u.s.val);
        break;
    case 13:
        if (sym->type == 0)
            fatal(2);
    case 1:
    case 2:
    case 3:
    case 4:
        n = make_global_ref(type, sym);
        break;
    case 5:
    case 6:
        n = make_sym_leaf(OP_AUTO, type, sym);
        break;
    case 9:
        n = make_int_const(type_int, (long)sym->offset);
        break;
    default:
        error(0x49);
        return new_null_node();
    }
    return decay_array(n);
}

/* An array or function designator becomes the address of its first element. */
Node *decay_array(Node *n)
{
    if (n->kind == TK_ARRAY) {
        n->u.s.sym->flags |= 8;
        n = make_array_address(n->type->base, n);
    }
    if (n->kind == TK_KIND_11)
        n = make_array_address(n->type, n);
    return n;
}

static Node *near make_array_address(Type *elem, Node *n)
{
    int flags;

    flags = 0;
    if (n->op == OP_GLOBAL && n->u.s.sym->segkind == 5)
        flags = 5;
    return make_node(OP_ADDR, make_pointer_type_temp(elem, flags), n, 0);
}

/* 1 if lhs op= rhs has to be rewritten as lhs = lhs op rhs. */
static int near compound_assign_needs_rewrite(int op, Node *n)
{
    if (op == OP_MUL_ASG || op == OP_MOD_ASG || op == OP_DIV_ASG)
        return 1;
    if (n->kind == TK_LONG || n->kind == TK_ULONG) {
        if (op != OP_ADD_ASG && op != OP_SUB_ASG)
            return 1;
    } else if (n->kind == TK_FLOAT || n->kind == TK_DOUBLE || n->kind == TK_LDOUBLE)
        return 1;
    if (n->op == OP_BITFIELD || n->op == OP_REGVAR)
        return 1;
    return 0;
}

#define IS_PTR(n) (type_kind_flags[(n)->kind - 1] & 0x14)

/* Checks the operands of a unary or binary operator and builds its node. */
Node *build_expr(int op, Node *left, Node *right)
{
    Node *n;
    Type *type;
    Type *t;
    int mode;
    int ctx2;
    int ctx1;
    int flags;

    if (left->kind == 0)
        return left;
    if (right != 0 && right->kind == 0)
        return right;
    if (right == 0)
        right = left;
    n = left;
    if (op < OP_ADD || op > OP_OROR)
        flags = 0;
    else
        flags = op_flags[op - OP_ADD];
    if (flags & 0x8000) {
        if (!is_lvalue(left)) {
            error(0x4a);
            return new_null_node();
        }
        if ((left->type->flags & 0x40) || (left->kind == TK_STRUCT && struct_has_const_member(left->type, 0x40))) {
            error(0x3f);
            return new_null_node();
        }
    }
    if (IS_PTR(left) || IS_PTR(right))
        flags &= ~0x10;
    if (check_operand_allowed(left, flags))
        return new_null_node();
    if (check_operand_allowed(right, flags))
        return new_null_node();
    if (op > OP_ASSIGN && op <= OP_XOR_ASG && compound_assign_needs_rewrite(op, left))
        return rewrite_compound_assign(op, left, right);
    ctx2 = 0x6b;
    ctx1 = 0xa4;
    switch (op) {
    case OP_DEREF:
        if (!(type_kind_flags[left->kind - 1] & 8)) {
            error(0x4e);
            return new_null_node();
        }
        t = left->type;
        type = t->base;
        if (type->kind == TK_KIND_F) {
            error(0x40);
            return new_null_node();
        }
        if (type->kind == TK_ARRAY) {
            left = make_node(OP_DEREF, type, left, 0);
            n = make_node(OP_ADDR, make_pointer_type_temp(type->base, t->flags), left, 0);
            return n;
        }
        if (type->kind == TK_KIND_11) {
            n = left;
            return n;
        }
        if (left->op == OP_ADDR && is_simple_operand(left->u.b.left)) {
            left = left->u.b.left;
            left->type = type;
            left->kind = type->kind;
            return left;
        }
        n = make_node(op, type, left, 0);
        return n;
    case OP_ADDR:
        if (left->op == OP_ADDR) {
            if (left->type->base != left->u.b.left->type)
                left->type = make_pointer_type_temp(left->u.b.left->type, left->type->flags);
            else
                warning(0xa3);
            return left;
        }
        if (is_register_object(left) || left->op == OP_BITFIELD || !is_lvalue(left)) {
            error(0x59);
            return new_null_node();
        }
        if (left->op == OP_DEREF) {
            n = left->u.b.left;
            n->type = type = make_pointer_type_temp(left->type, n->type->flags);
            n->kind = type->kind;
            return n;
        }
        if (left->op == OP_COND) {
            Node *p;
            Node *q;

            p = left->u.b.right;
            q = p->u.b.left = build_expr(OP_ADDR, p->u.b.left, 0);
            p->u.b.right = build_expr(OP_ADDR, p->u.b.right, 0);
            left->kind = p->kind = q->kind;
            left->type = p->type = q->type;
            return left;
        }
        if (left->op == OP_GLOBAL || left->op == OP_AUTO)
            left->u.s.sym->flags |= 8;
        return make_array_address(left->type, left);
    case OP_NOT:
        left = check_assignment_in_condition(left);
        return make_node(OP_NOT, type_int, left, 0);
    case OP_NEG:
        left = promote_argument(left);
        return make_node(op, left->type, left, 0);
    case OP_COMPL:
        left = promote_operand(left);
        return make_node(op, left->type, left, 0);
    case OP_POSTINC:
    case OP_POSTDEC:
        if (IS_PTR(left))
            n = pointer_scale(left);
        else if (type_kind_flags[left->kind - 1] & 2)
            return rewrite_float_postincdec(op, left);
        else
            n = make_int_const(type_int, 1L);
        return make_node(op, left->type, left, n);
    case OP_ADD:
        if (IS_PTR(left)) {
            type = left->type;
            if (IS_PTR(right)) {
                error(0x5a);
                return new_null_node();
            }
            right = scale_index(right, left);
            n = make_add_node(type, left, right);
            return n;
        } else if (IS_PTR(right)) {
            left = scale_index(left, right);
            n = make_add_node(right->type, right, left);
            return n;
        }
        break;
    case OP_ADD_ASG:
        if (IS_PTR(left)) {
            if (IS_PTR(right)) {
                error(0x5a);
                return new_null_node();
            }
            right = scale_index(right, left);
            return make_node(op, left->type, left, right);
        }
        if (IS_PTR(right)) {
            error(0x5b);
            return new_null_node();
        }
        break;
    case OP_SUB:
    case OP_SUB_ASG:
        if (IS_PTR(left)) {
            if (IS_PTR(right)) {
                Node *scale;

                if (op == OP_SUB_ASG) {
                    error(0x5c);
                    return new_null_node();
                }
                right = convert_expr(right, left->type, 0, 0, 0);
                scale = pointer_scale(left);
                type = basic_type(right->kind == TK_PTR_FAR_B ? TK_LONG : TK_INT, 0);
                if (type->kind == TK_LONG && (right->type->flags & 0xf) == 5) {
                    Type *u;

                    u = basic_type(TK_UINT, 0);
                    left = convert_expr(left, u, 1, 0, 0);
                    right = convert_expr(right, u, 1, 0, 0);
                }
                n = make_node(OP_PTRDIFF, type, left, right);
                n = make_node(OP_DIV, n->type, n, scale);
                return n;
            }
            right = scale_index(right, left);
            n = make_node(op, left->type, left, right);
            return n;
        }
        if (IS_PTR(right)) {
            error(0x5c);
            return new_null_node();
        }
        break;
    case OP_COND:
        if (left->op != OP_ICONST)
            left = check_assignment_in_condition(left);
        if (right->op != OP_COLON)
            error(0x3b);
        n = make_node(OP_COND, right->type, left, right);
        return n;
    case OP_ASSIGN:
        ctx2 = 0x6a;
        ctx1 = 0xa5;
        if (left->kind == TK_STRUCT || right->kind == TK_STRUCT) {
            if (!types_compatible(left->type, right->type, 1)) {
                error(0x4c);
                return new_null_node();
            }
            n = make_node(OP_ASSIGN, left->type, left, right);
            return n;
        }
        break;
    case OP_EQ:
    case OP_NE:
    case OP_GT:
    case OP_LT:
    case OP_GE:
    case OP_LE:
        ctx2 = 0x6c;
        ctx1 = 0xa6;
        if (!IS_PTR(left) && !IS_PTR(right)) {
            right = fold_tree(right);
            left = fold_tree(left);
            if (right->op != OP_ICONST)
                check_constant_comparison(left, right->kind);
            else if (left->op != OP_ICONST)
                check_constant_comparison(right, left->kind);
            break;
        }
        if (IS_PTR(left) && IS_PTR(right)) {
            if (right->kind == TK_PTR_FAR_B && left->kind != TK_PTR_FAR_B)
                left = check_pointer_compare(left, right->type);
            else
                right = check_pointer_compare(right, left->type);
        }
        break;
    case OP_ANDAND:
    case OP_OROR:
        left = check_assignment_in_condition(left);
        right = check_assignment_in_condition(right);
        return make_node(op, type_int, left, right);
    }
    if (flags & 0x2000) {
        right = promote_argument(right);
        left = promote_argument(left);
    } else if (flags & 0x4000) {
        right = promote_operand(right);
        left = promote_operand(left);
    }
    mode = flags & 3;
    if (mode == 3)
        right = convert_expr(right, basic_type(TK_UCHAR, 0), 1, 0, 0);
    else {
        if (mode == 1)
            right = convert_expr(right, left->type, 0, ctx2, ctx1);
        else if (mode == 2)
            right = convert_expr(right, basic_type(TK_UCHAR, 0), 0, ctx2, ctx1);
        else if (IS_PTR(left) && right->op == OP_ICONST && right->u.ival == 0)
            right = convert_expr(right, left->type, 1, 0, 0);
        else if (IS_PTR(right) && left->op == OP_ICONST && left->u.ival == 0)
            left = convert_expr(left, right->type, 1, 0, 0);
        else if (right->kind < left->kind)
            right = convert_expr(right, left->type, 0, ctx2, ctx1);
        if (!(flags & 4) && left->kind < right->kind)
            left = convert_expr(left, right->type, 0, ctx2, ctx1);
    }
    if (flags & 8)
        type = type_int;
    else
        type = left->type;
    n = make_node(op, type, left, right);
    return n;
}

/* Builds the assignment of an initializer. */
Node *build_init_assign(Node *left, Node *right)
{
    Node *n;

    if (left->kind == 0)
        return left;
    if (right != 0 && right->kind == 0)
        return right;
    if (left->kind == TK_STRUCT || right->kind == TK_STRUCT) {
        if (!types_compatible(left->type, right->type, 1)) {
            error(0x4c);
            return new_null_node();
        }
        n = make_node(OP_ASSIGN, left->type, left, right);
        return n;
    }
    right = convert_expr(right, left->type, 0, 0x6a, 0xa5);
    return make_node(OP_ASSIGN, left->type, left, right);
}

/* A condition: warns about an assignment, and compares anything that is not already a truth value with 0. */
Node *check_assignment_in_condition(Node *n)
{
    if (n->op == OP_ASSIGN)
        warning(0xb6);
    if ((n->op >= OP_EQ && n->op <= OP_LE) || n->op == OP_ANDAND || n->op == OP_OROR || n->op == OP_NOT)
        return n;
    return build_expr(OP_NE, n, make_int_const(type_int, 0L));
}

/* Promotes a call argument (or each argument of an OP_ARGLIST chain); a structure passed by value is
 * reported. */
static Node *near promote_args(Node *n)
{
    Node *p;

    if (n == 0)
        return 0;
    if (n->op == OP_ARGLIST) {
        n->u.b.left = promote_args(n->u.b.left);
        p = n->u.b.right;
    } else
        p = n;
    if (p->kind == TK_STRUCT)
        warning(0xb7);
    else {
        p = promote_argument(p);
        if (n->op == OP_ARGLIST)
            n->u.b.right = p;
        else
            n = p;
    }
    return n;
}

Node *convert_switch_selector(Node *n, Type *t)
{
    return convert_expr(n, t, 0, 0x6b, 0xa4);
}

/* Evaluates n in the narrower type to, as far as its operators allow. */
static Node *near narrow_tree(Node *n, Type *to)
{
    char c;
    int k;

    if (n == 0 || n->op == OP_NULL)
        return 0;
    c = op_tbl_4ab0[n->op];
    switch (c) {
    case 0:
        return convert_expr(n, to, 1, 0, 0);
    case 3:
        n->u.ival = truncate_to_kind(n->u.ival, to->kind);
        break;
    case 2:
        k = n->u.b.left->kind;
        if (k > 9) {
            n->type = to;
            n->kind = to->kind;
            return n;
        }
        if (kind_size_class[to->kind] > kind_size_class[k])
            break;
        return narrow_tree(n->u.b.left, to);
    case 1:
        break;
    default:
        if (c & 0x10)
            n->u.b.left = narrow_tree(n->u.b.left, to);
        if (c & 0x20)
            n->u.b.right = narrow_tree(n->u.b.right, to);
    }
    n->kind = to->kind;
    n->type = to;
    return n;
}

/* The narrowest type in which n can be evaluated without changing its value. */
static Type *near required_type(Node *n)
{
    int kk;
    Type *l;
    Type *r;
    long v;
    int c;
    int k;

    if (n == 0)
        return 0;
    switch (c = op_tbl_4af2[n->op]) {
    case 0:
        return n->type;
    case 3:
        v = n->u.ival;
        if (v >= int_kind_limits[0].min && v <= int_kind_limits[0].max)
            k = 1;
        else if (v <= int_kind_limits[1].max)
            k = 2;
        else if (v >= int_kind_limits[2].min && v <= int_kind_limits[2].max)
            k = 3;
        else if (v <= int_kind_limits[3].max)
            k = 4;
        else if (v >= int_kind_limits[4].min && v <= int_kind_limits[4].max)
            k = 5;
        else if (v <= int_kind_limits[5].max)
            k = 6;
        else
            return n->type;
        if (n->kind > k)
            return basic_type(k, 0);
        return n->type;
    case 2:
        kk = n->kind;
        k = n->u.b.left->kind;
        if (k > 9 || kind_size_class[kk] <= kind_size_class[k])
            return n->type;
        return required_type(n->u.b.left);
    }
    if (c & 0x40)
        l = required_type(n->u.b.left);
    else
        l = 0;
    if (c & 0x80)
        r = required_type(n->u.b.right);
    else
        r = 0;
    if (l != 0 && (r == 0 || l->kind > r->kind))
        return l;
    return r;
}

/* n evaluated in the narrowest type that holds its value, when that is narrower than its own. */
Node *narrow_expression(Node *n)
{
    Type *t;

    if (n == 0 || n->kind <= TK_UCHAR || n->kind > TK_ULONG || op_tbl_4af2[n->op] == 0)
        return n;
    t = required_type(n);
    if (t->kind == n->kind)
        return n;
    return narrow_tree(n, t);
}

/* Warns about an assignment between incompatible pointers. */
static void near check_pointer_assign(Type *from, Type *to)
{
    int c1;
    int c2;
    int v1;
    int v2;

    if (pointer_targets_compatible(from, to, 2))
        return;
    v1 = from->base->flags;
    v2 = to->base->flags;
    c1 = v1 & 0x40;
    c2 = v2 & 0x40;
    v1 &= 0x80;
    v2 &= 0x80;
    if (from->base->kind <= TK_UCHAR && to->base->kind <= TK_UCHAR && v2 >= v1 && c2 >= c1
        && pointer_kinds_compatible(from, to))
        warning(0xbe);
    else
        warning(0xb0);
}

/* e converted to the type to; explicit for a cast, else err and warn are the messages for a conversion
 * that is not allowed or suspicious. */
Node *convert_expr(Node *e, Type *to, int explicit, int err, int warn)
{
    char ld[10];
    int tk;
    unsigned to_size;
    unsigned e_size;
    int ek;

    if (e->op == OP_NULL)
        return e;
    e = fold_tree(e);
    if (e->type == to)
        return e;
    ek = e->kind;
    tk = to->kind;
    switch (tk) {
    case TK_ARRAY:
    case TK_KIND_11:
    case TK_STRUCT:
        error_incompatible_conversion();
        return e;
    case TK_KIND7_SIZE2:
    case TK_PTR_NEAR_A:
    case TK_PTR_FAR_B:
        optimize_far_pointers(e);
        ek = e->kind;
        if (!explicit && (type_kind_flags[ek - 1] & 1) && (e->op != OP_ICONST || e->u.ival != 0)) {
            if (tk != TK_PTR_FAR_B && (ek == TK_LONG || ek == TK_ULONG))
                error(err);
            else
                warning(warn);
        }
        if (e->op == OP_ADDR && ek == tk && types_compatible(e->type, to, 2)) {
            e->type = to;
            return e;
        }
        if (!explicit && (type_kind_flags[ek - 1] & 0x14))
            check_pointer_assign(e->type, to);
        break;
    case TK_KIND_F:
        return make_node(OP_35, to, e, 0);
    }
    switch (ek) {
    case TK_LONG:
    case TK_ULONG:
        if ((tk == TK_INT || tk == TK_UINT) && !explicit)
            warning(0xb1);
        break;
    case TK_KIND7_SIZE2:
    case TK_PTR_NEAR_A:
    case TK_PTR_FAR_B:
        if (type_kind_flags[tk - 1] & 2)
            error_incompatible_conversion();
        if (!explicit && (type_kind_flags[tk - 1] & 1)) {
            if (ek == TK_PTR_FAR_B) {
                if (tk == TK_LONG || tk == TK_ULONG)
                    warning(warn);
                else
                    error(err);
            } else if (tk == TK_LONG || tk == TK_ULONG)
                error(err);
            else
                warning(warn);
        }
        if (e->op == OP_ICONST && tk == TK_PTR_FAR_B && ek != TK_PTR_FAR_B)
            return make_node(OP_35, to, e, 0);
        if (tk == ek && (to->flags & 7) == (e->type->flags & 7)) {
            e->type = to;
            return e;
        }
        break;
    case TK_FLOAT:
    case TK_DOUBLE:
        if (type_kind_flags[tk - 1] & 0x14)
            error_incompatible_conversion();
        break;
    case TK_KIND_F:
        error(0x40);
        break;
    case TK_STRUCT:
        error_incompatible_conversion();
        break;
    }
    if (is_simple_operand(e) && !(type_kind_flags[ek - 1] & 2) && !(type_kind_flags[tk - 1] & 2)) {
        to_size = type_sizeof(to);
        e_size = type_sizeof(e->type);
        if (to_size > e_size)
            return make_node(OP_35, to, e, 0);
        if (e->op == OP_AUTO && to_size < e_size) {
            if (e->u.s.sym->flags & 0x40)
                return make_node(OP_35, to, e, 0);
            e->u.s.sym->flags |= 8;
        }
        e->kind = tk;
        e->type = to;
        return e;
    }
    if (e->op == OP_ADDR && (type_kind_flags[tk - 1] & 0x14)) {
        e->kind = tk;
        e->type = to;
        return e;
    }
    if (machine_kind[ek] == machine_kind[tk] && e->type->flags == to->flags) {
        e->kind = tk;
        e->type = to;
        return e;
    }
    if (e->op == OP_ICONST) {
        switch (tk) {
        case TK_FLOAT:
        case TK_DOUBLE:
        case TK_LDOUBLE:
            if (type_kind_flags[ek - 1] & 0x20)
                __ld_from_ulong(e->u.ival, ld);
            else
                __ld_from_long(e->u.ival, ld);
            if (tk == TK_FLOAT)
                __ld_round_to_float(ld);
            else if (tk == TK_DOUBLE)
                __ld_round_to_double(ld);
            return make_float_const(ld, tk);
        default:
            e->u.ival = truncate_to_kind(e->u.ival, tk);
        }
        e->kind = tk;
        e->type = to;
        return e;
    }
    if (e->op == OP_FCONST) {
        if (tk == TK_FLOAT)
            __ld_round_to_float(e->u.fval);
        else if (tk == TK_DOUBLE)
            __ld_round_to_double(e->u.fval);
        else if (tk != TK_LDOUBLE) {
            if (type_kind_flags[tk - 1] & 0x20)
                e->u.ival = __ld_to_ulong(e->u.fval);
            else
                e->u.ival = __ld_to_long(e->u.fval);
            e->op = OP_ICONST;
        }
        e->kind = tk;
        e->type = to;
        return e;
    }
    if (tk < TK_PTR_NEAR_A && ek < TK_PTR_NEAR_A && kind_size_class[tk] < kind_size_class[ek]) {
        if (op_tbl_4ab0[e->op] != 0)
            return narrow_tree(e, to);
    } else if (tk == TK_FLOAT && ek == TK_DOUBLE && e->op == OP_35 && e->u.b.left->kind == TK_FLOAT)
        return e->u.b.left;
    return make_node(OP_35, to, e, 0);
}

/* Converts n to the type t of the pointer it is compared with, warning if the pointers do not match. */
static Node *near check_pointer_compare(Node *n, Type *t)
{
    Type *nt;

    nt = n->type;
    if (!pointer_targets_compatible(nt, t, 3)) {
        if (nt->base->kind <= TK_UCHAR && t->base->kind <= TK_UCHAR && pointer_kinds_compatible(nt, t))
            warning(0xbe);
        else
            warning(0xb0);
    }
    return convert_expr(n, t, 1, 0, 0);
}

/* 1 if the argument arg can be passed for a parameter of type pt. */
static int near arg_matches_param(Node *arg, Type *pt)
{
    int ak;
    int pk;

    if (arg->type == pt)
        return 1;
    ak = arg->kind;
    switch (pk = pt->kind) {
    case TK_ARRAY:
    case TK_KIND_11:
    case TK_STRUCT:
        return 0;
    }
    switch (ak) {
    case TK_KIND7_SIZE2:
    case TK_PTR_FAR_B:
        if (!(type_kind_flags[pk - 1] & 0x14))
            return 0;
        if (pt->base->kind != TK_KIND_11)
            return 1;
        if (types_compatible(pt->base, arg->type->base, 1))
            return 1;
        return 0;
    case TK_CHAR:
    case TK_UCHAR:
    case TK_SHORT:
    case TK_USHORT:
    case TK_INT:
    case TK_UINT:
    case TK_LONG:
    case TK_ULONG:
    case TK_FLOAT:
    case TK_DOUBLE:
    case TK_LDOUBLE:
        if (arg->op == OP_ICONST && arg->u.ival == 0 && (type_kind_flags[pk - 1] & 0x14))
            return 1;
        if (pk <= TK_LDOUBLE || pk == TK_ENUM)
            return 1;
        return 0;
    case TK_STRUCT:
        return 0;
    }
    return 1;
}

static void near error_incompatible_conversion(void)
{
    error(0x5d);
}

/* 1 if pointers of the types a and b have compatible sizes and segments. */
static int near pointer_kinds_compatible(Type *a, Type *b)
{
    int fa;
    int fb;

    fa = a->flags;
    fa &= 0xf;
    fb = b->flags;
    fb &= 0xf;
    if (b->kind == TK_PTR_NEAR_A) {
        if (a->kind != TK_PTR_NEAR_A)
            return 0;
        return 1;
    }
    if (b->kind == TK_PTR_FAR_B) {
        if (a->kind != TK_PTR_FAR_B)
            return 1;
        if (fa == fb)
            return 1;
        if (fa == 6)
            return 0;
        return 1;
    }
    if (a->kind == TK_KIND7_SIZE2 && fa == fb)
        return 1;
    return 0;
}

static int near pointer_targets_compatible(Type *a, Type *b, int strict)
{
    if (!pointer_kinds_compatible(a, b))
        return 0;
    if (a->base->kind == TK_KIND_F || b->base->kind == TK_KIND_F)
        return 1;
    return types_compatible(a->base, b->base, strict);
}

/* The size of what the pointer n points to (of n itself, if it is no pointer), as a constant. */
static Node *near pointer_scale(Node *n)
{
    unsigned size;

    if (IS_PTR(n))
        size = type_sizeof(n->type->base);
    else
        size = type_sizeof(n->type);
    if (size == 0)
        error(0x5e);
    return make_int_const(ptrdiff_type(n), size);
}

/* The index n scaled by the size of what ptr points to. */
static Node *near scale_index(Node *n, Node *ptr)
{
    Type *t;

    t = ptrdiff_type(ptr);
    n = make_node(OP_MUL, t, convert_expr(n, t, 0, 0x6b, 0xa4), pointer_scale(ptr));
    return n;
}

/* a[b] */
Node *build_array_index(Node *a, Node *b)
{
    if (a->kind == 0)
        return a;
    if (b->kind == 0)
        return b;
    if (IS_PTR(a)) {
        b = scale_index(b, a);
        b = make_add_node(a->type, a, b);
    } else {
        a = scale_index(a, b);
        b = make_add_node(b->type, b, a);
    }
    b = build_expr(OP_DEREF, b, 0);
    return b;
}

static Node *near promote_argument(Node *n)
{
    int k;

    k = n->kind;
    if (promoted_kind[k] != 0)
        n = convert_expr(n, basic_type(promoted_kind[k], 0), 0, 0, 0);
    return n;
}

static Node *near promote_operand(Node *n)
{
    int k;

    k = n->kind;
    if (k >= TK_LONG && k != TK_KIND_F && promoted_kind[k] != 0)
        n = convert_expr(n, basic_type(promoted_kind[k], 0), 0, 0, 0);
    return n;
}

/* Nonzero for a register variable. */
static int near is_register_object(Node *n)
{
    if (n->op == OP_AUTO)
        return (char)n->u.s.sym->flags & 0x40;
    if (n->op == OP_REGVAR || n->op == 6)
        return 1;
    return 0;
}

/* 1 if n designates an object. */
int is_lvalue(Node *n)
{
    Node *c;

    switch (n->op) {
    case OP_COND:
        if (n->kind != TK_STRUCT)
            return 0;
        c = n->u.b.right;
        return is_lvalue(c->u.b.left) && is_lvalue(c->u.b.right);
    case OP_GLOBAL:
    case OP_REGVAR:
    case OP_LABEL:
    case OP_AUTO:
    case OP_08:
    case OP_VARARGS:
    case OP_DEREF:
    case OP_BITFIELD:
        if (n->kind == TK_ARRAY)
            return 0;
        return 1;
    }
    return 0;
}

/* Warns about a comparison of a variable of the given kind with a constant out of its range. */
static void near check_constant_comparison(Node *n, short kind)
{
    if (n->op != OP_ICONST)
        return;
    if (kind >= TK_LONG)
        return;
    if (kind == TK_UCHAR || kind == TK_USHORT || kind == TK_UINT) {
        if ((unsigned long)n->u.ival < (unsigned long)int_kind_limits[kind - 1].min
            || (unsigned long)n->u.ival > (unsigned long)int_kind_limits[kind - 1].max) {
            warning(0xa7);
            return;
        }
    } else if (n->u.ival < int_kind_limits[kind - 1].min || n->u.ival > int_kind_limits[kind - 1].max) {
        warning(0xa7);
        return;
    }
    n->u.ival = truncate_to_kind(n->u.ival, kind);
    n->kind = kind;
}

/* value as a value of an integral kind smaller than long: masked, and sign-extended for a signed kind. */
long truncate_to_kind(long value, int kind)
{
    switch (kind) {
    case TK_CHAR:
        value &= int_kind_limits[1].max;
        if (value & (int_kind_limits[1].max + 1) >> 1)
            value |= ~int_kind_limits[1].max;
        break;
    case TK_UCHAR:
        value &= int_kind_limits[1].max;
        break;
    case TK_SHORT:
        value &= int_kind_limits[3].max;
        if (value & (int_kind_limits[3].max + 1) >> 1)
            value |= ~int_kind_limits[3].max;
        break;
    case TK_USHORT:
        value &= int_kind_limits[3].max;
        break;
    case TK_INT:
        value &= int_kind_limits[5].max;
        if (value & (int_kind_limits[5].max + 1) >> 1)
            value |= ~int_kind_limits[5].max;
        break;
    case TK_UINT:
        value &= int_kind_limits[5].max;
        break;
    }
    return value;
}

/* n->name, for n a pointer to a structure (the -> operator; '.' takes the address first). */
Node *build_member_access(Node *n, char *name)
{
    Member *m;

    m = lookup_struct_member(name, n->type->base->tag, 0);
    if (m == 0) {
        error(0x48, name);
        return new_null_node();
    }
    return build_member_ref(n, m->type, m->offset);
}

/* The member of type t at the given offset in the structure n points to. */
Node *build_member_ref(Node *n, Type *t, int offset)
{
    Type *pt;
    Node *c;
    int f;

    pt = n->type;
    f = pt->flags;
    f &= 0xf;
    if (f == 6)
        f = 5;
    pt = make_pointer_type_temp(t, f);
    n = convert_expr(n, pt, 1, 0, 0);
    if (offset != 0) {
        c = make_int_const(type_int, (unsigned)offset);
        n = make_add_node(pt, n, c);
        n = fold_tree(n);
    }
    n = build_expr(OP_DEREF, n, 0);
    if (n->kind == TK_BITFIELD) {
        pt = n->type;
        n = make_bitfield_node(pt->base, n, pt->dim, pt->bitpos);
    }
    return n;
}

/* fn(args) */
Node *build_call_expr(Node *fn, Node *args)
{
    char *name;
    Type *t;
    Tag *params;
    int intrinsic;

    intrinsic = 0;
    if (fn->kind == 0)
        return fn;
    t = fn->type;
    if ((type_kind_flags[t->kind - 1] & 0x14) && t->base->kind == TK_KIND_11) {
        if (fn->op == OP_ADDR && fn->u.b.left->op == OP_GLOBAL) {
            t = t->base;
            fn = fn->u.b.left;
            name = fn->u.s.sym->name;
            if (fn->u.s.sym->sclass == 13)
                intrinsic = 1;
        } else {
            t = t->base;
            fn = make_node(OP_DEREF, t, fn, 0);
            name = 0;
        }
    } else {
        error(0x61);
        return new_null_node();
    }
    params = t->tag;
    arg_number = 1;
    if (params != 0)
        args = check_too_few_args(params->bitpos, params->members, promote_args(args), name);
    else if (!intrinsic) {
        args = promote_args(args);
        if (fn->op == OP_GLOBAL)
            warning(0xbf, name);
        else
            warning(0xbc);
    } else {
        args = fold_tree(args);
        expand_intrinsic_call(fn->u.s.sym->offset, args);
    }
    t = t->base;
    fn = make_node(OP_CALL, t, fn, args);
    return fn;
}

/* Checks and converts each argument against the next parameter *pm of the prototype. */
static Node *near check_call_argument(char ellipsis, Member **pm, Node *arg, char *name)
{
    Member *m;

    if (arg == 0)
        return 0;
    if (arg->op == OP_ARGLIST) {
        arg->u.b.left = check_call_argument(ellipsis, pm, arg->u.b.left, name);
        arg->u.b.right = check_call_argument(ellipsis, pm, arg->u.b.right, name);
        return arg;
    }
    m = *pm;
    if (m != 0) {
        *pm = m->next;
        if (arg_matches_param(arg, m->type))
            arg = convert_expr(arg, m->type, 0, 0x6b, 0xa4);
        else if (m->name != 0)
            error(name != 0 ? 0x53 : 0x55, m->name, name);
        else
            error(name != 0 ? 0x52 : 0x54, arg_number, name);
        arg_number++;
    } else if (!ellipsis)
        error(name != 0 ? 0x57 : 0x56, name);
    return arg;
}

static Node *near check_too_few_args(char ellipsis, Member *params, Node *args, char *name)
{
    args = check_call_argument(ellipsis, &params, args, name);
    if (params != 0)
        error(name != 0 ? 0x51 : 0x50, name);
    return args;
}

static int near is_zero_const(Node *n)
{
    if (n->op == OP_ICONST && n->u.ival == 0)
        return 1;
    return 0;
}

/* A far pointer whose segment is known to be DS or SS becomes a near pointer. */
void optimize_far_pointers(Node *n)
{
    int seg;

    if (ds_not_dgroup == 0 && (seg = far_ptr_segment_known(n)) != 0)
        retype_far_to_near(n, make_pointer_type_temp(n->type->base, seg));
}

static void near retype_far_to_near(Node *n, Type *t)
{
    if (n == 0)
        return;
    if (n->kind != TK_PTR_FAR_B)
        return;
    n->type = t;
    n->kind = t->kind;
    switch (n->op) {
    case OP_GLOBAL:
    case OP_ICONST:
    case OP_FCONST:
    case OP_REGVAR:
    case OP_LABEL:
    case OP_AUTO:
    case OP_08:
    case OP_VARARGS:
    case OP_DEREF:
    case OP_ADDR:
    case OP_BITFIELD:
    case OP_35:
        return;
    default:
        retype_far_to_near(n->u.b.left, t);
    case OP_COMMA:
        retype_far_to_near(n->u.b.right, t);
    }
}

/* The pointer flags (segment) of a far pointer whose segment is known, else 0. */
static int near far_ptr_segment_known(Node *n)
{
    int seg;

    if (n == 0)
        return 0;
    if (n->kind != TK_PTR_FAR_B)
        return 0;
    if ((n->type->flags & 7) == 6)
        return 0;
    switch (n->op) {
    case OP_ADDR:
        if ((n->type->flags & 0xf) == 6)
            return 0;
        if (n->u.b.left->op == OP_GLOBAL) {
            if (symbol_is_near(n->u.b.left))
                return 0;
            return 7;
        }
        if (n->u.b.left->op == OP_CALL || n->u.b.left->op == OP_DEREF)
            return 0;
        return 3;
    case OP_COLON:
        seg = far_ptr_segment_known(n->u.b.left);
        if (seg == 0)
            return 0;
        if (far_ptr_segment_known(n->u.b.right) == seg)
            return seg;
        return 0;
    case OP_GLOBAL:
    case OP_ICONST:
    case OP_FCONST:
    case OP_REGVAR:
    case OP_LABEL:
    case OP_AUTO:
    case OP_08:
    case OP_VARARGS:
    case OP_ASSIGN:
    case OP_ADD_ASG:
    case OP_SUB_ASG:
    case OP_DEREF:
    case OP_BITFIELD:
    case OP_35:
    case OP_CALL:
    case OP_37:
        return 0;
    default:
        seg = far_ptr_segment_known(n->u.b.left);
        if (seg != 0)
            return seg;
    case OP_COMMA:
        return far_ptr_segment_known(n->u.b.right);
    }
}

static Node *near make_add_node(Type *t, Node *a, Node *b)
{
    return make_node(OP_ADD, t, a, b);
}

int is_simple_operand(Node *n)
{
    if (n->op == OP_LABEL || n->op == OP_08 || n->op == OP_AUTO || n->op == OP_GLOBAL || n->op == OP_DEREF)
        return 1;
    return 0;
}

/* 1 if a member of the structure type t has one of the type flags in mask (0x40 const). */
static int near struct_has_const_member(Type *t, int mask)
{
    Member *m;

    for (m = ((Tag *)t->tag)->members; m != 0; m = m->next)
        if (mask & m->type->flags)
            return 1;
    return 0;
}

