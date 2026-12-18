/* type.c */
#include "type.h"

typedef struct TypeInfo
{
  const char* name;
  u8 bitWidth;
  u8 isSigned;
  u8 rank; /* integer conversion rank; long ranks above int even though both are 32 bits */
} TypeInfo;

// clang-format off
static const TypeInfo TYPE_INFO[TypeKindCount] = {
  [TypeKindVoid]      = {"void",               0,  0, 0},
  [TypeKindBool]      = {"bool",               8,  0, 1},
  [TypeKindChar]      = {"char",               8,  1, 2},
  [TypeKindSChar]     = {"signed char",        8,  1, 2},
  [TypeKindUChar]     = {"unsigned char",      8,  0, 2},
  [TypeKindShort]     = {"short",              16, 1, 3},
  [TypeKindUShort]    = {"unsigned short",     16, 0, 3},
  [TypeKindInt]       = {"int",                32, 1, 4},
  [TypeKindUInt]      = {"unsigned int",       32, 0, 4},
  [TypeKindLong]      = {"long",               32, 1, 5},
  [TypeKindULong]     = {"unsigned long",      32, 0, 5},
  [TypeKindLongLong]  = {"long long",          64, 1, 6},
  [TypeKindULongLong] = {"unsigned long long", 64, 0, 6},
  [TypeKindFunc]      = {"function",           0,  0, 0},
};

static const Type TYPE_BASIC[TypeKindCount] = {
  [TypeKindVoid] = {TypeKindVoid, 0, nullptr, nullptr},
  [TypeKindBool] = {TypeKindBool, 0, nullptr, nullptr},
  [TypeKindChar] = {TypeKindChar, 0, nullptr, nullptr},
  [TypeKindSChar] = {TypeKindSChar, 0, nullptr, nullptr},
  [TypeKindUChar] = {TypeKindUChar, 0, nullptr, nullptr},
  [TypeKindShort] = {TypeKindShort, 0, nullptr, nullptr},
  [TypeKindUShort] = {TypeKindUShort, 0, nullptr, nullptr},
  [TypeKindInt] = {TypeKindInt, 0, nullptr, nullptr},
  [TypeKindUInt] = {TypeKindUInt, 0, nullptr, nullptr},
  [TypeKindLong] = {TypeKindLong, 0, nullptr, nullptr},
  [TypeKindULong] = {TypeKindULong, 0, nullptr, nullptr},
  [TypeKindLongLong] = {TypeKindLongLong, 0, nullptr, nullptr},
  [TypeKindULongLong] = {TypeKindULongLong, 0, nullptr, nullptr},
  [TypeKindFunc] = {TypeKindFunc, 0, nullptr, nullptr},
};
// clang-format on

const Type* TypeBasic(TypeKind _kind)
{
  NC_ASSERT(_kind < TypeKindCount && _kind != TypeKindFunc);
  return &TYPE_BASIC[_kind];
}

const Type* TypeNewFunc(Arena* _arena, const Type* _returnType, const Type* const* _paramTypes, u32 _paramCount)
{
  NC_ASSERT(_paramCount <= UINT16_MAX);
  Type* type = ARENA_NEW(_arena, Type);
  type->kind = (u8)TypeKindFunc;
  type->paramCount = (u16)_paramCount;
  type->returnType = _returnType;
  type->paramTypes = _paramTypes;
  return type;
}

bool TypeIsInteger(const Type* _type)
{
  return _type->kind >= (u8)TypeKindBool && _type->kind <= (u8)TypeKindULongLong;
}

bool TypeIsSigned(const Type* _type)
{
  return TYPE_INFO[_type->kind].isSigned != 0;
}

u32 TypeBitWidth(const Type* _type)
{
  return TYPE_INFO[_type->kind].bitWidth;
}

const Type* TypePromote(const Type* _type)
{
  NC_ASSERT(TypeIsInteger(_type));
  if (TYPE_INFO[_type->kind].rank < TYPE_INFO[TypeKindInt].rank)
  {
    return TypeBasic(TypeKindInt); /* every narrower type fits in int */
  }
  return _type;
}

/* The unsigned type with the same rank as `_kind`. */
static TypeKind UnsignedOf(TypeKind _kind)
{
  TypeKind result = _kind;
  if (_kind == TypeKindInt)
  {
    result = TypeKindUInt;
  }
  else if (_kind == TypeKindLong)
  {
    result = TypeKindULong;
  }
  else if (_kind == TypeKindLongLong)
  {
    result = TypeKindULongLong;
  }
  return result;
}

const Type* TypeCommon(const Type* _left, const Type* _right)
{
  const Type* left = TypePromote(_left);
  const Type* right = TypePromote(_right);
  if (left->kind == right->kind)
  {
    return left;
  }
  const TypeInfo* leftInfo = &TYPE_INFO[left->kind];
  const TypeInfo* rightInfo = &TYPE_INFO[right->kind];
  if (leftInfo->isSigned == rightInfo->isSigned)
  {
    return leftInfo->rank >= rightInfo->rank ? left : right;
  }
  const Type* unsignedType = leftInfo->isSigned ? right : left;
  const Type* signedType = leftInfo->isSigned ? left : right;
  const TypeInfo* unsignedInfo = &TYPE_INFO[unsignedType->kind];
  const TypeInfo* signedInfo = &TYPE_INFO[signedType->kind];
  if (unsignedInfo->rank >= signedInfo->rank)
  {
    return unsignedType;
  }
  if (signedInfo->bitWidth > unsignedInfo->bitWidth)
  {
    return signedType; /* the signed type can represent every value of the unsigned one */
  }
  return TypeBasic(UnsignedOf((TypeKind)signedType->kind));
}

bool TypeSame(const Type* _left, const Type* _right)
{
  if (_left->kind != _right->kind)
  {
    return false;
  }
  if (_left->kind != (u8)TypeKindFunc)
  {
    return true;
  }
  if (_left->paramCount != _right->paramCount || !TypeSame(_left->returnType, _right->returnType))
  {
    return false;
  }
  for (u32 i = 0; i < _left->paramCount; i++)
  {
    if (!TypeSame(_left->paramTypes[i], _right->paramTypes[i]))
    {
      return false;
    }
  }
  return true;
}

const char* TypeName(const Type* _type)
{
  return TYPE_INFO[_type->kind].name;
}
