/* declartr.c - declarator parsing (TCC.EXE code segment 2ab5).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:5090-50D9, laid out by TCC in identifier-hash order */
char *cur_param_ident;                   /* 5090 */
Tag empty_param_list;                    /* 5094 */
unsigned decl_cc;                        /* 50AE */
unsigned decl_modifier5;                 /* 50B0 */
char *dcl_name;                          /* 50B2 */
Tag *idlist;                             /* 50B6 */
unsigned decl_ln;                        /* 50BA */
unsigned dcl_scs;                        /* 50BC */
unsigned decl_file;                      /* 50BE */
unsigned char cur_token;                 /* 50C0 */
char token_kind;                         /* 50C1 */
unsigned token_file;                     /* 50C2 */
unsigned token_line;                     /* 50C4 */
unsigned long token_value;               /* 50C6 */
char reserved_50ca[6];                   /* 50CA: unreferenced */
char near *char_class_p;                 /* 50D0 */
char *declarator_name;                   /* 50D2 */
unsigned declarator_line;                /* 50D6 */
unsigned declarator_file;                /* 50D8 */

static Declarator *near parse_declarator_rec(int mode, int outer);
static Tag *near parse_param_list(int mode);
static int near parse_cv_qualifiers(void);
static Declarator *near new_declarator_node(int kind, int dim, int quals, Declarator *next, Tag *params, int modifiers);

Declarator *parse_declarator(int mode)
{
    Declarator *d;

    d = parse_declarator_rec(mode, 1);

    if (d == 0)
        return 0;
    dcl_name = declarator_name;
    decl_ln = declarator_line;
    decl_file = declarator_file;
    return d;
}

Declarator *parse_param_declarator(void)
{
    Declarator *d;

    d = parse_declarator_rec(0, 0);

    if (d == 0)
        return 0;
    cur_param_ident = declarator_name;
    return d;
}

Declarator *parse_abstract_declarator(void)
{
    return parse_declarator_rec(0, -1);
}

static int near parse_type_modifiers(void)
{
    int model;
    int conv;
    int m, c;

    model = 0;
    conv = 0;
    for (;;) {
        c = m = 0;
        switch (cur_token) {
        case TOK_CDECL:     c = 0x400; break;
        case TOK_PASCAL:    c = 0x100; break;
        case TOK_INTERRUPT: c = 0x300; break;
        case TOK__CS:       m = 2; break;
        case TOK__DS:       m = 4; break;
        case TOK__ES:       m = 1; break;
        case TOK__SS:       m = 3; break;
        case TOK_NEAR:      m = 7; break;
        case TOK_FAR:       m = 5; break;
        case TOK_HUGE:      m = 6; break;
        default:
            if (conv != 0 && model != 0 && model <= 1)
                error(0x9b);                    /* Conflicting type modifiers */
            return conv | model;
        }
        if (c != 0) {
            if (conv != 0)
                error(0x9b);
            conv = c;
        }
        if (m != 0) {
            if (model != 0)
                error(0x9b);
            model = m;
        }
        next_token();
        cur_line_num = source_line;
    }
}

static Declarator *near parse_declarator_rec(int mode, int outer)
{
    int quals;
    Declarator *d;
    unsigned mods;

    if ((char near *)_SP < (char *)stack_limit)
        fatal(6);
    mods = parse_type_modifiers();
    if (cur_token == TOK_STAR) {
        next_token();
        quals = parse_cv_qualifiers();
        d = parse_declarator_rec(mode, outer);
        if (d == 0)
            return 0;
        return new_declarator_node(7, 0, quals, d, 0, mods);
    }
    declarator_name = 0;
    if (cur_token == TOK_LPAREN) {
        next_token();
        if (cur_token != TOK_RPAREN) {
            d = parse_declarator_rec(mode, outer);
            if (d == 0)
                return 0;
        } else {
            if (outer > 0) {
                syntax_error_recover(0x91);
                return 0;
            }
            d = new_declarator_node(0x11, 0, 0, 0, 0, mods);
            mods = 0;
        }
        next_token();
    } else {
        if (cur_token == TOK_IDENT && outer >= 0) {
            declarator_name = (char *)token_value;
            declarator_line = token_line;
            declarator_file = token_file;
            next_token();
        } else if (outer > 0) {
            syntax_error_recover(0x91);
            return 0;
        }
        d = new_declarator_node(0, 0, 0, 0, 0, mods);
    }
    cur_line_num = source_line;
    if (cur_token != TOK_LPAREN && cur_token != TOK_LBRACKET &&
        (mods & 0xff) != 0 && (mods & 0xff) != 7 && (mods & 0xff) != 5)
        error(0x9b);
    while (cur_token == TOK_LPAREN || cur_token == TOK_LBRACKET) {
        if (cur_token != TOK_LBRACKET) {
            char *name;
            unsigned line;
            unsigned file;
            Tag *params;

            next_token();
            name = declarator_name;
            line = declarator_line;
            file = declarator_file;
            params = parse_param_list(mode);
            declarator_name = name;
            declarator_line = line;
            declarator_file = file;
            if (params == 0)
                return 0;
            if (params == &empty_param_list) {
                mode = 0;
                params = 0;
            } else if (params->bitpos != 0) {
                if ((mods & 0xff00) != 0x400 && (mods & 0xff00) != 0)
                    error(0x9b);
                mods |= 0x8000;
            }
            d = new_declarator_node(0x11, 0, 0, d, params, mods);
        } else {
            char *name;

            if ((mods & 0xff) != 0 && (mods & 0xff) != 7 && (mods & 0xff) != 5)
                error(0x9b);
            next_token();
            if (cur_token != TOK_RBRACKET) {
                name = declarator_name;
                if (parse_constant_expr(1) == 0)
                    return 0;
                declarator_name = name;
                if (token_value < int_kind_limits[5].min || token_value > int_kind_limits[5].max)
                    error(0x62);
                d = new_declarator_node(0x10, (int)token_value, 0, d, 0, 0);
                unget_token();
            } else
                d = new_declarator_node(0x10, 0, 0, d, 0, mods);
        }
        next_token();
        cur_line_num = source_line;
    }
    return d;
}

static Tag *near parse_param_list(int mode)
{
    Tag *tag;
    Member *m;
    Declarator *d;
    Type *t;

    if (cur_token == TOK_RPAREN)
        return &empty_param_list;
    if (is_decl_specifier_start(cur_token)) {
        tag = xalloc(sizeof(Tag));
        tag->members = 0;
        tag->last = 0;
        tag->bitpos = 0;
        tag->offset = 0;
        tag->size = 0;
        for (;;) {
            t = parse_decl_specifiers();
            if (t == 0)
                return 0;
            if (dcl_scs == 0)
                dcl_scs = 6;
            else if (dcl_scs != 10) {
                error(0x8c);
                dcl_scs = 6;
            }
            if (cur_token != TOK_COMMA && cur_token != TOK_RPAREN) {
                d = parse_param_declarator();
                if (d == 0)
                    return 0;
                t = build_declarator_type(d, t);
            } else
                cur_param_ident = 0;
            declare_prototype_param(tag, cur_param_ident, t, dcl_scs, 6);
            if (cur_token == TOK_COMMA) {
                next_token();
                if (cur_token == TOK_ELLIPSIS) {
                    next_token();
                    tag->bitpos = 1;
                } else if (is_decl_specifier_start(cur_token))
                    continue;
                else {
                    syntax_error_recover(0x91);
                    return 0;
                }
            }
            if (cur_token != TOK_RPAREN) {
                syntax_error_recover(0x91);
                return 0;
            }
            m = tag->members;
            if (m != 0 && m->type->kind == TK_KIND_F && m->next == 0 && m->name == 0)
                tag->members = 0;
            return tag;
        }
    }
    if (mode == 0) {
        syntax_error_recover(0x92);
        return 0;
    }
    begin_function_scope();
    tag = arena_alloc(sizeof(Tag));
    tag->members = 0;
    tag->last = 0;
    tag->bitpos = 0;
    tag->offset = 0;
    tag->size = 0;
    for (;;) {
        if (cur_token != TOK_IDENT) {
            syntax_error_recover(0x91);
            cur_scope = 0;
            return 0;
        }
        declare_prototype_param(tag, (char *)token_value, 0, 0, 7);
        next_token();
        if (cur_token == TOK_RPAREN)
            break;
        if (cur_token != TOK_COMMA) {
            syntax_error_recover(0x94);
            cur_scope = 0;
            return 0;
        }
        next_token();
    }
    idlist = tag;
    return &empty_param_list;
}

static int near parse_cv_qualifiers(void)
{
    int q;

    q = 0;
    for (;;) {
        switch (cur_token) {
        case TOK_CONST:
            if (q & 0x40)
                error(0x9b);
            q |= 0x40;
            break;
        case TOK_VOLATILE:
            if (q & 0x80)
                error(0x9b);
            q |= 0x80;
            break;
        default:
            return q;
        }
        next_token();
    }
}

static Declarator *near new_declarator_node(int kind, int dim, int quals, Declarator *next, Tag *params, int modifiers)
{
    Declarator *p;

    if (dcl_freelist != 0) {
        p = dcl_freelist;
        dcl_freelist = p->next;
    } else
        p = xalloc(sizeof(Declarator));
    p->kind = kind;
    p->params = params;
    p->dim = dim;
    p->quals = quals;
    p->next = next;
    p->modifiers = modifiers;
    return p;
}

Type *build_declarator_type(Declarator *d, Type *base)
{
    Declarator *next;
    int kw;
    unsigned mods;
    unsigned flags;

    decl_cc = 0;
    decl_modifier5 = 0;
    while (d != 0) {
        next = d->next;
        if (d->kind == 0x10)
            base = make_array_type(d->dim, base, d->quals);
        else if (d->kind == 0x11) {
            mods = d->modifiers;
            if (next != 0 && next->kind == 7) {
                if (mods == 0)
                    mods = next->modifiers;
                else if (next->modifiers == 0)
                    next->modifiers = mods;
            }
            flags = mods >> 8;
            switch (kw = mods & 0xff) {
            case 7: flags |= 0x10; break;
            case 5: flags |= 8; break;
            case 6: flags |= 0x28; break;
            }
            base = make_function_type(base, d->params, flags);
        } else if (d->kind == 7) {
            if ((d->modifiers & 0xff00) != 0 && base->kind != TK_KIND_11)
                error(0x9b);
            base = make_pointer_type(base, d->quals | d->modifiers & 0xff);
        } else {
            decl_cc = (d->modifiers >> 8) & 0xff;
            if ((d->modifiers & 0xff) == 5)
                decl_modifier5 = 5;
        }
        d->next = dcl_freelist;
        dcl_freelist = d;
        d = next;
    }
    return base;
}

int is_empty_declarator(Declarator *d)
{
    return d->kind == 0;
}
