/* os.h — the OS layer: whole-file input and output (Design/13 §5, Q-32). */
#ifndef NC_OS_H
#define NC_OS_H

#include "arena.h"
#include "core.h"

/* Reads a whole file into the arena and appends a NUL that `*_sizeBytes` does not count. */
bool OsReadFile(Arena* _arena, const char* _path, const u8** _bytes, u32* _sizeBytes);
/* Writes `<path>.ncc-tmp` and renames it over `_path`, so a failure leaves no partial file. */
bool OsWriteFile(const char* _path, const u8* _bytes, u32 _sizeBytes);
/* Deletes `_path` if it exists. */
void OsRemoveFile(const char* _path);

#endif
