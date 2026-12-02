/* genstmt.c - building the function's statement list: expression statements, conditional jumps,
 * labels, switch, scopes, inline asm text (TCC.EXE code segment 2212).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code and data bytes. */

#include "tcc.h"

/* _BSS 3420:500C-500D, laid out by TCC in identifier-hash order */
unsigned building_stmt_list;             /* 500C */

/* nonzero for the operators whose evaluation has an effect (no 'Code has no effect' warning) */
char op_has_effect[66] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
    1, 0, 1, 1, 1, 0, 1, 1, 1
};

int invert_relop_table[6] = { OP_NE, OP_EQ, OP_LE, OP_GE, OP_LT, OP_GT };
int swap_relop_table[6] = { OP_EQ, OP_NE, OP_LT, OP_GT, OP_LE, OP_GE };

static void near check_use_before_definition(Symbol *sym);
static int near gen_cond_jump_false(Node *cond, Label *target, int file, int line, int end_file, int end_line);
static void near stmt_append(Stmt *s);

static void near gen_expression_statement(Node *n)
{
    if (n->op == OP_COMMA)
        n = n->u.b.right;
    else if (n->op == OP_37)
        return;
    if (n->op == OP_35 && n->kind == 15)
        return;
    if (!op_has_effect[n->op])
        warning(0xb3);                          /* Code has no effect */
}

void mark_expr_uses(Node *n)
{
    Node *p;
    Symbol *sym;

    if (n == 0)
        return;
    cur_line_num = source_line;
    switch (n->op) {
    case OP_REGVAR:
        note_si_di_use(n->u.s.sym->offset);
    case OP_GLOBAL:
    case OP_AUTO:
        check_use_before_definition(n->u.s.sym);
        break;
    case OP_BITFIELD:
        mark_expr_uses(n->u.b.left);
        break;
    case OP_ASSIGN:
        p = n->u.b.left;
        if (p->op == OP_BITFIELD)
            p = p->u.b.left;
        sym = 0;
        if ((p->op == OP_AUTO || p->op == OP_REGVAR) && p->u.s.sym != 0) {
            sym = p->u.s.sym;
            p->u.s.sym = 0;
            if (sym->uses <= 0x1fff)
                sym->uses += loop_weight;
        }
        mark_expr_uses(n->u.b.left);
        mark_expr_uses(n->u.b.right);
        if (sym != 0) {
            sym->flags |= 2;
            p->u.s.sym = sym;
        }
        break;
    case OP_ADDR:
        if (n->type->base->kind >= 12 && n->type->base->kind <= 14)
            float_used = 1;
        p = n->u.b.left;
        if ((p->op == OP_GLOBAL || p->op == OP_AUTO) && p->u.s.sym != 0)
            p->u.s.sym->flags |= 0xb;
        mark_expr_uses(p);
        break;
    case OP_COMMA:
        gen_expression_statement(n->u.b.left);
    default:
        mark_expr_uses(n->u.b.left);
        mark_expr_uses(n->u.b.right);
    case OP_ICONST:
    case OP_FCONST:
    case OP_VARARGS:
        break;
    }
}

static void near check_use_before_definition(Symbol *sym)
{
    if (sym != 0) {
        if (!(sym->flags & 2))
            warning(0xaa, sym->name);           /* Possible use of '%s' before definition */
        sym->flags |= 1;
        if (sym->uses <= 0x1fff)
            sym->uses += loop_weight;
    }
}

void stmt_expr(Node *e, int file, int line, int end_file, int end_line)
{
    StmtExpr *s;

    e = fold_expression(e);
    gen_expression_statement(e);
    s = arena_alloc(sizeof(StmtExpr));
    s->kind = 0;
    mark_expr_uses(e);
    s->expr = e;
    s->file = file;
    s->line = line;
    s->end_file = end_file;
    s->end_line = end_line;
    stmt_append((Stmt *)s);
}

StmtExpr *make_deferred_expr_stmt(Node *e, int file, int line, int end_file, int end_line)
{
    StmtExpr *s;

    e = fold_expression(e);
    gen_expression_statement(e);
    s = arena_alloc(sizeof(StmtExpr));
    s->kind = 0;
    s->expr = e;
    s->file = file;
    s->line = line;
    if (file == 0)
        end_file = 0;
    s->end_file = end_file;
    s->end_line = end_line;
    return s;
}

void stmt_emit_deferred(StmtExpr *s, char *file_name)
{
    char *saved;

    saved = cur_file_name;
    cur_file_name = file_name;
    cur_line_num = s->line;
    mark_expr_uses(s->expr);
    cur_file_name = saved;
    stmt_append((Stmt *)s);
}

int stmt_if_false_jump(Node *cond, Label *target, int file, int line, int end_file, int end_line)
{
    cond = fold_tree(check_assignment_in_condition(cond));
    mark_expr_uses(cond);
    return gen_cond_jump_false(cond, target, file, line, end_file, end_line);
}

void cond_jump_false_simple(Node *cond, Label *target)
{
    gen_cond_jump_false(cond, target, 0, 0, 0, 0);
}

static int near gen_cond_jump_false(Node *cond, Label *target, int file, int line, int end_file, int end_line)
{
    StmtCond *s;
    Label *skip;

    switch (cond->op) {
    case OP_ICONST:
        if (cond->u.ival == 0) {
            stmt_jump(target, file, line);
            return -1;
        }
    case OP_ADDR:
        return 0;
    case OP_NOT:
        gen_cond_jump_true(cond->u.b.left, target, file, line, end_file, end_line);
        break;
    case OP_OROR:
        skip = building_stmt_list ? new_label() : new_label_with_buf();
        gen_cond_jump_true(cond->u.b.left, skip, file, line, end_file, end_line);
        cond_jump_false_simple(cond->u.b.right, target);
        stmt_label(skip);
        break;
    case OP_ANDAND:
        gen_cond_jump_false(cond->u.b.left, target, file, line, end_file, end_line);
        cond_jump_false_simple(cond->u.b.right, target);
        break;
    default:
        if (building_stmt_list == 0)
            gen_branch_false(cond, target);
        else {
            s = arena_alloc(sizeof(StmtCond));
            s->kind = 2;
            s->target = target;
            target->refs++;
            s->cond = cond;
            s->file = file;
            s->line = line;
            s->end_file = end_file;
            s->end_line = end_line;
            stmt_append((Stmt *)s);
        }
    }
    return 1;
}

int stmt_do_while_jump(Node *cond, Label *target, int file, int line, int end_file, int end_line)
{
    return gen_cond_jump_true(prepare_condition(cond), target, file, line, end_file, end_line);
}

Node *prepare_condition(Node *n)
{
    n = fold_tree(check_assignment_in_condition(n));
    mark_expr_uses(n);
    return n;
}

int gen_cond_jump_true(Node *cond, Label *target, int file, int line, int end_file, int end_line)
{
    Node *t;
    StmtCond *s;
    Label *skip;

    switch (cond->op) {
    case OP_ICONST:
        if (cond->u.ival == 0)
            return 0;
    case OP_ADDR:
        stmt_jump(target, file, line);
        return -1;
    case OP_NOT:
        gen_cond_jump_false(cond->u.b.left, target, file, line, end_file, end_line);
        break;
    case OP_ANDAND:
        skip = building_stmt_list ? new_label() : new_label_with_buf();
        gen_cond_jump_false(cond->u.b.left, skip, file, line, end_file, end_line);
        gen_cond_jump_true(cond->u.b.right, target, 0, 0, 0, 0);
        stmt_label(skip);
        break;
    case OP_OROR:
        gen_cond_jump_true(cond->u.b.left, target, file, line, end_file, end_line);
        gen_cond_jump_true(cond->u.b.right, target, 0, 0, 0, 0);
        break;
    case OP_EQ:
    case OP_NE:
    case OP_GT:
    case OP_LT:
    case OP_GE:
    case OP_LE:
        if (cond->u.b.left->op == OP_ICONST) {
            t = cond->u.b.right;
            cond->u.b.right = cond->u.b.left;
            cond->u.b.left = t;
            cond->op = swap_relop(cond->op);
        }
    default:
        if (building_stmt_list == 0)
            gen_branch_true(cond, target);
        else {
            s = arena_alloc(sizeof(StmtCond));
            s->kind = 1;
            s->target = target;
            target->refs++;
            s->cond = cond;
            s->file = file;
            s->line = line;
            s->end_file = end_file;
            s->end_line = end_line;
            stmt_append((Stmt *)s);
        }
    }
    return 1;
}

void stmt_return(Node *e, int file, int line, int end_file, int end_line)
{
    StmtExpr *s;

    e = fold_tree(e);
    s = arena_alloc(sizeof(StmtExpr));
    s->kind = 6;
    mark_expr_uses(e);
    s->expr = e;
    s->file = file;
    s->line = line;
    s->end_file = end_file;
    s->end_line = end_line;
    stmt_append((Stmt *)s);
}

void stmt_asm_text(char *text, int a2, unsigned char a3, int a4)
{
    StmtAsm *s;

    if (building_stmt_list == 0) {
        (*backend.begin_data_segment)();
        while (*text)
            out_putc(*text++);
        out_putc('\r');
        out_putc('\n');
    } else {
        func_has_asm = 1;
        s = arena_alloc(strlen(text) + sizeof(StmtAsm));
        s->kind = 7;
        s->file = a3;
        s->line = a4;
        s->end_file = 0;
        s->end_line = 0;
        s->sub = a2;
        strcpy(&s->text, text);
        stmt_append((Stmt *)s);
    }
}

StmtJump *stmt_jump(Label *target, int cond, int line)
{
    StmtJump *s;

    if (building_stmt_list == 0)
        code_jump(target);
    else {
        s = arena_alloc(sizeof(StmtJump));
        s->kind = 4;
        stmt_append((Stmt *)s);
        s->target = target;
        s->sub = cond;
        s->line = line;
        target->refs++;
        s->user_next = target->user_next;
        target->user_next = ((StmtJump *)target->user_next)->user_prev = s;
        s->user_prev = (StmtJump *)target;
    }
    return s;
}

static void near stmt_append(Stmt *s)
{
    s->prev = fn_stmt_last;
    if (fn_stmt_last != 0)
        fn_stmt_last->next = s;
    else
        fn_stmt_list = s;
    s->next = 0;
    fn_stmt_last = s;
}

void stmt_label(Label *label)
{
    if (label != 0) {
        if (building_stmt_list == 0)
            code_label(label);
        else
            stmt_append((Stmt *)label);
    }
}

void gen_function_body(struct StmtScope *scope, int file, int line)
{
    if (error_count == 0) {
        cur_line_num = source_line;
        if (opt_jump_opt)
            optimize_jumps();
        (*backend.begin_code_segment)();
        gen_function_prologue();
        building_stmt_list = 0;
        gen_stmt_list(fn_stmt_list);
        gen_function_epilogue(scope, file, line);
    }
}

void begin_function_body(int file, int line)
{
    func_line = line;
    func_file = file;
    fn_stmt_list = fn_stmt_last = 0;
    func_has_asm = 0;
    building_stmt_list = 1;
    regalloc_init();
}

StmtScope *stmt_scope_begin(Scope *scope)
{
    StmtScope *s;

    s = arena_alloc(sizeof(StmtScope));
    s->kind = 8;
    s->scope = scope;
    stmt_append((Stmt *)s);
    return s;
}

void stmt_scope_end(StmtScope *begin)
{
    Scope *sc;
    StmtScope *s;

    sc = begin->scope;
    if (sc->symbols == 0)
        unlink_stmt((Stmt *)begin);
    else {
        s = arena_alloc(sizeof(StmtScope));
        s->kind = 9;
        s->scope = sc;
        stmt_append((Stmt *)s);
    }
}

void stmt_switch_begin(Node *e, int file, int line, int end_file, int end_line)
{
    e = fold_tree(e);
    active_switch = arena_alloc(sizeof(StmtSwitch));
    active_switch->ncases = 0;
    active_switch->default_label = 0;
    active_switch->cases = 0;
    active_switch->kind = 3;
    active_switch->file = file;
    active_switch->line = line;
    active_switch->end_file = end_file;
    active_switch->end_line = end_line;
    mark_expr_uses(e);
    active_switch->expr = e;
    stmt_append((Stmt *)active_switch);
}

void stmt_switch_end(int *reach)
{
    SwitchCase *c;

    active_switch->default_label->refs++;
    for (c = active_switch->cases; c != 0; c = c->next)
        c->label->refs++;
}

int invert_relop(int op)
{
    return invert_relop_table[op - OP_EQ];
}

int swap_relop(int op)
{
    return swap_relop_table[op - OP_EQ];
}

int tree_uses_value(Node *n, int id)
{
    if (n == 0)
        return 0;
    switch (n->op) {
    case OP_GLOBAL:
    case OP_ICONST:
    case OP_FCONST:
    case OP_AUTO:
    case OP_08:
        return 0;
    case OP_REGVAR:
    case OP_LABEL:
    case 6:
        return n->u.s.val == id;
    case OP_BITFIELD:
        return tree_uses_value(n->u.b.left, id);
    default:
        return tree_uses_value(n->u.b.left, id) || tree_uses_value(n->u.b.right, id);
    }
}
