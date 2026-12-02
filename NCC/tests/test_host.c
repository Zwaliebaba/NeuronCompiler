/* test_host.c - host services, arenas and floating constant regression tests. */
#include "../NCC/float.h"
#include "../NCC/memory.h"
#include "../NCC/os.h"

#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Test callbacks share these counters with the test driver. */
static unsigned g_failures;
static unsigned g_files;

static void TestCheck(bool _condition, const char* _description)
{
  if (!_condition)
  {
    fprintf(stderr, "FAIL: %s\n", _description);
    g_failures++;
  }
}

/* These are the compiler diagnostics and cleanup hooks used by the host modules. */
void fatal(int _message, ...)
{
  fprintf(stderr, "Unexpected fatal diagnostic %d\n", _message);
  exit(1);
}

void out_abort(void)
{
  exit(1);
}

static uint64_t TestDoubleBits(const char* _value)
{
  uint64_t result;
  FloatToDouble(_value, &result);
  return result;
}

static void TestLiteral(const char* _text, uint64_t _expected)
{
  char value[10];
  FloatParse(_text, value);
  uint64_t actual = TestDoubleBits(value);
  if (actual != _expected)
  {
    fprintf(stderr, "FAIL: %s: %016" PRIx64 " != %016" PRIx64 "\n", _text, actual, _expected);
    g_failures++;
  }
}

static void TestFloat(void)
{
  TestLiteral("0.0", UINT64_C(0));
  TestLiteral("-0.0", UINT64_C(0x8000000000000000));
  TestLiteral("1.0", UINT64_C(0x3ff0000000000000));
  TestLiteral("0.5", UINT64_C(0x3fe0000000000000));
  TestLiteral("0.1", UINT64_C(0x3fb999999999999a));
  TestLiteral("3.141592653589793", UINT64_C(0x400921fb54442d18));
  TestLiteral("1e-300", UINT64_C(0x01a56e1fc2f8f359));
  TestLiteral("1e300", UINT64_C(0x7e37e43c8800759c));
  TestLiteral("1e-5000", UINT64_C(0));
  TestLiteral("1e5000", UINT64_C(0x7ff0000000000000));

  char value[10];
  char other[10] = {0, 0, 0, 0, 0, 0, 0, (char)0x80, (char)0xca, 0x3f};
  FloatFromInt(1, value);
  FloatAdd(value, other);
  TestCheck(TestDoubleBits(value) == UINT64_C(0x3ff0000000000000), "double tie rounds to even");
  FloatAdd(value, other);
  TestCheck(TestDoubleBits(value) == UINT64_C(0x3ff0000000000001), "double increment above tie");
  FloatFromInt(INT32_MIN, value);
  TestCheck(FloatToInt(value) == INT32_MIN, "signed integer conversion");
  FloatFromUint(UINT32_MAX, value);
  TestCheck(FloatToUint(value) == UINT32_MAX, "unsigned integer conversion");
  FloatParse("16777217", value);
  FloatRoundToFloat(value);
  TestCheck(FloatToUint(value) == 16777216, "float tie rounds to even");
  FloatParse("9007199254740993", value);
  FloatRoundToDouble(value);
  TestCheck(TestDoubleBits(value) == UINT64_C(0x4340000000000000), "double rounding stores an extended value");

  FloatFromUint(2065568232u, value);
  FloatFromUint(935349287u, other);
  FloatDivide(value, other);
  const unsigned char expectedQuotient[10] = {0x00, 0x1c, 0x9b, 0x5b, 0xc1, 0x6c, 0x55, 0x8d, 0x00, 0x40};
  TestCheck(memcmp(value, expectedQuotient, sizeof value) == 0, "extended quotient rounds to its own 64-bit precision");

  uint32_t state = 17;
  for (unsigned i = 0; i < 10000; i++)
  {
    state = state * 1664525u + 1013904223u;
    uint32_t left = state;
    state = state * 1664525u + 1013904223u;
    uint32_t right = state | 1;
    FloatFromUint(right, other);
    for (unsigned operation = 0; operation < 4; operation++)
    {
      FloatFromUint(left, value);
      double expected;
      if (operation == 0)
      {
        FloatAdd(value, other);
        expected = (double)left + (double)right;
      }
      else if (operation == 1)
      {
        FloatSubtract(value, other);
        expected = (double)left - (double)right;
      }
      else if (operation == 2)
      {
        FloatMultiply(value, other);
        expected = (double)left * (double)right;
      }
      else
      {
        FloatDivide(value, other);
        expected = (double)left / (double)right;
      }
      uint64_t bits;
      memcpy(&bits, &expected, sizeof bits);
      uint64_t actual = TestDoubleBits(value);
      /* An intermediate extended quotient can double-round at a double tie. */
      uint64_t difference = actual > bits ? actual - bits : bits - actual;
      TestCheck(difference == 0 || (operation == 3 && difference == 1), "extended arithmetic agrees within its final rounding step");
    }
  }
}

static void TestMemory(void)
{
  unsigned char* session = MemoryAlloc(1);
  *session = 42;
  for (unsigned round = 0; round < 4; round++)
  {
    MemoryMarkUnit();
    for (size_t sizeBytes = 1; sizeBytes <= 100000; sizeBytes *= 10)
    {
      unsigned char* memory = MemoryAlloc(sizeBytes);
      TestCheck((uintptr_t)memory % alignof(max_align_t) == 0, "arena allocation alignment");
      memset(memory, 0xa5, sizeBytes);
      memory = MemoryAllocFunction(sizeBytes);
      TestCheck((uintptr_t)memory % alignof(max_align_t) == 0, "function allocation alignment");
      memset(memory, 0x5a, sizeBytes);
    }
    MemoryResetFunction();
    MemoryResetUnit();
    TestCheck(*session == 42, "unit reset preserves session allocations");
  }
  MemoryRelease();
}

static int TestFile(char* _path)
{
  TestCheck(OsFileExists(_path), "enumerated file exists");
  g_files++;
  return 1;
}

static int TestStopFile(char* _path)
{
  g_files++;
  return 0;
}

static void TestOs(void)
{
  char drive[3], directory[OS_PATH_BYTES], name[OS_PATH_BYTES], extension[OS_PATH_BYTES], merged[OS_PATH_BYTES];
  TestCheck(OsSplitPath("C:/some directory/long name.c", drive, directory, name, extension) == 2, "path extension flag");
  OsMergePath(merged, drive, directory, name, extension);
  TestCheck(strcmp(merged, "C:/some directory/long name.c") == 0, "path round trip with spaces");
  TestCheck(OsComparePath("HELLO.C", "hello.c") == 0, "case-insensitive path comparison");
  int handle = OsCreate("host_file.tmp");
  TestCheck(handle >= 0, "create file");
  const unsigned char bytes[] = {0, 13, 10, 26, 255};
  TestCheck(OsWrite(handle, bytes, sizeof bytes) == sizeof bytes, "binary write");
  TestCheck(OsClose(handle) == 0, "close output");
  handle = OsOpenRead("host_file.tmp");
  unsigned char actual[sizeof bytes];
  TestCheck(OsRead(handle, actual, sizeof actual) == sizeof actual && memcmp(bytes, actual, sizeof bytes) == 0, "binary read");
  TestCheck(OsSeek(handle, 0, 0) == 0, "seek input");
  OsClose(handle);
  TestCheck(OsFileTimestamp("host_file.tmp") != 0, "file timestamp");
  for (unsigned i = 0; i < 200; i++)
  {
    g_files = 0;
    TestCheck(OsForEachFile("host_file.*", TestFile) == 1 && g_files == 1, "wildcard enumeration");
    g_files = 0;
    TestCheck(OsForEachFile("host_file.*", TestStopFile) == 0 && g_files == 1, "stop enumeration early");
  }
  TestCheck(OsRemove("host_file.tmp") == 0, "remove file");
  TestCheck(OsForEachFile("host_file.*", TestFile) == -1, "missing wildcard");
#if defined(_WIN32)
  TestCheck(OsRunProgram("cmd.exe", "/d /c exit 7") == 7, "child exit status");
#else
  TestCheck(OsRunProgram("/bin/sh", "-c \"exit 7\"") == 7, "child exit status");
#endif
}

int main(void)
{
  TestFloat();
  TestMemory();
  TestOs();
  if (g_failures)
    return 1;
  puts("Host regression tests passed");
  return 0;
}
