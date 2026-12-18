/* core.c */
#include "core.h"

#include <stdio.h>
#include <stdlib.h>

void NcFatal(const char* _file, int _line, const char* _message)
{
  fflush(stdout);
  fprintf(stderr, "%s(%d): ncc internal error: %s\n", _file, _line, _message);
  fflush(stderr);
  exit(3);
}

void* NcRealloc(void* _block, size_t _sizeBytes)
{
  void* grown = realloc(_block, _sizeBytes == 0 ? 1 : _sizeBytes);
  if (grown == nullptr)
  {
    NcFatal(__FILE__, __LINE__, "out of memory");
  }
  return grown;
}

void NcFree(void* _block)
{
  free(_block);
}

bool NcFitsUnsigned(u64 _value, u32 _bitWidth)
{
  NC_ASSERT(_bitWidth >= 1 && _bitWidth <= 64);
  return _bitWidth == 64 || _value < ((u64)1 << _bitWidth);
}

bool NcFitsSigned(i64 _value, u32 _bitWidth)
{
  NC_ASSERT(_bitWidth >= 1 && _bitWidth <= 64);
  if (_bitWidth == 64)
  {
    return true;
  }
  i64 limit = (i64)((u64)1 << (_bitWidth - 1));
  return _value >= -limit && _value < limit;
}
