/* driver.h — options, the pipeline and output files (Design/12). */
#ifndef NC_DRIVER_H
#define NC_DRIVER_H

#include "../core/buf.h"
#include "../core/core.h"
#include "../core/diag.h"

typedef enum DriverCrt
{
  DriverCrtMt,
  DriverCrtMtd,
  DriverCrtMd,
  DriverCrtMdd
} DriverCrt;

typedef struct DriverOptions
{
  const char* sourcePath;
  const char* objectPath;  /* /Fo, or nullptr for the default */
  const char* listingPath; /* /Fa, or nullptr for the default */
  bool compileOnly;        /* /c */
  bool assemblyOnly;       /* -S: the listing alone, no object */
  bool writeListing;       /* /FA or /Fa */
  bool showVersion;        /* /? or --version */
  u8 language;             /* LexLanguage */
  u8 crt;                  /* DriverCrt */
  u8 optimizationLevel;    /* 0 for /Od, 2 for /O2 */
} DriverOptions;

/* Parses cl-style arguments (without the program name). Returns false after reporting an error. */
bool DriverParseOptions(int _argc, const char* const* _argv, Diag* _diag, DriverOptions* _options);

/* Compiles one source text into object bytes and listing text. Returns false if any error was
 * reported, in which case `_object` and `_listing` are not to be written. */
bool DriverCompile(const DriverOptions* _options, const char* _fileName, const u8* _text, u32 _sizeBytes, Diag* _diag, Buf* _object,
                   Buf* _listing);

/* The whole program: returns the process exit status (Design/12). */
int DriverMain(int _argc, const char* const* _argv);

#endif
