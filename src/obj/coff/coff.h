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
  IMAGE_SCN_CNT_INITIALIZED_DATA = 0x00000040,
  IMAGE_SCN_LNK_INFO = 0x00000200,
  IMAGE_SCN_LNK_REMOVE = 0x00000800,
  IMAGE_SCN_ALIGN_1BYTES = 0x00100000,
  IMAGE_SCN_ALIGN_4BYTES = 0x00300000,
  IMAGE_SCN_MEM_EXECUTE = 0x20000000,
  IMAGE_SCN_MEM_READ = 0x40000000,
  IMAGE_SYM_UNDEFINED = 0,
  IMAGE_SYM_CLASS_EXTERNAL = 2,
  IMAGE_SYM_CLASS_STATIC = 3,
  IMAGE_SYM_DTYPE_FUNCTION_TYPE = 0x20, /* IMAGE_SYM_DTYPE_FUNCTION << 4: the "function" type */
  IMAGE_REL_ARM64_ADDR32NB = 0x0002,
  IMAGE_REL_ARM64_BRANCH26 = 0x0003
};

/* A relocation names a symbol added with CoffAddSymbol, or a section, whose symbol the writer adds. */
typedef struct CoffReloc
{
  u32 offsetBytes;
  u32 target; /* a symbol index, or a 1-based section number if targetIsSection */
  u16 type;
  bool targetIsSection;
} CoffReloc;

typedef VEC(CoffReloc) CoffRelocVec;

typedef struct CoffSection
{
  char name[8];
  u32 characteristics;
  Buf data;
  CoffRelocVec relocs;
} CoffSection;

typedef struct CoffSymbol
{
  const char* name;
  u32 value;
  u16 sectionNumber; /* 1-based, or IMAGE_SYM_UNDEFINED */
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
/* `_name` must outlive the object. Returns the symbol's index, which relocations use. */
u32 CoffAddSymbol(CoffObject* _object, const char* _name, u32 _value, u16 _sectionNumber, u16 _type, u8 _storageClass);
CoffSymbol* CoffGetSymbol(CoffObject* _object, u32 _index);
/* Finds the symbol named `_name` and sets `*_index`; false if there is none. */
bool CoffFindSymbol(const CoffObject* _object, const char* _name, u32* _index);
/* Adds a relocation at `_offsetBytes` in a section. The addend, if any, is stored in place. */
void CoffAddReloc(CoffObject* _object, u16 _sectionNumber, u32 _offsetBytes, u16 _type, u32 _target, bool _targetIsSection);
/* Serializes the object (Design/08 §1). */
void CoffWrite(const CoffObject* _object, Buf* _out);

#endif
