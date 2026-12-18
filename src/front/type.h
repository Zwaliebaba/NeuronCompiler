/* type.h — C types for the LLP64 Windows ARM64 data model (Design/03). */
#ifndef NC_TYPE_H
#define NC_TYPE_H

#include "../core/arena.h"
#include "../core/core.h"

typedef enum TypeKind
{
  TypeKindVoid,
  TypeKindBool,
  TypeKindChar,
  TypeKindSChar,
  TypeKindUChar,
  TypeKindShort,
  TypeKindUShort,
  TypeKindInt,
  TypeKindUInt,
  TypeKindLong,
  TypeKindULong,
  TypeKindLongLong,
  TypeKindULongLong,
  TypeKindFunc,
  TypeKindCount
} TypeKind;

typedef struct Type Type;

struct Type
{
  u8 kind; /* TypeKind */
  u16 paramCount;
  const Type* returnType;        /* functions */
  const Type* const* paramTypes; /* functions */
};

const Type* TypeBasic(TypeKind _kind);
/* Every function type has a prototype: in C23, `()` means no parameters. */
const Type* TypeNewFunc(Arena* _arena, const Type* _returnType, const Type* const* _paramTypes, u32 _paramCount);

bool TypeIsInteger(const Type* _type); /* bool, the character types and the standard integer types */
bool TypeIsSigned(const Type* _type);  /* plain char is signed on the target */
u32 TypeBitWidth(const Type* _type);   /* bool counts as 8 */
const Type* TypePromote(const Type* _type);
const Type* TypeCommon(const Type* _left, const Type* _right);
bool TypeSame(const Type* _left, const Type* _right);
const char* TypeName(const Type* _type);

#endif
