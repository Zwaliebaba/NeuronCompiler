/* diag.h — diagnostics in MSVC format with stable NC ids (Design/12, R18). */
#ifndef NC_DIAG_H
#define NC_DIAG_H

#include "buf.h"
#include "core.h"

#include <stdarg.h>
#include <stdio.h>

typedef enum DiagSeverity
{
  DiagSeverityWarning,
  DiagSeverityError,
  DiagSeverityFatal
} DiagSeverity;

typedef enum DiagId
{
#define DIAG(name, number, severity, format) DiagId##name,
#include "diag.def"
#undef DIAG
  DiagIdCount
} DiagId;

typedef struct Diag
{
  FILE* stream;   /* where diagnostics are printed, or nullptr to keep them in `captured` only */
  Buf captured;   /* every rendered diagnostic, one per line, for tests */
  u32 errorCount; /* errors and fatal errors */
  u32 warningCount;
  u16 firstErrorNumber; /* the NC number of the first error, or 0 */
} Diag;

void DiagInit(Diag* _diag, FILE* _stream);
void DiagFree(Diag* _diag);

/* `_fileName` may be nullptr for a diagnostic with no location; `_line` 0 omits the position. */
void DiagReport(Diag* _diag, const char* _fileName, u32 _line, u32 _column, DiagId _id, ...);
void DiagReportV(Diag* _diag, const char* _fileName, u32 _line, u32 _column, DiagId _id, va_list _args);
u16 DiagNumber(DiagId _id);

#endif
