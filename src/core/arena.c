/* arena.c */
#include "arena.h"

#include <string.h>

struct ArenaChunk
{
  ArenaChunk* next;
  size_t sizeBytes;
};

enum
{
  ARENA_HEADER_BYTES = 16
};

static_assert(sizeof(ArenaChunk) <= ARENA_HEADER_BYTES, "the chunk header fits its reserved space");

void ArenaInit(Arena* _arena)
{
  memset(_arena, 0, sizeof *_arena);
}

void ArenaRelease(Arena* _arena)
{
  ArenaChunk* chunk = _arena->head;
  while (chunk != nullptr)
  {
    ArenaChunk* next = chunk->next;
    NcFree(chunk);
    chunk = next;
  }
  memset(_arena, 0, sizeof *_arena);
}

void* ArenaAlloc(Arena* _arena, size_t _sizeBytes, size_t _alignBytes)
{
  NC_ASSERT(_alignBytes != 0 && (_alignBytes & (_alignBytes - 1)) == 0 && _alignBytes <= ARENA_HEADER_BYTES);
  size_t sizeBytes = _sizeBytes == 0 ? 1 : _sizeBytes;
  /* Pad by offset rather than by converting an integer back to a pointer. */
  size_t misalignBytes = (size_t)((uintptr_t)_arena->cur & (uintptr_t)(_alignBytes - 1));
  size_t padBytes = misalignBytes == 0 ? 0 : _alignBytes - misalignBytes;
  if (_arena->cur == nullptr || sizeBytes + padBytes > (size_t)(_arena->end - _arena->cur))
  {
    size_t chunkBytes = ARENA_CHUNK_BYTES;
    if (sizeBytes + ARENA_HEADER_BYTES > chunkBytes)
    {
      chunkBytes = sizeBytes + ARENA_HEADER_BYTES;
    }
    ArenaChunk* chunk = (ArenaChunk*)NcRealloc(nullptr, chunkBytes);
    chunk->next = _arena->head;
    chunk->sizeBytes = chunkBytes;
    _arena->head = chunk;
    _arena->cur = (u8*)chunk + ARENA_HEADER_BYTES;
    _arena->end = (u8*)chunk + chunkBytes;
    _arena->bytesReserved += chunkBytes;
    padBytes = 0; /* a chunk's payload starts ARENA_HEADER_BYTES-aligned */
  }
  u8* block = _arena->cur + padBytes;
  _arena->cur = block + sizeBytes;
  memset(block, 0, sizeBytes);
  return block;
}

char* ArenaStrndup(Arena* _arena, const char* _text, size_t _lengthBytes)
{
  char* copy = (char*)ArenaAlloc(_arena, _lengthBytes + 1, 1);
  memcpy(copy, _text, _lengthBytes);
  copy[_lengthBytes] = '\0';
  return copy;
}
