/* os.h - host services used by the reconstructed compiler. */
#ifndef NC_OS_H
#define NC_OS_H

#include <stddef.h>
#include <stdint.h>

enum
{
  OS_PATH_BYTES = 4096
};

struct DosDate;
struct DosTime;

void OsInit(void);
void OsPollInterrupt(void);
void OsGetCompileTime(struct DosDate* _date, struct DosTime* _time);
void OsExecutablePath(char* _path, size_t _sizeBytes, const char* _fallback);
int OsOpenRead(const char* _path);
int OsCreate(const char* _path);
int OsRead(int _handle, void* _buffer, unsigned _sizeBytes);
int OsWrite(int _handle, const void* _buffer, unsigned _sizeBytes);
int OsClose(int _handle);
int32_t OsSeek(int _handle, int32_t _offsetBytes, int _origin);
int OsRemove(const char* _path);
int OsFileExists(const char* _path);
uint32_t OsFileTimestamp(const char* _path);
int OsForEachFile(const char* _pattern, int (*_callback)(char*));
int OsRunProgram(const char* _program, const char* _arguments);
int OsComparePath(const char* _left, const char* _right);
int OsSplitPath(const char* _path, char* _drive, char* _directory, char* _name, char* _extension);
void OsMergePath(char* _path, const char* _drive, const char* _directory, const char* _name, const char* _extension);
void OsPathAddSlash(char* _path);

#endif
