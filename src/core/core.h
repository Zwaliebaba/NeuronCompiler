/* core.h — fixed-width shorthand, assertions and heap growth for the whole compiler (Design/02 §3). */
#ifndef NC_CORE_H
#define NC_CORE_H

#include "compiler.h"

#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

/* A compiler defect: prints the location and exits with status 3. Never a user error (R18). */
[[noreturn]] void NcFatal(const char* _file, int _line, const char* _message);

#define NC_ASSERT(cond) ((cond) ? (void)0 : NcFatal(__FILE__, __LINE__, "assertion failed: " #cond))
#define NC_UNREACHABLE() NcFatal(__FILE__, __LINE__, "unreachable")

/* Heap growth for vectors that are not arena-owned (R13). Both exit through NcFatal on exhaustion. */
[[nodiscard]] void* NcRealloc(void* _block, size_t _sizeBytes);
void NcFree(void* _block);

/* Range checks for encoders and record writers. */
bool NcFitsUnsigned(u64 _value, u32 _bitWidth);
bool NcFitsSigned(i64 _value, u32 _bitWidth);

#endif
