/* test_compile.c — the whole pipeline on small sources: instruction sequences, the object's layout and
 * the diagnostics of the first slice (Design/03, Design/06, Design/08). */
#include "test.h"

#include "../../src/core/buf.h"
#include "../../src/core/diag.h"
#include "../../src/driver/driver.h"
#include "../../src/front/lex.h"
#include "../../src/obj/coff/coff.h"

#include <string.h>

typedef struct TestCompileResult
{
  bool ok;
  Buf object;
  Buf listing;
  Buf instructions; /* the listing's instructions, one per line, blanks collapsed */
  Buf diagnostics;
  u16 firstError;
} TestCompileResult;

static void TestCompileFree(TestCompileResult* _result)
{
  BufFree(&_result->object);
  BufFree(&_result->listing);
  BufFree(&_result->instructions);
  BufFree(&_result->diagnostics);
}

/* Keeps the instruction text of each listing line that carries an encoding comment. */
static void TestCompileExtract(const Buf* _listing, Buf* _out)
{
  const char* text = (const char*)_listing->bytes;
  u32 size = _listing->sizeBytes;
  u32 lineStart = 0;
  while (lineStart < size)
  {
    u32 lineEnd = lineStart;
    while (lineEnd < size && text[lineEnd] != '\n')
    {
      lineEnd++;
    }
    u32 commentAt = lineEnd;
    for (u32 i = lineStart; i + 1u < lineEnd; i++)
    {
      if (text[i] == '/' && text[i + 1u] == '/')
      {
        commentAt = i;
        break;
      }
    }
    if (text[lineStart] == '\t' && commentAt != lineEnd)
    {
      bool pendingSpace = false;
      bool any = false;
      for (u32 i = lineStart; i < commentAt; i++)
      {
        if (text[i] == ' ' || text[i] == '\t')
        {
          pendingSpace = any;
          continue;
        }
        if (pendingSpace)
        {
          BufAppendU8(_out, ' ');
          pendingSpace = false;
        }
        BufAppendU8(_out, (u8)text[i]);
        any = true;
      }
      BufAppendU8(_out, '\n');
    }
    lineStart = lineEnd + 1u;
  }
}

static void TestCompileRun(const char* _source, LexLanguage _language, TestCompileResult* _result)
{
  memset(_result, 0, sizeof *_result);
  DriverOptions options;
  memset(&options, 0, sizeof options);
  options.language = (u8)_language;
  options.crt = (u8)DriverCrtMt;
  Diag diag;
  DiagInit(&diag, nullptr);
  _result->ok = DriverCompile(&options, "t.c", (const u8*)_source, (u32)strlen(_source), &diag, &_result->object, &_result->listing);
  TestCompileExtract(&_result->listing, &_result->instructions);
  BufAppend(&_result->diagnostics, diag.captured.bytes, diag.captured.sizeBytes);
  _result->firstError = diag.firstErrorNumber;
  DiagFree(&diag);
}

/* Compiles `_source` and checks that it produces exactly `_expected` instructions. */
static void TestCompileCode(const char* _source, const char* _expected, int _line)
{
  TestCompileResult result;
  TestCompileRun(_source, LexLanguageC23, &result);
  TestCheck(result.ok, __FILE__, _line, "compiles");
  TestCheckText(BufText(&result.instructions), _expected, __FILE__, _line, _source);
  if (!result.ok)
  {
    TestCheckText(BufText(&result.diagnostics), "", __FILE__, _line, "diagnostics");
  }
  TestCompileFree(&result);
}

/* Compiles `_source` and checks that it fails with `_number` as its first error. */
static void TestCompileError(const char* _source, u16 _number, int _line)
{
  TestCompileResult result;
  TestCompileRun(_source, LexLanguageC23, &result);
  TestCheck(!result.ok, __FILE__, _line, _source);
  TestCheckU64(result.firstError, _number, __FILE__, _line, _source);
  TestCheck(result.object.sizeBytes == 0, __FILE__, _line, "no object on error");
  TestCompileFree(&result);
}

static u16 TestCompileReadU16(const Buf* _buf, u32 _offset)
{
  return (u16)(_buf->bytes[_offset] | _buf->bytes[_offset + 1u] << 8);
}

static void TestCompileObject(void)
{
  TestCompileResult result;
  TestCompileRun("unsigned Mix(unsigned _x, unsigned _y, unsigned _bias)\n{\n  return _x * _y + _bias;\n}\n", LexLanguageC2y, &result);
  TEST_CHECK(result.ok);
  const Buf* object = &result.object;
  static const char DIRECTIVES[] = "/DEFAULTLIB:\"LIBCMT\" /DEFAULTLIB:\"OLDNAMES\" ";
  u32 directiveBytes = (u32)(sizeof DIRECTIVES - 1u);
  u32 textOffset = 20u + 2u * 40u;
  u32 symbolTableOffset = textOffset + 8u + directiveBytes;
  TEST_CHECK(object->sizeBytes > symbolTableOffset);
  if (object->sizeBytes <= symbolTableOffset)
  {
    TestCompileFree(&result);
    return;
  }
  TEST_EQ(TestCompileReadU16(object, 0), IMAGE_FILE_MACHINE_ARM64);
  TEST_EQ(TestCompileReadU16(object, 2), 2); /* .text and .drectve */
  TEST_EQ(BufReadU32(object, 4), 0);         /* TimeDateStamp (R15) */
  TEST_EQ(BufReadU32(object, 8), symbolTableOffset);
  TEST_EQ(BufReadU32(object, 12), 5); /* two section symbols with an aux record each, and Mix */
  TEST_CHECK(memcmp(object->bytes + 20, ".text\0\0\0", 8) == 0);
  TEST_EQ(BufReadU32(object, 20 + 16), 8); /* SizeOfRawData */
  TEST_EQ(BufReadU32(object, 20 + 20), textOffset);
  TEST_EQ(BufReadU32(object, 20 + 36), 0x60300020u);
  TEST_CHECK(memcmp(object->bytes + 60, ".drectve", 8) == 0);
  TEST_EQ(BufReadU32(object, 60 + 16), directiveBytes);
  TEST_EQ(BufReadU32(object, 60 + 36), 0x00100A00u);
  TEST_EQ(BufReadU32(object, textOffset), 0x1B010800u); /* madd w0, w0, w1, w2 */
  TEST_EQ(BufReadU32(object, textOffset + 4u), 0xD65F03C0u);
  TEST_CHECK(memcmp(object->bytes + textOffset + 8u, DIRECTIVES, directiveBytes) == 0);
  u32 mixSymbol = symbolTableOffset + 4u * 18u;
  TEST_CHECK(memcmp(object->bytes + mixSymbol, "Mix\0\0\0\0\0", 8) == 0);
  TEST_EQ(BufReadU32(object, mixSymbol + 8u), 0);
  TEST_EQ(TestCompileReadU16(object, mixSymbol + 12u), 1);
  TEST_EQ(TestCompileReadU16(object, mixSymbol + 14u), 0x20);
  TEST_EQ(object->bytes[mixSymbol + 16u], IMAGE_SYM_CLASS_EXTERNAL);
  TEST_EQ(BufReadU32(object, symbolTableOffset + 5u * 18u), 4); /* an empty string table */
  TestCompileFree(&result);
}

void TestCompile(void)
{
  /* The first test of compiler_prompt.md, and variations on it. */
  TestCompileCode("unsigned Mix(unsigned _x, unsigned _y, unsigned _bias)\n{\n  return _x * _y + _bias;\n}\n", "madd w0, w0, w1, w2\nret\n",
                  __LINE__);
  TestCompileCode("unsigned Blend(unsigned a, unsigned b, unsigned c) { return c + b * a; }", "madd w0, w1, w0, w2\nret\n", __LINE__);
  TestCompileCode("int f(int a, int b) { return a - b * 3; }", "mov w2, #0x3\nmsub w0, w1, w2, w0\nret\n", __LINE__);
  TestCompileCode("int f(int a, int b) { int t = a + 5; t -= b; return t; }", "add w0, w0, #0x5\nsub w0, w0, w1\nret\n", __LINE__);
  TestCompileCode("int f(int a) { return a - -7; }", "add w0, w0, #0x7\nret\n", __LINE__);
  TestCompileCode("int f(signed char c) { return c; }", "sxtb w0, w0\nret\n", __LINE__);
  TestCompileCode("unsigned f(unsigned short s) { return s; }", "uxth w0, w0\nret\n", __LINE__);
  TestCompileCode("long long f(int i) { return i; }", "sxtw x0, w0\nret\n", __LINE__);
  TestCompileCode("unsigned long long f(unsigned i) { return i; }", "mov w0, w0\nret\n", __LINE__);
  TestCompileCode("int f(unsigned a, unsigned b) { return a < b; }", "cmp w0, w1\ncset w0, lo\nret\n", __LINE__);
  TestCompileCode("int f(int a) { return a >= 10; }", "cmp w0, #0xa\ncset w0, ge\nret\n", __LINE__);
  TestCompileCode("unsigned f(unsigned a, unsigned b) { return a % b; }", "udiv w2, w0, w1\nmsub w0, w2, w1, w0\nret\n", __LINE__);
  TestCompileCode("int f(int a, int b) { return a / b; }", "sdiv w0, w0, w1\nret\n", __LINE__);
  TestCompileCode("int f(int a) { return a >> 3; }", "asr w0, w0, #3\nret\n", __LINE__);
  TestCompileCode("unsigned f(unsigned a) { return a >> 3; }", "lsr w0, w0, #3\nret\n", __LINE__);
  TestCompileCode("unsigned f(unsigned a) { return a << 4; }", "lsl w0, w0, #4\nret\n", __LINE__);
  TestCompileCode("unsigned f(unsigned a, unsigned b) { return a << b; }", "lsl w0, w0, w1\nret\n", __LINE__);
  TestCompileCode("int f(int a) { return ~a; }", "mvn w0, w0\nret\n", __LINE__);
  TestCompileCode("int f(int a) { return -a; }", "neg w0, w0\nret\n", __LINE__);
  TestCompileCode("long long f(void) { return 0x123456789ABCDEF0; }",
                  "mov x0, #0xdef0\nmovk x0, #0x9abc, lsl #16\nmovk x0, #0x5678, lsl #32\nmovk x0, #0x1234, lsl #48\nret\n", __LINE__);
  TestCompileCode("unsigned f(void) { return 0xFFFF1234u; }", "mov w0, #-0xedcc\nret\n", __LINE__);
  TestCompileCode("int f(int a, int b, int c) { return c ? a : b; }", "cmp w2, #0x0\ncsel w0, w0, w1, ne\nret\n", __LINE__);
  TestCompileCode("int main(void) { }", "mov w0, wzr\nret\n", __LINE__);
  TestCompileCode("void f(int a) { a = a + 1; }", "ret\n", __LINE__);
  TestCompileCode("int f(int a, int b, int c, int d, int e, int g, int h, int i) { return i; }", "mov w0, w7\nret\n", __LINE__);
  TestCompileCode("int f(int a, int b, int c, int d, int e, int g, int h, int i, int j) { return j; }", "ldr w0, [sp]\nret\n", __LINE__);
  TestCompileCode("long long f(int a, int b, int c, int d, int e, int g, int h, int i, int j, long long k) { return k; }",
                  "ldr x0, [sp, #0x8]\nret\n", __LINE__);
  TestCompileCode("int f(void) { return -1; }", "mov w0, #-0x1\nret\n", __LINE__);
  TestCompileCode("int f(void) { return (3 + 4) * 2 - (10 >> 1) + !0 + (7 / 0) + (unsigned char)511; }", "mov w0, #0x109\nret\n", __LINE__);
  TestCompileCode("static int g(int a) { return a; }", "ret\n", __LINE__);

  TestCompileObject();

  TestCompileError("int f(void) { return x; }", 2040, __LINE__);
  TestCompileError("int g(void); int f(void) { return g(); }", 2022, __LINE__);
  TestCompileError("int f(void) { if (1) return 0; return 1; }", 2023, __LINE__);
  TestCompileError("int f(int a) { int a = 1; return a; }", 2041, __LINE__);
  TestCompileError("int f(void) { const int c = 1; c = 2; return c; }", 2043, __LINE__);
  TestCompileError("int f(int a, int b) { return a && (b = 1); }", 2021, __LINE__);
  TestCompileError("int f(void) { return 1 }", 2012, __LINE__);
  TestCompileError("void f(void) { return 1; }", 2045, __LINE__);
  TestCompileError("int f(void);\nlong f(void) { return 0; }", 2042, __LINE__);
  TestCompileError("#include <stdio.h>\nint f(void) { return 0; }", 2010, __LINE__);
  TestCompileError("int f(int* p) { return 0; }", 2020, __LINE__);
  TestCompileError("float f(void) { return 0; }", 2023, __LINE__);
  TestCompileError("f(void) { return 0; }", 2014, __LINE__);

  TestCompileResult result;
  TestCompileRun("int f(void) { return x; }", LexLanguageC23, &result);
  TEST_EQ_TEXT(BufText(&result.diagnostics), "t.c(1,22): error NC2040: 'x' is undeclared\n");
  TestCompileFree(&result);

  TestCompileRun("static int g(int a) { return a; }\nint f(int a) { return a; }\n", LexLanguageC23, &result);
  TEST_CHECK(strstr(BufText(&result.listing), ".globl\tg") == nullptr);
  TEST_CHECK(strstr(BufText(&result.listing), ".globl\tf") != nullptr);
  TestCompileFree(&result);
}
