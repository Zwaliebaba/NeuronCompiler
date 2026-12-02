/* expr.c - expression parser (segment 2ef5).
 *
 * parse_unary_expr reads a primary expression with its prefix operators and postfix suffixes;
 * parse_binary_expr climbs the operator precedence table (binop_prec, binop_op, prec_assoc), with ?:
 * handled inline. parse_expression, parse_type_name and parse_constant_expr are the entry points. */

#include "tcc.h"

/* Binary operator precedence by token; 0 = not a binary operator. */
char binop_prec[40] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    13, 13, 14, 14, 14, 9, 7, 8, 12, 12, 3, 0, 5, 6, 10, 10, 11, 11, 11, 11
};

/* The NodeOp each binary operator token builds. */
char binop_op[40] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0x38, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1f, 0x20, 0x21, 0x1d, 0x1e,
    0x0d, 0x0e, 0x0f, 0x10, 0x11, 0x14, 0x15, 0x16, 0x12, 0x13, 0x30, 0x31, 0x33, 0x32, 0x22, 0x23, 0x25, 0x24, 0x27, 0x26
};

/* Associativity by precedence: 1 = left to right, 2 = right to left. */
char prec_assoc[16] = { 0, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 };

static Node *near parse_binary_expr(int prec, char *name, int stop, int op, int flag);

static Node *near parse_unary_expr(char *name, int flag)
{
    Node *n;
    Node *n2;
    int len;
    char *id;
    Type *t;
    int i;

    cur_line_num = source_line;
    if (name == 0) {
        switch (cur_token) {
        case TOK_STAR:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n = build_expr(OP_DEREF, n, 0);
            break;
        case TOK_AMP:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n = build_expr(OP_ADDR, n, 0);
            break;
        case TOK_MINUS:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n = build_expr(OP_NEG, n, 0);
            break;
        case TOK_PLUS:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n != 0)
                break;
            return 0;
        case TOK_NOT:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n = build_expr(OP_NOT, n, 0);
            break;
        case TOK_TILDE:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n = build_expr(OP_COMPL, n, 0);
            break;
        case TOK_INC:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n2 = make_int_const(type_int, 1L);
            n = build_expr(OP_ADD_ASG, n, n2);
            break;
        case TOK_DEC:
            next_token();
            n = parse_unary_expr(0, flag);
            if (n == 0)
                return 0;
            n2 = make_int_const(type_int, 1L);
            n = build_expr(OP_SUB_ASG, n, n2);
            break;
        case TOK_SIZEOF:
            if (next_token() == TOK_LPAREN) {
                if (is_decl_specifier_start(next_token())) {
                    t = parse_type_name();
                    if (t == 0)
                        return 0;
                    token_value = (unsigned)type_sizeof(t);
                    if (token_value == 0)
                        error(0x5e);
                    n = make_int_const(basic_type(TK_UINT, 0), token_value);
                    break;
                }
                n2 = parse_binary_expr(0, 0, 0, 0, 0);
                if (n2 == 0)
                    return 0;
                if (cur_token != TOK_RPAREN) {
                    syntax_error_recover(0x3b);
                    return 0;
                }
                next_token();
            } else {
                n2 = parse_unary_expr(0, flag);
                if (n2 == 0)
                    return 0;
            }
            if (n2->op == OP_ADDR && (n2->u.b.left->kind == TK_ARRAY || n2->u.b.left->kind == TK_KIND_11))
                t = n2->u.b.left->type;
            else
                t = n2->type;
            token_value = (unsigned)type_sizeof(t);
            if (token_value == 0)
                error(0x5e);
            n = make_int_const(basic_type(TK_UINT, 0), token_value);
            break;
        case TOK_LPAREN:
            if (is_decl_specifier_start(next_token())) {
                t = parse_type_name();
                if (t == 0)
                    return 0;
                n = parse_unary_expr(0, flag);
                if (n == 0)
                    return 0;
                n = convert_expr(n, t, 1, 0, 0);
                break;
            }
            n = parse_binary_expr(0, 0, 0, 0, 1);
            if (n == 0)
                return 0;
            if (cur_token == TOK_RPAREN) {
                next_token();
                break;
            }
            syntax_error_recover(0x3b);
            return 0;
        case TOK_ELLIPSIS:
            if (cur_scope == 0)
                error(0x65);
            n = make_int_leaf(OP_VARARGS, type_int, 0);
            n = build_expr(OP_ADDR, n, 0);
            next_token();
            break;
        case TOK_IDENT:
            id = (char *)token_value;
            if (next_token() == TOK_LPAREN && lookup_symbol(id) == 0) {
                if (warning_switches[29] == 0)
                    warning(0xbd, id);
                i = 0;
                if (opt_pascal)
                    i = 0x80;
                if (large_code)
                    i |= 0x100;
                check_redeclaration(id, 2, ty_int_func, i);
            }
            n = expr_identifier(id);
            break;
        case TOK_INTCONST:
            n = make_int_const(basic_type(token_kind, 0), token_value);
            next_token();
            break;
        case TOK_FLOATCONST:
            n = make_float_const((char *)&token_value, token_kind);
            next_token();
            break;
        case TOK_STRING:
            backend.select_segment3();
            i = segment_lens[SEG_STRING];
            len = 0;
            do {
                read_string_literal(flag);
                len += (int)token_value;
            } while (next_token() == TOK_STRING);
            if (flag)
                data_emit_byte(0);
            if (opt_merge_strings)
                i = merge_string_literal(i);
            t = make_array_type(len + 1, type_char, 0);
            n = make_global_ref(t, &seg_symbol[SEG_STRING]);
            n->u.s.val = i;
            n = make_node(OP_ADDR, make_pointer_type(type_char, 0), n, 0);
            break;
        default:
            syntax_error_recover(0x3b);
            return 0;
        }
    } else {
        if (cur_token == TOK_LPAREN && lookup_symbol(name) == 0) {
            if (warning_switches[29] == 0)
                warning(0xbd, name);
            i = 0;
            if (opt_pascal)
                i = 0x80;
            if (large_code)
                i |= 0x100;
            check_redeclaration(name, 2, ty_int_func, i);
        }
        n = expr_identifier(name);
    }
    for (;;) {
        switch (cur_token) {
        case TOK_INC:
            n = build_expr(OP_POSTINC, n, 0);
            break;
        case TOK_DEC:
            n = build_expr(OP_POSTDEC, n, 0);
            break;
        case TOK_LBRACKET:
            next_token();
            n2 = parse_binary_expr(0, 0, 0, 0, 1);
            if (n2 == 0)
                return 0;
            if (cur_token != TOK_RBRACKET) {
                syntax_error_recover(0x71);
                return 0;
            }
            n = build_array_index(n, n2);
            break;
        case TOK_LPAREN:
            if (next_token() == TOK_RPAREN)
                n2 = 0;
            else {
                n2 = parse_binary_expr(0, 0, 1, 0, 1);
                if (n2 == 0)
                    return 0;
                if (cur_token != TOK_RPAREN) {
                    syntax_error_recover(0x72);
                    return 0;
                }
            }
            cur_line_num = source_line;
            n = build_call_expr(n, n2);
            break;
        case TOK_DOT:
            if (next_token() != TOK_IDENT) {
                syntax_error_recover(0x73);
                return 0;
            }
            cur_line_num = source_line;
            if (n->kind == TK_NONE)
                break;
            if (n->kind != TK_STRUCT) {
                error(0x4c);
                n = new_null_node();
                break;
            }
            if (n->op == OP_CALL)
                n = make_node(OP_ADDR, make_pointer_type_temp(n->type, 0), n, 0);
            else
                n = build_expr(OP_ADDR, n, 0);
member:
            n = build_member_access(n, (char *)token_value);
            break;
        case TOK_ARROW:
            if (next_token() != TOK_IDENT) {
                syntax_error_recover(0x74);
                return 0;
            }
            cur_line_num = source_line;
            if (n->kind == TK_NONE)
                break;
            if ((type_kind_flags[n->kind - 1] & 0x14) && n->type->base->kind == TK_STRUCT)
                goto member;
            error(0x4f);
            n = new_null_node();
            break;
        default:
            return n;
        }
        next_token();
    }
}

Node *parse_expression(char *name, int mode)
{
    return parse_binary_expr(0, name, mode, 0, 1);
}

static Node *near parse_binary_expr(int prec, char *name, int stop, int op, int flag)
{
    Node *left;
    Node *rhs;
    Node *rhs2;
    int assoc;
    int line;
    int bop;
    int p;

    if ((char near *)_SP < (char *)stack_limit)
        fatal(6);
    left = parse_unary_expr(name, flag);
    if (left == 0)
        return 0;
    assoc = prec_assoc[prec];
    for (;;) {
        if (cur_token > TOK_GE)
            break;
        if (stop == 4 && cur_token == TOK_NEWLINE)
            break;
        if (stop == 2 && cur_token == TOK_COMMA)
            break;
        if (stop == 3 && cur_token == TOK_COLON)
            break;
        p = binop_prec[cur_token];
        if (p == 0)
            break;
        bop = binop_op[cur_token];
        cur_line_num = line = source_line;
        if (bop != op && prec >= 7 && p >= 7
            && ((prec <= 12 && p <= 12) || (prec == 13 && p == 12) || (prec == 12 && p == 13)))
            warning(0xb5);
        if (prec > p)
            break;
        if (prec == p && assoc == 1)
            break;
        if (bop == OP_COND) {
            next_token();
            rhs = parse_binary_expr(0, 0, 3, 0, flag);
            if (rhs == 0)
                return 0;
            if (cur_token != TOK_COLON) {
                syntax_error_recover(0x3b);
                return 0;
            }
            next_token();
            rhs2 = parse_binary_expr(binop_prec[TOK_QUESTION], 0, stop, 0, flag);
            if (rhs2 == 0)
                return 0;
            cur_line_num = line;
            rhs = build_expr(OP_COLON, rhs, rhs2);
            left = build_expr(OP_COND, left, rhs);
        } else {
            next_token();
            rhs = parse_binary_expr(p, 0, stop, bop, flag);
            if (rhs == 0)
                return 0;
            cur_line_num = line;
            if (bop == OP_COMMA) {
                if (stop == 1)
                    left = make_node(OP_ARGLIST, type_int, left, rhs);
                else
                    left = make_node(OP_COMMA, rhs->type, left, rhs);
            } else
                left = build_expr(bop, left, rhs);
        }
    }
    return left;
}

Type *parse_type_name(void)
{
    Type *t;
    Declarator *d;

    t = parse_decl_specifiers();
    if (dcl_scs != 0)
        error(0x8c);
    if (t == 0)
        return 0;
    d = parse_abstract_declarator();
    if (d == 0)
        return 0;
    if (cur_token != TOK_RPAREN) {
        syntax_error_recover(0x3b);
        return 0;
    }
    next_token();
    return build_declarator_type(d, t);
}

int parse_constant_expr(int mode)
{
    Node *n;

    switch (mode) {
    case 1:
        n = parse_binary_expr(0, 0, 0, 0, 1);
        if (cur_token != TOK_RBRACKET) {
            syntax_error_recover(0x76);
            return 0;
        }
        next_token();
        break;
    case 2:
        n = parse_binary_expr(0, 0, 2, 0, 1);
        if (cur_token != TOK_COMMA && cur_token != TOK_SEMI) {
            syntax_error_recover(0x77);
            return 0;
        }
        break;
    case 4:
        n = parse_binary_expr(0, 0, 2, 0, 1);
        if (cur_token != TOK_COMMA && cur_token != TOK_RBRACE) {
            syntax_error_recover(0x60);
            return 0;
        }
        break;
    case 5:
        line_mode_on = 1;
        next_token();
        n = parse_binary_expr(0, 0, 4, 0, 1);
        line_mode_on = 0;
        if (cur_token != TOK_NEWLINE) {
            error(0x3b);
            token_value = 0;
            return 0;
        }
        break;
    case 3:
        n = parse_binary_expr(0, 0, 3, 0, 1);
        if (cur_token != TOK_COLON) {
            error(0x78);
            token_value = 0;
            return 1;
        }
        break;
    }
    n = fold_tree(n);
    if (n->kind != TK_NONE) {
        if (n->op == OP_ICONST) {
            token_value = n->u.ival;
            return 1;
        }
        error(0x79);
    }
    token_value = 0;
    return 1;
}
