/* arena.h — region allocator with session, unit and function lifetimes (Design/02 §3, R13). */
#ifndef NC_ARENA_H
#define NC_ARENA_H

#include "core.h"

enum
{
  ARENA_CHUNK_BYTES = 64 * 1024
};

typedef struct ArenaChunk ArenaChunk; /* opaque: defined in arena.c */

typedef struct Arena
{
  ArenaChunk* head;
  u8* cur;
  u8* end;
  size_t bytesReserved;
} Arena;

void ArenaInit(Arena* _arena);
/* Ends the arena's lifetime: every allocation from it becomes invalid. */
void ArenaRelease(Arena* _arena);
/* Returns zeroed memory. */
[[nodiscard]] void* ArenaAlloc(Arena* _arena, size_t _sizeBytes, size_t _alignBytes);
[[nodiscard]] char* ArenaStrndup(Arena* _arena, const char* _text, size_t _lengthBytes);

#define ARENA_NEW(a, T) ((T*)ArenaAlloc((a), sizeof(T), alignof(T)))
#define ARENA_NEW_ARRAY(a, T, n) ((T*)ArenaAlloc((a), sizeof(T) * (size_t)(n), alignof(T)))

#endif
