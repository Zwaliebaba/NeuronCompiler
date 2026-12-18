/* test_main.c — runs every suite and reports each failed check. */
#include "test.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

typedef struct TestSuite
{
  const char* name;
  void (*run)(void);
} TestSuite;

/* Every suite entry point must be listed here, or it compiles, links and never runs (AGENTS.md §2). */
static const TestSuite TEST_SUITES[] = {
  {"core", TestCore},
  {"lex", TestLex},
  {"a64", TestA64},
  {"compile", TestCompile},
};

/* The harness counts across suites; tests are single-threaded. */
static u32 g_checkCount;
static u32 g_failureCount;

void TestCheck(bool _condition, const char* _file, int _line, const char* _text)
{
  g_checkCount++;
  if (!_condition)
  {
    g_failureCount++;
    printf("%s(%d): check failed: %s\n", _file, _line, _text);
  }
}

void TestCheckU64(u64 _actual, u64 _expected, const char* _file, int _line, const char* _text)
{
  g_checkCount++;
  if (_actual != _expected)
  {
    g_failureCount++;
    printf("%s(%d): check failed: %s: got 0x%" PRIx64 ", expected 0x%" PRIx64 "\n", _file, _line, _text, _actual, _expected);
  }
}

void TestCheckText(const char* _actual, const char* _expected, const char* _file, int _line, const char* _text)
{
  g_checkCount++;
  if (_actual == nullptr || strcmp(_actual, _expected) != 0)
  {
    g_failureCount++;
    printf("%s(%d): check failed: %s\n  got:      \"%s\"\n  expected: \"%s\"\n", _file, _line, _text,
           _actual == nullptr ? "(null)" : _actual, _expected);
  }
}

int main(void)
{
  for (size_t i = 0; i < sizeof TEST_SUITES / sizeof TEST_SUITES[0]; i++)
  {
    u32 failuresBefore = g_failureCount;
    u32 checksBefore = g_checkCount;
    TEST_SUITES[i].run();
    printf("suite %-8s %5u checks, %u failed\n", TEST_SUITES[i].name, (unsigned)(g_checkCount - checksBefore),
           (unsigned)(g_failureCount - failuresBefore));
  }
  printf("ncc-test: %u checks, %u failed\n", (unsigned)g_checkCount, (unsigned)g_failureCount);
  return g_failureCount == 0 ? 0 : 1;
}
