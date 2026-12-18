/* buf.h — growable byte buffers for object files and text (Design/02 §3). Values are written
 * little-endian byte by byte, so the output never depends on the host's byte order (R15). */
#ifndef NC_BUF_H
#define NC_BUF_H

#include "core.h"

#include <stdarg.h>

typedef struct Buf
{
  u8* bytes;
  u32 sizeBytes;
  u32 capacityBytes;
} Buf;

void BufFree(Buf* _buf);
void BufReserve(Buf* _buf, u32 _sizeBytes);
void BufAppend(Buf* _buf, const void* _data, u32 _sizeBytes);
void BufAppendZeros(Buf* _buf, u32 _sizeBytes);
void BufAppendU8(Buf* _buf, u8 _value);
void BufAppendU16(Buf* _buf, u16 _value);
void BufAppendU32(Buf* _buf, u32 _value);
void BufAppendText(Buf* _buf, const char* _text);
void BufFormat(Buf* _buf, const char* _format, ...);
void BufFormatV(Buf* _buf, const char* _format, va_list _args);
/* Overwrites four bytes at `_offsetBytes`, which must already exist. */
void BufPatchU32(Buf* _buf, u32 _offsetBytes, u32 _value);
u32 BufReadU32(const Buf* _buf, u32 _offsetBytes);
/* Returns the contents as a NUL-terminated string; the terminator is not counted in sizeBytes. */
const char* BufText(Buf* _buf);

#endif
