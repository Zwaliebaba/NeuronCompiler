/* test_lex.c — tokens, integer constants by C23 §6.4.4.1 for LLP64, and the diagnostics of the lexer. */
#include "test.h"

#include "../../src/core/arena.h"
#include "../../src/core/diag.h"
#include "../../src/front/lex.h"
#include "../../src/front/source.h"

#include <string.h>

enum
{
  TEST_LEX_MAX_TOKENS = 32
};

typedef struct TestLexResult
{
  LexToken tokens[TEST_LEX_MAX_TOKENS];
  u32 count; /* tokens before end of file */
  u32 errorCount;
  u16 firstError;
} TestLexResult;

static void TestLexRun(const char* _text, LexLanguage _language, TestLexResult* _result)
{
  memset(_result, 0, sizeof *_result);
  Arena arena;
  ArenaInit(&arena);
  Diag diag;
  DiagInit(&diag, nullptr);
  Source source;
  SourceInit(&source, &arena, "t.c", (const u8*)_text, (u32)strlen(_text));
  Lexer lexer;
  LexInit(&lexer, &source, &arena, &diag, _language);
  for (;;)
  {
    LexToken token = LexNext(&lexer);
    if (token.kind == (u16)LexKindEof || _result->count == TEST_LEX_MAX_TOKENS)
    {
      break;
    }
    token.text = nullptr; /* arena-owned: released below */
    _result->tokens[_result->count++] = token;
  }
  _result->errorCount = diag.errorCount;
  _result->firstError = diag.firstErrorNumber;
  DiagFree(&diag);
  ArenaRelease(&arena);
}

/* Lexes one integer constant and checks its value and type. */
static void TestLexNumber(const char* _text, u64 _value, LexIntType _type)
{
  TestLexResult result;
  TestLexRun(_text, LexLanguageC23, &result);
  TEST_EQ(result.errorCount, 0);
  TEST_EQ(result.count, 1);
  TEST_EQ(result.tokens[0].kind, LexKindNumber);
  TEST_EQ(result.tokens[0].value, _value);
  TEST_EQ(result.tokens[0].intType, _type);
}

static void TestLexError(const char* _text, u16 _number)
{
  TestLexResult result;
  TestLexRun(_text, LexLanguageC23, &result);
  TEST_EQ(result.firstError, _number);
}

void TestLex(void)
{
  TestLexResult result;
  TestLexRun("unsigned Mix(unsigned _x) { return _x * 2u; } // done", LexLanguageC23, &result);
  static const LexKind EXPECTED[] = {LexKindKwUnsigned,  LexKindIdent,       LexKindPunctLParen, LexKindKwUnsigned, LexKindIdent,
                                     LexKindPunctRParen, LexKindPunctLBrace, LexKindKwReturn,    LexKindIdent,      LexKindPunctStar,
                                     LexKindNumber,      LexKindPunctSemi,   LexKindPunctRBrace};
  TEST_EQ(result.count, sizeof EXPECTED / sizeof EXPECTED[0]);
  for (u32 i = 0; i < result.count && i < sizeof EXPECTED / sizeof EXPECTED[0]; i++)
  {
    TEST_EQ(result.tokens[i].kind, EXPECTED[i]);
  }
  TEST_EQ(result.errorCount, 0);

  TestLexRun("a<<=b>>c->d...e", LexLanguageC23, &result);
  TEST_EQ(result.count, 9);
  TEST_EQ(result.tokens[1].kind, LexKindPunctShlAssign);
  TEST_EQ(result.tokens[3].kind, LexKindPunctShr);
  TEST_EQ(result.tokens[5].kind, LexKindPunctArrow);
  TEST_EQ(result.tokens[7].kind, LexKindPunctEllipsis);

  TestLexNumber("0", 0, LexIntTypeInt);
  TestLexNumber("2147483647", 2147483647u, LexIntTypeInt);
  TestLexNumber("2147483648", 2147483648u, LexIntTypeLongLong); /* decimal: int, long, long long */
  TestLexNumber("0x80000000", 0x80000000u, LexIntTypeUnsignedInt);
  TestLexNumber("4294967295", 4294967295u, LexIntTypeLongLong);
  TestLexNumber("0xFFFFFFFFFFFFFFFF", UINT64_MAX, LexIntTypeUnsignedLongLong);
  TestLexNumber("017", 15, LexIntTypeInt);
  TestLexNumber("0b101", 5, LexIntTypeInt);
  TestLexNumber("1'000'000", 1000000, LexIntTypeInt);
  TestLexNumber("43u", 43, LexIntTypeUnsignedInt);
  TestLexNumber("1l", 1, LexIntTypeLong);
  TestLexNumber("1UL", 1, LexIntTypeUnsignedLong);
  TestLexNumber("1ll", 1, LexIntTypeLongLong);
  TestLexNumber("1uLL", 1, LexIntTypeUnsignedLongLong);
  TestLexNumber("0xffffffffu", 0xFFFFFFFFu, LexIntTypeUnsignedInt);

  TestLexError("18446744073709551616", 2003);
  TestLexError("09", 2002);
  TestLexError("1lul", 2002);
  TestLexError("1.5", 2011);
  TestLexError("'a'", 2011);
  TestLexError("@", 2001);
  TestLexError("/* open", 2004);
  TestLexError("#include <stdio.h>\nint", 2010);

  TestLexRun("#define X 1\nint", LexLanguageC23, &result);
  TEST_EQ(result.count, 1); /* the directive is reported and skipped */
  TEST_EQ(result.tokens[0].kind, LexKindKwInt);

  TestLexRun("_Countof", LexLanguageC23, &result);
  TEST_EQ(result.tokens[0].kind, LexKindIdent);
  TestLexRun("_Countof", LexLanguageC2y, &result);
  TEST_EQ(result.tokens[0].kind, LexKindKwUCountof);

  TestLexRun("a /* b */ \\\nc // d", LexLanguageC23, &result);
  TEST_EQ(result.count, 2); /* comments and a line splice between tokens are whitespace */
}
