/* types.c - type construction and queries (TCC.EXE code segment 2668).
 * Derived from the reconstructed compiler; adapted for the native NCC host build.
 *
 * Types are hash-consed: intern_type returns the one Type that has a given kind, dimension, tag, bit position,
 * base and flags, so that two types are the same type exactly when their pointers are equal. Interned types live
 * in 0x280-byte chunks of 16-byte slots; the 14-byte key is compared with REPE CMPSW. Function types with a
 * prototype and struct types that are still being declared are allocated outside the table. */


#include "tcc.h"

static void error_not_allowed_type(void);

/* The labels at the start of the data, string and BSS segments, indexed by SEG_*. */
Symbol seg_symbol[5] = {
  {},
  {},
  {.name = "d@", 0, 3, 3, 0, 0, 0, 2},
  {.name = "s@", 0, 3, 3, 0, 0, 0, 2},
  {.name = "b@", 0, 3, 3, 0, 0, 0, 4},
};

/* Indexed by TypeKind - 1 (there is no entry for kind 0): 1 integral, 2 floating, 4 pointer, 8 pointer,
 * 0x10 far pointer, 0x20 unsigned. Every user indexes it as [kind - 1]: the code addresses 3420:2FB1. */
unsigned char type_kind_flags[20] = {
  0x01, 0x21, 0x01, 0x21, 0x01, 0x21, 0x0c, 0x01, 0x21, 0x0c,
  0x18, 0x02, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00
};

/* Conversion rank of the arithmetic kinds, indexed by TypeKind - 1. */
char kind_rank[14] = {2, 8, 4, 10, 4, 10, 0, 6, 12, 0, 0, 14, 15, 16};

/* The unique Type with these fields; a new one is made when none exists. */
static Type* intern_type(char kind, int dim, void* tag, char bitpos, Type* base, char flags)
{
  type_key = (Type){.base = base, .kind = kind, .flags = flags, .bitpos = bitpos, .tag = tag, .dim = dim};
  for (TypeChunk* chunk = type_chunks; chunk; chunk = chunk->next)
  {
    Type* end = chunk == type_chunk_cur ? type_free : chunk->data + 40;
    for (Type* type = chunk->data; type < end; type++)
      if (type->base == base && type->kind == kind && type->flags == (unsigned char)flags && type->bitpos == bitpos && type->tag == tag && type->dim == dim)
        return type;
  }
  if (type_free == type_chunk_cur->data + 40)
  {
    TypeChunk* chunk = MemoryAlloc(sizeof *chunk);
    chunk->prev = type_chunk_cur;
    type_chunk_cur->next = chunk;
    type_chunk_cur = chunk;
    type_free = chunk->data;
  }
  if (type_kind_flags[(unsigned char)kind - 1] & 3)
    type_key.rank = kind_rank[(unsigned char)kind - 1];
  else if (kind == TK_KIND_F)
    type_key.rank = 1;
  Type* result = type_free++;
  *result = type_key;
  return result;
}

/* Nonzero if a and b are compatible. strict 0: qualifiers must match; 2: b must have at least a's const and
 * volatile; 1: like 0 at the top level and like 2 below it. */
int types_compatible(Type* a, Type* b, int strict)
{
  Tag* ta;
  Tag* tb;
  Member* ma;
  Member* mb;

  do
  {
    if (a == b)
      return 1;
    if (a->kind != b->kind)
      return 0;
    if (a->bitpos != b->bitpos)
      return 0;
    if (a->kind != TK_KIND_11)
    {
      if (strict == 0)
      {
        if (a->flags != b->flags)
          return 0;
      }
      else if (strict == 2)
      {
        if ((a->flags & 0x40) > (b->flags & 0x40))
          return 0;
        if ((a->flags & 0x80) > (b->flags & 0x80))
          return 0;
      }
    }
    switch (a->kind)
    {
    case TK_ARRAY:
      if (a->dim != b->dim && a->dim != 0 && b->dim != 0)
        return 0;
      break;
    case TK_STRUCT:
      if (a->tag != b->tag)
        return 0;
      break;
    case TK_KIND_11:
      if ((a->flags & ~0x80) != (b->flags & ~0x80))
        return 0;
      if (a->tag != 0 && b->tag != 0)
      {
        if (a->flags != b->flags)
          return 0;
        ta = a->tag;
        tb = b->tag;
        if (ta->bitpos != tb->bitpos)
          return 0;
        for (ma = ta->members, mb = tb->members; ma != 0 && mb != 0; ma = ma->next, mb = mb->next)
          if (!types_compatible(ma->type, mb->type, 0))
            return 0;
        if (ma != mb)
          return 0;
      }
      break;
    }
    a = a->base;
    b = b->base;
    if (strict == 1)
      strict = 2;
  } while (a != 0 && b != 0);
  return a == b;
}

Type* intern_type_from(Type* t, int flags)
{
  return intern_type(t->kind, t->dim, t->tag, t->bitpos, t->base, flags);
}

Type* basic_type(int kind, int flags)
{
  return intern_type(kind, 0, 0, 0, 0, flags);
}

Type* make_array_type(int dim, Type* t, int flags)
{
  int32_t size;

  if (t->kind == TK_KIND_11 || t->kind == TK_BITFIELD || t->kind == TK_KIND_F)
    error_not_allowed_type();
  size = (unsigned)type_sizeof(t);
  if ((unsigned)dim * size > 0xffffL)
    error(0x62); /* Array size too large */
  flags |= t->flags & 0xe0;
  return intern_type(TK_ARRAY, dim, 0, 0, t, flags);
}

/* Function returning t. flags: bits 0-2 calling convention (3 = interrupt), bits 3-5 distance. */
Type* make_function_type(Type* t, Tag* params, int flags)
{
  Type* ft;

  switch (t->kind)
  {
  case TK_ARRAY:
  case TK_KIND_11:
  case TK_BITFIELD:
    error_not_allowed_type();
  }
  if ((flags & 7) == 3)
  {
    flags &= ~0x38;
    flags |= 8;
  }
  else
  {
    if ((flags & 7) == 0)
    {
      if (opt_pascal)
        flags |= 1;
      else
        flags |= 4;
    }
    if ((flags & 0x38) == 0)
    {
      if (opt_model == 5)
        flags |= 0x20;
      if (model_far_code)
        flags |= 8;
      else
        flags |= 0x10;
    }
  }
  if (params != 0)
  {
    ft = MemoryAlloc(sizeof(Type));
    ft->kind = TK_KIND_11;
    ft->flags = flags;
    ft->base = t;
    ft->dim = 0;
    ft->rank = 0;
    ft->bitpos = 0;
    ft->tag = params;
    return ft;
  }
  return intern_type(TK_KIND_11, 0, 0, 0, t, flags);
}

/* The pointer kind for a pointer to t; *pflags holds the near/far/huge modifier in its low four bits and is
 * rewritten with the distance that was chosen. */
static int pointer_kind(Type* t, int* pflags)
{
  int fflags;
  int quals;
  int mod;
  int kind;

  mod = *pflags;
  quals = mod & 0xc0;
  mod = mod & 0xf;
  switch (mod)
  {
  case 7:
    kind = 7;
    if (t->kind == TK_KIND_11)
      mod = 2;
    else
      mod = 4;
    break;
  case 5:
  case 6:
    kind = 0xb;
    break;
  case 1:
  case 2:
  case 3:
  case 4:
    kind = 7;
    break;
  default:
    if (t->kind == TK_KIND_11)
    {
      fflags = t->flags;
      if (!model_far_code && !(fflags & 8))
      {
        kind = 7;
        mod = 2;
      }
      else
      {
        kind = 0xb;
        mod = 5;
      }
    }
    else if (model_far_data)
    {
      kind = 0xb;
      mod = 5;
    }
    else
    {
      kind = 7;
      mod = 4;
    }
  }
  *pflags = mod | quals;
  return kind;
}

Type* make_pointer_type(Type* t, int flags)
{
  int kind;

  kind = pointer_kind(t, &flags);
  return intern_type(kind, 0, 0, 0, t, flags);
}

Type* make_bitfield_type(int width, char pos, Type* t, int a3)
{
  if (t->kind != TK_INT && t->kind != TK_UINT && t->kind != TK_SHORT && t->kind != TK_USHORT
      && t->kind != TK_ENUM)
    error_not_allowed_type();
  return intern_type(TK_BITFIELD, width, 0, pos, t, a3);
}

/* The type of a struct, union or enum tag. Without qualifiers it is the tag's own Type. */
Type* make_tagged_type(int kind, Tag* tag, int flag)
{
  Type* t;

  if (flag == 0)
  {
    if (tag->type == 0 || tag->type->flags != 0)
    {
      t = MemoryAlloc(sizeof(Type));
      t->kind = kind;
      t->flags = flag;
      t->dim = 0;
      t->base = 0;
      t->rank = 0;
      t->bitpos = 0;
      t->tag = tag;
      return tag->type = t;
    }
    return tag->type;
  }
  return intern_type(kind, 0, tag, 0, 0, flag);
}

static void error_not_allowed_type(void)
{
  error(0x40); /* Not an allowed type */
}

int type_sizeof(Type* t)
{
  unsigned n;
  int size;

  if (t == 0)
    return 1;
  for (n = 1; t->kind == TK_ARRAY; t = t->base)
    n *= t->dim;
  switch (t->kind)
  {
  case TK_STRUCT:
    size = ((Tag*)t->tag)->size;
    if (size == 0)
    {
      error(0x99, ((Tag*)t->tag)->name); /* Undefined structure '%s' */
      ((Tag*)t->tag)->offset = 1;
    }
    break;
  default:
    size = type_size[(unsigned char)t->kind];
  }
  return n * size;
}

int type_alignment(Type* t)
{
  while (t->kind == TK_ARRAY)
    t = t->base;
  return type_align[(unsigned char)t->kind];
}

/* A pointer type in the arena, not interned: only base, kind and flags. */
Type* make_pointer_type_temp(Type* t, int flags)
{
  Type* p;
  int kind;

  kind = pointer_kind(t, &flags);
  p = MemoryAllocFunction(sizeof(Type));
  p->kind = kind;
  p->flags = flags;
  p->base = t;
  return p;
}
