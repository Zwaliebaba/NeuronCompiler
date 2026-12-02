/* lower.c - statement-list code generation driver and expression-tree lowering (TCC.EXE code segment 23da).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:5012-501B, laid out by TCC in identifier-hash order */
struct Symbol *stklen_sym;               /* 5012 */
unsigned param_offset;                   /* 5016 */
char unused_5018_x[4];                   /* 5018: unreferenced */

int cdecl __abs__(int x);               /* stdlib.h: abs is the in-line function */
#define abs(x) __abs__(x)
#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

static void near gen_line_markers(StmtExpr *s);
static void near gen_switch(StmtSwitch *sw);
static int near node_reg_need(Node *n);

void gen_stmt_list(Stmt *list)
{
    Stmt *s;
    Node *e;

    if (!opt_asm_output) {
        for (s = list; s; s = s->next)
            if (s->kind == SK_LABEL)
                ((Label *)s)->user_next = xalloc(2);
    }
    while (list) {
        poll_ctrl_break();
        if (debug_gen_trace.bytes[0])
            printf("gen %lx(%d)\n", list, list->kind);
        switch (list->kind) {
        case SK_ASM:
            gen_line_markers((StmtExpr *)list);
            backend.inline_text(&((StmtAsm *)list)->text, list->sub);
            break;
        case SK_EXPR:
            regalloc_free_values();
            e = ((StmtExpr *)list)->expr;
            lower_tree(&e);
            gen_line_markers((StmtExpr *)list);
            gen_expr_root(e);
            break;
        case SK_RETURN:
            regalloc_free_values();
            e = ((StmtExpr *)list)->expr;
            lower_tree(&e);
            gen_line_markers((StmtExpr *)list);
            gen_return_value(e);
            break;
        case SK_SCOPE_BEGIN:
            code_marker_d(((StmtScope *)list)->scope);
            break;
        case SK_SCOPE_END:
            code_marker_e(((StmtScope *)list)->scope);
            break;
        case SK_LABEL:
            code_label((Label *)list);
            break;
        case SK_JUMP:
            code_line_marker((char)list->sub, ((StmtJump *)list)->line);
            code_jump(((StmtJump *)list)->target);
            break;
        case SK_IF_TRUE:
            regalloc_free_values();
            e = ((StmtCond *)list)->cond;
            lower_tree(&e);
            gen_line_markers((StmtExpr *)list);
            gen_branch_true(e, ((StmtCond *)list)->target);
            break;
        case SK_IF_FALSE:
            regalloc_free_values();
            e = ((StmtCond *)list)->cond;
            lower_tree(&e);
            gen_line_markers((StmtExpr *)list);
            gen_branch_false(e, ((StmtCond *)list)->target);
            break;
        case SK_SWITCH:
            gen_switch((StmtSwitch *)list);
            lower_tree(&((StmtSwitch *)list)->expr);
            gen_line_markers((StmtExpr *)list);
            gen_switch_code((StmtSwitch *)list);
            break;
        }
        list = list->next;
    }
}

static void near gen_line_markers(StmtExpr *s)
{
    if (s->file)
        code_line_marker(s->file, s->line);
    if (s->end_file && s->end_file == s->file && s->end_line != s->line)
        code_line_marker(s->end_file, s->end_line);
}

static void near gen_switch(StmtSwitch *sw)
{
    SwitchCase *tmp;
    SwitchCase *tab[257];
    SwitchCase *c;
    int i;
    int j;

    i = 0;
    for (c = sw->cases; c; c = c->next, i++)
        tab[i] = c;
    for (i = 0; i < sw->ncases; i++)
        for (j = i + 1; j < sw->ncases; j++)
            if (tab[i]->value > tab[j]->value) {
                tmp = tab[i];
                tab[i] = tab[j];
                tab[j] = tmp;
            }
    for (i = sw->ncases, c = 0; i; i--) {
        tab[i - 1]->next = c;
        c = tab[i - 1];
    }
    sw->cases = c;
    sw->prev = (Stmt *)tab[sw->ncases - 1];
}

void gen_expr_discard(Node *n)
{
    for (;;) {
        if (n == 0)
            return;
        if (n->op == OP_REGVAR) {
            release_operand(n);
            return;
        }
        if (!gen_expr_node(&n, -1)) {
            fatal(0);
            return;
        }
    }
}

Node *gen_value(Node *n, int mask)
{
    for (;;) {
        if (node_in_reg_class(n, mask))
            return n;
        if (n == 0 || !gen_expr_node(&n, mask))
            break;
    }
    fatal(0);
    return n;
}

void lower_tree(Node **pn)
{
    Node *n;
    Symbol *sym;
    int need;
    int lneed;
    int rneed;
    int rdepth;
    int t;
    Node *c;
    Node *l;
    int ldepth;
    int bits;

    n = *pn;
    if (n->kind == TK_STRUCT) {
        switch (n->op) {
        case OP_AUTO:
            n->u.s.val += n->u.s.sym->offset;
            return;
        case OP_GLOBAL:
            sym = n->u.s.sym;
            if (sym->sclass != 4)
                return;
            n->u.s.sym = sym->segkind == 2 ? &seg_symbol[SEG_DATA] : &seg_symbol[SEG_BSS];
        add_offset:
            n->u.s.val += sym->offset;
            return;
        default:
            if (n->u.b.right)
                lower_tree(&n->u.b.right);
        case OP_DEREF:
            lower_tree(&n->u.b.left);
            return;
        }
    }
    n->kind = machine_kind[n->kind];
    OPND_FLAGS(n) = n->type->flags;
    OPND_SEG(n) = 0;
    OPND_MODE(n) = 0;
    switch (n->op) {
    case OP_ICONST:
    case OP_FCONST:
        return;
    case OP_REGVAR:
        fix_reg_operand_class(n);
        return;
    case OP_VARARGS:
        n->op = 8;
        n->u.s.val += param_bytes + param_offset;
        return;
    case OP_AUTO:
        sym = n->u.s.sym;
        if (!(sym->flags & 0x80))
            goto add_offset;
        n->op = 5;
        n->u.s.val = reg_var_register(sym->uses);
        return;
    case OP_GLOBAL:
        sym = n->u.s.sym;
        if (sym->sclass == 4) {
            n->u.s.sym = sym->segkind == 2 ? &seg_symbol[SEG_DATA] : &seg_symbol[SEG_BSS];
            n->u.s.val += sym->offset;
        }
        if (symbol_is_near(n))
            OPND_MODE(n) = 1;
        return;
    case OP_BITFIELD:
        l = n->u.bf.obj;
        if (!(type_kind_flags[n->kind - 1] & 0x20)) {
            bits = 16 - (n->u.bf.pos + n->u.bf.width);
            l->kind = TK_INT;
            if (bits) {
                c = make_int_const(type_int, bits);
                c->kind = TK_UCHAR;
                l = make_node(OP_SHL, type_int, l, c);
            }
            bits = 16 - n->u.bf.width;
            if (bits) {
                c = make_int_const(type_int, bits);
                c->kind = TK_UCHAR;
                l = make_node(OP_SHR, type_int, l, c);
                l->kind = machine_kind[TK_INT];
            }
            n = l;
        } else {
            bits = (1 << n->u.bf.width) - 1;
            l->kind = TK_INT;
            if (n->u.bf.pos) {
                c = make_int_const(type_int, n->u.bf.pos);
                c->kind = TK_UCHAR;
                l = make_node(OP_SHR, basic_type(TK_USHORT, 0), l, c);
            }
            c = make_int_const(type_int, bits);
            n = make_node(OP_AND, basic_type(TK_USHORT, 0), l, c);
        }
        *pn = n;
        break;
    case OP_ASSIGN:
    case OP_POSTINC:
    case OP_POSTDEC:
        if (n->u.b.left->op != OP_BITFIELD)
            break;
        lower_tree(&n->u.b.right);
        l = n->u.b.left;
        lower_tree(&l->u.b.left);
        OPND_MODE(l) = -OPND_MODE(l->u.b.left);
        goto compute;
    case OP_COMMA:
        lower_tree(&n->u.b.left);
        lower_tree(&n->u.b.right);
        OPND_MODE(n) = OPND_MODE(n->u.b.right);
        return;
    case OP_37:
        lower_tree(&n->u.b.left);
        lower_tree(&n->u.b.right);
        OPND_MODE(n) = OPND_MODE(n->u.b.left);
        return;
    case OP_ADDR:
        lower_tree(&n->u.b.left);
        if (!is_simple_operand(n->u.b.left)) {
            OPND_MODE(n) = reg_need_table[OP_37][TK_INT - 1];
            return;
        }
        if (n->u.b.left->op == OP_AUTO || n->u.b.left->op == 8)
            OPND_MODE(n) = 1;
        else
            OPND_MODE(n) = 0;
        return;
    }
    lower_tree(&n->u.b.left);
    if (n->u.b.right)
        lower_tree(&n->u.b.right);
compute:
    need = node_reg_need(n);
    lneed = node_reg_need(n->u.b.left);
    ldepth = abs(OPND_MODE(n->u.b.left));
    if (n->op == OP_POSTINC || n->op == OP_POSTDEC)
        ldepth += need;
    OPND_SEG(n) = 0;
    if (n->op != OP_BITFIELD && n->u.b.right) {
        rneed = node_reg_need(n->u.b.right);
        rdepth = abs(OPND_MODE(n->u.b.right));
        t = min(rdepth + lneed, ldepth + rneed);
        t = max(need, t);
        t = max(ldepth, t);
        t = max(rdepth, t);
        OPND_MODE(n) = t;
        if (ldepth >= rdepth)
            goto check;
    } else
        OPND_MODE(n) = -max(need, ldepth);
    return;
check:
    if (ldepth != rdepth || n->op < OP_ASSIGN || n->op > OP_XOR_ASG)
        OPND_MODE(n) = -OPND_MODE(n);
}

static int near node_reg_need(Node *n)
{
    if (n->kind <= 14)
        return reg_need_table[n->op][n->kind - 1];
    return 4;
}

int tree_has_side_effects(Node *n)
{
    while (n) {
        switch (n->op) {
        default:
            if (n->u.b.right && tree_has_side_effects(n->u.b.right))
                return 1;
            n = n->u.b.left;
            break;
        case OP_ASSIGN: case OP_ADD_ASG: case OP_SUB_ASG: case OP_MUL_ASG: case OP_DIV_ASG: case OP_MOD_ASG:
        case OP_SHL_ASG: case OP_SHR_ASG: case OP_AND_ASG: case OP_OR_ASG: case OP_XOR_ASG:
        case OP_POSTINC: case OP_POSTDEC: case OP_CALL:
            return 1;
        case OP_BITFIELD:
            n = n->u.b.left;
            break;
        case OP_GLOBAL: case OP_ICONST: case OP_FCONST: case OP_REGVAR: case OP_LABEL: case OP_AUTO: case OP_VARARGS:
            return 0;
        }
    }
    return 0;
}
