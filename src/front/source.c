/* source.c */
#include "source.h"

void SourceInit(Source* _source, Arena* _arena, const char* _fileName, const u8* _text, u32 _sizeBytes)
{
  u32 lineCount = 1;
  for (u32 i = 0; i < _sizeBytes; i++)
  {
    if (_text[i] == '\n')
    {
      lineCount++;
    }
  }
  u32* lineStarts = ARENA_NEW_ARRAY(_arena, u32, lineCount);
  u32 line = 1;
  for (u32 i = 0; i < _sizeBytes; i++)
  {
    if (_text[i] == '\n')
    {
      lineStarts[line++] = i + 1u;
    }
  }
  _source->fileName = _fileName;
  _source->text = _text;
  _source->sizeBytes = _sizeBytes;
  _source->lineStarts = lineStarts;
  _source->lineCount = lineCount;
}

void SourceLocate(const Source* _source, u32 _offsetBytes, u32* _line, u32* _column)
{
  u32 low = 0;
  u32 high = _source->lineCount;
  while (high - low > 1u)
  {
    u32 mid = low + (high - low) / 2u;
    if (_source->lineStarts[mid] <= _offsetBytes)
    {
      low = mid;
    }
    else
    {
      high = mid;
    }
  }
  *_line = low + 1u;
  *_column = _offsetBytes - _source->lineStarts[low] + 1u;
}
