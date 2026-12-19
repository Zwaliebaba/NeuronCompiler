# 08 — COFF object writer

`Coff` builds a PE/COFF object for `IMAGE_FILE_MACHINE_ARM64` in memory and serializes it in one pass. It knows the format, not C or the ARM64 instruction set.

## §1 Layout

The file is the 20-byte file header, the section headers, each section's raw data followed by its relocations, the symbol table and the string table. `TimeDateStamp` is zero and the order of sections and symbols is the order of creation, so the bytes depend only on the input (R15).

## §2 Sections

- `.text`: `IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | IMAGE_SCN_ALIGN_4BYTES`, one section per translation unit in the first slice.
- `.xdata`, if any function needs a full unwind record, and `.pdata` with one entry per function that has a frame: `IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ | IMAGE_SCN_ALIGN_4BYTES` ([09](09-frames-and-unwind.md) §4).
- `.drectve`: `IMAGE_SCN_LNK_INFO | IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_ALIGN_1BYTES`, holding the default-library directives for the selected CRT, as `cl.exe` writes them: `/MT` → `LIBCMT`, `/MTd` → `LIBCMTD`, `/MD` → `MSVCRT`, `/MDd` → `MSVCRTD`, each with `OLDNAMES`.

## §3 Symbols

Each section has a static section symbol with one auxiliary record (length, relocation count, section number). A function has `IMAGE_SYM_CLASS_EXTERNAL` or, if `static`, `IMAGE_SYM_CLASS_STATIC`, with type `0x20` (function). Names longer than eight bytes go to the string table. Every function defined in the translation unit gets its symbol before any code is emitted, so a call finds its callee wherever it is defined; a callee that is not defined here becomes an undefined external symbol (section 0) on its first call.

## §4 Relocations

A section's relocations follow its raw data, ten bytes each, in the order they were added. `bl` carries `IMAGE_REL_ARM64_BRANCH26` to its callee's symbol, with the offset field left zero. A `.pdata` entry carries `IMAGE_REL_ARM64_ADDR32NB` to its function's symbol and, for a full record, another to the `.xdata` section symbol, with the record's offset stored in place as the addend. A relocation names either a symbol or a section; the writer turns either into its index in the symbol table.

## §5 Not yet implemented

Data sections and their relocations, COMDATs, `.debug$S`/`.debug$T`, more than 65535 relocations in a section, and the bigobj format.
