/* buf.c */
#include "buf.h"

#include <stdio.h>
#include <string.h>

void BufFree(Buf* _buf)
{
  NcFree(_buf->bytes);
  memset(_buf, 0, sizeof *_buf);
}

void BufReserve(Buf* _buf, u32 _sizeBytes)
{
  if (_sizeBytes <= _buf->capacityBytes)
  {
    return;
  }
  u32 capacity = _buf->capacityBytes < 256u ? 256u : _buf->capacityBytes;
  while (capacity < _sizeBytes)
  {
    NC_ASSERT(capacity <= UINT32_MAX / 2u);
    capacity *= 2u;
  }
  _buf->bytes = (u8*)NcRealloc(_buf->bytes, capacity);
  _buf->capacityBytes = capacity;
}

void BufAppend(Buf* _buf, const void* _data, u32 _sizeBytes)
{
  NC_ASSERT(_sizeBytes <= UINT32_MAX - _buf->sizeBytes - 1u);
  BufReserve(_buf, _buf->sizeBytes + _sizeBytes + 1u);
  if (_sizeBytes != 0)
  {
    memcpy(_buf->bytes + _buf->sizeBytes, _data, _sizeBytes);
  }
  _buf->sizeBytes += _sizeBytes;
}

void BufAppendZeros(Buf* _buf, u32 _sizeBytes)
{
  NC_ASSERT(_sizeBytes <= UINT32_MAX - _buf->sizeBytes - 1u);
  BufReserve(_buf, _buf->sizeBytes + _sizeBytes + 1u);
  memset(_buf->bytes + _buf->sizeBytes, 0, _sizeBytes);
  _buf->sizeBytes += _sizeBytes;
}

void BufAppendU8(Buf* _buf, u8 _value)
{
  BufAppend(_buf, &_value, 1);
}

void BufAppendU16(Buf* _buf, u16 _value)
{
  u8 bytes[2] = {(u8)(_value & 0xFFu), (u8)(_value >> 8)};
  BufAppend(_buf, bytes, 2);
}

void BufAppendU32(Buf* _buf, u32 _value)
{
  u8 bytes[4] = {(u8)(_value & 0xFFu), (u8)((_value >> 8) & 0xFFu), (u8)((_value >> 16) & 0xFFu), (u8)(_value >> 24)};
  BufAppend(_buf, bytes, 4);
}

void BufAppendText(Buf* _buf, const char* _text)
{
  BufAppend(_buf, _text, (u32)strlen(_text));
}

void BufFormat(Buf* _buf, const char* _format, ...)
{
  va_list args;
  va_start(args, _format);
  BufFormatV(_buf, _format, args);
  va_end(args);
}

void BufFormatV(Buf* _buf, const char* _format, va_list _args)
{
  va_list probe;
  va_copy(probe, _args);
  int needed = vsnprintf(nullptr, 0, _format, probe);
  va_end(probe);
  NC_ASSERT(needed >= 0);
  BufReserve(_buf, _buf->sizeBytes + (u32)needed + 1u);
  int written = vsnprintf((char*)_buf->bytes + _buf->sizeBytes, (size_t)needed + 1u, _format, _args);
  NC_ASSERT(written == needed);
  _buf->sizeBytes += (u32)needed;
}

void BufPatchU32(Buf* _buf, u32 _offsetBytes, u32 _value)
{
  NC_ASSERT(_offsetBytes <= _buf->sizeBytes && _buf->sizeBytes - _offsetBytes >= 4u);
  u8* at = _buf->bytes + _offsetBytes;
  at[0] = (u8)(_value & 0xFFu);
  at[1] = (u8)((_value >> 8) & 0xFFu);
  at[2] = (u8)((_value >> 16) & 0xFFu);
  at[3] = (u8)(_value >> 24);
}

u32 BufReadU32(const Buf* _buf, u32 _offsetBytes)
{
  NC_ASSERT(_offsetBytes <= _buf->sizeBytes && _buf->sizeBytes - _offsetBytes >= 4u);
  const u8* at = _buf->bytes + _offsetBytes;
  return (u32)at[0] | ((u32)at[1] << 8) | ((u32)at[2] << 16) | ((u32)at[3] << 24);
}

const char* BufText(Buf* _buf)
{
  BufReserve(_buf, _buf->sizeBytes + 1u);
  _buf->bytes[_buf->sizeBytes] = 0;
  return (const char*)_buf->bytes;
}
