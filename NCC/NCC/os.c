/* os.c - the only compiler module that includes host-specific headers. */
#include "os.h"

#include "tcc.h"

#include <errno.h>
#include <signal.h>
#include <time.h>

#if defined(_WIN32)
#include <fcntl.h>
#include <io.h>
#include <process.h>
#include <sys/stat.h>
#else
#include <fcntl.h>
#include <glob.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

/* A signal handler records the interrupt for normal compiler code to handle. */
static volatile sig_atomic_t g_interrupted;

static void OsHandleInterrupt(int _signal)
{
  g_interrupted = 1;
}

void OsInit(void)
{
  signal(SIGINT, OsHandleInterrupt);
}

void OsPollInterrupt(void)
{
  if (g_interrupted)
  {
    out_abort();
    exit(1);
  }
}

void OsGetCompileTime(struct DosDate* _date, struct DosTime* _time)
{
  const char* epoch = getenv("SOURCE_DATE_EPOCH");
  /* A fixed default keeps the built-in macros independent of the host clock. */
  time_t seconds = epoch ? (time_t)strtoll(epoch, nullptr, 10) : 0;
  struct tm* parts = gmtime(&seconds);
  if (!parts)
  {
    seconds = 0;
    parts = gmtime(&seconds);
  }
  _date->da_year = (unsigned)(parts->tm_year + 1900);
  _date->da_mon = (char)(parts->tm_mon + 1);
  _date->da_day = (char)parts->tm_mday;
  _time->ti_hour = (unsigned char)parts->tm_hour;
  _time->ti_min = (unsigned char)parts->tm_min;
  _time->ti_sec = (unsigned char)parts->tm_sec;
  _time->ti_hund = 0;
}

void OsExecutablePath(char* _path, size_t _sizeBytes, const char* _fallback)
{
  const char* name = _fallback;
#if defined(_WIN32)
  char* executable = nullptr;
  if (_get_pgmptr(&executable) == 0 && executable)
    name = executable;
#endif
  snprintf(_path, _sizeBytes, "%s", name);
}

int OsOpenRead(const char* _path)
{
#if defined(_WIN32)
  return _open(_path, _O_RDONLY | _O_BINARY);
#else
  return open(_path, O_RDONLY);
#endif
}

int OsCreate(const char* _path)
{
#if defined(_WIN32)
  return _open(_path, _O_CREAT | _O_TRUNC | _O_WRONLY | _O_BINARY, _S_IREAD | _S_IWRITE);
#else
  return open(_path, O_CREAT | O_TRUNC | O_WRONLY, 0666);
#endif
}

int OsRead(int _handle, void* _buffer, unsigned _sizeBytes)
{
#if defined(_WIN32)
  return _read(_handle, _buffer, _sizeBytes);
#else
  return (int)read(_handle, _buffer, _sizeBytes);
#endif
}

int OsWrite(int _handle, const void* _buffer, unsigned _sizeBytes)
{
#if defined(_WIN32)
  return _write(_handle, _buffer, _sizeBytes);
#else
  return (int)write(_handle, _buffer, _sizeBytes);
#endif
}

int OsClose(int _handle)
{
#if defined(_WIN32)
  return _close(_handle);
#else
  return close(_handle);
#endif
}

int32_t OsSeek(int _handle, int32_t _offsetBytes, int _origin)
{
#if defined(_WIN32)
  return (int32_t)_lseek(_handle, _offsetBytes, _origin);
#else
  return (int32_t)lseek(_handle, _offsetBytes, _origin);
#endif
}

int OsRemove(const char* _path)
{
  return remove(_path);
}

int OsFileExists(const char* _path)
{
#if defined(_WIN32)
  struct _finddata_t entry;
  intptr_t search = _findfirst(_path, &entry);
  if (search == -1)
    return 0;
  _findclose(search);
  return 1;
#else
  glob_t matches = {};
  int result = glob(_path, 0, nullptr, &matches);
  globfree(&matches);
  return result == 0;
#endif
}

uint32_t OsFileTimestamp(const char* _path)
{
#if defined(_WIN32)
  struct _stat64 info;
  if (_stat64(_path, &info) != 0)
    return 0;
#else
  struct stat info;
  if (stat(_path, &info) != 0)
    return 0;
#endif
  time_t seconds = (time_t)info.st_mtime;
  struct tm* parts = gmtime(&seconds);
  if (!parts || parts->tm_year < 80 || parts->tm_year > 207)
    return 0;
  uint32_t date = ((uint32_t)(parts->tm_year - 80) << 9) | ((uint32_t)(parts->tm_mon + 1) << 5) | (uint32_t)parts->tm_mday;
  uint32_t time = ((uint32_t)parts->tm_hour << 11) | ((uint32_t)parts->tm_min << 5) | (uint32_t)(parts->tm_sec / 2);
  return (date << 16) | time;
}

int OsForEachFile(const char* _pattern, int (*_callback)(char*))
{
#if defined(_WIN32)
  struct _finddata_t entry;
  intptr_t search = _findfirst(_pattern, &entry);
  if (search == -1)
    return -1;
  const char* name = _pattern;
  for (const char* part = _pattern; *part; part++)
    if (*part == '/' || *part == '\\' || *part == ':')
      name = part + 1;
  int result = -1;
  do
  {
    if (entry.attrib & (_A_SUBDIR | _A_HIDDEN | _A_SYSTEM))
      continue;
    char filename[OS_PATH_BYTES];
    int sizeBytes = snprintf(filename, sizeof filename, "%.*s%s", (int)(name - _pattern), _pattern, entry.name);
    if (sizeBytes < 0 || (size_t)sizeBytes >= sizeof filename)
      break;
    result = 1;
    if (!_callback(filename))
    {
      result = 0;
      break;
    }
  } while (_findnext(search, &entry) == 0);
  _findclose(search);
  return result;
#else
  glob_t matches = {};
  if (glob(_pattern, 0, nullptr, &matches) != 0)
  {
    globfree(&matches);
    return -1;
  }
  int result = -1;
  for (size_t i = 0; i < matches.gl_pathc; i++)
  {
    struct stat info;
    if (stat(matches.gl_pathv[i], &info) != 0 || !S_ISREG(info.st_mode))
      continue;
    result = 1;
    if (!_callback(matches.gl_pathv[i]))
    {
      result = 0;
      break;
    }
  }
  globfree(&matches);
  return result;
#endif
}

int OsRunProgram(const char* _program, const char* _arguments)
{
  char text[OS_PATH_BYTES];
  char program[OS_PATH_BYTES];
  char* arguments[128];
  size_t count = 1;
  if (strlen(_arguments) >= sizeof text || strlen(_program) >= sizeof program)
    return -1;
  strcpy(text, _arguments);
  strcpy(program, _program);
  arguments[0] = program;
  char* current = text;
  while (*current)
  {
    while (isspace((unsigned char)*current))
      current++;
    if (!*current)
      break;
    if (count + 1 >= sizeof arguments / sizeof arguments[0])
      return -1;
    char* output = current;
    arguments[count++] = output;
    bool quoted = false;
    while (*current && (quoted || !isspace((unsigned char)*current)))
    {
      if (*current == '"')
        quoted = !quoted;
      else
        *output++ = *current;
      current++;
    }
    if (quoted)
      return -1;
    if (*current)
      current++;
    *output = 0;
  }
  arguments[count] = nullptr;
#if defined(_WIN32)
  return (int)_spawnvp(_P_WAIT, _program, (const char* const*)arguments);
#else
  pid_t child = fork();
  if (child < 0)
    return -1;
  if (child == 0)
  {
    execvp(_program, arguments);
    _exit(127);
  }
  int status;
  while (waitpid(child, &status, 0) < 0)
    if (errno != EINTR)
      return -1;
  return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
#endif
}

int OsComparePath(const char* _left, const char* _right)
{
  for (;; _left++, _right++)
  {
    int left = tolower((unsigned char)*_left);
    int right = tolower((unsigned char)*_right);
    if (left != right || !left)
      return left - right;
  }
}

static void OsCopyPart(char* _destination, const char* _begin, const char* _end)
{
  if (_destination)
  {
    size_t sizeBytes = (size_t)(_end - _begin);
    memcpy(_destination, _begin, sizeBytes);
    _destination[sizeBytes] = 0;
  }
}

int OsSplitPath(const char* _path, char* _drive, char* _directory, char* _name, char* _extension)
{
  const char* driveEnd = _path;
  if (_path[0] && _path[1] == ':')
    driveEnd += 2;
  const char* name = driveEnd;
  const char* extension = nullptr;
  const char* end = driveEnd;
  for (; *end; end++)
  {
    if (*end == '/' || *end == '\\')
    {
      name = end + 1;
      extension = nullptr;
    }
    else if (*end == '.')
      extension = end;
  }
  if (!extension || extension == name)
    extension = end;
  OsCopyPart(_drive, _path, driveEnd);
  OsCopyPart(_directory, driveEnd, name);
  OsCopyPart(_name, name, extension);
  OsCopyPart(_extension, extension, end);
  return extension != end ? 2 : 0;
}

void OsMergePath(char* _path, const char* _drive, const char* _directory, const char* _name, const char* _extension)
{
  _path[0] = 0;
  if (_drive)
    strcat(_path, _drive);
  if (_directory)
    strcat(_path, _directory);
  if (_name)
    strcat(_path, _name);
  if (_extension)
    strcat(_path, _extension);
}

void OsPathAddSlash(char* _path)
{
  size_t sizeBytes = strlen(_path);
  if (sizeBytes && _path[sizeBytes - 1] != '/' && _path[sizeBytes - 1] != '\\' && _path[sizeBytes - 1] != ':')
    strcat(_path, "/");
}
