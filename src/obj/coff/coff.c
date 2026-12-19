/* coff.c */
#include "coff.h"

#include <string.h>

enum
{
  COFF_FILE_HEADER_BYTES = 20,
  COFF_SECTION_HEADER_BYTES = 40,
  COFF_SYMBOL_BYTES = 18,
  COFF_RELOC_BYTES = 10,
  COFF_SHORT_NAME_BYTES = 8
};

void CoffInit(CoffObject* _object)
{
  memset(_object, 0, sizeof *_object);
}

void CoffFree(CoffObject* _object)
{
  for (u32 i = 0; i < _object->sections.count; i++)
  {
    BufFree(&_object->sections.items[i].data);
    VEC_FREE(&_object->sections.items[i].relocs);
  }
  VEC_FREE(&_object->sections);
  VEC_FREE(&_object->symbols);
}

u16 CoffAddSection(CoffObject* _object, const char* _name, u32 _characteristics)
{
  size_t length = strlen(_name);
  NC_ASSERT(length <= COFF_SHORT_NAME_BYTES);
  CoffSection section;
  memset(&section, 0, sizeof section);
  memcpy(section.name, _name, length);
  section.characteristics = _characteristics;
  VEC_PUSH(&_object->sections, section);
  NC_ASSERT(_object->sections.count < 0xFF00u);
  return (u16)_object->sections.count;
}

Buf* CoffSectionData(CoffObject* _object, u16 _sectionNumber)
{
  NC_ASSERT(_sectionNumber >= 1u && _sectionNumber <= _object->sections.count);
  return &_object->sections.items[_sectionNumber - 1u].data;
}

u32 CoffAddSymbol(CoffObject* _object, const char* _name, u32 _value, u16 _sectionNumber, u16 _type, u8 _storageClass)
{
  NC_ASSERT(_sectionNumber <= _object->sections.count);
  CoffSymbol symbol = {_name, _value, _sectionNumber, _type, _storageClass};
  VEC_PUSH(&_object->symbols, symbol);
  return _object->symbols.count - 1u;
}

CoffSymbol* CoffGetSymbol(CoffObject* _object, u32 _index)
{
  NC_ASSERT(_index < _object->symbols.count);
  return &_object->symbols.items[_index];
}

bool CoffFindSymbol(const CoffObject* _object, const char* _name, u32* _index)
{
  for (u32 i = 0; i < _object->symbols.count; i++)
  {
    if (strcmp(_object->symbols.items[i].name, _name) == 0)
    {
      *_index = i;
      return true;
    }
  }
  return false;
}

void CoffAddReloc(CoffObject* _object, u16 _sectionNumber, u32 _offsetBytes, u16 _type, u32 _target, bool _targetIsSection)
{
  NC_ASSERT(_sectionNumber >= 1u && _sectionNumber <= _object->sections.count);
  NC_ASSERT(_targetIsSection ? _target >= 1u && _target <= _object->sections.count : _target < _object->symbols.count);
  CoffSection* section = &_object->sections.items[_sectionNumber - 1u];
  NC_ASSERT(_offsetBytes + 4u <= section->data.sizeBytes);
  CoffReloc reloc = {_offsetBytes, _target, _type, _targetIsSection};
  VEC_PUSH(&section->relocs, reloc);
}

/* Writes the eight-byte name field: inline if it fits, else a string table reference. */
static void CoffWriteName(Buf* _out, Buf* _strings, const char* _name)
{
  size_t length = strlen(_name);
  if (length <= COFF_SHORT_NAME_BYTES)
  {
    BufAppend(_out, _name, (u32)length);
    BufAppendZeros(_out, COFF_SHORT_NAME_BYTES - (u32)length);
    return;
  }
  BufAppendU32(_out, 0);
  BufAppendU32(_out, 4u + _strings->sizeBytes); /* offsets count the table's size field */
  BufAppend(_strings, _name, (u32)length + 1u);
}

static void CoffWriteSymbol(Buf* _out, Buf* _strings, const char* _name, u32 _value, u16 _section, u16 _type, u8 _class, u8 _auxCount)
{
  CoffWriteName(_out, _strings, _name);
  BufAppendU32(_out, _value);
  BufAppendU16(_out, _section);
  BufAppendU16(_out, _type);
  BufAppendU8(_out, _class);
  BufAppendU8(_out, _auxCount);
}

void CoffWrite(const CoffObject* _object, Buf* _out)
{
  u32 sectionCount = _object->sections.count;
  u32 offset = COFF_FILE_HEADER_BYTES + COFF_SECTION_HEADER_BYTES * sectionCount;
  u32 rawOffsets[256];
  u32 relocOffsets[256];
  NC_ASSERT(sectionCount <= 256u);
  for (u32 i = 0; i < sectionCount; i++)
  {
    const CoffSection* section = &_object->sections.items[i];
    u32 sizeBytes = section->data.sizeBytes;
    rawOffsets[i] = sizeBytes == 0 ? 0 : offset;
    offset += sizeBytes;
    NC_ASSERT(section->relocs.count <= 0xFFFFu); /* more needs IMAGE_SCN_LNK_NRELOC_OVFL */
    relocOffsets[i] = section->relocs.count == 0 ? 0 : offset;
    offset += COFF_RELOC_BYTES * section->relocs.count;
  }
  u32 symbolTableOffset = offset;
  u32 symbolCount = 2u * sectionCount + _object->symbols.count; /* each section symbol has one aux record */

  /* File header. TimeDateStamp is zero so the bytes depend only on the input (R15). */
  BufAppendU16(_out, (u16)IMAGE_FILE_MACHINE_ARM64);
  BufAppendU16(_out, (u16)sectionCount);
  BufAppendU32(_out, 0);
  BufAppendU32(_out, symbolTableOffset);
  BufAppendU32(_out, symbolCount);
  BufAppendU16(_out, 0);
  BufAppendU16(_out, 0);

  for (u32 i = 0; i < sectionCount; i++)
  {
    const CoffSection* section = &_object->sections.items[i];
    BufAppend(_out, section->name, COFF_SHORT_NAME_BYTES);
    BufAppendU32(_out, 0); /* VirtualSize */
    BufAppendU32(_out, 0); /* VirtualAddress */
    BufAppendU32(_out, section->data.sizeBytes);
    BufAppendU32(_out, rawOffsets[i]);
    BufAppendU32(_out, relocOffsets[i]);
    BufAppendU32(_out, 0); /* PointerToLinenumbers */
    BufAppendU16(_out, (u16)section->relocs.count);
    BufAppendU16(_out, 0); /* NumberOfLinenumbers */
    BufAppendU32(_out, section->characteristics);
  }
  /* Each section's data, then its relocations. Section symbols come first in the symbol table, two
   * records each, so a section's symbol is 2 * (number - 1) and symbol i is 2 * sectionCount + i. */
  for (u32 i = 0; i < sectionCount; i++)
  {
    const CoffSection* section = &_object->sections.items[i];
    BufAppend(_out, section->data.bytes, section->data.sizeBytes);
    for (u32 r = 0; r < section->relocs.count; r++)
    {
      const CoffReloc* reloc = &section->relocs.items[r];
      BufAppendU32(_out, reloc->offsetBytes);
      BufAppendU32(_out, reloc->targetIsSection ? 2u * (reloc->target - 1u) : 2u * sectionCount + reloc->target);
      BufAppendU16(_out, reloc->type);
    }
  }
  NC_ASSERT(_out->sizeBytes == symbolTableOffset);

  Buf strings = {0};
  for (u32 i = 0; i < sectionCount; i++)
  {
    const CoffSection* section = &_object->sections.items[i];
    char name[COFF_SHORT_NAME_BYTES + 1];
    memcpy(name, section->name, COFF_SHORT_NAME_BYTES);
    name[COFF_SHORT_NAME_BYTES] = 0;
    CoffWriteSymbol(_out, &strings, name, 0, (u16)(i + 1u), 0, IMAGE_SYM_CLASS_STATIC, 1);
    /* Auxiliary format 5: Length, NumberOfRelocations, NumberOfLinenumbers, CheckSum, Number, Selection. */
    BufAppendU32(_out, section->data.sizeBytes);
    BufAppendU16(_out, (u16)section->relocs.count);
    BufAppendU16(_out, 0);
    BufAppendU32(_out, 0);
    BufAppendU16(_out, 0);
    BufAppendU8(_out, 0);
    BufAppendZeros(_out, 3);
  }
  for (u32 i = 0; i < _object->symbols.count; i++)
  {
    const CoffSymbol* symbol = &_object->symbols.items[i];
    CoffWriteSymbol(_out, &strings, symbol->name, symbol->value, symbol->sectionNumber, symbol->type, symbol->storageClass, 0);
  }
  NC_ASSERT(_out->sizeBytes == (size_t)symbolTableOffset + (size_t)COFF_SYMBOL_BYTES * symbolCount);
  BufAppendU32(_out, 4u + strings.sizeBytes);
  BufAppend(_out, strings.bytes, strings.sizeBytes);
  BufFree(&strings);
}
