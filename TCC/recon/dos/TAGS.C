/* tags.c - struct/union/enum tags, their scopes and member layout (TCC.EXE code segment 2369).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

static int near find_member_in_struct(Scope *scope, char *name, Member **result);

Tag *lookup_tag(char *name)
{
    Scope *s;
    Tag *t;

    for (s = cur_scope; s != 0; s = s->outer)
        for (t = s->tags; t != 0; t = t->next)
            if (t->name == name)
                return t;
    for (t = global_scope.tags; t != 0; t = t->next)
        if (t->name == name)
            return t;
    return 0;
}

Tag *declare_tag(char *name, int kind)
{
    Scope *s;
    Tag *t;

    if (cur_scope != 0)
        s = cur_scope;
    else
        s = &global_scope;
    if (name != 0)
        for (t = s->tags; t != 0; t = t->next)
            if (t->name == name) {
                if (t->kind == kind && t->size == 0)
                    return t;
                error(0x46, name);              /* Redeclaration of '%s' */
                return t;
            }
    t = xalloc(sizeof(Tag));
    setmem(t, sizeof(Tag), 0);
    t->next = s->tags;
    t->name = name;
    s->tags = t;
    t->kind = kind;
    return t;
}

Member *lookup_struct_member(char *name, Tag *tag, int quiet)
{
    Scope *s;
    Member *m;
    Member *found;

    if (tag != 0)
        for (m = tag->members; m != 0; m = m->next)
            if (m->name == name)
                return m;
    found = 0;
    for (s = cur_scope; s != 0; s = s->outer)
        if (!find_member_in_struct(s, name, &found))
            return found;
    if (find_member_in_struct(&global_scope, name, &found) && found != 0 && !quiet)
        warning(0xa2, name);                    /* '%s' not part of structure */
    return found;
}

static int near find_member_in_struct(Scope *scope, char *name, Member **result)
{
    Tag *t;
    Member *m;

    for (t = scope->tags; t != 0; t = t->next)
        for (m = t->members; m != 0; m = m->next)
            if (m->name == name) {
                if (*result == 0)
                    *result = m;
                else if ((*result)->offset != m->offset || !types_compatible((*result)->type, m->type, 0)) {
                    error(0x44, name);          /* Ambiguous member name '%s' */
                    return 0;
                }
            }
    return 1;
}

Member *declare_struct_member(char *name, Tag *tag, Type *type, int bits)
{
    Member *m;
    unsigned old;

    for (m = tag->members; m != 0; m = m->next)
        if (m->name == name) {
            error(0x46, name);                  /* Redeclaration of '%s' */
            return m;
        }
    m = xalloc(sizeof(Member));
    if (tag->last != 0) {
        if (tag->last->type->kind == TK_ARRAY && type_sizeof(tag->last->type) == 0)
            error(0x5e);                        /* Size of structure or array not known */
        tag->last->next = m;
    } else
        tag->members = m;
    tag->last = m;
    m->next = 0;
    m->name = name;
    m->type = type;
    if (tag->kind == 1) {
        old = tag->offset;
        if (opt_word_align)
            tag->offset += tag->offset % type_alignment(type);
        if (bits == 16)
            bits = 0;
        else if (bits > 16) {
            error(0x98);                        /* Bit field too large */
            bits = 0;
        }
        if (bits == 0) {
            if (tag->bitpos != 0) {
                if (opt_word_align)
                    tag->offset += type_size[TK_SHORT];
                else
                    tag->offset++;
            }
            m->offset = tag->offset;
            tag->offset += type_sizeof(type);
            tag->bitpos = 0;
        } else {
            if (tag->bitpos + bits > 16) {
                if (opt_word_align)
                    tag->offset += type_size[TK_SHORT];
                else
                    tag->offset++;
                tag->bitpos = 0;
            }
            m->offset = tag->offset;
            m->type = type = make_bitfield_type(bits, tag->bitpos, type, 0);
            tag->bitpos += bits;
            if (!opt_word_align && tag->bitpos >= 8) {
                tag->offset += (unsigned)tag->bitpos >> 3;
                tag->bitpos %= 8;
            }
        }
        if (tag->offset < old)
            error(0x64);                        /* Structure size too large */
    } else {
        m->offset = 0;
        if (bits == 0) {
            if (type_sizeof(type) > tag->offset)
                tag->offset = type_sizeof(type);
        } else {
            m->type = type = make_bitfield_type(bits, tag->bitpos, type, 0);
            if (tag->offset < type_size[TK_SHORT])
                tag->offset = type_sizeof(type);
        }
    }
    return m;
}

void layout_bitfield(Tag *tag, int bits)
{
    if (bits > 16) {
        error(0x98);                            /* Bit field too large */
        bits = 0;
    }
    if (bits == 0) {
        if (tag->bitpos != 0) {
            if (opt_word_align)
                tag->offset += type_size[TK_SHORT];
            else
                tag->offset++;
            tag->bitpos = 0;
        }
    } else if (tag->bitpos + bits > 16) {
        if (opt_word_align)
            tag->offset += type_size[TK_SHORT];
        else
            tag->offset++;
        tag->bitpos = 0;
    }
    tag->bitpos += bits;
    if (!opt_word_align && tag->bitpos > 8) {
        tag->offset += (unsigned)tag->bitpos >> 3;
        tag->bitpos %= 8;
    }
}

void end_struct_declaration(Tag *tag)
{
    if (tag->bitpos > 0)
        layout_bitfield(tag, 0);
    if (tag->offset == 0) {
        warning(0xa8);                          /* Zero length structure */
        tag->offset = 1;
    }
    if (opt_word_align) {
        tag->offset++;
        tag->offset &= ~1;
    }
    tag->size = tag->offset;
}
