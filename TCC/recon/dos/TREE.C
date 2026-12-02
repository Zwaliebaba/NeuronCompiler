/* tree.c - expression tree node constructors and copiers (TCC.EXE code segment 2746).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

char ld_one[10] = { 0, 0, 0, 0, 0, 0, 0, 0x80, 0xff, 0x3f }; /* 2FF4: long double 1.0 */

static int near tree_has_call(Node *n);
static Node *near copy_node(Node *n);
static Node *near copy_tree_strip_postincdec(Node *n);
static Node *near copy_tree_strip_assign(Node *n);

Node *new_null_node(void)
{
    Node *n;

    n = arena_alloc(sizeof(Node));
    n->kind = 0;
    n->type = 0;
    n->op = 0;
    n->u.b.left = 0;
    n->u.b.right = 0;
    return n;
}

Node *make_node(char op, Type *type, Node *left, Node *right)
{
    Node *n;

    n = arena_alloc(14);
    n->type = type;
    n->op = op;
    if (type != 0)
        n->kind = type->kind;
    else
        n->kind = 0;
    n->u.b.left = left;
    n->u.b.right = right;
    return n;
}

Node *make_int_leaf(char op, Type *type, int value)
{
    Node *n;

    n = arena_alloc(12);
    n->type = type;
    n->op = op;
    if (type != 0)
        n->kind = type->kind;
    else
        n->kind = 0;
    n->u.s.val = value;
    n->u.s.sym = 0;
    return n;
}

Node *make_sym_leaf(char op, Type *type, Symbol *sym)
{
    Node *n;

    n = arena_alloc(12);
    n->type = type;
    n->op = op;
    if (type != 0)
        n->kind = type->kind;
    else
        n->kind = 0;
    n->u.s.sym = sym;
    n->u.s.val = 0;
    return n;
}

Node *make_global_ref(Type *type, Symbol *sym)
{
    Node *n;

    n = arena_alloc(12);
    n->type = type;
    n->op = 1;
    if (type != 0)
        n->kind = type->kind;
    else
        n->kind = 0;
    n->u.s.val = 0;
    n->u.s.sym = sym;
    return n;
}

Node *make_bitfield_node(Type *type, Node *obj, char width, char pos)
{
    Node *n;

    n = arena_alloc(12);
    n->type = type;
    n->op = 0x2d;
    if (type != 0)
        n->kind = type->kind;
    else
        n->kind = 0;
    n->u.bf.obj = obj;
    n->u.bf.width = width;
    n->u.bf.pos = pos;
    return n;
}

Node *make_int_const(Type *type, long value)
{
    Node *n;

    n = arena_alloc(10);
    n->type = type;
    n->op = 2;
    if (type != 0)
        n->kind = type->kind;
    else
        n->kind = 0;
    n->u.ival = value;
    return n;
}

Node *make_float_const(char *value, int kind)
{
    Node *n;

    n = arena_alloc(sizeof(Node));
    n->type = basic_type(kind, 0);
    n->op = 3;
    n->kind = kind;
    movmem(value, n->u.fval, 10);
    return n;
}

Label *new_label(void)
{
    Label *l;

    l = arena_alloc(sizeof(Label));
    setmem(l, sizeof(Label), 0);
    l->op = 5;
    l->id = lbl_number++;
    l->user_next = l->user_prev = l;
    return l;
}

Label *new_label_with_buf(void)
{
    Label *l;

    l = new_label();
    l->user_next = xalloc(2);
    return l;
}

Node *rewrite_compound_assign(int op, Node *lhs, Node *rhs)
{
    Node *x;
    Node *tmp;
    Node *t;
    Symbol *sym;

    if (tree_has_call(lhs)) {
        if (lhs->op == 0x2d)
            x = lhs->u.bf.obj;
        else
            x = lhs;
        t = x->u.b.left;
        sym = new_symbol(0, 5, t->type, 1);
        tmp = make_sym_leaf(7, t->type, sym);
        x->u.b.left = make_sym_leaf(7, t->type, sym);
        tmp = build_expr(0x17, tmp, t);
        rhs = build_expr(op - 11, copy_tree_strip_postincdec(lhs), rhs);
        t = build_expr(0x17, lhs, rhs);
        return make_node(0x38, t->type, tmp, t);
    }
    return build_expr(0x17, copy_tree_strip_assign(lhs), build_expr(op - 11, copy_tree_strip_postincdec(lhs), rhs));
}

Node *rewrite_float_postincdec(register int op, Node *n)
{
    Node *one;
    Node *tmp;
    Node *t;
    Symbol *sym;

    one = make_float_const(ld_one, 12);
    if (tree_has_call(n)) {
        if (op == 0x2e)
            op = 0xd;
        else
            op = 0xe;
        t = n->u.b.left;
        sym = new_symbol(0, 5, t->type, 1);
        tmp = make_sym_leaf(7, t->type, sym);
        n->u.b.left = make_sym_leaf(7, t->type, sym);
        tmp = build_expr(0x17, tmp, t);
        tmp = build_expr(0x2b, tmp, 0);
        one = build_expr(op, copy_tree_strip_postincdec(n), one);
        t = build_expr(0x17, n, one);
        return make_node(0x37, tmp->type, tmp, t);
    }
    tmp = copy_tree_strip_postincdec(n);
    n = copy_tree_strip_assign(n);
    if (op == 0x2e)
        op = 0xd;
    else
        op = 0xe;
    one = build_expr(0x17, copy_tree_strip_assign(n), build_expr(op, copy_tree_strip_postincdec(n), one));
    return make_node(0x37, tmp->type, tmp, one);
}

static int near tree_has_call(Node *n)
{
    if (n == 0)
        return 0;
    switch (n->op) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        return 0;
    case 0x2d:
        return tree_has_call(n->u.b.left);
    case 0x36:
        return 1;
    default:
        return tree_has_call(n->u.b.left) || tree_has_call(n->u.b.right);
    }
}

static Node *near copy_node(Node *n)
{
    Node *p;

    p = arena_alloc(sizeof(Node));
    *p = *n;
    return p;
}

static Node *near copy_tree_strip_postincdec(Node *n)
{
    if (n == 0)
        return 0;
    n = copy_node(n);
    if (n->op >= 1 && n->op <= 9)
        return n;
    if (n->op != 0x2d) {
        if (n->op == 0x2e || n->op == 0x2f)
            return copy_tree_strip_postincdec(n->u.b.left);
        n->u.b.right = copy_tree_strip_postincdec(n->u.b.right);
    }
    n->u.b.left = copy_tree_strip_postincdec(n->u.b.left);
    return n;
}

static Node *near copy_tree_strip_assign(Node *n)
{
    if (n == 0)
        return 0;
    n = copy_node(n);
    if (n->op >= 1 && n->op <= 9)
        return n;
    if (n->op != 0x2d) {
        if (n->op >= 0x17 && n->op <= 0x21)
            return copy_tree_strip_assign(n->u.b.left);
        n->u.b.right = copy_tree_strip_assign(n->u.b.right);
    }
    n->u.b.left = copy_tree_strip_assign(n->u.b.left);
    return n;
}
