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

/* Compiles `_source` and checks that the listing contains `_text`. */
static void TestCompileContains(const char* _source, const char* _text, int _line)
{
  TestCompileResult result;
  TestCompileRun(_source, LexLanguageC23, &result);
  TestCheck(result.ok, __FILE__, _line, "compiles");
  TestCheck(strstr(BufText(&result.listing), _text) != nullptr, __FILE__, _line, _text);
  TestCompileFree(&result);
}

/* A call and its frame: .text with a BRANCH26 relocation to an undefined g, and .pdata whose one entry
 * holds packed unwind data with an ADDR32NB relocation to f (Design/08 §3-§4, Design/09 §4). */
static void TestCompileCallObject(void)
{
  TestCompileResult result;
  TestCompileRun("int g(int); int f(int a) { return g(a) + 1; }", LexLanguageC23, &result);
  TEST_CHECK(result.ok);
  const Buf* object = &result.object;
  u32 textOffset = 20u + 3u * 40u;
  u32 textRelocs = textOffset + 24u;
  u32 pdataOffset = textRelocs + 10u;
  u32 pdataRelocs = pdataOffset + 8u;
  TEST_CHECK(object->sizeBytes > pdataRelocs + 10u);
  if (object->sizeBytes <= pdataRelocs + 10u)
  {
    TestCompileFree(&result);
    return;
  }
  TEST_EQ(TestCompileReadU16(object, 2), 3); /* .text, .pdata and .drectve */
  TEST_EQ(BufReadU32(object, 12), 8);        /* three section symbols with aux records, f and g */
  TEST_EQ(BufReadU32(object, 20 + 16), 24);
  TEST_EQ(BufReadU32(object, 20 + 24), textRelocs);
  TEST_EQ(TestCompileReadU16(object, 20 + 32), 1);
  TEST_EQ(BufReadU32(object, textOffset + 8u), 0x94000000u); /* bl g */
  TEST_EQ(BufReadU32(object, textRelocs), 8);
  TEST_EQ(BufReadU32(object, textRelocs + 4u), 7); /* g */
  TEST_EQ(TestCompileReadU16(object, textRelocs + 8u), IMAGE_REL_ARM64_BRANCH26);
  TEST_CHECK(memcmp(object->bytes + 60, ".pdata\0\0", 8) == 0);
  TEST_EQ(BufReadU32(object, 60 + 16), 8);
  TEST_EQ(BufReadU32(object, 60 + 20), pdataOffset);
  TEST_EQ(BufReadU32(object, 60 + 24), pdataRelocs);
  TEST_EQ(BufReadU32(object, 60 + 36), 0x40300040u);
  TEST_EQ(BufReadU32(object, pdataOffset), 0);
  TEST_EQ(BufReadU32(object, pdataOffset + 4u), 0x00E00019u); /* 6 words, CR = 3, 16 bytes: LLVM 18 */
  TEST_EQ(BufReadU32(object, pdataRelocs), 0);
  TEST_EQ(BufReadU32(object, pdataRelocs + 4u), 6); /* f */
  TEST_EQ(TestCompileReadU16(object, pdataRelocs + 8u), IMAGE_REL_ARM64_ADDR32NB);
  u32 symbolTableOffset = BufReadU32(object, 8);
  u32 gSymbol = symbolTableOffset + 7u * 18u;
  TEST_CHECK(memcmp(object->bytes + gSymbol, "g\0\0\0\0\0\0\0", 8) == 0);
  TEST_EQ(TestCompileReadU16(object, gSymbol + 12u), IMAGE_SYM_UNDEFINED);
  TEST_EQ(object->bytes[gSymbol + 16u], IMAGE_SYM_CLASS_EXTERNAL);
  TestCompileFree(&result);
}

/* An outgoing argument area needs the full form: .xdata holds the record and .pdata points at it through
 * the .xdata section's symbol (Design/09 §4). The words are LLVM 18's for the same instructions. */
static void TestCompileXdataObject(void)
{
  TestCompileResult result;
  TestCompileRun("int h(int, int, int, int, int, int, int, int, int);\nint f(void) { return h(1, 2, 3, 4, 5, 6, 7, 8, 9); }\n",
                 LexLanguageC23, &result);
  TEST_CHECK(result.ok);
  const Buf* object = &result.object;
  u32 textOffset = 20u + 4u * 40u;
  u32 xdataOffset = textOffset + 17u * 4u + 10u;
  u32 pdataOffset = xdataOffset + 8u;
  u32 pdataRelocs = pdataOffset + 8u;
  TEST_CHECK(object->sizeBytes > pdataRelocs + 20u);
  if (object->sizeBytes <= pdataRelocs + 20u)
  {
    TestCompileFree(&result);
    return;
  }
  TEST_EQ(TestCompileReadU16(object, 2), 4); /* .text, .xdata, .pdata and .drectve */
  TEST_CHECK(memcmp(object->bytes + 60, ".xdata\0\0", 8) == 0);
  TEST_EQ(BufReadU32(object, 60 + 20), xdataOffset);
  TEST_EQ(BufReadU32(object, xdataOffset), 0x08600011u);
  TEST_EQ(BufReadU32(object, xdataOffset + 4u), 0xE481E101u);
  TEST_CHECK(memcmp(object->bytes + 100, ".pdata\0\0", 8) == 0);
  TEST_EQ(TestCompileReadU16(object, 100 + 32), 2);
  TEST_EQ(BufReadU32(object, pdataOffset + 4u), 0); /* the record's offset in .xdata */
  TEST_EQ(BufReadU32(object, pdataRelocs + 10u), 4);
  TEST_EQ(BufReadU32(object, pdataRelocs + 14u), 2); /* the .xdata section's symbol */
  TEST_EQ(TestCompileReadU16(object, pdataRelocs + 18u), IMAGE_REL_ARM64_ADDR32NB);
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

  TestCompileCode("int g(int); int f(int a) { return g(a) + 1; }",
                  "stp x29, x30, [sp, #-0x10]!\nmov x29, sp\nbl g\nadd w0, w0, #0x1\nldp x29, x30, [sp], #0x10\nret\n", __LINE__);
  TestCompileCode("int g(int); int f(int a) { return g(a) + a; }",
                  "str x19, [sp, #-0x10]!\nstp x29, x30, [sp, #-0x10]!\nmov x29, sp\nmov w19, w0\nmov w0, w19\nbl g\nadd w0, w0, w19\n"
                  "ldp x29, x30, [sp], #0x10\nldr x19, [sp], #0x10\nret\n",
                  __LINE__);
  TestCompileCode("int h(int, int, int, int, int, int, int, int, int); int f(void) { return h(1, 2, 3, 4, 5, 6, 7, 8, 9); }",
                  "stp x29, x30, [sp, #-0x10]!\nmov x29, sp\nsub sp, sp, #0x10\nmov w0, #0x1\nmov w1, #0x2\nmov w2, #0x3\nmov w3, #0x4\n"
                  "mov w4, #0x5\nmov w5, #0x6\nmov w6, #0x7\nmov w7, #0x8\nmov w8, #0x9\nstr w8, [sp]\nbl h\nmov sp, x29\n"
                  "ldp x29, x30, [sp], #0x10\nret\n",
                  __LINE__);
  TestCompileCode("int k(int); int f(int a, int b, int c, int d, int e, int g, int h, int i, int j) { return k(j); }",
                  "stp x29, x30, [sp, #-0x10]!\nmov x29, sp\nldr w0, [x29, #0x10]\nbl k\nldp x29, x30, [sp], #0x10\nret\n", __LINE__);
  TestCompileContains("int g(int); int f(int a) { return g(a) + 1; }", "// unwind f: frame 16 bytes, packed 00e00019", __LINE__);
  TestCompileContains("static int g(int a); int f(int a) { return g(a); } static int g(int a) { return a; }", "\tbl\tg", __LINE__);
  TestCompileContains(
    "int f(int a) { int t0 = a + 1; int t1 = a + 2; int t2 = a + 3; int t3 = a + 4; int t4 = a + 5; int t5 = a + 6; int t6 = a + 7; int t7 "
    "= a + 8; int t8 = a + 9; int t9 = a + 10; int t10 = a + 11; int t11 = a + 12; int t12 = a + 13; int t13 = a + 14; int t14 = a + 15; "
    "int t15 = a + 16; int t16 = a + 17; int t17 = a + 18; int t18 = a + 19; int t19 = a + 20; int t20 = a + 21; int t21 = a + 22; int t22 "
    "= a + 23; int t23 = a + 24; int t24 = a + 25; int t25 = a + 26; int t26 = a + 27; int t27 = a + 28; int t28 = a + 29; int t29 = a + "
    "30; return t0 + t1 + t2 + t3 + t4 + t5 + t6 + t7 + t8 + t9 + t10 + t11 + t12 + t13 + t14 + t15 + t16 + t17 + t18 + t19 + t20 + t21 + "
    "t22 + t23 + t24 + t25 + t26 + t27 + t28 + t29; }",
    "[x29, #0x", __LINE__);

  /* Control flow (Design/05 §4, Design/06 §3). */
  TestCompileCode("int f(int a) { if (a) return 1; return 2; }", "cbz w0, .LBB0_2\nmov w0, #0x1\nb .LBB0_3\nmov w0, #0x2\nret\n", __LINE__);
  TestCompileCode("int f(void) { if (1) return 0; return 1; }", "mov w0, wzr\nret\n", __LINE__);
  TestCompileCode("void f(void) { for (;;) { } }", "b .LBB0_1\nret\n", __LINE__);
  TestCompileContains("int f(int a, int b) { return a && (b = 1); }", "\tcbz\tw0, .LBB0_", __LINE__);
  TestCompileContains("unsigned f(unsigned n) { unsigned s = 0; for (unsigned i = 0; i < n; i++) s += i; return s; }", "\tb.hs\t.LBB0_",
                      __LINE__);
  TestCompileContains("int f(int n) { int s = 0; while (n != 0) { s += n; n--; } return s; }", "\tcbz\tw", __LINE__);
  TestCompileContains("int f(int n) { int s = 1; do { s *= 2; } while (--n > 0); return s; }", "\tb.gt\t.LBB0_", __LINE__);
  TestCompileContains("int f(int a) { switch (a) { case 1: return 10; case 7: a++; default: return a; } }", "\tb.eq\t.LBB0_", __LINE__);
  /* The block holding only the goto is next, so the test branches around it; nothing threads jumps yet. */
  TestCompileContains("int f(int a) { if (a > 3) goto big; return 0; big: return 1; }", "\tb.le\t.LBB0_", __LINE__);
  TestCompileContains("int g(int); int f(int a) { return a && g(a); }", "\tbl\tg", __LINE__);
  TestCompileContains("int g(int); int f(int a) { return a ? g(a) : 0; }", "\tbl\tg", __LINE__);
  TestCompileContains("int f(int a, int b) { while (a) { int t = a; a = b; b = t; a--; } return b; }", "\tret", __LINE__);
  TestCompileContains("int f(int a) { if (a) return 1; return 2; }", ".LBB0_3:\n", __LINE__);
  TestCompileObject();
  TestCompileCallObject();
  TestCompileXdataObject();

  TestCompileError("int f(void) { return x; }", 2040, __LINE__);
  TestCompileError("int g(int); int f(void) { return g(); }", 2053, __LINE__);
  TestCompileError("int f(int a) { return a(1); }", 2054, __LINE__);
  TestCompileError("static int g(int); int f(void) { return g(1); }", 2055, __LINE__);
  TestCompileError("void g(int); int f(int a) { return g(a) + 1; }", 2047, __LINE__);
  TestCompileError("int f(void) { return g(1); }", 2040, __LINE__);
  TestCompileError("int f(int a) { int a = 1; return a; }", 2041, __LINE__);
  TestCompileError("int f(void) { const int c = 1; c = 2; return c; }", 2043, __LINE__);
  TestCompileError("int f(void) { return 1 }", 2012, __LINE__);
  TestCompileError("int f(void) { break; return 0; }", 2056, __LINE__);
  TestCompileError("int f(int a) { switch (a) { case 1: continue; } return 0; }", 2057, __LINE__);
  TestCompileError("int f(void) { case 1: return 0; }", 2058, __LINE__);
  TestCompileError("int f(int a) { switch (a) { case 1: case 2 - 1: return 0; } return 1; }", 2059, __LINE__);
  TestCompileError("int f(int a) { switch (a) { default: default: return 0; } return 1; }", 2060, __LINE__);
  TestCompileError("int f(int a) { switch (a) { case a: return 0; } return 1; }", 2061, __LINE__);
  TestCompileError("int f(void) { goto out; return 0; }", 2062, __LINE__);
  TestCompileError("int f(void) { x: x: return 0; }", 2063, __LINE__);
  TestCompileError("int f(void) { else return 0; }", 2013, __LINE__);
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

  /* 520 arguments need 4096 bytes of outgoing area, which needs stack probes (Design/09 §2). */
  Buf source = {0};
  BufAppendText(&source, "int h(int");
  for (u32 i = 1; i < 520u; i++)
  {
    BufAppendText(&source, ", int");
  }
  BufAppendText(&source, "); int f(void) { return h(0");
  for (u32 i = 1; i < 520u; i++)
  {
    BufAppendText(&source, ", 0");
  }
  BufAppendText(&source, "); }");
  TestCompileError(BufText(&source), 2031, __LINE__);
  BufFree(&source);
}
