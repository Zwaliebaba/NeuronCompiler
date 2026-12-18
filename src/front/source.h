/* source.h — a loaded source file and its line map (Design/03 §1). */
#ifndef NC_SOURCE_H
#define NC_SOURCE_H

#include "../core/arena.h"
#include "../core/core.h"

typedef struct Source
{
  const char* fileName;
  const u8* text; /* NUL-terminated; sizeBytes does not count the NUL */
  u32 sizeBytes;
  const u32* lineStarts; /* byte offset of each line's first character */
  u32 lineCount;
} Source;

/* `_text` must be NUL-terminated and outlive the Source. */
void SourceInit(Source* _source, Arena* _arena, const char* _fileName, const u8* _text, u32 _sizeBytes);
/* Maps a byte offset to a 1-based line and column; the column counts bytes. */
void SourceLocate(const Source* _source, u32 _offsetBytes, u32* _line, u32* _column);

#endif
