/* strlit.c - reuse of identical string literals (TCC.EXE code segment 207b).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */


#include "tcc.h"

/* The newest string literal occupies the string segment from offset start to its end (seg_size[SEG_STRING]).
 * If the same bytes already occur earlier in the segment, the new copy is dropped and the earlier offset is
 * returned; otherwise start is returned. Only a string that does not cross a 1K block boundary is looked up. */
int merge_string_literal(int start)
{
  unsigned length = seg_size[SEG_STRING] - (unsigned)start;
  if (!length || (unsigned)start < length || ((seg_size[SEG_STRING] - 1) / 1024 != (unsigned)start / 1024))
    return start;
  const char* text = seg_cur_block[SEG_STRING]->data + ((unsigned)start % 1024);
  DataBlock* chunk = seg_first_block[SEG_STRING];
  for (unsigned offset = 0; offset + length <= (unsigned)start; offset++)
  {
    if (offset && offset % 1024 == 0)
      chunk = chunk->next;
    DataBlock* block = chunk;
    unsigned index = offset % 1024;
    unsigned matched = 0;
    while (matched < length && block->data[index] == text[matched])
    {
      matched++;
      if (++index == 1024)
      {
        index = 0;
        block = block->next;
      }
    }
    if (matched == length)
    {
      seg_size[SEG_STRING] = (unsigned)start;
      seg_cur_block[SEG_STRING]->used = (unsigned)start % 1024;
      return (int)offset;
    }
  }
  return start;
}