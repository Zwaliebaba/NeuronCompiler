/* memory.c - native aligned arenas, without DOS segments or per-object free. */
#include "memory.h"
#include "tcc.h"

enum
{
  MEMORY_CHUNK_BYTES = 64 * 1024
};

typedef struct MemoryChunk
{
  struct MemoryChunk* next;
  size_t sizeBytes;
  size_t usedBytes;
  alignas(max_align_t) unsigned char data[];
} MemoryChunk;

typedef struct MemoryArena
{
  MemoryChunk* head;
} MemoryArena;

/* The single compiler invocation owns the arenas and the current unit mark. */
static MemoryArena g_unitArena;
static MemoryArena g_functionArena;
static MemoryChunk* g_unitMark;
static size_t g_unitMarkBytes;

static void* MemoryArenaAlloc(MemoryArena* _arena, size_t _sizeBytes)
{
  size_t alignBytes = alignof(max_align_t);
  if (_sizeBytes > SIZE_MAX - alignBytes)
    fatal(6);
  size_t sizeBytes = (_sizeBytes + alignBytes - 1) & ~(alignBytes - 1);
  if (!sizeBytes)
    sizeBytes = alignBytes;
  MemoryChunk* chunk = _arena->head;
  if (!chunk || sizeBytes > chunk->sizeBytes - chunk->usedBytes)
  {
    size_t chunkBytes = sizeBytes > MEMORY_CHUNK_BYTES ? sizeBytes : MEMORY_CHUNK_BYTES;
    if (chunkBytes > SIZE_MAX - sizeof *chunk)
      fatal(6);
    chunk = realloc(nullptr, sizeof *chunk + chunkBytes);
    if (!chunk)
      fatal(6);
    chunk->next = _arena->head;
    chunk->sizeBytes = chunkBytes;
    chunk->usedBytes = 0;
    _arena->head = chunk;
  }
  void* result = chunk->data + chunk->usedBytes;
  chunk->usedBytes += sizeBytes;
  memset(result, 0, sizeBytes);
  return result;
}

static void MemoryArenaReset(MemoryArena* _arena, MemoryChunk* _mark, size_t _usedBytes)
{
  while (_arena->head != _mark)
  {
    MemoryChunk* chunk = _arena->head;
    _arena->head = chunk->next;
    free(chunk);
  }
  if (_mark)
    _mark->usedBytes = _usedBytes;
}

void* MemoryAlloc(size_t _sizeBytes)
{
  return MemoryArenaAlloc(&g_unitArena, _sizeBytes);
}
void* MemoryAllocFunction(size_t _sizeBytes)
{
  return MemoryArenaAlloc(&g_functionArena, _sizeBytes);
}
void MemoryMarkUnit(void)
{
  g_unitMark = g_unitArena.head;
  g_unitMarkBytes = g_unitMark ? g_unitMark->usedBytes : 0;
}
void MemoryResetUnit(void)
{
  MemoryResetFunction();
  MemoryArenaReset(&g_unitArena, g_unitMark, g_unitMarkBytes);
}
void MemoryResetFunction(void)
{
  MemoryArenaReset(&g_functionArena, nullptr, 0);
}
void MemoryRelease(void)
{
  MemoryResetFunction();
  MemoryArenaReset(&g_unitArena, nullptr, 0);
  g_unitMark = nullptr;
  g_unitMarkBytes = 0;
}
