# 06 — Assembly output

`ncc` writes one `.s` file per translation unit. The assembler turns it into a COFF object; `ncc` never encodes an instruction or writes a COFF structure itself (B-03). Turbo C had an assembler back end and an object back end behind one interface; `ncc` keeps only the first.

## 1. The assembler

The proposed assembler is LLVM's (Q-01), invoked as `clang --target=aarch64-pc-windows-msvc -c file.s` or `llvm-mc --triple=aarch64-pc-windows-msvc --filetype=obj`. Reasons:

- It supports the ARM64 Windows unwind directives (`.seh_*`, §6) and builds `.pdata`/`.xdata` from them.
- It supports the CodeView line directives (`.cv_file`, `.cv_loc`, §7).
- It runs on Linux, macOS and Windows, so `.s` files can be assembled on any development host.
- The same syntax is what `clang -S` writes, so `ncc`'s output can be compared with Clang's line by line.

Microsoft's `armasm64` uses a different syntax and different unwind macros. Supporting it as a second output dialect is possible because only the writer would change, but it is not planned.

## 2. Rules for what `ncc` writes

The assembler must not change the code, because `ncc` has already decided branch sizes and unwind data:

- **Only real instructions.** No pseudo-instructions that the assembler expands into a sequence of unknown length: no `ldr x0, =value`, no literal pools, no `adrl`. Constants and addresses are materialized by `ncc` (04 §4).
- **No alignment inside a function.** No `.p2align` between a function's first and last instruction, so instruction offsets are what `ncc` computed. Jump tables are 4-byte entries after 4-byte instructions and need no alignment.
- **No reliance on assembler relaxation.** LLVM's AArch64 assembler does not relax branches; an out-of-range branch is an error. `ncc` relaxes branches itself (04 §8).

## 3. Syntax and sections

GNU/LLVM syntax. A function looks like this:

```asm
    .section .text,"xr",one_only,add
    .globl  add
    .p2align 2
    .def    add
    .scl    2
    .type   32
    .endef
add:
    .seh_proc add
    .seh_endprologue
    add     w0, w0, w1
    ret
    .seh_endproc
```

| Section | Contents |
|---------|----------|
| `.text` | code; one COMDAT section per function by default (`one_only`), so `link /OPT:REF` can drop unused functions (Q-07) |
| `.rdata` | string literals, floating-point constants, `const` objects with static storage |
| `.data` | initialized writable objects |
| `.bss` | zero-initialized objects |
| `.tls$` | thread-local objects |
| `.drectve` | linker directives (default libraries, §8) |
| `.debug$S` | CodeView line tables, from `.cv_*` directives (§7) |

## 4. Symbols and addresses

- External functions and objects use their C names without decoration (no leading underscore on ARM64). `static` functions and objects are local COFF symbols with their C names, made unique per translation unit with a counter when two block-scope statics share a name. Compiler labels are `.L` labels and never reach the symbol table.
- The address of a symbol is formed with `adrp x0, sym` and `add x0, x0, :lo12:sym`. When the address is only used to load or store, the low part folds into the access: `ldr w0, [x0, :lo12:sym]`. Folding requires the symbol to be aligned to the access size, which `ncc` knows for its own symbols and assumes for external ones of the declared type.
- A function declared `__declspec(dllimport)` is called through its import pointer: `adrp x16, __imp_f`, `ldr x16, [x16, :lo12:__imp_f]`, `blr x16`. Other calls are `bl f`; the linker adds a veneer when the target is out of range.

## 5. Data

A data image from the front end (03 §7) is written as directives: runs of bytes as `.byte` or `.ascii`, aligned words as `.hword`, `.word` or `.xword`, zero runs as `.zero`, and relocations as `.xword sym+offset`. String literals are `.asciz` in `.rdata` under a `.L` label. Floating-point constants that `fmov` cannot encode go to `.rdata` as their bit patterns, under labels named by their value (`__real@<hex>`, as MSVC names them), in a COMDAT so identical constants from different objects are merged by the linker.

Tentative definitions (`int x;` at file scope with no initializer) become ordinary `.bss` definitions, as with `cl` and modern GCC (Q-08). Two such definitions in different files are a link error.

## 6. Unwind directives

The frame code (05 §5) emits one unwind directive after each prologue instruction and wraps the epilogue in `.seh_startepilogue` / `.seh_endepilogue`:

| Instruction | Directive |
|-------------|-----------|
| `stp x19, x20, [sp, #-N]!` | `.seh_save_regp_x x19, N` |
| `stp x21, x22, [sp, #M]` | `.seh_save_regp x21, M` |
| `stp d8, d9, [sp, #M]` | `.seh_save_fregp d8, M` |
| `stp x29, x30, [sp, #-N]!` | `.seh_save_fplr_x N` |
| `mov x29, sp` | `.seh_set_fp` |
| `sub sp, sp, #N` | `.seh_stackalloc N` |
| `str x19, [sp, #-16]!` | `.seh_save_reg_x x19, 16` |

The assembler chooses between packed and full unwind records. `ncc`'s job is that every prologue is one of the canonical shapes and that each directive matches its instruction exactly; tests check the resulting tables with `llvm-readobj --unwind` and, on Windows, with `RtlVirtualUnwind` (08 §4).

## 7. Line information

With `-g`, the writer emits `.cv_file` for each source file, `.cv_func_id` for each function, and a `.cv_loc` before the first instruction of each source line. The assembler then builds CodeView line tables in `.debug$S`, and debuggers can step through the source and set breakpoints.

Variables and types are a later step (01 §4). They need CodeView symbol and type records, which `ncc` would write as data directives in `.debug$S` and `.debug$T`; the assembler cannot generate them from a summary.

## 8. Linker directives

The `.drectve` section names the default libraries, so that `link file.obj` works without listing them: `/DEFAULTLIB:msvcrt`, `/DEFAULTLIB:oldnames` and `/DEFAULTLIB:libncrt` (07 §2). `-Zl` leaves them out.

## 9. Size and speed

Assembly text is several times larger than the object it describes, and writing and assembling it is a real share of the compile time. The writer formats into one buffer without `printf` and writes the file once. If the assembler step turns out to dominate the build time (G4), the answer is an integrated assembler; with only one syntax to support and the instruction table already in `arm64.def`, that would be a contained addition. It is not planned for v1.
