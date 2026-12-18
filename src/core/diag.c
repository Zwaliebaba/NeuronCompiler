/* diag.c */
#include "diag.h"

#include <stdarg.h>
#include <string.h>

typedef struct DiagInfo
{
  u16 number;
  u8 severity; /* DiagSeverity */
  const char* format;
} DiagInfo;

static const DiagInfo DIAG_INFO[] = {
#define DIAG(name, number, severity, format) {(u16)(number), (u8)DiagSeverity##severity, format},
#include "diag.def"
#undef DIAG
};

static_assert(sizeof DIAG_INFO / sizeof DIAG_INFO[0] == (size_t)DiagIdCount, "one row per diagnostic");

void DiagInit(Diag* _diag, FILE* _stream)
{
  memset(_diag, 0, sizeof *_diag);
  _diag->stream = _stream;
}

void DiagFree(Diag* _diag)
{
  BufFree(&_diag->captured);
}

u16 DiagNumber(DiagId _id)
{
  NC_ASSERT((u32)_id < (u32)DiagIdCount);
  return DIAG_INFO[_id].number;
}

void DiagReport(Diag* _diag, const char* _fileName, u32 _line, u32 _column, DiagId _id, ...)
{
  va_list args;
  va_start(args, _id);
  DiagReportV(_diag, _fileName, _line, _column, _id, args);
  va_end(args);
}

void DiagReportV(Diag* _diag, const char* _fileName, u32 _line, u32 _column, DiagId _id, va_list _args)
{
  NC_ASSERT((u32)_id < (u32)DiagIdCount);
  const DiagInfo* info = &DIAG_INFO[_id];
  const char* severityText = "error";
  if (info->severity == (u8)DiagSeverityWarning)
  {
    severityText = "warning";
    _diag->warningCount++;
  }
  else
  {
    if (info->severity == (u8)DiagSeverityFatal)
    {
      severityText = "fatal error";
    }
    if (_diag->errorCount == 0)
    {
      _diag->firstErrorNumber = info->number;
    }
    _diag->errorCount++;
  }

  u32 start = _diag->captured.sizeBytes;
  if (_fileName == nullptr)
  {
    BufAppendText(&_diag->captured, "ncc");
  }
  else if (_line == 0)
  {
    BufAppendText(&_diag->captured, _fileName);
  }
  else
  {
    BufFormat(&_diag->captured, "%s(%u,%u)", _fileName, (unsigned)_line, (unsigned)_column);
  }
  BufFormat(&_diag->captured, ": %s NC%04u: ", severityText, (unsigned)info->number);
  BufFormatV(&_diag->captured, info->format, _args);
  BufAppendText(&_diag->captured, "\n");

  if (_diag->stream != nullptr)
  {
    fwrite(_diag->captured.bytes + start, 1, _diag->captured.sizeBytes - start, _diag->stream);
    fflush(_diag->stream);
  }
}
