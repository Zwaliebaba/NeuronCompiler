/* symbol.c - ordinary identifiers: lookup, declaration, parameters and end-of-scope checks
 * (TCC.EXE code segment 1153).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:4CF4-4CF7, laid out by TCC in identifier-hash order */
Scope *cur_scope;                        /* 4CF4 */

/* An interned name is the name field of its Ident (ident.c). */
#define NAME_IDENT(name) ((Ident *)((name) - 10))

static void near error_redeclared(char *name);

/* The innermost visible symbol called name: block scopes first, then the global binding. */
Symbol *lookup_symbol(char *name)
{
    Symbol *sym;
    Scope *s;
    Ident *id;

    for (s = cur_scope; s != 0; s = s->outer)
        for (sym = s->symbols; sym != 0; sym = sym->next)
            if (sym->name == name) {
                if (sym->sclass != 2)
                    return sym;
                return (Symbol *)sym->type;     /* block-scope extern: the global it stands for */
            }
    id = NAME_IDENT(name);
    sym = id->binding;
    if (sym != 0 && sym->sclass == 12)         /* a macro: the symbol it hides */
        sym = sym->next;
    if (sym != 0 && (sym->flags & 0x20))
        return sym;
    return 0;
}

/* On redeclaration, keeps the more complete of the new and the old type. */
Type *merge_incomplete_type(Type *t, Type *old)
{
    if (t->kind == TK_KIND_11) {
        if (t->tag == 0)
            return old;
    } else if (t->kind == TK_ARRAY && t->dim == 0)
        return old;
    return t;
}

/* Declares name at file scope, or checks a redeclaration against the existing symbol. */
Symbol *check_redeclaration(char *name, int sclass, Type *type, int flags)
{
    Symbol *sym;
    Ident *id;
    int seg5 = flags & 0x100;             /* a new extern gets segkind 5 */

    if (name == 0) {
        static_count++;
        return 0;
    }
    id = NAME_IDENT(name);
    sym = id->binding;
    if (sym != 0 && sym->sclass == 12)
        sym = sym->next;
    if (sym != 0) {
        if ((sym->flags & 0x10) && (flags & 0x10)) {
            error_redeclared(name);
            return sym;
        }
        switch (sclass) {
        case 2:
            if (sym->sclass == 13) {
                if (sym->type == 0) {
                    sym->type = type;
                    return sym;
                }
            } else if (sym->sclass == 2 || sym->sclass == 3 || sym->sclass == 1) {
                if (seg5 && sym->sclass == 2 && sym->segkind != 5)
                    error_redeclared(name);
            } else
                error_redeclared(name);
            break;
        case 1:
        case 3:
            if (sym->sclass == 2 || sym->sclass == 3 || sym->sclass == 1) {
                if (sym->sclass != 3)
                    sym->sclass = sclass;
            } else
                error_redeclared(name);
            break;
        default:
            error_redeclared(name);
        }
        sym->flags |= 0x20 | flags;
        if (!types_compatible(sym->type, type, 0)) {
            error(0x41, name);                  /* Type mismatch in redeclaration of '%s' */
            return sym;
        }
        sym->type = merge_incomplete_type(type, sym->type);
        return sym;
    }
    sym = xalloc(sizeof(Symbol));
    if (id->binding != 0)
        id->binding->next = sym;
    else
        id->binding = sym;
    sym->sclass = sclass;
    sym->segkind = bss_split ? 4 : 2;
    if (type->kind == TK_KIND_11)
        sym->segkind = 1;
    sym->type = type;
    sym->name = name;
    sym->flags = 0x22 | flags;
    sym->uses = 0;
    sym->offset = 0;
    switch (sclass) {
    case 13:
        sym->offset = intrin_num++;
        break;
    case 11:
        sym->offset = ++static_count;
        break;
    case 2:
        if (seg5)
            sym->segkind = 5;
    default:
        return sym;
    case 1:
    case 8:
    case 9:
        break;
    }
    sym->flags |= 1;
    return sym;
}

Symbol *new_symbol(char *name, int sclass, Type *type, int flags)
{
    Symbol *sym;
    Symbol *alias;

    if (name != 0) {
        for (sym = cur_scope->symbols; sym != 0; sym = sym->next)
            if (sym->name == name)
                break;
        if (sclass == 2) {
            if (sym != 0) {
                if (sym->sclass != 2)
redeclared:         error_redeclared(name);
                return sym;
            }
            sym = check_redeclaration(name, sclass, type, flags);
            alias = arena_alloc(sizeof(Symbol));
            alias->type = (Type *)sym;
            alias->sclass = 2;
            alias->name = name;
            alias->flags = sym->flags;
            alias->next = cur_scope->symbols;
            cur_scope->symbols = alias;
            return sym;
        }
        if (sym != 0)
            goto redeclared;
    }
    sym = arena_alloc(sizeof(Symbol));
    sym->next = cur_scope->symbols;
    cur_scope->symbols = sym;
    sym->sclass = sclass;
    sym->segkind = bss_split ? 4 : 2;
    sym->type = type;
    sym->name = name;
    sym->flags = flags & 0x7f;
    sym->uses = 0;
    sym->offset = 0;
    switch (sclass) {
    case 8:
    case 9:
        sym->flags |= 1;
    case 4:
        sym->flags |= 2;
    }
    return sym;
}

/* Old-style definition: gives the identifier-list parameter name its declared type. */
void declare_parameter(Tag *list, char *name, int sclass, Type *type)
{
    Symbol *p;

    for (p = (Symbol *)list->members; p != 0; p = p->next)
        if (p->name == name) {
            if (p->sclass != 7) {
                error_redeclared(name);
                return;
            }
            if (type != 0) {
                if (type->kind == TK_ARRAY)
                    type = make_pointer_type(type->base, (unsigned char)type->flags);
                else if (type->kind == TK_KIND_11)
                    type = make_pointer_type(type, 0);
            }
            p->type = type;
            p->sclass = 6;
            p->flags = sclass == 10 ? 0x40 : 0;
            return;
        }
    error(0x43, name);                          /* '%s' not an argument */
}

/* At a function definition, an identifier-list parameter without a declaration becomes an int. */
void finalize_param_symbols(Tag *list)
{
    Symbol *p;

    for (p = (Symbol *)list->members; p != 0; p = p->next)
        if (p->sclass == 7) {
            p->flags = 0;
            p->sclass = 6;
            p->type = type_int;
        }
}

/* Appends one parameter to a prototype's list (array and function parameters become pointers). */
void *declare_prototype_param(Tag *list, char *name, Type *type, int sclass, int kind)
{
    Symbol *p;
    int k;

    if (name != 0)
        for (p = (Symbol *)list->members; p != 0; p = p->next)
            if (p->name == name) {
                error_redeclared(name);
                return p;
            }
    p = xalloc(sizeof(Symbol));
    if (list->last != 0)
        ((Symbol *)list->last)->next = p;
    else
        list->members = (Member *)p;
    list->last = (Member *)p;
    p->next = 0;
    p->name = name;
    p->sclass = kind;
    if (type != 0) {
        if (type->kind == TK_ARRAY)
            type = make_pointer_type(type->base, (unsigned char)type->flags);
        else if (type->kind == TK_KIND_11)
            type = make_pointer_type(type, 0);
    }
    p->type = type;
    p->uses = 0;
    p->flags = sclass == 10 ? 0x40 : 0;
    if (type != 0) {
        k = promoted_kind[type->kind];
        if (k != 0)
            type = basic_type(k, (unsigned char)type->flags);
        list->offset += type_sizeof(type);
    }
    return p;
}

/* At a function definition: every prototype parameter needs a name; copies them into the function's scope. */
void check_param_names(Tag *list)
{
    Symbol *p;
    Symbol *copy;
    Type *t;
    int offset;
    int n;
    int k;

    offset = 0;
    list->offset = 0;
    for (p = (Symbol *)list->members, n = 1; p != 0; p = p->next, n++) {
        if (p->name == 0)
            error(0x86, n);                     /* Argument %d missing name */
        t = p->type;
        k = promoted_kind[t->kind];
        if (k != 0)
            t = basic_type(k, 0);
        list->offset += type_sizeof(t);
        copy = arena_alloc(sizeof(Symbol));
        *copy = *p;
        copy->offset = offset++;
        copy->next = cur_scope->symbols;
        cur_scope->symbols = copy;
        copy->flags |= 0x22;
    }
}

static void near error_redeclared(char *name)
{
    error(0x46, name);                          /* Redeclaration of '%s' */
}

/* End of the file: undefined structures, unused statics, undefined functions; allocates tentative definitions. */
void check_file_scope_symbols(void)
{
    Symbol *sym;
    Tag *tag;
    Ident *id;
    int i;

    for (tag = global_scope.tags; tag != 0; tag = tag->next)
        if (tag->offset == 0 && tag->kind != 3) {
            warning(0xb8, tag->name);
            tag->size = 1;
        }
    global_scope.symbols = 0;
    for (i = 0; i < 1024; i++)
        for (id = ident_tab[i]; id != 0; id = id->next) {
            sym = id->binding;
            if (sym != 0 && sym->sclass == 12)
                sym = sym->next;
            if (sym != 0) {
                sym->next = global_scope.symbols;
                global_scope.symbols = sym;
                switch ((char)sym->sclass) {
                case 3:
                    if (!(sym->flags & 1))
                        warning(0xac, sym->name);
                case 1:
                    if (!(sym->flags & 0x10)) {
                        if (sym->type->kind == TK_KIND_11) {
                            if (sym->flags & 1)
                                error(0x48, sym->name);
                        } else {
                            backend.begin_bss_segment();
                            backend.align(type_alignment(sym->type));
                            backend.emit_label(sym);
                            backend.define_symbol(type_sizeof(sym->type));
                        }
                    }
                }
            }
        }
    seg_symbol[SEG_STRING].offset = segment_lens[SEG_DATA];
    seg_symbol[SEG_STRING].segkind = 2;
}

/* End of a block: undefined structures, unused and set-but-unused locals. */
void check_block_scope_symbols(Scope *scope)
{
    Symbol *sym;
    Tag *tag;

    for (tag = scope->tags; tag != 0; tag = tag->next)
        if (tag->offset == 0 && tag->kind != 3) {
            warning(0xb8, tag->name);
            tag->size = 1;
        }
    for (sym = scope->symbols; sym != 0; sym = sym->next)
        if (sym->sclass != 2 && sym->name != 0) {
            if (((char)sym->flags & 3) == 2)
                warning(sym->sclass == 6 ? 0xb4 : 0xab, sym->name);
            else if (!(sym->flags & 3))
                warning(0xac, sym->name);
        }
}
