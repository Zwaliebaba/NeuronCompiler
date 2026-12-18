/* os.c — Windows only (Q-32). Nothing here needs Win32 yet: the C library covers whole-file I/O. */
#include "os.h"

#include "buf.h"

#include <stdio.h>
#include <string.h>

bool OsReadFile(Arena* _arena, const char* _path, const u8** _bytes, u32* _sizeBytes)
{
  FILE* file = fopen(_path, "rb");
  if (file == nullptr)
  {
    return false;
  }
  Buf contents = {0};
  u8 chunk[16384];
  size_t got = fread(chunk, 1, sizeof chunk, file);
  while (got != 0)
  {
    BufAppend(&contents, chunk, (u32)got);
    got = fread(chunk, 1, sizeof chunk, file);
  }
  bool failed = ferror(file) != 0;
  fclose(file);
  if (failed)
  {
    BufFree(&contents);
    return false;
  }
  u8* copy = (u8*)ArenaAlloc(_arena, (size_t)contents.sizeBytes + 1u, 1);
  if (contents.sizeBytes != 0)
  {
    memcpy(copy, contents.bytes, contents.sizeBytes);
  }
  copy[contents.sizeBytes] = 0;
  *_bytes = copy;
  *_sizeBytes = contents.sizeBytes;
  BufFree(&contents);
  return true;
}

bool OsWriteFile(const char* _path, const u8* _bytes, u32 _sizeBytes)
{
  Buf tempName = {0};
  BufFormat(&tempName, "%s.ncc-tmp", _path);
  const char* tempPath = BufText(&tempName);
  FILE* file = fopen(tempPath, "wb");
  if (file == nullptr)
  {
    BufFree(&tempName);
    return false;
  }
  bool ok = _sizeBytes == 0 || fwrite(_bytes, 1, _sizeBytes, file) == _sizeBytes;
  if (fclose(file) != 0)
  {
    ok = false;
  }
  if (ok)
  {
    remove(_path);
    ok = rename(tempPath, _path) == 0;
  }
  if (!ok)
  {
    remove(tempPath);
  }
  BufFree(&tempName);
  return ok;
}

void OsRemoveFile(const char* _path)
{
  remove(_path);
}
