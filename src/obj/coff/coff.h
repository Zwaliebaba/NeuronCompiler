/* coff.h — a PE/COFF object for IMAGE_FILE_MACHINE_ARM64, built in memory (Design/08). */
#ifndef NC_COFF_H
#define NC_COFF_H

#include "../../core/buf.h"
#include "../../core/core.h"
#include "../../core/vec.h"

/* Names and values from the PE/COFF specification (AGENTS.md R4). */
enum
{
  IMAGE_FILE_MACHINE_ARM64 = 0xAA64,
  IMAGE_SCN_CNT_CODE = 0x00000020,
  IMAGE_SCN_LNK_INFO = 0x00000200,
  IMAGE_SCN_LNK_REMOVE = 0x00000800,
  IMAGE_SCN_ALIGN_1BYTES = 0x00100000,
  IMAGE_SCN_ALIGN_4BYTES = 0x00300000,
  IMAGE_SCN_MEM_EXECUTE = 0x20000000,
  IMAGE_SCN_MEM_READ = 0x40000000,
  IMAGE_SYM_CLASS_EXTERNAL = 2,
  IMAGE_SYM_CLASS_STATIC = 3,
  IMAGE_SYM_DTYPE_FUNCTION_TYPE = 0x20 /* IMAGE_SYM_DTYPE_FUNCTION << 4: the "function" type */
};

typedef struct CoffSection
{
  char name[8];
  u32 characteristics;
  Buf data;
} CoffSection;

typedef struct CoffSymbol
{
  const char* name;
  u32 value;
  u16 sectionNumber; /* 1-based */
  u16 type;
  u8 storageClass;
} CoffSymbol;

typedef VEC(CoffSection) CoffSectionVec;
typedef VEC(CoffSymbol) CoffSymbolVec;

typedef struct CoffObject
{
  CoffSectionVec sections;
  CoffSymbolVec symbols; /* in addition to one symbol per section, which the writer adds */
} CoffObject;

void CoffInit(CoffObject* _object);
void CoffFree(CoffObject* _object);
/* Adds a section and returns its 1-based number. `_name` is at most eight bytes. */
u16 CoffAddSection(CoffObject* _object, const char* _name, u32 _characteristics);
Buf* CoffSectionData(CoffObject* _object, u16 _sectionNumber);
/* `_name` must outlive the object. */
void CoffAddSymbol(CoffObject* _object, const char* _name, u32 _value, u16 _sectionNumber, u16 _type, u8 _storageClass);
/* Serializes the object (Design/08 §1). */
void CoffWrite(const CoffObject* _object, Buf* _out);

#endif
