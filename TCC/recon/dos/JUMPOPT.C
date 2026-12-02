/* jumpopt.c - the -O jump optimizer over the function's statement list: jumps to jumps, jumps to the
 * next statement, dead code after jumps, constant switches and cross-jumping (TCC.EXE code segment 20a7).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:4FFE-5001, laid out by TCC in identifier-hash order */
unsigned func_has_asm;                   /* 4FFE */
unsigned jumps_changed;                  /* 5000 */

#define JMP(s)  ((StmtJump *)(s))
#define COND(s) ((StmtCond *)(s))
#define SW(s)   ((StmtSwitch *)(s))
#define LAB(s)  ((Label *)(s))

static void near retarget_label_users(Label *from, Label *to);
static void near label_add_user(StmtJump *j);
static void near label_remove_user(StmtJump *j);
static int near cross_jump_label(StmtJump *j);
static void near cross_jump_label2(Label *l);
static int near stmts_equal(Stmt *a, Stmt *b);
static int near trees_equal(Node *a, Node *b);
static void near remove_dead_after_jump(Stmt *j, Stmt *l);
static void near shortcut_jump_to_jump(StmtCond *c, StmtJump *j);
static void near retarget_jump(StmtJump *j, StmtJump *via);
static void near retarget_jump_nolink(StmtCond *c, StmtJump *j);
static void near insert_stmt_after(Stmt *s, Stmt *after);
static Stmt *near next_real_stmt(Stmt *s);
static Stmt *near prev_real_stmt(Stmt *s);

void optimize_jumps(void)
{
    Stmt *s;
    Stmt *t;
    Stmt *nj;
    Stmt *nx;
    SwitchCase *c;
    SwitchCase *pc;
    int v;

    do {
        jumps_changed = 0;
        for (s = fn_stmt_list; s != 0; s = nx) {
            poll_ctrl_break();
            nx = s->next;
            switch (s->kind) {
            case SK_JUMP:
                if (cross_jump_label(JMP(s)))
                    break;
                t = next_real_stmt(s);
                if (t != 0) {
                    while (t != 0 && t->kind != SK_LABEL) {
                        unlink_stmt(t);
                        nx = s->next;
                        t = next_real_stmt(s);
                    }
                    if (t != 0 && JMP(s)->target == LAB(t)) {
                        unlink_stmt(s);
                        break;
                    }
                }
                if (JMP(s)->target == 0)
                    break;
                t = next_real_stmt((Stmt *)JMP(s)->target);
                if (t->kind == SK_JUMP && JMP(t)->target != JMP(s)->target)
                    retarget_jump(JMP(s), JMP(t));
                t = (Stmt *)JMP(s)->target;
                if (LAB(t)->refs == 1)
                    remove_dead_after_jump(s, t);
                break;
            case SK_SWITCH:
                if (SW(s)->expr->op == OP_ICONST) {
                    v = (int)SW(s)->expr->u.ival;
                    for (c = SW(s)->cases; c != 0; c = c->next)
                        if (c->value == v)
                            break;
                    nj = arena_alloc(sizeof(StmtJump));
                    nj->kind = SK_JUMP;
                    t = c ? (Stmt *)c->label : (Stmt *)SW(s)->default_label;
                    for (c = SW(s)->cases; c != 0; c = c->next)
                        c->label->refs--;
                    SW(s)->default_label->refs--;
                    JMP(nj)->target = LAB(t);
                    label_add_user(JMP(nj));
                    insert_stmt_after(nj, s);
                    unlink_stmt(s);
                    jumps_changed = 1;
                    break;
                }
                pc = 0;
                for (c = SW(s)->cases; c != 0; c = c->next) {
                    nj = (Stmt *)c->label;
                    t = next_real_stmt(nj);
                    if (t->kind == SK_JUMP && JMP(t)->target != LAB(nj)) {
                        LAB(nj)->refs--;
                        nj = (Stmt *)(c->label = JMP(t)->target);
                        LAB(nj)->refs++;
                        jumps_changed = 1;
                    } else if (t->kind == SK_LABEL) {
                        LAB(nj)->refs--;
                        nj = (Stmt *)(c->label = LAB(t));
                        LAB(t)->refs++;
                        jumps_changed = 1;
                    }
                    if (SW(s)->default_label == LAB(nj)) {
                        LAB(nj)->refs--;
                        if (pc != 0)
                            pc->next = c->next;
                        else
                            SW(s)->cases = c->next;
                        SW(s)->ncases--;
                        jumps_changed = 1;
                    } else
                        pc = c;
                }
                t = next_real_stmt((Stmt *)SW(s)->default_label);
                if (t->kind == SK_JUMP && SW(s)->default_label != JMP(t)->target) {
                    SW(s)->default_label->refs--;
                    SW(s)->default_label = JMP(t)->target;
                    SW(s)->default_label->refs++;
                    jumps_changed = 1;
                } else if (t->kind == SK_LABEL) {
                    SW(s)->default_label->refs--;
                    SW(s)->default_label = LAB(t);
                    LAB(t)->refs++;
                    jumps_changed = 1;
                }
                if (SW(s)->ncases == 0) {
                    nj = arena_alloc(sizeof(StmtJump));
                    nj->kind = SK_JUMP;
                    t = (Stmt *)SW(s)->default_label;
                    JMP(nj)->target = LAB(t);
                    LAB(t)->refs--;
                    label_add_user(JMP(nj));
                    insert_stmt_after(nj, s);
                    s->kind = SK_EXPR;
                    jumps_changed = 1;
                    break;
                }
                t = next_real_stmt(s);
                if (t == 0)
                    break;
                if (t->kind == SK_LABEL)
                    break;
                if (t->next == 0)
                    break;
                unlink_stmt(t);
                nx = s->next;
                break;
            case SK_IF_TRUE:
            case SK_IF_FALSE:
                t = next_real_stmt(s);
                if (COND(s)->target == LAB(t)) {
                    if (!tree_has_side_effects(COND(s)->cond))
                        unlink_stmt(s);
                    else {
                        ((StmtExpr *)s)->expr = COND(s)->cond;
                        s->kind = SK_EXPR;
                    }
                    jumps_changed = 1;
                    LAB(t)->refs--;
                    break;
                }
                if (t->kind == SK_JUMP) {
                    shortcut_jump_to_jump(COND(s), JMP(t));
                    nx = s->next;
                }
                if (COND(s)->target == 0)
                    break;
                t = next_real_stmt((Stmt *)COND(s)->target);
                if (t->kind == SK_JUMP && JMP(t)->target != COND(s)->target) {
                    retarget_jump_nolink(COND(s), JMP(t));
                    break;
                }
                if (t->kind == SK_LABEL) {
                    COND(s)->target->refs--;
                    COND(s)->target = LAB(t);
                    LAB(t)->refs++;
                    jumps_changed = 1;
                }
                break;
            case SK_LABEL:
                if (!func_has_asm && LAB(s)->refs <= 0) {
                    unlink_stmt(s);
                    break;
                }
                if (LAB(s)->refs > 0) {
                    t = next_real_stmt(s);
                    if (t != 0 && t->kind == SK_LABEL) {
                        retarget_label_users(LAB(s), LAB(t));
                        nx = t;
                    }
                } else
                    cross_jump_label2(LAB(s));
                break;
            }
        }
    } while (jumps_changed);
}

static void near retarget_label_users(Label *from, Label *to)
{
    StmtJump *j;
    StmtJump *jn;

    for (j = from->user_next; j != JMP(from); j = jn) {
        jn = j->user_next;
        label_remove_user(j);
        j->target = to;
        label_add_user(j);
        jumps_changed = 1;
    }
}

static void near label_add_user(StmtJump *j)
{
    Label *l;

    l = j->target;
    if (l == 0)
        j->user_prev = j->user_next = j;
    else {
        l->refs++;
        j->user_next = l->user_next;
        l->user_next = JMP(l->user_next)->user_prev = j;
        j->user_prev = JMP(l);
    }
}

static void near label_remove_user(StmtJump *j)
{
    j->target->refs--;
    j->user_prev->user_next = j->user_next;
    j->user_next->user_prev = j->user_prev;
}

static int near cross_jump_label(StmtJump *j)
{
    StmtJump *u;
    Stmt *p;
    Stmt *q;
    StmtJump *un;
    Stmt *r;

    p = prev_real_stmt((Stmt *)j);
    if (p == 0)
        return 0;
    for (u = j->user_next; u != j; u = un) {
        un = u->user_next;
        q = prev_real_stmt((Stmt *)u);
        if (q != 0 && stmts_equal(p, q)) {
            r = prev_real_stmt(q);
            label_remove_user(j);
            unlink_stmt(p);
            if (r == 0 || r->kind != SK_LABEL) {
                r = (Stmt *)new_label();
                insert_stmt_after(r, q->prev);
            }
            j->target = LAB(r);
            label_add_user(j);
            return 1;
        }
    }
    return 0;
}

static void near cross_jump_label2(Label *l)
{
    StmtJump *u;
    Stmt *p;
    Stmt *q;
    StmtJump *un;
    Stmt *r;

    p = prev_real_stmt((Stmt *)l);
    if (p == 0)
        return;
    for (u = l->user_next; u != JMP(l); u = un) {
        un = u->user_next;
        q = prev_real_stmt((Stmt *)u);
        if (q != 0 && stmts_equal(p, q)) {
            r = prev_real_stmt(p);
            label_remove_user(u);
            unlink_stmt(q);
            if (r == 0 || r->kind != SK_LABEL) {
                r = (Stmt *)new_label();
                insert_stmt_after(r, p->prev);
            }
            u->target = LAB(r);
            label_add_user(u);
            return;
        }
    }
}

static int near stmts_equal(Stmt *a, Stmt *b)
{
    SwitchCase *ca;
    SwitchCase *cb;
    int r;

    if (a->kind == b->kind) {
        switch (a->kind) {
        case SK_IF_TRUE:
        case SK_IF_FALSE:
            if (COND(a)->target != COND(b)->target)
                return 0;
            r = trees_equal(COND(a)->cond, COND(b)->cond);
            break;
        case SK_SWITCH:
            if (SW(a)->ncases != SW(b)->ncases)
                return 0;
            if (SW(a)->default_label != SW(b)->default_label)
                return 0;
            for (ca = SW(a)->cases, cb = SW(b)->cases; ca != 0 && cb != 0; ca = ca->next, cb = cb->next) {
                if (ca->value != cb->value)
                    return 0;
                if (ca->label != cb->label)
                    return 0;
            }
        case SK_EXPR:
        case SK_RETURN:
            r = trees_equal(((StmtExpr *)a)->expr, ((StmtExpr *)b)->expr);
            break;
        default:
            return 0;
        }
        return r;
    }
    return 0;
}

static int near trees_equal(Node *a, Node *b)
{
    int i;

    if (a == 0)
        return b == 0;
    if (b == 0)
        return 0;
    if (a->op != b->op)
        return 0;
    if (a->kind != b->kind)
        return 0;
    if (a->type->flags != b->type->flags)
        return 0;
    switch (a->op) {
    case OP_GLOBAL:
    case OP_REGVAR:
    case OP_AUTO:
        return a->u.s.sym == b->u.s.sym && a->u.s.val == b->u.s.val;
    case OP_ICONST:
        return a->u.ival == b->u.ival;
    case OP_FCONST:
        for (i = 0; i < 10; i++)
            if (a->u.fval[i] != b->u.fval[i])
                return 0;
    case OP_VARARGS:
        return 1;
    case OP_BITFIELD:
        return a->u.bf.width == b->u.bf.width && a->u.bf.pos == b->u.bf.pos && trees_equal(a->u.bf.obj, b->u.bf.obj);
    default:
        return trees_equal(a->u.b.left, b->u.b.left) && trees_equal(a->u.b.right, b->u.b.right);
    }
}

static void near remove_dead_after_jump(Stmt *j, Stmt *l)
{
    Stmt *p;
    Stmt *s;
    Stmt *x;
    Stmt *y;

    p = prev_real_stmt(l);
    if (p == 0)
        return;
    if (p->kind != SK_JUMP)
        return;
    for (s = l->next; s != 0; s = s->next) {
        if (s->kind == SK_LABEL)
            return;
        if (s->kind == SK_JUMP || s->kind == SK_SWITCH)
            break;
    }
    if (s == 0)
        return;
    if (s == j) {
        for (;;) {
            s = next_real_stmt(l);
            if (l->kind == SK_IF_FALSE || l->kind == SK_IF_TRUE)
                COND(l)->target->refs--;
            unlink_stmt(l);
            if (l == j)
                return;
            l = s;
        }
    }
    y = j->next;
    x = s->next;
    p = l->prev;
    p->next = x;
    x->prev = p;
    s->next = y;
    y->prev = s;
    j->next = l;
    l->prev = j;
    unlink_stmt(j);
    unlink_stmt(l);
}

static void near shortcut_jump_to_jump(StmtCond *c, StmtJump *j)
{
    Stmt *n;

    n = next_real_stmt((Stmt *)j);
    if (n != 0 && c->target == LAB(n)) {
        LAB(n)->refs--;
        c->target = j->target;
        c->target->refs++;
        c->kind = c->kind == SK_IF_TRUE ? SK_IF_FALSE : SK_IF_TRUE;
        unlink_stmt((Stmt *)j);
    }
}

static void near retarget_jump(StmtJump *j, StmtJump *via)
{
    label_remove_user(j);
    j->target = via->target;
    label_add_user(j);
    jumps_changed = 1;
}

static void near retarget_jump_nolink(StmtCond *c, StmtJump *j)
{
    c->target->refs--;
    c->target = j->target;
    if (c->target != 0)
        c->target->refs++;
    jumps_changed = 1;
}

void unlink_stmt(Stmt *s)
{
    if (s == fn_stmt_list)
        fn_stmt_list = s->next;
    if (s == fn_stmt_last)
        fn_stmt_last = s->prev;
    if (s->kind == SK_JUMP)
        label_remove_user(JMP(s));
    if (s->prev != 0)
        s->prev->next = s->next;
    if (s->next != 0)
        s->next->prev = s->prev;
    jumps_changed = 1;
}

static void near insert_stmt_after(Stmt *s, Stmt *after)
{
    if (after == 0) {
        fn_stmt_list->prev = s;
        s->next = fn_stmt_list;
        fn_stmt_list = s;
    } else {
        after->next->prev = s;
        s->next = after->next;
        after->next = s;
    }
    s->prev = after;
    jumps_changed = 1;
}

static Stmt *near next_real_stmt(Stmt *s)
{
    for (;;) {
        s = s->next;
        if (s == 0)
            break;
        switch (s->kind) {
        case SK_SCOPE_BEGIN:
        case SK_SCOPE_END:
        case 10:
        case 11:
            continue;
        }
        break;
    }
    return s;
}

static Stmt *near prev_real_stmt(Stmt *s)
{
    for (;;) {
        s = s->prev;
        if (s == 0)
            break;
        switch (s->kind) {
        case SK_SCOPE_BEGIN:
        case SK_SCOPE_END:
        case 10:
        case 11:
            continue;
        }
        break;
    }
    return s;
}
