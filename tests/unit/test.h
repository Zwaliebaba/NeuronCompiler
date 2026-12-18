/* test.h — the unit-test harness (Design/14). A suite is a test_<module>.c with one entry point,
 * declared here and listed in TEST_SUITES in test_main.c (AGENTS.md §2). */
#ifndef NC_TEST_H
#define NC_TEST_H

#include "../../src/core/core.h"

void TestCheck(bool _condition, const char* _file, int _line, const char* _text);
void TestCheckU64(u64 _actual, u64 _expected, const char* _file, int _line, const char* _text);
void TestCheckText(const char* _actual, const char* _expected, const char* _file, int _line, const char* _text);

#define TEST_CHECK(cond) TestCheck((cond), __FILE__, __LINE__, #cond)
#define TEST_EQ(actual, expected) TestCheckU64((u64)(actual), (u64)(expected), __FILE__, __LINE__, #actual " == " #expected)
#define TEST_EQ_TEXT(actual, expected) TestCheckText((actual), (expected), __FILE__, __LINE__, #actual " == " #expected)

/* The suites. */
void TestCore(void);
void TestLex(void);
void TestA64(void);
void TestCompile(void);

#endif
