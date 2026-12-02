/* stmt.c - statement parser (segment 2c3f).
 *
 * parse_compound_statement reads a '{' ... '}' body: local declarations, then statements.
 * parse_statement reads one statement and hands it to the statement-list builders in genstmt.
 * Each takes or returns a "reachable" flag: nonzero when control can fall out of the statement. */

#include "tcc.h"

static void near parse_statement(int *reach);

int parse_compound_statement(int scoped)
{
    Scope *sc;
    int reach;
    struct StmtScope *ss;

    sc = cur_scope;
    ss = 0;
    if (is_decl_specifier_start(next_token())) {
        if (!scoped) {
            sc = arena_alloc(sizeof(Scope));
            setmem(sc, sizeof(Scope), 0);
            sc->outer = cur_scope;
            if (cur_scope != 0) {
                if (cur_scope->children != 0)
                    sc->sibling = cur_scope->children;
                cur_scope->children = sc;
            }
            cur_scope = sc;
            scoped = 1;
            if (opt_debug_info)
                ss = stmt_scope_begin(cur_scope);
        }
        do {
            parse_local_declaration();
            if (cur_token != TOK_SEMI)
                syntax_error_recover(0x8f);
        } while (is_decl_specifier_start(next_token()));
    }
    reach = 1;
    while (cur_token != TOK_RBRACE && cur_token != TOK_EOF) {
        unget_token();
        parse_statement(&reach);
        next_token();
    }
    cur_line = src_line;
    if (cur_token != TOK_RBRACE)
        error(0x7a);
    if (scoped) {
        cur_scope = sc->outer;
        check_block_scope_symbols(sc);
        if (ss != 0)
            stmt_scope_end(ss);
    }
    return reach;
}

/* Entering a loop: register-variable use weight *= 3. */
static void near loop_weight_enter(void)
{
    if (opt_speed && loop_weight <= 0x1fff)
        loop_weight *= 3;
}

/* Leaving a loop: use weight /= 3. */
static void near loop_weight_leave(void)
{
    if (loop_weight > 1)
        loop_weight /= 3;
}

static void near check_unreachable_code(int *reach)
{
    if (*reach == 0)
        warning(0xb2);          /* Unreachable code */
}

static void near parse_statement(int *reach)
{
    int line;
    int cfile2;
    Label *lab;
    Label *lab2;
    struct StmtExpr *deferred;
    Node *expr;
    Node *incr;
    LoopCtx ctx;
    struct StmtSwitch *saved_switch;
    struct SwitchCase *cs;
    char *name;
    char *what;
    char *fname;
    int file;
    int cline2;
    int cfile;
    int cline;
    int ifres;
    int saved;

again:
    poll_ctrl_break();
    name = 0;
    next_token();
    cur_line = src_line;
    file = token_file;
    line = token_line;
    switch (cur_token) {
    case TOK_CASE:
        *reach = 1;
        next_token();
        if (parse_constant_expr(3) == 0)
            return;
        lab = new_label();
        if (cur_switch == 0)
            error(0x7b);
        else if (cur_switch->ncases < 0x101) {
            for (cs = cur_switch->cases; cs != 0; cs = cs->next)
                if (cs->value == token_value) {
                    error(0x7c);
                    break;
                }
            if (cs != 0)
                goto again;
            cs = arena_alloc(sizeof(struct SwitchCase));
            cs->next = cur_switch->cases;
            cur_switch->cases = cs;
            cur_switch->ncases++;
            cs->label = lab;
            cs->value = token_value;
        } else
            error(0x7d);
        stmt_label(lab);
        goto again;

    case TOK_DEFAULT:
        *reach = 1;
        if (next_token() != TOK_COLON) {
            error(0x7e);
            unget_token();
            goto again;
        }
        if (cur_switch == 0) {
            error(0x7f);
            goto again;
        }
        if (cur_switch->default_label != 0) {
            error(0x80);
            goto again;
        }
        cur_switch->default_label = new_label();
        stmt_label(cur_switch->default_label);
        goto again;

    case TOK_RBRACE:
        unget_token();
    case TOK_EOF:
        error(0x8b);
        return;

    case TOK_ASM:
        check_unreachable_code(reach);
        asm_statement();
        return;

    case TOK_ELSE:
        error(0x81);
        goto again;

    case TOK_IF:
        check_unreachable_code(reach);
        what = "If";
        if (next_token() != TOK_LPAREN) {
            syntax_error_recover(0x82, what);
            return;
        }
        next_token();
        lab = new_label();
        expr = parse_expression(0, 0);
        if (expr == 0)
            return;
        ifres = stmt_if_false_jump(expr, lab, file, line, token_file, token_line);
        *reach = ifres >= 0;
        if (cur_token != TOK_RPAREN) {
            syntax_error_recover(0x83, what);
            return;
        }
        parse_statement(reach);
        file = token_file;
        line = token_line;
        if (next_token() == TOK_ELSE) {
            saved = *reach;
            if (ifres == 0)
                *reach = 0;
            else
                *reach = 1;
            lab2 = new_label();
            stmt_jump(lab2, file, line);
            stmt_label(lab);
            parse_statement(reach);
            stmt_label(lab2);
            if (ifres == 0)
                *reach = saved;
            else
                *reach |= saved;
            return;
        }
        if (ifres != 0)
            *reach = 1;
        unget_token();
        stmt_label(lab);
        return;

    case TOK_FOR:
        check_unreachable_code(reach);
        what = "For";
        if (next_token() != TOK_LPAREN) {
            syntax_error_recover(0x82, what);
            return;
        }
        if (next_token() != TOK_SEMI) {
            expr = parse_expression(0, 0);
            if (expr == 0)
                return;
            stmt_expr(expr, file, line, token_file, token_line);
            file = token_file;
            line = token_line;
            if (cur_token != TOK_SEMI) {
                syntax_error_recover(0x84, what);
                return;
            }
        } else
            file = 0;
        loop_weight_enter();
        if (next_token() != TOK_SEMI) {
            cfile2 = token_file;
            cline2 = token_line;
            if (line == cline2 && file == cfile2)
                cfile2 = 0;
            expr = parse_expression(0, 0);
            if (expr == 0)
                return;
            if (cur_token != TOK_SEMI) {
semi_err:
                syntax_error_recover(0x84, what);
                return;
            }
            if (cfile2 != 0) {
                cfile = token_file;
                cline = token_line;
            } else
                cfile = 0;
            expr = prepare_condition(expr);
        } else
            expr = 0;
        if (next_token() != TOK_RPAREN) {
            fname = cur_file_name;
            if (line != token_line || file != token_file) {
                file = token_file;
                line = token_line;
            } else
                file = 0;
            incr = parse_expression(0, 0);
            if (incr == 0)
                return;
            if (cur_token != TOK_RPAREN) {
                syntax_error_recover(0x83, what);
                return;
            }
            deferred = make_deferred_expr_stmt(incr, file, line, token_file, token_line);
        } else
            deferred = 0;
        ctx.prev = loop_ctx_stack;
        loop_ctx_stack = &ctx;
        ctx.break_label = new_label();
        ctx.continue_label = new_label();
        ctx.falls_through = 0;
        lab2 = new_label();
        if (expr != 0) {
            lab = new_label();
            stmt_jump(lab, 0, 0);
        }
        if (expr != 0 && expr->op == OP_ICONST && expr->u.ival == 0)
            *reach = 0;
        else
            stmt_label(lab2);
        parse_statement(reach);
        stmt_label(ctx.continue_label);
        if (deferred != 0)
            stmt_emit_deferred(deferred, fname);
        if (expr != 0) {
            stmt_label(lab);
            if (gen_cond_jump_true(expr, lab2, cfile2, cline2, cfile, cline) >= 0)
                ctx.falls_through = 1;
        } else
            stmt_jump(lab2, 0, 0);
        loop_weight_leave();
        *reach = ctx.falls_through;
        loop_ctx_stack = ctx.prev;
        stmt_label(ctx.break_label);
        return;

    case TOK_DO:
        check_unreachable_code(reach);
        what = "Do-while";
        ctx.prev = loop_ctx_stack;
        loop_ctx_stack = &ctx;
        ctx.continue_label = new_label();
        ctx.break_label = new_label();
        ctx.falls_through = 0;
        lab = new_label();
        stmt_label(lab);
        loop_weight_enter();
        *reach = 1;
        parse_statement(reach);
        if (next_token() != TOK_WHILE) {
            syntax_error_recover(0x85);
            return;
        }
        file = token_file;
        line = token_line;
        if (next_token() != TOK_LPAREN) {
            syntax_error_recover(0x82, what);
            return;
        }
        next_token();
        loop_ctx_stack = ctx.prev;
        stmt_label(ctx.continue_label);
        expr = parse_expression(0, 0);
        if (expr == 0)
            return;
        if (stmt_do_while_jump(expr, lab, file, line, token_file, token_line) >= 0)
            ctx.falls_through = 1;
        loop_weight_leave();
        *reach = ctx.falls_through;
        stmt_label(ctx.break_label);
        if (cur_token != TOK_RPAREN) {
            syntax_error_recover(0x83, what);
            return;
        }
        if (next_token() == TOK_SEMI)
            return;
        goto semi_err;

    case TOK_WHILE:
        check_unreachable_code(reach);
        what = "While";
        if (next_token() != TOK_LPAREN) {
            syntax_error_recover(0x82, what);
            return;
        }
        next_token();
        ctx.prev = loop_ctx_stack;
        loop_ctx_stack = &ctx;
        ctx.continue_label = new_label();
        ctx.break_label = new_label();
        ctx.falls_through = 0;
        *reach = 1;
        expr = parse_expression(0, 0);
        if (expr == 0)
            return;
        if (cur_token != TOK_RPAREN) {
            syntax_error_recover(0x83, what);
            return;
        }
        loop_weight_enter();
        cfile = token_file;
        cline = token_line;
        expr = prepare_condition(expr);
        lab2 = (Label *)stmt_jump(ctx.continue_label, 0, 0);
        lab = new_label();
        stmt_label(lab);
        parse_statement(reach);
        loop_weight_leave();
        if (token_line == line && token_file == file) {
            ((struct StmtJump *)lab2)->sub = file;
            ((struct StmtJump *)lab2)->line = line;
        }
        loop_ctx_stack = ctx.prev;
        stmt_label(ctx.continue_label);
        if (gen_cond_jump_true(expr, lab, file, line, cfile, cline) != 0)
            ctx.falls_through = 1;
        *reach = ctx.falls_through;
        stmt_label(ctx.break_label);
        return;

    case TOK_SWITCH:
        check_unreachable_code(reach);
        what = "Switch";
        if (next_token() != TOK_LPAREN) {
            syntax_error_recover(0x82, what);
            return;
        }
        next_token();
        expr = parse_expression(0, 0);
        if (expr == 0)
            return;
        expr = convert_expr(expr, type_int, 0, 0x6b, 0xa4);
        saved_switch = cur_switch;
        stmt_switch_begin(expr, file, line, token_file, token_line);
        if (cur_token != TOK_RPAREN) {
            syntax_error_recover(0x83, what);
            return;
        }
        ctx.break_label = new_label();
        if (loop_ctx_stack != 0)
            ctx.continue_label = loop_ctx_stack->continue_label;
        else
            ctx.continue_label = 0;
        ctx.prev = loop_ctx_stack;
        ctx.falls_through = 0;
        loop_ctx_stack = &ctx;
        *reach = 1;
        parse_statement(reach);
        if (cur_switch->default_label == 0) {
            cur_switch->default_label = new_label();
            stmt_label(cur_switch->default_label);
            *reach = 1;
        } else if (ctx.falls_through)
            *reach = 1;
        stmt_switch_end(reach);
        stmt_label(ctx.break_label);
        cur_switch = saved_switch;
        loop_ctx_stack = ctx.prev;
        return;

    case TOK_BREAK:
        check_unreachable_code(reach);
        if (next_token() != TOK_SEMI) {
            syntax_error_recover(0x84, "Break");
            return;
        }
        if (loop_ctx_stack == 0 || loop_ctx_stack->break_label == 0)
            error(0x88);
        else {
            stmt_jump(loop_ctx_stack->break_label, file, line);
            loop_ctx_stack->falls_through = 1;
        }
        *reach = 0;
        return;

    case TOK_CONTINUE:
        check_unreachable_code(reach);
        if (next_token() != TOK_SEMI) {
            syntax_error_recover(0x84, "Continue");
            return;
        }
        if (loop_ctx_stack == 0 || loop_ctx_stack->continue_label == 0)
            error(0x89);
        else
            stmt_jump(loop_ctx_stack->continue_label, file, line);
        *reach = 0;
        return;

    case TOK_RETURN:
        check_unreachable_code(reach);
        *reach = 0;
        if (next_token() != TOK_SEMI) {
            expr = parse_expression(0, 0);
            if (expr == 0)
                return;
            if (func_return_type->kind == TK_KIND_F)
                warning(0xad);
            else
                expr = convert_switch_selector(expr, func_return_type);
            if (struct_needs_hidden_return(expr->type)) {
                incr = make_global_ref(expr->type, &seg_symbol[SEG_BSS]);
                incr->u.s.val = func_static_base;
                expr = build_expr(0x17, incr, expr);
                stmt_expr(expr, file, line, token_file, token_line);
                expr = make_global_ref(expr->type, &seg_symbol[SEG_BSS]);
                expr->u.s.val = func_static_base;
            }
            stmt_return(expr, file, line, token_file, token_line);
            if (return_kinds == 1)
                warning(0xae);
            return_kinds = 2;
            if (cur_token != TOK_SEMI)
                syntax_error_recover(0x84, "Return");
        } else {
            if (func_return_type != type_int && func_return_type->kind != TK_KIND_F)
                warning(0xaf);
            else if (return_kinds == 2)
                warning(0xae);
            return_kinds = 1;
        }
        stmt_jump(return_label, 0, 0);
        return;

    case TOK_LBRACE:
        check_unreachable_code(reach);
        *reach = parse_compound_statement(0);
        return;

    case TOK_GOTO:
        check_unreachable_code(reach);
        if (next_token() != TOK_IDENT) {
            syntax_error_recover(0x8a);
            return;
        }
        stmt_jump(find_goto_label((char *)token_value), file, line);
        if (next_token() != TOK_SEMI)
            syntax_error_recover(0x84, "Goto");
        *reach = 0;
        return;

    case TOK_IDENT:
        name = (char *)token_value;
        if (next_token() == TOK_COLON) {
            stmt_label(define_label(name));
            *reach = 1;
            goto again;
        }
    default:
        check_unreachable_code(reach);
        expr = parse_expression(name, 0);
        if (expr == 0)
            return;
        stmt_expr(expr, file, line, token_file, token_line);
        if (cur_token != TOK_SEMI)
            syntax_error_recover(0x8b);
        *reach = 1;
    case TOK_SEMI:
        return;
    }
}
