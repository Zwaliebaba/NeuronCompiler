/* uwcheck.c — checks the unwind data of an ncc object against the operating system's own unwinder
 * (Design/09 §5, Design/14, Q-40). Not part of ncc.
 *
 * The object's .text, .xdata and .pdata are laid out at RVAs in memory and the .pdata relocations are
 * applied, as a linker would. Each function is then run one instruction at a time by a small emulator
 * on a scratch stack, starting from known values in sp, x19–x28, x29 and x30. Before every instruction
 * of a function with a .pdata entry, RtlVirtualUnwind unwinds the emulated state to the caller, which
 * must get back its sp, its return address, its frame pointer and x19–x28 exactly. At the ret, every
 * function, with or without .pdata, must have restored all of them. A function without .pdata must
 * therefore never change them at all, which is what the unwinder assumes of a leaf.
 *
 * The emulator knows the instructions ncc emits: pairs, loads and stores with an immediate offset, add
 * and sub with an immediate, bl and ret. Anything else is taken to write its destination register with
 * an unknown value, which is all the unwinder may rely on.
 *
 * This is the one tool that includes windows.h (AGENTS.md §2): it exists to compare against the
 * operating system.
 *
 *   ncc-uwcheck [--self-test] <object.obj>
 *
 * With --self-test, the object must pass, and then each function's unwind data is corrupted in turn and
 * every corruption must be reported, which proves the check can fail (Design/09 §5).
 *
 * Exit status: 0 if every function unwinds correctly, 1 if not, 2 on a usage or I/O error. */
#include "../core/compiler.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <inttypes.h>
#include <stdalign.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
  UW_MAX_SECTIONS = 64,
  UW_MAX_FUNCTIONS = 4096,
  UW_STACK_WORDS = 8192, /* 64 KiB of scratch stack; entry sp is in the middle */
  UW_SECTION_ALIGN = 0x1000,
  UW_SYMBOL_BYTES = 18,
  UW_SECTION_HEADER_BYTES = 40,
  UW_RELOC_BYTES = 10
};

/* Outside the range of an int, so this is a const object rather than an enumerator. */
static const uint32_t UW_INSN_RET = 0xD65F03C0u;

typedef struct UwSection
{
  char name[9];
  uint32_t sizeBytes;
  uint32_t rawOffset;
  uint32_t relocOffset;
  uint32_t relocCount;
  uint32_t rva;
} UwSection;

typedef struct UwFunction
{
  char name[64];
  uint32_t offsetBytes; /* in .text */
  uint32_t sizeBytes;
  IMAGE_ARM64_RUNTIME_FUNCTION_ENTRY* entry; /* in the image; nullptr without .pdata */
} UwFunction;

typedef struct UwObject
{
  uint8_t* file;
  uint32_t fileBytes;
  UwSection sections[UW_MAX_SECTIONS];
  uint32_t sectionCount;
  uint32_t symbolOffset;
  uint32_t symbolCount;
  uint8_t* image;
  uint32_t imageBytes;
  int text; /* section indices, or -1 */
  int pdata;
  UwFunction functions[UW_MAX_FUNCTIONS];
  uint32_t functionCount;
} UwObject;

/* The emulated machine: x0–x30 and sp. Memory is the scratch stack, addressed through `stackBase`. */
typedef struct UwState
{
  uint64_t x[31];
  uint64_t sp;
} UwState;

typedef struct UwRun
{
  uint64_t* stack;
  uint64_t stackBase; /* the address of stack[0] */
  uint64_t unknown;   /* the next value given to a register the emulator cannot follow */
  uint32_t checks;
  uint32_t failures;
  bool quiet; /* the self-test counts failures without printing them */
} UwRun;

static uint16_t UwRead16(const uint8_t* _bytes)
{
  return (uint16_t)(_bytes[0] | _bytes[1] << 8);
}

static uint32_t UwRead32(const uint8_t* _bytes)
{
  return (uint32_t)_bytes[0] | (uint32_t)_bytes[1] << 8 | (uint32_t)_bytes[2] << 16 | (uint32_t)_bytes[3] << 24;
}

static void UwWrite32(uint8_t* _bytes, uint32_t _value)
{
  _bytes[0] = (uint8_t)_value;
  _bytes[1] = (uint8_t)(_value >> 8);
  _bytes[2] = (uint8_t)(_value >> 16);
  _bytes[3] = (uint8_t)(_value >> 24);
}

static bool UwInFile(const UwObject* _object, uint64_t _offset, uint64_t _sizeBytes)
{
  return _offset + _sizeBytes <= _object->fileBytes;
}

static bool UwReadFile(const char* _path, UwObject* _object)
{
  FILE* file = fopen(_path, "rb");
  if (file == nullptr)
  {
    return false;
  }
  bool ok = fseek(file, 0, SEEK_END) == 0;
  int64_t sizeBytes = ok ? (int64_t)_ftelli64(file) : -1;
  ok = ok && sizeBytes > 0 && sizeBytes < 0x40000000 && fseek(file, 0, SEEK_SET) == 0;
  if (ok)
  {
    _object->fileBytes = (uint32_t)sizeBytes;
    _object->file = (uint8_t*)malloc(_object->fileBytes);
    ok = _object->file != nullptr && fread(_object->file, 1, _object->fileBytes, file) == _object->fileBytes;
  }
  fclose(file);
  return ok;
}

static const uint8_t* UwSymbol(const UwObject* _object, uint32_t _index)
{
  return _object->file + _object->symbolOffset + (size_t)UW_SYMBOL_BYTES * _index;
}

/* The name of symbol `_index`, inline or from the string table. */
static void UwSymbolName(const UwObject* _object, uint32_t _index, char* _out, size_t _outBytes)
{
  const uint8_t* symbol = UwSymbol(_object, _index);
  const char* name = (const char*)symbol;
  size_t length = 0;
  if (UwRead32(symbol) == 0)
  {
    uint32_t stringTable = _object->symbolOffset + 18u * _object->symbolCount;
    uint32_t offset = stringTable + UwRead32(symbol + 4);
    name = offset < _object->fileBytes ? (const char*)_object->file + offset : "?";
    length = strnlen(name, _object->fileBytes - (offset < _object->fileBytes ? offset : 0));
  }
  else
  {
    length = strnlen(name, 8);
  }
  if (length >= _outBytes)
  {
    length = _outBytes - 1u;
  }
  memcpy(_out, name, length);
  _out[length] = 0;
}

static int UwCompareFunctions(const void* _left, const void* _right)
{
  uint32_t left = ((const UwFunction*)_left)->offsetBytes;
  uint32_t right = ((const UwFunction*)_right)->offsetBytes;
  return left < right ? -1 : (left > right ? 1 : 0);
}

/* Parses the headers, lays the sections out at RVAs, applies the .pdata relocations and finds the
 * functions. Returns false with a message on a malformed object. */
static bool UwLoad(UwObject* _object)
{
  const uint8_t* file = _object->file;
  if (!UwInFile(_object, 0, 20) || UwRead16(file) != IMAGE_FILE_MACHINE_ARM64)
  {
    fprintf(stderr, "ncc-uwcheck: not an ARM64 object\n");
    return false;
  }
  _object->sectionCount = UwRead16(file + 2);
  _object->symbolOffset = UwRead32(file + 8);
  _object->symbolCount = UwRead32(file + 12);
  uint32_t headers = 20u + UwRead16(file + 16);
  if (_object->sectionCount > UW_MAX_SECTIONS || !UwInFile(_object, headers, 40u * (uint64_t)_object->sectionCount) ||
      !UwInFile(_object, _object->symbolOffset, 18u * (uint64_t)_object->symbolCount + 4u))
  {
    fprintf(stderr, "ncc-uwcheck: malformed headers\n");
    return false;
  }
  _object->text = -1;
  _object->pdata = -1;
  uint32_t rva = UW_SECTION_ALIGN;
  for (uint32_t i = 0; i < _object->sectionCount; i++)
  {
    const uint8_t* header = file + headers + (size_t)UW_SECTION_HEADER_BYTES * i;
    UwSection* section = &_object->sections[i];
    memcpy(section->name, header, 8);
    section->name[8] = 0;
    section->sizeBytes = UwRead32(header + 16);
    section->rawOffset = UwRead32(header + 20);
    section->relocOffset = UwRead32(header + 24);
    section->relocCount = UwRead16(header + 32);
    section->rva = rva;
    rva += (section->sizeBytes + UW_SECTION_ALIGN - 1u) & ~(uint32_t)(UW_SECTION_ALIGN - 1u);
    if (!UwInFile(_object, section->rawOffset, section->sizeBytes) ||
        !UwInFile(_object, section->relocOffset, 10u * (uint64_t)section->relocCount))
    {
      fprintf(stderr, "ncc-uwcheck: malformed section %s\n", section->name);
      return false;
    }
    if (strcmp(section->name, ".text") == 0)
    {
      _object->text = (int)i;
    }
    else if (strcmp(section->name, ".pdata") == 0)
    {
      _object->pdata = (int)i;
    }
  }
  if (_object->text < 0)
  {
    fprintf(stderr, "ncc-uwcheck: no .text section\n");
    return false;
  }
  _object->imageBytes = rva;
  _object->image = (uint8_t*)calloc(1, _object->imageBytes);
  if (_object->image == nullptr)
  {
    return false;
  }
  for (uint32_t i = 0; i < _object->sectionCount; i++)
  {
    const UwSection* section = &_object->sections[i];
    memcpy(_object->image + section->rva, file + section->rawOffset, section->sizeBytes);
  }

  /* Relocations: only ADDR32NB matters here, and only for the unwinder's tables. */
  for (uint32_t i = 0; i < _object->sectionCount; i++)
  {
    const UwSection* section = &_object->sections[i];
    for (uint32_t r = 0; r < section->relocCount; r++)
    {
      const uint8_t* reloc = file + section->relocOffset + (size_t)UW_RELOC_BYTES * r;
      uint32_t offset = UwRead32(reloc);
      uint32_t symbolIndex = UwRead32(reloc + 4);
      uint16_t type = UwRead16(reloc + 8);
      if (type != IMAGE_REL_ARM64_ADDR32NB)
      {
        continue;
      }
      if (symbolIndex >= _object->symbolCount || offset + 4u > section->sizeBytes)
      {
        fprintf(stderr, "ncc-uwcheck: malformed relocation in %s\n", section->name);
        return false;
      }
      const uint8_t* symbol = UwSymbol(_object, symbolIndex);
      int16_t symbolSection = (int16_t)UwRead16(symbol + 12);
      if (symbolSection <= 0 || (uint32_t)symbolSection > _object->sectionCount)
      {
        fprintf(stderr, "ncc-uwcheck: ADDR32NB to an undefined symbol in %s\n", section->name);
        return false;
      }
      uint8_t* place = _object->image + section->rva + offset;
      uint32_t target = _object->sections[symbolSection - 1].rva + UwRead32(symbol + 8);
      UwWrite32(place, UwRead32(place) + target);
    }
  }

  /* Functions: the function symbols in .text, in address order, each up to the next. */
  const UwSection* text = &_object->sections[_object->text];
  for (uint32_t i = 0; i < _object->symbolCount; i++)
  {
    const uint8_t* symbol = UwSymbol(_object, i);
    uint8_t auxCount = symbol[17];
    if (UwRead16(symbol + 12) == (uint16_t)(_object->text + 1) && UwRead16(symbol + 14) == 0x20)
    {
      if (_object->functionCount == UW_MAX_FUNCTIONS)
      {
        fprintf(stderr, "ncc-uwcheck: too many functions\n");
        return false;
      }
      UwFunction* function = &_object->functions[_object->functionCount++];
      UwSymbolName(_object, i, function->name, sizeof function->name);
      function->offsetBytes = UwRead32(symbol + 8);
    }
    i += auxCount;
  }
  if (_object->functionCount > 1u)
  {
    qsort(_object->functions, _object->functionCount, sizeof _object->functions[0], UwCompareFunctions);
  }
  for (uint32_t i = 0; i < _object->functionCount; i++)
  {
    uint32_t end = i + 1u < _object->functionCount ? _object->functions[i + 1u].offsetBytes : text->sizeBytes;
    _object->functions[i].sizeBytes = end - _object->functions[i].offsetBytes;
  }

  /* .pdata entries, matched to functions by their start. */
  if (_object->pdata >= 0)
  {
    const UwSection* pdata = &_object->sections[_object->pdata];
    IMAGE_ARM64_RUNTIME_FUNCTION_ENTRY* entries = (IMAGE_ARM64_RUNTIME_FUNCTION_ENTRY*)(_object->image + pdata->rva);
    uint32_t entryCount = pdata->sizeBytes / (uint32_t)sizeof entries[0];
    for (uint32_t e = 0; e < entryCount; e++)
    {
      bool matched = false;
      for (uint32_t i = 0; i < _object->functionCount && !matched; i++)
      {
        UwFunction* function = &_object->functions[i];
        if (entries[e].BeginAddress == text->rva + function->offsetBytes)
        {
          if (function->entry != nullptr)
          {
            fprintf(stderr, "ncc-uwcheck: %s has two .pdata entries\n", function->name);
            return false;
          }
          function->entry = &entries[e];
          matched = true;
        }
      }
      if (!matched)
      {
        fprintf(stderr, "ncc-uwcheck: .pdata entry %u starts at no function\n", (unsigned)e);
        return false;
      }
    }
  }
  return true;
}

/* ---- The emulator ---- */

static uint64_t UwUnknown(UwRun* _run)
{
  return 0xDEAD000000000000ull | ++_run->unknown;
}

static uint64_t UwReg(const UwState* _state, uint32_t _reg)
{
  return _reg == 31u ? 0 : _state->x[_reg];
}

static uint64_t UwRegOrSp(const UwState* _state, uint32_t _reg)
{
  return _reg == 31u ? _state->sp : _state->x[_reg];
}

static void UwSetReg(UwState* _state, uint32_t _reg, uint64_t _value)
{
  if (_reg != 31u)
  {
    _state->x[_reg] = _value;
  }
}

static void UwSetRegOrSp(UwState* _state, uint32_t _reg, uint64_t _value)
{
  if (_reg == 31u)
  {
    _state->sp = _value;
  }
  else
  {
    _state->x[_reg] = _value;
  }
}

/* The byte index in the scratch stack of an access, or false if it falls outside. */
static bool UwStackIndex(const UwRun* _run, uint64_t _address, uint32_t _sizeBytes, uint64_t* _index)
{
  uint64_t index = _address - _run->stackBase;
  if (_address < _run->stackBase || index + _sizeBytes > (uint64_t)UW_STACK_WORDS * 8u || _address % _sizeBytes != 0)
  {
    return false;
  }
  *_index = index;
  return true;
}

static bool UwLoadMemory(const UwRun* _run, uint64_t _address, uint32_t _sizeBytes, uint64_t* _value)
{
  uint64_t index = 0;
  if (!UwStackIndex(_run, _address, _sizeBytes, &index))
  {
    return false;
  }
  uint64_t value = 0;
  memcpy(&value, (const uint8_t*)_run->stack + index, _sizeBytes);
  *_value = value;
  return true;
}

static bool UwStoreMemory(UwRun* _run, uint64_t _address, uint32_t _sizeBytes, uint64_t _value)
{
  uint64_t index = 0;
  if (!UwStackIndex(_run, _address, _sizeBytes, &index))
  {
    return false;
  }
  memcpy((uint8_t*)_run->stack + index, &_value, _sizeBytes);
  return true;
}

static int64_t UwSignExtend(uint32_t _value, uint32_t _bitWidth)
{
  uint32_t sign = 1u << (_bitWidth - 1u);
  return (int64_t)(int32_t)((_value ^ sign) - sign);
}

/* Executes one instruction. Returns false if it touches memory outside the scratch stack. */
static bool UwStep(UwRun* _run, UwState* _state, uint32_t _word)
{
  uint32_t rt = _word & 31u;
  uint32_t rn = (_word >> 5) & 31u;
  uint32_t rt2 = (_word >> 10) & 31u;
  if ((_word & 0xFC000000u) == 0x94000000u) /* bl: the callee may change x0–x17 and returns to x30 */
  {
    for (uint32_t r = 0; r < 18u; r++)
    {
      _state->x[r] = UwUnknown(_run);
    }
    _state->x[30] = UwUnknown(_run);
    return true;
  }
  /* b, b.cond, cbz and cbnz change no register. The walk goes straight on past them: between the
   * prologue and the epilogue sp and the saved registers do not move, so every offset in the body is
   * reached in the same state whichever way control gets there. */
  if ((_word & 0xFC000000u) == 0x14000000u || (_word & 0xFF000010u) == 0x54000000u || (_word & 0x7E000000u) == 0x34000000u)
  {
    return true;
  }
  switch (_word & 0xFFC00000u)
  {
  case 0xA9000000u: /* stp x, signed offset */
  case 0xA9800000u: /* stp x, pre-index */
  case 0xA8800000u: /* stp x, post-index */
  case 0xA9400000u: /* ldp x, signed offset */
  case 0xA9C00000u: /* ldp x, pre-index */
  case 0xA8C00000u: /* ldp x, post-index */
  {
    int64_t offset = UwSignExtend((_word >> 15) & 0x7Fu, 7) * 8;
    bool isLoad = (_word & 0x00400000u) != 0;
    bool isPost = (_word & 0x01800000u) == 0x00800000u;
    bool writeBack = (_word & 0x00800000u) != 0;
    uint64_t base = UwRegOrSp(_state, rn);
    uint64_t address = isPost ? base : base + (uint64_t)offset;
    if (isLoad)
    {
      uint64_t first = 0;
      uint64_t second = 0;
      if (!UwLoadMemory(_run, address, 8, &first) || !UwLoadMemory(_run, address + 8u, 8, &second))
      {
        return false;
      }
      UwSetReg(_state, rt, first);
      UwSetReg(_state, rt2, second);
    }
    else if (!UwStoreMemory(_run, address, 8, UwReg(_state, rt)) || !UwStoreMemory(_run, address + 8u, 8, UwReg(_state, rt2)))
    {
      return false;
    }
    if (writeBack)
    {
      UwSetRegOrSp(_state, rn, base + (uint64_t)offset);
    }
    return true;
  }
  case 0xF9000000u: /* str x, unsigned offset */
  case 0xB9000000u: /* str w */
  case 0xF9400000u: /* ldr x */
  case 0xB9400000u: /* ldr w */
  {
    uint32_t sizeBytes = (_word & 0x40000000u) != 0 ? 8u : 4u;
    uint64_t address = UwRegOrSp(_state, rn) + (uint64_t)((_word >> 10) & 0xFFFu) * sizeBytes;
    if ((_word & 0x00400000u) == 0)
    {
      return UwStoreMemory(_run, address, sizeBytes, UwReg(_state, rt));
    }
    uint64_t value = 0;
    if (!UwLoadMemory(_run, address, sizeBytes, &value))
    {
      return false;
    }
    UwSetReg(_state, rt, value);
    return true;
  }
  case 0x91000000u: /* add x, immediate: rd and rn may be sp */
  case 0xD1000000u: /* sub x, immediate */
  {
    uint64_t imm = (_word >> 10) & 0xFFFu;
    uint64_t base = UwRegOrSp(_state, rn);
    UwSetRegOrSp(_state, rt, (_word & 0x40000000u) != 0 ? base - imm : base + imm);
    return true;
  }
  default:
    break;
  }
  switch (_word & 0xFFE00C00u)
  {
  case 0xF8000C00u: /* str x, pre-index */
  case 0xF8000400u: /* str x, post-index */
  case 0xF8400C00u: /* ldr x, pre-index */
  case 0xF8400400u: /* ldr x, post-index */
  {
    int64_t offset = UwSignExtend((_word >> 12) & 0x1FFu, 9);
    bool isPre = (_word & 0x00000800u) != 0;
    uint64_t base = UwRegOrSp(_state, rn);
    uint64_t address = isPre ? base + (uint64_t)offset : base;
    if ((_word & 0x00400000u) != 0)
    {
      uint64_t value = 0;
      if (!UwLoadMemory(_run, address, 8, &value))
      {
        return false;
      }
      UwSetReg(_state, rt, value);
    }
    else if (!UwStoreMemory(_run, address, 8, UwReg(_state, rt)))
    {
      return false;
    }
    UwSetRegOrSp(_state, rn, base + (uint64_t)offset);
    return true;
  }
  default:
    break;
  }
  /* Every other instruction ncc emits writes bits 0–4, where 31 is the zero register. */
  UwSetReg(_state, rt, UwUnknown(_run));
  return true;
}

/* ---- The checks ---- */

static void UwFail(UwRun* _run, const UwFunction* _function, uint32_t _offsetBytes, const char* _what, uint64_t _actual, uint64_t _expected)
{
  if (!_run->quiet)
  {
    printf("ncc-uwcheck: %s+0x%x: %s is %016" PRIx64 ", expected %016" PRIx64 "\n", _function->name, (unsigned)_offsetBytes, _what, _actual,
           _expected);
  }
  _run->failures++;
}

/* Compares the caller's registers with the values the function started with. */
static void UwCompare(UwRun* _run, const UwFunction* _function, uint32_t _offsetBytes, const char* _when, const UwState* _entry,
                      uint64_t _sp, uint64_t _returnAddress, const uint64_t* _x)
{
  char what[64];
  if (_sp != _entry->sp)
  {
    snprintf(what, sizeof what, "%s sp", _when);
    UwFail(_run, _function, _offsetBytes, what, _sp, _entry->sp);
  }
  if (_returnAddress != _entry->x[30])
  {
    snprintf(what, sizeof what, "%s return address", _when);
    UwFail(_run, _function, _offsetBytes, what, _returnAddress, _entry->x[30]);
  }
  for (uint32_t r = 19; r <= 29u; r++)
  {
    if (_x[r] != _entry->x[r])
    {
      snprintf(what, sizeof what, "%s x%u", _when, (unsigned)r);
      UwFail(_run, _function, _offsetBytes, what, _x[r], _entry->x[r]);
    }
  }
}

/* Unwinds the state at `_offsetBytes` into the function with RtlVirtualUnwind. */
static void UwCheckUnwind(UwRun* _run, const UwObject* _object, const UwFunction* _function, uint32_t _offsetBytes, const UwState* _state,
                          const UwState* _entry)
{
  uint64_t imageBase = (uint64_t)(uintptr_t)_object->image;
  uint64_t pc = imageBase + _object->sections[_object->text].rva + _function->offsetBytes + _offsetBytes;
  CONTEXT context;
  memset(&context, 0, sizeof context);
  context.ContextFlags = CONTEXT_FULL;
  for (uint32_t r = 0; r < 31u; r++)
  {
    context.X[r] = _state->x[r];
  }
  context.Sp = _state->sp;
  context.Pc = pc;
  PVOID handlerData = nullptr;
  DWORD64 establisherFrame = 0;
  RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, pc, (PRUNTIME_FUNCTION)_function->entry, &context, &handlerData, &establisherFrame,
                   nullptr);
  _run->checks++;
  UwCompare(_run, _function, _offsetBytes, "unwound", _entry, context.Sp, context.Pc, context.X);
}

static void UwCheckFunction(UwRun* _run, const UwObject* _object, const UwFunction* _function)
{
  const UwSection* text = &_object->sections[_object->text];
  uint32_t wordCount = _function->sizeBytes / 4u;
  if (_function->entry != nullptr)
  {
    /* Both forms keep FunctionLength in instructions: 11 bits at bit 2 when packed, 18 bits at bit 0 of
     * the .xdata header otherwise. */
    uint32_t unwindData = _function->entry->UnwindData;
    uint32_t length = 0;
    if ((unwindData & 3u) != 0)
    {
      length = (unwindData >> 2) & 0x7FFu;
    }
    else if ((uint64_t)unwindData + 4u <= _object->imageBytes)
    {
      length = UwRead32(_object->image + unwindData) & 0x3FFFFu;
    }
    if (length != wordCount)
    {
      UwFail(_run, _function, 0, "FunctionLength", length, wordCount);
    }
  }
  memset(_run->stack, 0xCD, (size_t)UW_STACK_WORDS * 8u);
  UwState state;
  for (uint32_t r = 0; r < 31u; r++)
  {
    state.x[r] = 0x5EED000000000000ull | (uint64_t)r << 32 | r;
  }
  state.sp = _run->stackBase + (uint64_t)UW_STACK_WORDS * 4u; /* 16-byte aligned, with room above for arguments */
  UwState entry = state;
  bool returned = false;
  for (uint32_t k = 0; k < wordCount && !returned; k++)
  {
    uint32_t offsetBytes = _function->offsetBytes + 4u * k;
    uint32_t word = UwRead32(_object->image + text->rva + offsetBytes);
    if (_function->entry != nullptr)
    {
      UwCheckUnwind(_run, _object, _function, 4u * k, &state, &entry);
    }
    if (word == UW_INSN_RET)
    {
      if (k + 1u != wordCount)
      {
        UwFail(_run, _function, 4u * k, "the offset of the ret", (uint64_t)k * 4u, (uint64_t)_function->sizeBytes - 4u);
      }
      UwCompare(_run, _function, 4u * k, "at ret", &entry, state.sp, state.x[30], state.x);
      returned = true;
    }
    else if (!UwStep(_run, &state, word))
    {
      if (!_run->quiet)
      {
        printf("ncc-uwcheck: %s+0x%x: %08x accesses memory outside the stack\n", _function->name, (unsigned)(4u * k), (unsigned)word);
      }
      _run->failures++;
      return;
    }
  }
  if (!returned)
  {
    if (!_run->quiet)
    {
      printf("ncc-uwcheck: %s: no ret\n", _function->name);
    }
    _run->failures++;
  }
}

/* The byte of the unwind data that the self-test corrupts, and the bit to flip: FrameSize's low bit in a
 * packed word, or in an .xdata record the size of the frame record's allocation, the code after set_fp.
 * The record's earlier codes allocate the outgoing area, which set_fp makes irrelevant to the unwinder:
 * corrupting them cannot be detected, and must not be. */
static uint8_t* UwCorruptionSite(const UwObject* _object, const UwFunction* _function, uint8_t* _mask)
{
  if ((_function->entry->UnwindData & 3u) != 0)
  {
    *_mask = 0x80; /* bit 23 of the word: FrameSize */
    return (uint8_t*)&_function->entry->UnwindData + 2;
  }
  uint32_t record = _function->entry->UnwindData;
  if (_object->image == nullptr || (uint64_t)record + 8u > _object->imageBytes)
  {
    return nullptr;
  }
  uint8_t* image = _object->image;
  uint32_t header = UwRead32(image + record);
  uint32_t epilogueWords = ((header >> 21) & 1u) != 0 ? 0u : (header >> 22) & 0x1Fu;
  uint32_t codeOffset = record + 4u + 4u * epilogueWords;
  uint32_t codeBytes = 4u * (header >> 27);
  if ((header >> 22) == 0 || (uint64_t)codeOffset + codeBytes > _object->imageBytes)
  {
    return nullptr; /* an extended header: not written by ncc */
  }
  for (uint32_t k = 0; k + 1u < codeBytes; k++)
  {
    if (image[codeOffset + k] == 0xE1u) /* set_fp */
    {
      uint32_t site = codeOffset + k + 1u;
      if ((image[site] & 0xF8u) == 0xC0u && k + 2u < codeBytes)
      {
        site++; /* alloc_m: its low byte */
      }
      *_mask = 0x01;
      return image + site;
    }
  }
  return nullptr;
}

/* Proves that the check can fail: every function's unwind data is corrupted in turn, and each corruption
 * must be reported. A checker that passes everything would pass the objects it is given too. */
static uint32_t UwSelfTest(UwRun* _run, const UwObject* _object, uint32_t* _corrupted)
{
  uint32_t missed = 0;
  _run->quiet = true;
  for (uint32_t i = 0; i < _object->functionCount; i++)
  {
    const UwFunction* function = &_object->functions[i];
    if (function->entry == nullptr)
    {
      continue;
    }
    uint8_t mask = 0;
    uint8_t* site = UwCorruptionSite(_object, function, &mask);
    if (site == nullptr)
    {
      continue;
    }
    *site = (uint8_t)(*site ^ mask);
    uint32_t before = _run->failures;
    UwCheckFunction(_run, _object, function);
    *site = (uint8_t)(*site ^ mask);
    (*_corrupted)++;
    if (_run->failures == before)
    {
      printf("ncc-uwcheck: self-test: corrupting the unwind data of %s went unnoticed\n", function->name);
      missed++;
    }
    _run->failures = before;
  }
  _run->quiet = false;
  return missed;
}

int main(int argc, char** argv)
{
  bool selfTest = argc == 3 && strcmp(argv[1], "--self-test") == 0;
  if (argc != 2 && !selfTest)
  {
    fprintf(stderr, "usage: ncc-uwcheck [--self-test] <object.obj>\n");
    return 2;
  }
  const char* path = argv[argc - 1];
  UwObject* object = (UwObject*)calloc(1, sizeof(UwObject));
  if (object == nullptr || !UwReadFile(path, object))
  {
    fprintf(stderr, "ncc-uwcheck: cannot read '%s'\n", path);
    free(object);
    return 2;
  }
  int status = 2;
  if (UwLoad(object))
  {
    alignas(16) uint64_t stack[UW_STACK_WORDS];
    UwRun run;
    memset(&run, 0, sizeof run);
    run.stack = stack;
    run.stackBase = (uint64_t)(uintptr_t)stack;
    uint32_t withUnwind = 0;
    for (uint32_t i = 0; i < object->functionCount; i++)
    {
      UwCheckFunction(&run, object, &object->functions[i]);
      withUnwind += object->functions[i].entry != nullptr ? 1u : 0u;
    }
    printf("ncc-uwcheck: %s: %u functions, %u with unwind data, %u unwinds checked, %u failures\n", path, (unsigned)object->functionCount,
           (unsigned)withUnwind, (unsigned)run.checks, (unsigned)run.failures);
    status = object->functionCount != 0 && run.failures == 0 ? 0 : 1;
    if (selfTest && status == 0)
    {
      uint32_t corrupted = 0;
      uint32_t missed = UwSelfTest(&run, object, &corrupted);
      printf("ncc-uwcheck: self-test: %u of %u corruptions detected\n", (unsigned)(corrupted - missed), (unsigned)corrupted);
      status = corrupted != 0 && missed == 0 ? 0 : 1;
    }
  }
  free(object->image);
  free(object->file);
  free(object);
  return status;
}
