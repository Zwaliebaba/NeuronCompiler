/* memory.h - session, translation-unit and function arenas. */
#ifndef NC_MEMORY_H
#define NC_MEMORY_H
#include <stddef.h>
void* MemoryAlloc(size_t _sizeBytes);
void* MemoryAllocFunction(size_t _sizeBytes);
void MemoryMarkUnit(void);
void MemoryResetUnit(void);
void MemoryResetFunction(void);
void MemoryRelease(void);
#endif
