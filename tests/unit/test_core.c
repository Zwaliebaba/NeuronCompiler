/* test_core.c — arenas, byte buffers, range checks and the C types of the target data model. */
#include "test.h"

#include "../../src/core/arena.h"
#include "../../src/core/buf.h"
#include "../../src/front/type.h"

#include <stdint.h>
#include <string.h>

static void TestCoreArena(void)
{
  Arena arena;
  ArenaInit(&arena);
  u8* small = (u8*)ArenaAlloc(&arena, 10, 8);
  TEST_EQ((uintptr_t)small % 8u, 0);
  bool zeroed = true;
  for (u32 i = 0; i < 10u; i++)
  {
    zeroed = zeroed && small[i] == 0;
  }
  TEST_CHECK(zeroed);
  u8* aligned = (u8*)ArenaAlloc(&arena, 1, 16);
  TEST_EQ((uintptr_t)aligned % 16u, 0);
  u8* large = (u8*)ArenaAlloc(&arena, (size_t)3u * ARENA_CHUNK_BYTES, 8);
  TEST_CHECK(large != nullptr);
  large[(size_t)3u * ARENA_CHUNK_BYTES - 1u] = 7;
  char* copy = ArenaStrndup(&arena, "Mix and more", 3);
  TEST_EQ_TEXT(copy, "Mix");
  ArenaRelease(&arena);
}

static void TestCoreBuf(void)
{
  Buf buf = {0};
  BufAppendU32(&buf, 0x11223344u);
  BufAppendU16(&buf, 0xAA64u);
  BufAppendU8(&buf, 0x7Fu);
  TEST_EQ(buf.sizeBytes, 7);
  static const u8 EXPECTED[] = {0x44, 0x33, 0x22, 0x11, 0x64, 0xAA, 0x7F};
  TEST_CHECK(memcmp(buf.bytes, EXPECTED, sizeof EXPECTED) == 0);
  BufPatchU32(&buf, 0, 0xD65F03C0u);
  TEST_EQ(BufReadU32(&buf, 0), 0xD65F03C0u);
  BufFree(&buf);

  Buf text = {0};
  BufFormat(&text, "%s(%u,%u)", "mix.c", 3u, 14u);
  BufAppendText(&text, ": ok");
  TEST_EQ_TEXT(BufText(&text), "mix.c(3,14): ok");
  BufFree(&text);
}

static void TestCoreFits(void)
{
  TEST_CHECK(NcFitsUnsigned(4095, 12));
  TEST_CHECK(!NcFitsUnsigned(4096, 12));
  TEST_CHECK(NcFitsSigned(-2048, 12));
  TEST_CHECK(!NcFitsSigned(2048, 12));
  TEST_CHECK(NcFitsSigned(INT64_MIN, 64));
}

static void TestCoreTypes(void)
{
  const Type* intType = TypeBasic(TypeKindInt);
  const Type* uintType = TypeBasic(TypeKindUInt);
  const Type* longType = TypeBasic(TypeKindLong);
  const Type* ulongType = TypeBasic(TypeKindULong);
  const Type* llType = TypeBasic(TypeKindLongLong);
  const Type* ullType = TypeBasic(TypeKindULongLong);
  TEST_EQ(TypeBitWidth(longType), 32); /* LLP64 */
  TEST_EQ(TypeBitWidth(llType), 64);
  TEST_CHECK(TypeIsSigned(TypeBasic(TypeKindChar))); /* plain char is signed on the target */
  TEST_EQ(TypePromote(TypeBasic(TypeKindBool))->kind, TypeKindInt);
  TEST_EQ(TypePromote(TypeBasic(TypeKindUShort))->kind, TypeKindInt);
  TEST_EQ(TypePromote(uintType)->kind, TypeKindUInt);
  TEST_EQ(TypeCommon(intType, uintType)->kind, TypeKindUInt);
  TEST_EQ(TypeCommon(TypeBasic(TypeKindChar), TypeBasic(TypeKindShort))->kind, TypeKindInt);
  /* long cannot hold every unsigned int on LLP64, so the result is unsigned long. */
  TEST_EQ(TypeCommon(longType, uintType)->kind, TypeKindULong);
  TEST_EQ(TypeCommon(llType, uintType)->kind, TypeKindLongLong);
  TEST_EQ(TypeCommon(ulongType, llType)->kind, TypeKindLongLong);
  TEST_EQ(TypeCommon(llType, ullType)->kind, TypeKindULongLong);
}

void TestCore(void)
{
  TestCoreArena();
  TestCoreBuf();
  TestCoreFits();
  TestCoreTypes();
}
