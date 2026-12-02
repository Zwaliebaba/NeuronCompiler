/* initzr.c - parsing of initializers (TCC.EXE code segment 2a2e).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

static void near init_emit_byte(int value);

/* Parses the initializer of an object of the given type and emits its bytes into the data segment.
 * offset is the member's byte offset (bit-fields); outermost is 1 for the declarator itself, where
 * an array without a size gets its size from the initializer. Returns the (completed) type, 0 on error. */
static Type *near parse_initializer(Type *type, int offset, int outermost)
{
    Node *e;
    Tag *tag;
    Member *m;
    int braced;
    unsigned limit;
    int seen;
    int bits;
    unsigned n;
    int align;

    if (cur_token == TOK_LBRACE) {
        braced = 1;
        seen = 0;
        next_token();
    } else
        braced = 0;

    switch (type->kind) {
    case TK_ARRAY:
        if (type->dim == 0)
            limit = 32000;
        else
            limit = type->dim;
        if ((type->base->kind == TK_CHAR || type->base->kind == TK_UCHAR) && cur_token == TOK_STRING) {
            n = 0;
            do {
                read_string_literal(1);
                n += (unsigned)token_value;
            } while (next_token() == TOK_STRING);
            seen = 1;
            if (type->dim == 0) {
                data_emit_byte(0);
                n++;
            }
            if (n > limit) {
                error(0x96);            /* Too many initializers */
                limit = 32000;
            }
            if (braced) {
                if (cur_token != TOK_RBRACE) {
                    syntax_error_recover(0x97);
                    return 0;
                }
                next_token();
            }
        } else if (!braced) {
            if (outermost) {
                syntax_error_recover(0x97);
                return 0;
            }
            seen = 1;
            n = 0;
            while (n < limit) {
                if (parse_initializer(type->base, 0, 0) == 0)
                    return 0;
                if (cur_token != TOK_COMMA && cur_token != TOK_SEMI && cur_token != TOK_RBRACE) {
                    syntax_error_recover(0x97);
                    return 0;
                }
                n++;
                if (cur_token == TOK_COMMA && n < limit)
                    next_token();
                if (cur_token == TOK_RBRACE || cur_token == TOK_SEMI)
                    break;
            }
        } else {
            n = 0;
            while (cur_token != TOK_RBRACE) {
                if (n >= limit) {
                    error(0x96);
                    limit = 32000;
                }
                seen = 1;
                if (parse_initializer(type->base, 0, 0) == 0)
                    return 0;
                if (cur_token != TOK_COMMA && cur_token != TOK_RBRACE) {
                    syntax_error_recover(0x97);
                    return 0;
                }
                if (cur_token == TOK_COMMA)
                    next_token();
                n++;
            }
            next_token();
        }
        if (!seen)
            error(0x97);
        if (type->dim == 0) {
            if (!outermost)
                error(0x5e);
            else
                type = make_array_type(n, type->base, (unsigned char)type->flags);
        } else if (type->dim > n)
            (*backend.define_symbol)(type_sizeof(type->base) * (type->dim - n));
        break;

    case TK_STRUCT:
        tag = type->tag;
        m = tag->members;
        init_bits_value = 0;
        init_bits_pending = 0;
        if (tag->kind == 2) {
            if (parse_initializer(m->type, 0, 0) == 0)
                return 0;
            seen = 1;
            if (cur_token != TOK_COMMA && cur_token != TOK_SEMI && cur_token != TOK_RBRACE) {
                syntax_error_recover(0x97);
                return 0;
            }
            n = type_sizeof(m->type);
            if (braced) {
                if (cur_token != TOK_RBRACE) {
                    syntax_error_recover(0x97);
                    return 0;
                }
                next_token();
            }
        } else if (!braced) {
            if (outermost) {
                syntax_error_recover(0x97);
                return 0;
            }
            seen = 1;
            n = 0;
            while (m) {
                if (init_bits_pending) {
                    while (m->offset != init_offset) {
                        init_emit_byte(init_bits_value);
                        init_bits_value >>= 8;
                        init_offset++;
                        n++;
                    }
                    if (init_bits_value == 0)
                        init_bits_pending = 0;
                }
                align = type_alignment(m->type);
                if (opt_word_align && align > 1 && n % align) {
                    (*backend.align)(align);
                    n += align - n % align;
                }
                if (parse_initializer(m->type, m->offset, 0) == 0)
                    return 0;
                if (cur_token != TOK_COMMA && cur_token != TOK_SEMI && cur_token != TOK_RBRACE) {
                    syntax_error_recover(0x97);
                    return 0;
                }
                n += type_sizeof(m->type);
                if (cur_token == TOK_COMMA && m->next)
                    next_token();
                if (cur_token == TOK_SEMI || cur_token == TOK_RBRACE)
                    break;
                m = m->next;
            }
        } else {
            n = 0;
            while (cur_token != TOK_RBRACE && m) {
                seen = 1;
                if (init_bits_pending) {
                    while (m->offset > init_offset) {
                        init_emit_byte(init_bits_value);
                        init_bits_value >>= 8;
                        init_offset++;
                        n++;
                    }
                    if (init_bits_value == 0)
                        init_bits_pending = 0;
                }
                align = type_alignment(m->type);
                if (opt_word_align && align > 1 && n % align) {
                    (*backend.align)(align);
                    n += align - n % align;
                }
                if (parse_initializer(m->type, m->offset, 0) == 0)
                    return 0;
                if (cur_token != TOK_COMMA && cur_token != TOK_RBRACE) {
                    syntax_error_recover(0x97);
                    return 0;
                }
                if (cur_token == TOK_COMMA)
                    next_token();
                n += type_sizeof(m->type);
                m = m->next;
            }
            if (cur_token != TOK_RBRACE) {
                syntax_error_recover(0x96);
                return 0;
            }
            next_token();
        }
        if (!seen)
            error(0x97);
        if (init_bits_pending) {
            while (init_bits_value) {
                init_emit_byte(init_bits_value);
                init_bits_value >>= 8;
                n++;
            }
            init_bits_pending = 0;
        }
        if (tag->size > n)
            (*backend.define_symbol)(tag->size - n);
        break;

    case TK_BITFIELD:
        e = parse_expression(0, 2);
        if (e == 0)
            return 0;
        e = convert_expr(e, type->base, 0, 0x6b, 0xa4);
        if (!init_bits_pending)
            init_bits_value = 0;
        init_bits_pending = 1;
        if (e->op != OP_ICONST)
            error(0x95);            /* Illegal initialization */
        bits = ((1 << type->dim) - 1) & (int)e->u.ival;
        init_bits_value += bits << type->bitpos;
        init_offset = offset;
        if (braced) {
            if (cur_token != TOK_RBRACE) {
                syntax_error_recover(0x97);
                return 0;
            }
            next_token();
        }
        break;

    case TK_KIND_F:
    case TK_KIND_11:
        error(0x95);
        break;

    default:
        e = parse_expression(0, 2);
        if (e == 0)
            return 0;
        e = convert_expr(e, type, 0, 0x6b, 0xa4);
        if (e->kind > 2)
            (*backend.begin_data_segment)();
        emit_static_initializer(e);
        if (braced) {
            if (cur_token != TOK_RBRACE) {
                syntax_error_recover(0x97);
                return 0;
            }
            next_token();
        }
    }
    return type;
}

static void near init_emit_byte(int value)
{
    (*backend.begin_data_segment)();
    (*backend.emit_byte)(value);
}

/* Skips the '=' and parses the initializer of a declared object. */
Type *parse_static_initializer(Type *type)
{
    if (cur_token == TOK_ASSIGN)
        next_token();
    return parse_initializer(type, 0, 1);
}

/* Initializer of an auto variable: an aggregate is emitted as static data and copied in
 * (OP_ASSIGN of the OP_AUTO from d@, plus OP_34 with the size for arrays); a scalar becomes an
 * assignment expression statement. */
void parse_local_initializer(Symbol *sym)
{
    Node *e;
    Node *lhs;
    Type *t;
    int file;
    int line;
    register unsigned off;

    t = sym->type;
    file = token_file;
    line = token_line;
    if (cur_token == TOK_ASSIGN)
        next_token();
    if ((cur_token == TOK_LBRACE || cur_token == TOK_STRING) && (t->kind == TK_ARRAY || t->kind == TK_STRUCT)) {
        (*backend.begin_data_segment)();
        (*backend.align)(type_alignment(t));
        off = seg_size[SEG_DATA];
        t = parse_static_initializer(t);
        if (t != 0)
            sym->type = t;
        else
            t = sym->type;
        sym->flags |= 0x32;
        e = make_global_ref(t, &seg_symbol[SEG_DATA]);
        e->u.s.val = off;
        lhs = make_sym_leaf(OP_AUTO, t, sym);
        e = make_node(OP_ASSIGN, t, lhs, e);
        if (t->kind == TK_ARRAY) {
            lhs = make_int_const(type_int, (unsigned)type_sizeof(t));
            e = make_node(OP_34, t, e, lhs);
        }
        stmt_expr(e, 0, 0, 0, 0);
    } else {
        if (cur_token == TOK_LBRACE) {
            next_token();
            e = parse_expression(0, 2);
            if (cur_token != TOK_RBRACE)
                syntax_error_recover(0x97);
            else
                next_token();
        } else
            e = parse_expression(0, 2);
        lhs = make_sym_leaf(OP_AUTO, t, sym);
        e = build_init_assign(lhs, e);
        stmt_expr(e, file, line, token_file, token_line);
    }
}
