/* decl.c - declarations: specifiers, struct/union/enum, declarations and function definitions
 * (TCC.EXE code segment 27cf).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:5050-508F, laid out by TCC in identifier-hash order */
struct Scope outer_func_scope;           /* 5050 */
struct Symbol *cur_func;                 /* 5066 */
char pad_506a[4];                        /* 506A: unreferenced */
GotoLabel *fn_lbls;                      /* 506E */
struct Label *exit_lbl;                  /* 5072 */
unsigned statics;                        /* 5076 */
unsigned frame_size;                     /* 5078 */
struct Type *fn_ret_type;                /* 507A */
unsigned char ret_kinds;                 /* 507E */
char func_flags;                         /* 507F */
unsigned param_bytes;                    /* 5080 */
unsigned reg_save_size;                  /* 5082 */
struct Stmt *fn_stmt_list;               /* 5084 */
struct Stmt *fn_stmt_last;               /* 5088 */
char spare_508c_s[2];                    /* 508C: unreferenced */
char regvar_count;                       /* 508E */
unsigned char prologue_style;            /* 508F */

static Type *near lookup_typedef_name(char *name);
static Tag *near parse_struct_union_specifier(int kind);
static void near parse_struct_union_body(Type *t, Tag *tag);
static Tag *near parse_enum_specifier(void);
static int near parse_declaration(int sclass, Type *t, int top);
static int near parse_function_definition(int sclass, Type *type, int flags);
static void near match_old_style_params(Symbol *func, Member *proto, Member *old);
static int near parse_old_style_param_decls(int sclass, Type *t);

void parse_translation_unit(void)
{
    Type *t;

    for (;;) {
        poll_ctrl_break();
        if (next_token() == TOK_EOF)
            return;
        cur_line_num = source_line;
        if (cur_token == TOK_ASM)
            asm_statement();
        else if (cur_token == TOK_RBRACE)
            error(0x91);
        else {
            if (is_decl_specifier_start(cur_token)) {
                t = parse_decl_specifiers();
                if (t == 0)
                    continue;
                if (dcl_scs == 0)
                    dcl_scs = 1;
                else if (dcl_scs == 5 || dcl_scs == 10) {
                    error(0x8c);
                    dcl_scs = 1;
                }
            } else {
                dcl_scs = 1;
                t = 0;
            }
            if (cur_token != TOK_SEMI) {
                idlist = 0;
                parse_declaration(dcl_scs, t, 1);
            }
        }
        arena_release_all();
    }
}

int is_decl_specifier_start(int tok)
{
    if ((token_flags[tok] & 0x30) || (tok == TOK_IDENT && lookup_typedef_name((char *)token_value) != 0))
        return 1;
    return 0;
}

Type *parse_decl_specifiers(void)
{
    Type *type;
    Tag *tag;
    int is_unsigned;
    int is_signed;
    int is_short;
    int is_long;
    int done;
    int kind;
    int flags;

    type = 0;
    is_unsigned = 0;
    is_signed = 0;
    is_short = 0;
    is_long = 0;
    kind = 0;
    flags = 0;
    dcl_scs = 0;
    do {
        done = 0;
        switch (cur_token) {
        case TOK_STATIC:
            if (dcl_scs != 0)
                error(0x9a);
            dcl_scs = 3;
            break;
        case TOK_EXTERN:
            if (dcl_scs != 0)
                error(0x9a);
            dcl_scs = 2;
            break;
        case TOK_TYPEDEF:
            if (dcl_scs != 0)
                error(0x9a);
            dcl_scs = 8;
            break;
        case TOK_AUTO:
            if (dcl_scs != 0)
                error(0x9a);
            dcl_scs = 5;
            break;
        case TOK_REGISTER:
            if (dcl_scs != 0)
                error(0x9a);
            dcl_scs = 10;
            break;
        case TOK_CONST:
            if (flags & 0x40)
                error(0x9b);
            flags |= 0x40;
            break;
        case TOK_VOLATILE:
            if (flags & 0x80)
                error(0x9b);
            flags |= 0x80;
            break;
        case TOK_VOID:
            if (kind != 0)
                error(0x9c);
            kind = TK_KIND_F;
            break;
        case TOK_CHAR:
            if (kind != 0)
                error(0x9c);
            kind = TK_CHAR;
            break;
        case TOK_SHORT:
            is_short = 1;
            break;
        case TOK_LONG:
            is_long = 1;
            break;
        case TOK_UNSIGNED:
            is_unsigned = 1;
            break;
        case TOK_SIGNED:
            is_signed = 1;
            break;
        case TOK_INT:
            if (kind != 0)
                error(0x9c);
            kind = TK_INT;
            break;
        case TOK_DOUBLE:
            if (kind != 0)
                error(0x9c);
            kind = TK_DOUBLE;
            break;
        case TOK_FLOAT:
            if (kind != 0)
                error(0x9c);
            kind = TK_FLOAT;
            break;
        case TOK_ENUM:
            if (kind != 0)
                error(0x9c);
            tag = parse_enum_specifier();
            if (tag == 0)
                return 0;
            kind = TK_ENUM;
            unget_token();
            break;
        case TOK_STRUCT:
            if (kind != 0)
                error(0x9c);
            tag = parse_struct_union_specifier(1);
            if (tag == 0)
                return 0;
            kind = TK_STRUCT;
            unget_token();
            break;
        case TOK_UNION:
            if (kind != 0)
                error(0x9c);
            tag = parse_struct_union_specifier(2);
            if (tag == 0)
                return 0;
            kind = TK_STRUCT;
            unget_token();
            break;
        case TOK_IDENT:
            if (kind == 0) {
                type = lookup_typedef_name((char *)token_value);
                if (type != 0) {
                    kind = -1;
                    break;
                }
            }
        default:
            unget_token();
            done = 1;
        }
        next_token();
        cur_line_num = source_line;
    } while (done == 0);
    if ((is_long && is_short) || (is_signed && is_unsigned))
        error(0x9c);
    switch (kind) {
    case TK_CHAR:
        if (is_unsigned)
            kind = TK_UCHAR;
        else if (!is_signed && opt_unsigned_char)
            kind = TK_UCHAR;
        break;
    case TK_FLOAT:
        if (is_long)
            kind = TK_DOUBLE;
        break;
    case TK_DOUBLE:
        if (is_long)
            kind = TK_LDOUBLE;
        break;
    case TK_STRUCT:
    case TK_ENUM:
        type = make_tagged_type(kind, tag, flags);
        break;
    case -1:
        if (flags)
            type = intern_type_from(type, type->flags | flags);
        break;
    case 0:
    case TK_INT:
        if (is_long && is_unsigned)
            kind = TK_ULONG;
        else if (is_long)
            kind = TK_LONG;
        else if (is_short && is_unsigned)
            kind = TK_USHORT;
        else if (is_short)
            kind = TK_SHORT;
        else if (is_unsigned)
            kind = TK_UINT;
        else
            kind = TK_INT;
    }
    if (type == 0)
        type = basic_type(kind, flags);
    return type;
}

static Type *near lookup_typedef_name(char *name)
{
    Symbol *sym;

    sym = lookup_symbol(name);
    if (sym != 0 && sym->sclass == 8)
        return sym->type;
    return 0;
}

static Tag *near parse_struct_union_specifier(int kind)
{
    Tag *tag;
    Type *t;
    char *name;
    int saved;

    saved = dcl_scs;
    if (next_token() == TOK_IDENT) {
        name = (char *)token_value;
        next_token();
    } else
        name = 0;
    if (cur_token == TOK_LBRACE) {
        tag = declare_tag(name, kind);
        while (next_token() != TOK_RBRACE && cur_token != TOK_EOF) {
            t = parse_decl_specifiers();
            if (dcl_scs != 0)
                error(0x8c);
            if (cur_token == TOK_COLON) {
                next_token();
                if (parse_constant_expr(2))
                    layout_bitfield(tag, (int)token_value);
            } else if (t != 0)
                parse_struct_union_body(t, tag);
            if (cur_token == TOK_RBRACE)
                break;
        }
        next_token();
        end_struct_declaration(tag);
    } else if (name != 0) {
        tag = lookup_tag(name);
        if (tag == 0)
            tag = declare_tag(name, kind);
        else if (tag->kind != kind)
            error(0x46, name);
    } else {
        syntax_error_recover(0x8e);
        tag = 0;
    }
    dcl_scs = saved;
    return tag;
}

static void near parse_struct_union_body(Type *t, Tag *tag)
{
    Type *mt;
    Declarator *d;
    int bits;

    for (;;) {
        d = parse_declarator(0);
        if (d == 0)
            return;
        mt = build_declarator_type(d, t);
        if (cur_token == TOK_COLON) {
            next_token();
            if (!parse_constant_expr(2))
                return;
            bits = (int)token_value;
            if (bits == 0)
                error(0x8e);
        } else
            bits = 0;
        declare_struct_member(dcl_name, tag, mt, bits);
        if (cur_token != TOK_COMMA)
            break;
        next_token();
    }
    if (cur_token != TOK_SEMI)
        syntax_error_recover(0x8f);
}

static Tag *near parse_enum_specifier(void)
{
    Member *m;
    Tag *tag;
    Symbol *sym;
    char *name;
    int value;

    if (next_token() == TOK_IDENT) {
        name = (char *)token_value;
        next_token();
    } else
        name = 0;
    if (cur_token == TOK_LBRACE) {
        tag = declare_tag(name, 3);
        value = 0;
        while (next_token() != TOK_RBRACE) {
            if (cur_token != TOK_IDENT)
                break;
            name = (char *)token_value;
            next_token();
            if (cur_token == TOK_ASSIGN) {
                next_token();
                parse_constant_expr(4);
                value = (int)token_value;
            }
            if (cur_scope != 0)
                sym = new_symbol(name, 9, make_tagged_type(TK_ENUM, tag, 0), 0);
            else
                sym = check_redeclaration(name, 9, make_tagged_type(TK_ENUM, tag, 0), 0);
            if (opt_debug_info) {
                m = declare_struct_member(name, tag, type_int, 0);
                m->offset = value;
            }
            sym->offset = value;
            value++;
            if (cur_token != TOK_COMMA)
                break;
        }
        if (cur_token != TOK_RBRACE) {
            syntax_error_recover(0x90);
            return 0;
        }
        next_token();
    } else if (name != 0) {
        tag = lookup_tag(name);
        if (tag == 0)
            tag = declare_tag(name, 3);
    } else {
        syntax_error_recover(0x90);
        return 0;
    }
    return tag;
}

void cdecl syntax_error_recover(int msgno, ...)
{
    int tok;
    int depth;

    cur_line_num = source_line;
    tok = cur_token;
    error(msgno, (&msgno)[1], (&msgno)[2]);
    if (line_mode_on) {
        while (tok != TOK_EOF && tok != TOK_NEWLINE)
            tok = next_token();
    } else {
        if (tok == TOK_RBRACE) {
            unget_token();
            return;
        }
        while (tok != TOK_EOF && tok != TOK_SEMI && tok != TOK_RBRACE) {
            if (tok == TOK_LBRACE) {
                depth = 1;
                for (;;) {
                    tok = next_token();
                    cur_line_num = source_line;
                    if (tok == TOK_EOF)
                        return;
                    if (tok == TOK_RBRACE) {
                        depth--;
                        if (depth <= 0)
                            break;
                    } else if (tok == TOK_LBRACE)
                        depth++;
                    else if (tok == TOK_STRING)
                        read_string_literal(0);
                }
            } else if (tok == TOK_STRING)
                read_string_literal(0);
            tok = next_token();
            cur_line_num = source_line;
        }
        if (tok == TOK_RBRACE)
            unget_token();
    }
}

void parse_local_declaration(void)
{
    Type *t;

    t = parse_decl_specifiers();
    if (t != 0) {
        if (dcl_scs == 0)
            dcl_scs = 5;
        else if (dcl_scs == 3)
            dcl_scs = 4;
        if (cur_token != TOK_SEMI)
            parse_declaration(dcl_scs, t, 0);
    }
}

static int near parse_declaration(int sclass, Type *t, int top)
{
    Type *init_type;
    int merged;
    unsigned start;
    Type *type;
    Declarator *d;
    Symbol *sym;
    int extra;
    register int flags;
    int sc;

    if (sclass == 10) {
        extra = 0x40;
        sclass = 5;
    } else
        extra = 0;
    for (;;) {
        flags = extra;
        d = parse_declarator(top);
        if (d == 0)
            return 0;
        if ((cur_token == TOK_SEMI || cur_token == TOK_COMMA || cur_token == TOK_ASSIGN) && t == 0 &&
            is_empty_declarator(d))
            error(0x42);
        if (t == 0)
            t = type_int;
        type = build_declarator_type(d, t);
        sc = sclass;
        if (sc == 8) {
            if (decl_modifier5)
                error(0x9b);
            if (cur_scope != 0 && top != 0) {
                error(0x91);
                cur_scope = 0;
            }
        } else if (type->kind == TK_KIND_11) {
            if (cur_scope == 0 && top != 0 && cur_token == TOK_LBRACE)
                begin_function_scope();
            if (type->flags & 8)
                flags |= 0x100;
            if ((type->flags & 7) == 1)
                flags |= 0x80;
            if (cur_scope != 0 && top != 0)
                return parse_function_definition(sclass, type, flags);
            if (sclass == 4)
                error(0x8c);
            if (sclass != 3)
                sc = 2;
        } else
            switch (sc) {
            case 2:
                if (decl_modifier5 || ds_not_dgroup)
                    flags |= 0x100;
                if (decl_cc == 1 || (decl_cc == 0 && opt_pascal))
                    flags |= 0x80;
                if (cur_token == TOK_ASSIGN) {
                    if (top == 0) {
                        syntax_error_recover(0x91);
                        return 0;
                    }
                    sc = 1;
                    flags |= 0x10;
                }
                break;
            case 1:
                if (decl_cc == 1 || (decl_cc == 0 && opt_pascal))
                    flags |= 0x80;
            case 3:
            case 4:
            case 5:
                if (decl_modifier5)
                    error(0x9b);
                if (cur_token == TOK_ASSIGN)
                    flags |= 0x10;
                else if (type_sizeof(type) == 0)
                    error(0x5e);
            }
        if (cur_scope != 0)
            sym = new_symbol(dcl_name, sc, type, flags);
        else
            sym = check_redeclaration(dcl_name, sc, type, flags);
        if (cur_token == TOK_ASSIGN) {
            if (sc == 1 || sc == 3 || sc == 4) {
                if ((sym->type->flags & 0x40) && opt_merge_strings && sym->type->kind == TK_ARRAY &&
                    sym->type->base->kind <= TK_UCHAR) {
                    (*backend.select_segment3)();
                    merged = 1;
                    start = segment_lens[SEG_STRING];
                } else {
                    (*backend.begin_data_segment)();
                    (*backend.align)(type_alignment(sym->type));
                    merged = 0;
                }
                (*backend.emit_label)(sym);
                init_type = parse_static_initializer(sym->type);
                if (merged)
                    sym->offset = merge_string_literal(start);
                if (init_type != 0)
                    sym->type = init_type;
                sym->flags |= 0x22;
            } else if (sc == 5 || sc == 10)
                parse_local_initializer(sym);
        } else if (sc == 4) {
            (*backend.begin_bss_segment)();
            (*backend.align)(type_alignment(sym->type));
            (*backend.emit_label)(sym);
            (*backend.define_symbol)(type_sizeof(sym->type));
        }
        if (cur_token != TOK_COMMA)
            break;
        next_token();
    }
    if (cur_token != TOK_SEMI) {
        syntax_error_recover(0x91);
        return 0;
    }
    return 1;
}

static int near parse_function_definition(int sclass, Type *type, int flags)
{
    Type *t;
    Symbol *sym;
    Tag *params;
    Tag *ptag;
    StmtScope *scope;
    int reach;

    if (sclass == 2)
        sclass = 1;
    sym = check_redeclaration(dcl_name, sclass, type, flags | 0x10);
    cur_func = sym;
    fn_ret_type = sym->type->base;
    cur_scope = &outer_func_scope;
    first_func_x748b = 1;
    cur_func_name = sym->name;
    begin_function_body(decl_file, decl_ln);
    if (type->tag == 0 && idlist != 0) {
        while (cur_token != TOK_EOF && cur_token != TOK_LBRACE) {
            if (is_decl_specifier_start(cur_token)) {
                t = parse_decl_specifiers();
                if (t == 0)
                    continue;
                if (dcl_scs == 0)
                    dcl_scs = 6;
                else if (dcl_scs != 10 && dcl_scs != 8) {
                    error(0x8c);
                    dcl_scs = 6;
                }
                if (cur_token != TOK_SEMI && !parse_old_style_param_decls(dcl_scs, t)) {
                    cur_scope = 0;
                    return 0;
                }
            } else {
                syntax_error_recover(0x91);
                if (cur_token == TOK_RBRACE) {
                    unget_token();
                    break;
                }
            }
            next_token();
        }
        finalize_param_symbols(params = idlist);
        ptag = sym->type->tag;
        if (ptag != 0)
            match_old_style_params(sym, ptag->members, params->members);
    } else
        params = type->tag;
    if (params != 0) {
        check_param_names(params);
        param_bytes = params->offset;
    } else
        param_bytes = 0;
    t = cur_func->type->base;
    if (struct_needs_hidden_return(t)) {
        (*backend.begin_bss_segment)();
        statics = bss_split ? segment_lens[SEG_BSS] : segment_lens[SEG_DATA];
        (*backend.define_symbol)(type_sizeof(t));
    }
    if (opt_debug_info)
        scope = stmt_scope_begin(cur_scope);
    reach = parse_compound_statement(1);
    stmt_label(exit_lbl);
    check_undefined_labels();
    func_flags = type->flags;
    if (reach) {
        if (fn_ret_type->kind != TK_KIND_F)
            warning(0xaf);
        else if (ret_kinds == 2)
            warning(0xae);
    }
    gen_function_body(scope, token_file, token_line);
    cur_func_name = 0;
    first_func_x748b = 1;
    return 1;
}

static void near match_old_style_params(Symbol *func, Member *proto, Member *old)
{
    Type *t;
    Type *pt;
    int k;

    while (old != 0 && proto != 0) {
        t = old->type;
        k = promoted_kind[t->kind];
        if (k != 0) {
            pt = basic_type(k, t->flags);
            if (types_compatible(pt, proto->type, 0))
                goto next;
            if (kind_is_float[t->kind])
                goto mismatch;
        }
        if (!types_compatible(t, proto->type, 0))
        mismatch:
            error(0x55, old->name);
    next:
        old = old->next;
        proto = proto->next;
    }
    if ((!(func->type->flags & 0x80) && old != 0) || proto != 0)
        error(0x2a);
}

static int near parse_old_style_param_decls(int sclass, Type *t)
{
    Type *pt;
    Declarator *d;

    for (;;) {
        d = parse_declarator(0);
        if (d == 0)
            return 0;
        pt = build_declarator_type(d, t);
        if (pt->kind == TK_KIND_11)
            pt = make_pointer_type(pt, 0);
        if (sclass == 8)
            check_redeclaration(dcl_name, sclass, pt, 0);
        else
            declare_parameter(idlist, dcl_name, sclass, pt);
        if (cur_token != TOK_COMMA)
            break;
        next_token();
    }
    if (cur_token != TOK_SEMI) {
        syntax_error_recover(0x91);
        return 0;
    }
    return 1;
}

void begin_function_scope(void)
{
    register int unused;

    if (cur_scope != 0)
        error(0x92);
    else {
        setmem(&outer_func_scope, 0x40, 0);
        exit_lbl = new_label();
        scope_level = 0;
        cur_scope = &outer_func_scope;
        idlist = 0;
    }
}
