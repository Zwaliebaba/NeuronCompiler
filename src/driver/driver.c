/* driver.c */
#include "driver.h"

#include "../core/arena.h"
#include "../core/os.h"
#include "../front/ast.h"
#include "../front/lex.h"
#include "../front/parse.h"
#include "../front/sema.h"
#include "../front/source.h"
#include "../ir/lower.h"
#include "../ir/nir.h"
#include "../obj/coff/coff.h"
#include "../target/arm64/a64.h"

#include <stdio.h>
#include <string.h>

#define NCC_VERSION "0.1.0"
#define NCC_TARGET "aarch64-pc-windows-msvc"

static const char* const DRIVER_CRT_DIRECTIVES[] = {
  "/DEFAULTLIB:\"LIBCMT\" /DEFAULTLIB:\"OLDNAMES\" ",
  "/DEFAULTLIB:\"LIBCMTD\" /DEFAULTLIB:\"OLDNAMES\" ",
  "/DEFAULTLIB:\"MSVCRT\" /DEFAULTLIB:\"OLDNAMES\" ",
  "/DEFAULTLIB:\"MSVCRTD\" /DEFAULTLIB:\"OLDNAMES\" ",
};

static bool DriverIsOption(const char* _arg)
{
  return _arg[0] == '/' || _arg[0] == '-';
}

/* `_arg` is `_name` followed by its value, as in `/Fomix.obj` or `/Fo:mix.obj`. */
static const char* DriverOptionValue(const char* _arg, const char* _name)
{
  size_t length = strlen(_name);
  if (strncmp(_arg + 1, _name, length) != 0)
  {
    return nullptr;
  }
  const char* value = _arg + 1 + length;
  return value[0] == ':' ? value + 1 : value;
}

bool DriverParseOptions(int _argc, const char* const* _argv, Diag* _diag, DriverOptions* _options)
{
  memset(_options, 0, sizeof *_options);
  _options->language = (u8)LexLanguageC23;
  _options->crt = (u8)DriverCrtMt;
  u32 errorsBefore = _diag->errorCount;
  for (int i = 0; i < _argc; i++)
  {
    const char* arg = _argv[i];
    if (!DriverIsOption(arg))
    {
      if (_options->sourcePath != nullptr)
      {
        DiagReport(_diag, nullptr, 0, 0, DiagIdTooManySources, arg);
      }
      _options->sourcePath = arg;
      continue;
    }
    const char* name = arg + 1;
    const char* objectValue = DriverOptionValue(arg, "Fo");
    const char* listingValue = DriverOptionValue(arg, "Fa");
    if (strcmp(name, "c") == 0)
    {
      _options->compileOnly = true;
    }
    else if (strcmp(name, "std:c23") == 0)
    {
      _options->language = (u8)LexLanguageC23;
    }
    else if (strcmp(name, "std:c2y") == 0)
    {
      _options->language = (u8)LexLanguageC2y;
    }
    else if (strcmp(name, "Od") == 0)
    {
      _options->optimizationLevel = 0;
    }
    else if (strcmp(name, "O2") == 0)
    {
      _options->optimizationLevel = 2;
    }
    else if (strcmp(name, "MT") == 0)
    {
      _options->crt = (u8)DriverCrtMt;
    }
    else if (strcmp(name, "MTd") == 0)
    {
      _options->crt = (u8)DriverCrtMtd;
    }
    else if (strcmp(name, "MD") == 0)
    {
      _options->crt = (u8)DriverCrtMd;
    }
    else if (strcmp(name, "MDd") == 0)
    {
      _options->crt = (u8)DriverCrtMdd;
    }
    else if (strcmp(name, "FA") == 0)
    {
      _options->writeListing = true;
    }
    else if (strcmp(name, "S") == 0)
    {
      _options->assemblyOnly = true;
    }
    else if (strcmp(name, "nologo") == 0 || strcmp(name, "WX") == 0 || (name[0] == 'W' && name[1] >= '0' && name[1] <= '4' && name[2] == 0))
    {
      /* accepted: no banner, and the first slice has no warnings that /WX could promote */
    }
    else if (strcmp(name, "Z7") == 0)
    {
      DiagReport(_diag, nullptr, 0, 0, DiagIdOptionNotImplemented, arg);
    }
    else if (strcmp(name, "?") == 0 || strcmp(arg, "--version") == 0)
    {
      _options->showVersion = true;
    }
    else if (objectValue != nullptr)
    {
      if (objectValue[0] == 0)
      {
        DiagReport(_diag, nullptr, 0, 0, DiagIdMissingOptionArgument, arg);
      }
      _options->objectPath = objectValue;
    }
    else if (listingValue != nullptr)
    {
      if (listingValue[0] == 0)
      {
        DiagReport(_diag, nullptr, 0, 0, DiagIdMissingOptionArgument, arg);
      }
      _options->listingPath = listingValue;
      _options->writeListing = true;
    }
    else
    {
      DiagReport(_diag, nullptr, 0, 0, DiagIdUnknownOption, arg);
    }
  }
  return _diag->errorCount == errorsBefore;
}

/* One .pdata entry: the function's symbol and either packed unwind data or an offset in .xdata. */
typedef struct DriverUnwind
{
  u32 symbol;
  u32 data;
  bool isPacked;
} DriverUnwind;

typedef VEC(DriverUnwind) DriverUnwindVec;

static void DriverListFunction(Buf* _listing, const char* _name, bool _isStatic, const A64Func* _func, u32 _offsetBytes)
{
  if (!_isStatic)
  {
    BufFormat(_listing, "\t.globl\t%s\n", _name);
  }
  BufFormat(_listing, "\t.p2align\t2\n%s:\n", _name);
  u32 nextLabel = 0;
  for (u32 i = 0; i < _func->insns.count; i++)
  {
    while (nextLabel < _func->labels.count && _func->labels.items[nextLabel].wordIndex == i)
    {
      BufFormat(_listing, ".LBB%u_%u:\n", (unsigned)_func->ordinal, (unsigned)_func->labels.items[nextLabel].block);
      nextLabel++;
    }
    const A64Insn* insn = &_func->insns.items[i];
    u32 start = _listing->sizeBytes;
    BufAppendText(_listing, "\t");
    A64Print(_func, insn, _listing);
    u32 width = _listing->sizeBytes - start + 7u; /* the tab counts as eight columns */
    BufAppendText(_listing, " ");
    for (u32 column = width + 1u; column < 40u; column++)
    {
      BufAppendText(_listing, " ");
    }
    BufFormat(_listing, "// %06x: %08x\n", (unsigned)(_offsetBytes + 4u * i), (unsigned)A64Encode(insn));
  }
  /* Comments start in the first column, so they are not mistaken for instructions (Design/09 §4). */
  if (_func->unwindKind == (u8)A64UnwindKindPacked)
  {
    BufFormat(_listing, "// unwind %s: frame %u bytes, packed %08x\n", _name, (unsigned)_func->frameBytes, (unsigned)_func->packedUnwind);
  }
  else if (_func->unwindKind == (u8)A64UnwindKindFull)
  {
    BufFormat(_listing, "// unwind %s: frame %u bytes, .xdata", _name, (unsigned)_func->frameBytes);
    for (u32 w = 0; w < _func->xdataWordCount; w++)
    {
      BufFormat(_listing, " %08x", (unsigned)_func->xdata[w]);
    }
    BufAppendText(_listing, "\n");
  }
}

/* Writes .xdata and .pdata for the functions that have frames (Design/08 §4, Design/09 §4). */
static void DriverWriteUnwind(CoffObject* _object, const DriverUnwindVec* _unwinds, const Buf* _xdata)
{
  u32 sectionFlags = IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ | IMAGE_SCN_ALIGN_4BYTES;
  u16 xdataSection = 0;
  if (_xdata->sizeBytes != 0)
  {
    xdataSection = CoffAddSection(_object, ".xdata", sectionFlags);
    BufAppend(CoffSectionData(_object, xdataSection), _xdata->bytes, _xdata->sizeBytes);
  }
  if (_unwinds->count == 0)
  {
    return;
  }
  u16 pdataSection = CoffAddSection(_object, ".pdata", sectionFlags);
  Buf* pdata = CoffSectionData(_object, pdataSection);
  for (u32 i = 0; i < _unwinds->count; i++)
  {
    const DriverUnwind* unwind = &_unwinds->items[i];
    u32 entryOffset = pdata->sizeBytes;
    BufAppendU32(pdata, 0); /* BeginAddress: the function's RVA */
    BufAppendU32(pdata, unwind->data);
    CoffAddReloc(_object, pdataSection, entryOffset, IMAGE_REL_ARM64_ADDR32NB, unwind->symbol, false);
    if (!unwind->isPacked)
    {
      /* The RVA of the record: the .xdata section's plus the offset stored in place. */
      CoffAddReloc(_object, pdataSection, entryOffset + 4u, IMAGE_REL_ARM64_ADDR32NB, xdataSection, true);
    }
  }
}

bool DriverCompile(const DriverOptions* _options, const char* _fileName, const u8* _text, u32 _sizeBytes, Diag* _diag, Buf* _object,
                   Buf* _listing)
{
  u32 errorsBefore = _diag->errorCount;
  Arena unitArena;
  ArenaInit(&unitArena);
  Source source;
  SourceInit(&source, &unitArena, _fileName, _text, _sizeBytes);
  AstUnit unit;
  ParseUnit(&source, &unitArena, _diag, (LexLanguage)_options->language, &unit);
  SemaUnit(&source, _diag, &unit);
  if (_diag->errorCount != errorsBefore)
  {
    ArenaRelease(&unitArena);
    return false;
  }

  CoffObject object;
  CoffInit(&object);
  u16 textSection =
    CoffAddSection(&object, ".text", IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | IMAGE_SCN_ALIGN_4BYTES);
  BufFormat(_listing, "// ncc %s listing of %s for %s\n\t.text\n", NCC_VERSION, _fileName, NCC_TARGET);
  /* A symbol for every definition first, in order, so that a call finds its callee whether it is
   * defined before or after the caller; the values are set as the functions are emitted. */
  for (const AstDecl* decl = unit.decls; decl != nullptr; decl = decl->next)
  {
    if (decl->isDefinition)
    {
      u8 storageClass = decl->isStatic ? (u8)IMAGE_SYM_CLASS_STATIC : (u8)IMAGE_SYM_CLASS_EXTERNAL;
      (void)CoffAddSymbol(&object, decl->name, 0, textSection, (u16)IMAGE_SYM_DTYPE_FUNCTION_TYPE, storageClass);
    }
  }
  DriverUnwindVec unwinds = {0};
  Buf xdata = {0};
  bool ok = true;
  u32 ordinal = 0;
  for (const AstDecl* decl = unit.decls; decl != nullptr; decl = decl->next)
  {
    if (!decl->isDefinition)
    {
      continue;
    }
    Arena funcArena;
    ArenaInit(&funcArena);
    NirFunc nir;
    LowerFunction(decl, &funcArena, &nir);
    NirVerify(&nir);
    A64Func func;
    A64FuncInit(&func);
    func.ordinal = ordinal++;
    A64Select(&nir, &funcArena, &func);
    A64Allocate(&func, &funcArena);
    if (A64FinishFrame(&func, _diag, _fileName, decl->name))
    {
      Buf* code = CoffSectionData(&object, textSection);
      u32 offsetBytes = code->sizeBytes;
      DriverListFunction(_listing, decl->name, decl->isStatic != 0, &func, offsetBytes);
      for (u32 i = 0; i < func.insns.count; i++)
      {
        const A64Insn* insn = &func.insns.items[i];
        BufAppendU32(code, A64Encode(insn));
        if (insn->op == (u16)A64OpBL)
        {
          /* A callee not defined here is an external symbol, added on its first call (Design/08 §3). */
          const char* callee = func.callees[insn->imm].name;
          u32 symbol = 0;
          if (!CoffFindSymbol(&object, callee, &symbol))
          {
            symbol =
              CoffAddSymbol(&object, callee, 0, (u16)IMAGE_SYM_UNDEFINED, (u16)IMAGE_SYM_DTYPE_FUNCTION_TYPE, (u8)IMAGE_SYM_CLASS_EXTERNAL);
          }
          CoffAddReloc(&object, textSection, offsetBytes + 4u * i, IMAGE_REL_ARM64_BRANCH26, symbol, false);
        }
      }
      u32 self = 0;
      bool found = CoffFindSymbol(&object, decl->name, &self);
      NC_ASSERT(found);
      CoffGetSymbol(&object, self)->value = offsetBytes;
      if (func.unwindKind == (u8)A64UnwindKindPacked)
      {
        DriverUnwind unwind = {self, func.packedUnwind, true};
        VEC_PUSH(&unwinds, unwind);
      }
      else if (func.unwindKind == (u8)A64UnwindKindFull)
      {
        DriverUnwind unwind = {self, xdata.sizeBytes, false};
        VEC_PUSH(&unwinds, unwind);
        for (u32 w = 0; w < func.xdataWordCount; w++)
        {
          BufAppendU32(&xdata, func.xdata[w]);
        }
      }
    }
    else
    {
      ok = false;
    }
    A64FuncFree(&func);
    NirFree(&nir);
    ArenaRelease(&funcArena);
  }

  DriverWriteUnwind(&object, &unwinds, &xdata);
  VEC_FREE(&unwinds);
  BufFree(&xdata);

  /* The default-library directives cl.exe writes for the selected CRT (Design/08 §2). */
  u16 directives = CoffAddSection(&object, ".drectve", IMAGE_SCN_LNK_INFO | IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_ALIGN_1BYTES);
  BufAppendText(CoffSectionData(&object, directives), DRIVER_CRT_DIRECTIVES[_options->crt]);
  if (ok)
  {
    CoffWrite(&object, _object);
  }
  CoffFree(&object);
  ArenaRelease(&unitArena);
  return ok && _diag->errorCount == errorsBefore;
}

/* The default output name: the source's file name, without its directory, with a new extension. */
static const char* DriverDefaultPath(Buf* _storage, const char* _sourcePath, const char* _extension)
{
  const char* base = _sourcePath;
  for (const char* c = _sourcePath; *c != 0; c++)
  {
    if (*c == '\\' || *c == '/' || *c == ':')
    {
      base = c + 1;
    }
  }
  const char* dot = strrchr(base, '.');
  size_t stemBytes = dot == nullptr ? strlen(base) : (size_t)(dot - base);
  BufAppend(_storage, base, (u32)stemBytes);
  BufAppendText(_storage, _extension);
  return BufText(_storage);
}

static void DriverPrintVersion(void)
{
  printf("ncc %s (NeuronCompiler) for %s\n", NCC_VERSION, NCC_TARGET);
  printf("Languages: /std:c23 (default), /std:c2y (WG14 N3998 draft)\n");
}

int DriverMain(int _argc, const char* const* _argv)
{
  Diag diag;
  DiagInit(&diag, stdout); /* cl.exe reports on standard output, where MSBuild reads it */
  DriverOptions options;
  bool parsed = DriverParseOptions(_argc, _argv, &diag, &options);
  if (parsed && options.showVersion)
  {
    DriverPrintVersion();
    DiagFree(&diag);
    return 0;
  }
  bool ok = parsed;
  if (ok && options.sourcePath == nullptr)
  {
    DiagReport(&diag, nullptr, 0, 0, DiagIdNoSourceFile);
    ok = false;
  }
  if (ok && !options.compileOnly && !options.assemblyOnly)
  {
    DiagReport(&diag, nullptr, 0, 0, DiagIdLinkNotSupported);
    ok = false;
  }
  if (!ok || diag.errorCount != 0)
  {
    DiagFree(&diag);
    return 2;
  }

  Buf objectPathStorage = {0};
  Buf listingPathStorage = {0};
  bool writeObject = !options.assemblyOnly;
  bool writeListing = options.assemblyOnly || options.writeListing;
  const char* objectPath =
    options.objectPath != nullptr ? options.objectPath : DriverDefaultPath(&objectPathStorage, options.sourcePath, ".obj");
  const char* listingPath = options.listingPath;
  if (listingPath == nullptr)
  {
    listingPath = DriverDefaultPath(&listingPathStorage, options.sourcePath, options.assemblyOnly ? ".s" : ".asm");
  }
  /* No stale output survives a failed compilation (Design/12). */
  if (writeObject)
  {
    OsRemoveFile(objectPath);
  }
  if (writeListing)
  {
    OsRemoveFile(listingPath);
  }

  Arena sessionArena;
  ArenaInit(&sessionArena);
  const u8* text = nullptr;
  u32 sizeBytes = 0;
  Buf object = {0};
  Buf listing = {0};
  if (!OsReadFile(&sessionArena, options.sourcePath, &text, &sizeBytes))
  {
    DiagReport(&diag, nullptr, 0, 0, DiagIdCannotOpenSource, options.sourcePath);
  }
  else if (DriverCompile(&options, options.sourcePath, text, sizeBytes, &diag, &object, &listing))
  {
    if (writeObject && !OsWriteFile(objectPath, object.bytes, object.sizeBytes))
    {
      DiagReport(&diag, nullptr, 0, 0, DiagIdCannotWriteOutput, objectPath);
    }
    if (writeListing && !OsWriteFile(listingPath, listing.bytes, listing.sizeBytes))
    {
      DiagReport(&diag, nullptr, 0, 0, DiagIdCannotWriteOutput, listingPath);
    }
  }
  int status = diag.errorCount == 0 ? 0 : 2;
  if (status != 0)
  {
    if (writeObject)
    {
      OsRemoveFile(objectPath);
    }
    if (writeListing)
    {
      OsRemoveFile(listingPath);
    }
  }
  BufFree(&object);
  BufFree(&listing);
  BufFree(&objectPathStorage);
  BufFree(&listingPathStorage);
  ArenaRelease(&sessionArena);
  DiagFree(&diag);
  return status;
}
