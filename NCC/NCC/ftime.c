/* ftime.c - file timestamp used by legacy dependency records. */
#include "tcc.h"

int32_t get_file_timestamp(char* _path)
{
  return (int32_t)OsFileTimestamp(_path);
}
