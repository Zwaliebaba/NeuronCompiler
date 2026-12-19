# AGENTS.md — Engineering Rules

Operating instructions for every agent (and human) writing code in this repository. **Read this before generating a single line.**

Build **NeuronCompiler** (`ncc`) as a self-hosting C compiler for native Windows ARM64. Emit COFF objects directly for Visual Studio `LINK.EXE` and provide an assembly listing of the final AArch64 instructions. Visual Studio 2026 builds the first compiler. Each subsequent stage uses `ncc` to compile the full compiler source (§3).

**Language target.** Support C23 and an experimental `/std:c2y` mode for the draft leading to C29. Pin the latter to [WG14 N3998](https://www.open-std.org/JTC1/SC22/WG14/www/docs/n3998.pdf), identify the draft in version output and track language, header and runtime coverage with tests. Review draft changes explicitly. Reserve final C29 conformance claims for the published standard and verified coverage. The compiler's own sources use NC-Boot (R12).

**Where these rules come from.** The naming and layout conventions are carried over from two sibling repositories, `Outpost.Warzone`, where the formatter and linter settings were measured against roughly 223,000 lines, and `Nomad-Commander`. Those trees are C++ and this one is C, so every rule here has been restated for C: the C++-only parts (namespaces, classes, access control, templates, RAII) are gone, and where C forces a different answer — enumerators share one namespace, a constant is an anonymous enum, a struct field has no access specifier — the rule says so. **What did not come across is the other trees' design, their decisions or their plan.** A decision taken there binds nothing here.

**Check the checkout before starting.** §8 records an earlier phase-0 implementation. Verify which sources, build scripts and tests are present before relying on those results. If `Design/` is absent, use the owner’s requirements in this file and [the compiler prompt](compiler_prompt.md) to establish the design index and relevant decisions before implementing a component (§6).

**What is authoritative, in order:**

1. **This file** — conformance: naming, style, build settings, and how to work here.
2. **[`Design/`](Design/README.md)** — what is built: the baseline decisions `D-01`…`D-07` in `Design/README.md`, the numbered component documents, and the decision log in [`Design/16-open-questions.md`](Design/16-open-questions.md).
3. **The surrounding code** — for anything neither of the above covers, match the file you are editing.

The design sits alongside this file rather than below it: it says what is built and this file says how. Where a design document spells an identifier in another style (`nc_assert`, `arena_alloc`), it is naming the thing, not prescribing its spelling. A task that needs a design answer the documents do not give asks the owner, and gets the answer written into `Design/` before the code is (§6).

If a rule here conflicts with a habit from another codebase, this file wins. If you think a rule is wrong or your task cannot be done without deviating, **say so in your report — never deviate silently.**

---

## 1. Naming convention (normative — no exceptions)

| Kind | Convention | Example |
|---|---|---|
| Type (struct, union, enum, typedef) | `PascalCase` | `CoffSection`, `ArenaMark` |
| Function | `PascalCase`, led by its module | `ArenaAlloc()`, `CoffAddReloc()` |
| Struct or union field | `camelCase` | `bytesReserved` |
| Variable at file scope, or function-local `static` | `g_camelCase` | `g_testFailures` |
| Parameter | `_camelCase` | `_arena`, `_sizeBytes` |
| Local | `camelCase` | `chunkBytes` |
| Compile-time constant — anonymous-enum enumerator, `const` object at file scope, `static const` local | `UPPER_CASE` | `ARENA_CHUNK_BYTES`, `A64_INSN_INFO` |
| Enumerator of a named enum | `PascalCase`, led by its type | `A64CondEq`, `A64KindXsp` |
| Macro, include guard | `UPPER_CASE` | `NC_ASSERT`, `VEC(T)`, `NC_ARENA_H` |
| Fixed-width shorthand (the one exception) | as in `core/core.h` | `u8` `u16` `u32` `u64` `i8` `i16` `i32` `i64` |
| File | lowercase `snake_case.c` / `.h` | `a64_enc.c`, `coff.h` |
| Directory | lowercase | `src/target/arm64` |

**Note the split that catches people out: a constant is `UPPER_CASE`, an enumerator of a named enum is `PascalCase`.** They are both compile-time and they are spelled differently on purpose — an enumerator is a *value of a type* and reads as one at the use site (`A64CondEq`), while a constant is a number with a name and is meant to look like one. C adds a twist: NC-Boot has no `constexpr` objects yet (Design/13 §1), so **an anonymous enum is how a constant is written**, and its enumerators are constants, not values of a type:

```c
enum
{
  ARENA_CHUNK_BYTES = 64 * 1024 // anonymous: a constant → UPPER_CASE
};

typedef enum A64Cond : u8
{
  A64CondEq, // named: a value of A64Cond → PascalCase, led by the type
  A64CondNe,
} A64Cond;
```

[`.clang-tidy`](.clang-tidy) enforces the table, and it is the single source of truth for the option values; this document states the rules in prose and does not repeat the settings, so there is nothing to drift. It cannot tell a named enum from an anonymous one, so it accepts either shape for an enumerator and review checks which one applies.

### The rules behind the table

**R1 — The leading underscore on parameters is deliberate.** It is legal C: C23 §7.1.3 reserves `_Uppercase` and anything beginning with `__` for any use, and `_lowercase` **only at file scope**. A parameter has block or prototype scope, never file scope, so `_fileName` is safe. Never introduce a reserved form — no `_Impl`, no `__helper`, no file-scope `_cache` (use `g_cache`, and `static`).

**R2 — A type name carries no prefix or affix.** PascalCase means the name and nothing else. This bans `CFoo`, `SFoo`, `EFoo`, `IFoo`, `FooBase`, `FooImpl`, and the `_t` suffix (which POSIX reserves anyway). The module word that leads a C name — `Coff` in `CoffSection`, `A64` in `A64Op` — is not an affix: it is C's namespace (R9). An interface in C is a struct of function pointers, and it is named for the concept, not `IWriter` or `WriterVtbl`; the implementations say what they are. A dispatch struct with one implementation is ceremony: call the function, and add the indirection when a second implementation needs it.

clang-tidy can require a case but cannot see a banned affix, so the repository checker carries that half (§6).

**R3 — Compile-time constants are `UPPER_CASE`.** That covers anonymous-enum enumerators, `const` objects at file scope (lookup tables included: `A64_INSN_INFO[]`), `static const` locals, and `constexpr` objects once NC-Boot allows them. A `const` local in a function body is a local and stays `camelCase` — it is a value computed at run time that happens not to change. Mutable state at file scope is `g_` and rare: the compiler core is single-threaded per process (Design/02 §1), but a global is state every function can reach and every test has to reset, so say in a comment why it is global.

**R4 — Acronyms capitalize as words**: `CoffReloc`, `CvTypeRecord`, `Crc32`, `Sha256`, `MirBlock` — never `COFFReloc`. Identifiers whose spelling is fixed outside this tree keep it and are never renamed to fit:

- the PE/COFF specification: `IMAGE_FILE_MACHINE_ARM64`, `IMAGE_SCN_CNT_CODE`, `IMAGE_REL_ARM64_BRANCH26`;
- CodeView: `S_GPROC32`, `LF_PROCEDURE`, `CV_CFL_ARM64`;
- the C standard, the UCRT and the ABI: `main`, `memcpy`, `__chkstk`, `va_list`;
- Win32 functions the OS layer declares by hand: `MoveFileExA`;
- the instruction ids in `arm64.def` (`ADDXri`, `LDRXui`), which are LLVM's opcode names. An enumerator generated from a table is its type's name followed by the table's id — `A64OpADDXri` — so the external spelling survives inside a PascalCase name.

**R5 — Type parameters of generator macros are single capitals or PascalCase**: `VEC(T)`, `HMAP(K, V)`, `ARENA_NEW(a, T)`. The macro itself is `UPPER_CASE`.

**R6 — Units belong in names; types do not.** `sizeBytes`, `alignBytes`, `offsetBytes`, `frameBytes`, `sizeWords`, `accessSizeLog2`, `bitWidth` are encouraged. A back end is a machine for converting between units — byte offsets, 4-byte instruction words, immediates scaled by the access size, unwind codes that count in 8- or 16-byte steps, branch ranges in words — and confusing two of them is a real defect class that the compiler cannot catch for you and that a test only catches at the boundary. A field called `sz` that holds the log2 of an access size is the case this rule exists for. Never encode the type: no `pArena`, `uCount`, `szName`.

**R7 — Files and directories are lowercase.** `.c` and `.h`, named for the module they hold, in `snake_case`: `arena.c`, `a64_enc.c`, `os.h`. Two more kinds exist, both from Design/02 §3: **`.def`** for an X-macro table (`arm64.def`) and **`.inc`** for an include-with-parameters template (`core/hmap.inc`). Nothing else — no `.cpp`, `.hpp` or `.inl`; this tree is C. The rule is lowercase rather than PascalCase because the tree is built on case-insensitive Windows and case-sensitive Linux: an include whose case does not match the file compiles on one host and fails on the other, and an all-lowercase tree makes that mistake impossible to write. Executables are `ncc` and `ncc-<tool>` (`ncc-test`, `ncc-check-tree`).

**R8 — Struct and union fields are plain `camelCase`, with no `m_`.** In the C++ trees `m_` marks encapsulated class state and a public aggregate's fields go unprefixed. C has no access control, so every field is the second kind. Encapsulation in C is an *opaque* struct — declared in the `.h`, defined in the `.c`, like `ArenaChunk` — and its fields are `camelCase` too. A record whose layout is fixed by a format (a COFF symbol, a CodeView record) names its fields for the meaning; the specification's spelling goes in a comment.

**R9 — One module word per module, and the edges run one way.** C has no namespaces, so the module word leading every name with external linkage *is* the namespace: everything `arena.h` exports begins `Arena`, everything `coff.h` exports begins `Coff`. Anything not used outside its `.c` is `static`. It also keeps a name clear of Win32's PascalCase API, which the OS layer declares by hand in the same translation unit. The layering is the design's (Design/02 §2): `core` is below everything, the pipeline's dependencies point strictly forward, **the back end never sees the AST and the IR never refers to sema types**. If a back-end function needs a front-end concept by name in order to do its job, it is in the wrong layer.

**R10 — Every header is self-contained, include-guarded and minimal.** The guard is `NC_<FILE>_H` (`NC_ARENA_H`); `#pragma once` is not used. A `.c` includes its own header first, which is what proves the header compiles on its own. A header includes what its declarations need and nothing for the convenience of its includers, and a forward declaration (`typedef struct ArenaChunk ArenaChunk;`) beats an include when a pointer is all that is needed.

**R11 — One spelling per family, and it is the C standard's.** `initializer`, `serialize`, `normalize`, `optimize`, `behavior`, `color`, `center`, `canceled`. Neither spelling is wrong English; the defect is a tree where a reader has to know which half they are in and a grep for one finds half the uses. The C standard writes *initializer* and the PE/COFF specification writes `IMAGE_SCN_CNT_INITIALIZED_DATA`, which settles which half wins. Prose is not checked — the design documents and the comments say *optimiser* and *serialisation*, and may go on doing so; an identifier says `Optimizer` and `Serialize`.

### Worked example — this is the target style

This is `core/arena.h` and a fragment of `core/arena.c` as they read after conversion (§8). It is formatted by the repository's `.clang-format` and is clean under its `.clang-tidy`; `ArenaLifetime` is an illustration, not a planned type.

```c
/* arena.h — region allocator (Design/02-architecture.md §3). */
#ifndef NC_ARENA_H
#define NC_ARENA_H

#include "core.h"

/* R3: an anonymous-enum enumerator is NC-Boot's compile-time constant → UPPER_CASE.
 * R6: the unit is in the name. */
enum
{
  ARENA_CHUNK_BYTES = 64 * 1024
};

/* A named enum is a taxonomy: PascalCase enumerators, led by the type's name,
 * because C enumerators share one namespace. */
typedef enum ArenaLifetime : u8
{
  ArenaLifetimeSession,
  ArenaLifetimeUnit,
  ArenaLifetimeFunction
} ArenaLifetime;

typedef struct ArenaChunk ArenaChunk; /* opaque: defined in arena.c */

/* R2: no prefix on the type. R8: C has no access control, so fields are plain camelCase. */
typedef struct Arena
{
  ArenaChunk* head;
  u8* cur;
  u8* end;
  size_t bytesReserved; /* R6 */
  ArenaLifetime lifetime;
} Arena;

/* R9: the module leads the name. R1: `_` on parameters. */
void ArenaInit(Arena* _arena, ArenaLifetime _lifetime);
[[nodiscard]] void* ArenaAlloc(Arena* _arena, size_t _sizeBytes, size_t _alignBytes);
[[nodiscard]] char* ArenaStrdup(Arena* _arena, const char* _text); /* R17: a string you do not write is const */

#define ARENA_NEW(a, T) ((T*)ArenaAlloc((a), sizeof(T), alignof(T)))

#endif
```

```c
/* arena.c */
#include "arena.h"

#include <string.h>

/* A file-scope `const` table is a constant (R3); mutable file-scope state is g_ and rare. */
static const char* const LIFETIME_NAMES[] = {"session", "unit", "function"};
static u32 g_chunkCount;

void ArenaInit(Arena* _arena, ArenaLifetime _lifetime)
{
  memset(_arena, 0, sizeof *_arena);
  _arena->lifetime = _lifetime;
  ...
}
```

### Enforcement

| Rule | Enforced by |
|---|---|
| The naming table, R1, R3, R5, R8 | [`.clang-tidy`](.clang-tidy) — `build.cmd tidy`, gated in CI over `src/` and `tests/` |
| R2 affixes, R7 file and directory names, R11 spellings, the enumerator shape (named vs anonymous), build and test registration (§2) | the tree checker, `build.cmd check-tree`, gated in CI |
| R4, R6, R9, R10 | Review. Check your own diff against the table before handing it back. |

When compiler builds are active (§6), CI runs all three gates in the `windows-arm64` job. Review the remaining rules manually.

---

## 2. Repository shape

Follow [Design/02-architecture.md](Design/02-architecture.md) §2. Place each component under `src/` (for example `core`, `target/arm64`, `obj/coff`, `debug/codeview` and `tools`). Put compiler-provided headers in `include/`, `libncrt` in `runtime/` and test suites in `tests/`.

**Headers live beside their `.c`, at whatever depth the component sits.** There is no `include/` split inside a component — the top-level `include/` is for headers `ncc` *ships*, not for its own. `.clang-tidy`'s `HeaderFilterRegex` matches every `.h` under `src/` and `tests/` at any depth, so nesting costs nothing; a header anywhere else is not linted.

**Includes are quoted and relative to the including file** — `#include "../../core/arena.h"` — and there are no `-I` flags anywhere. That is what lets every source compile with a plain `cl.exe /TC /c file.c` and the language and warning switches from `build.cmd` (D-07), and what lets clang-tidy run with no project-specific switches. Do not add an include directory.

**Platform headers appear only in the OS layer** (Design/13 §1, §5). The compiler does not include `windows.h` at all: the OS layer declares the few `kernel32` functions it needs itself. That layer is `src/core/os.c`, written for Windows only with no `#if defined(_WIN32)` (Q-32). The one sanctioned exception is a test tool that exists to compare against the operating system — `src/tools/uwcheck.c` includes `windows.h` to call `RtlVirtualUnwind` — and it says so in a comment. The compiler proper never takes that exception.

**A table lives in exactly one `.def` file** (Design/02 §3, D-07). Instruction encodings, IR opcodes, intrinsic signatures, diagnostics, CodeView record kinds and keywords are each an X-macro table, expanded wherever the table is needed — the enum, the name array, the encoder, the printer, the test. A fact written down in two places drifts. A `.def` is aligned into columns by hand and is not run through clang-format.

**The build file is a registry.** [`build.cmd`](build.cmd) lists the source *directories* in its `for` loop and globs within them, so a new file in an existing directory is picked up automatically. **A new directory must be added to that loop.** A directory missing from it compiles in an editor and silently never builds.

**Tests register by hand.** A suite in `tests/unit/` is a `test_<module>.c` with one entry point, declared in `tests/unit/test.h` **and** listed in the `tests[]` table in `tests/unit/test_main.c`. An entry point missing from the table compiles, links, and never runs — `build.cmd test` stays green over code nobody exercised.

**There is no third-party code in the compiler and no package manager.** See R14.

**Build output is never committed** — `build/`, `build-*/`, `*.ncc-tmp` (see `.gitignore`). Because `/build/` is the output directory and Windows is case-insensitive, **no source directory may be named `build` or `Build`**: on a Windows checkout the ignore rule swallows it.

---

## 3. Build and verify

**Windows ARM64 is the only target** (D-05). Write `IMAGE_FILE_MACHINE_ARM64` (`0xAA64`) COFF objects directly, excluding ARM64EC, ARM64X and x64. The target data model and ABI apply on every development host. Avoid host-dependent conversions, including host `long`, `strtod`, locale, unstable sort order and the signedness of plain `char` (R15).

### Self-hosting on Windows ARM64

Use an ARM64 Native Tools Command Prompt for Visual Studio 2026. Build in a clean output directory per stage and configuration. Use `LINK.EXE /MACHINE:ARM64` for all three links.

| Stage | Compiler used | Required result |
|---|---|---|
| 1 | Visual Studio 2026 MSVC `cl.exe /TC` | Build the initial native `ncc.exe` from C sources without any other C compiler or a previous `ncc`. |
| 2 | Stage 1 `ncc.exe` | Preprocess and compile every compiler translation unit and link a working, self-hosted `ncc.exe`. |
| 3 | Stage 2 `ncc.exe` | Rebuild the full compiler from the same sources and headers with the same flags as Stage 2. Use the resulting compiler to compile the regression suite. |

Stages 2 and 3 must handle preprocessing, compilation, optimization and object emission themselves. Never fall back to an external compiler, preprocessor or assembler. Establish self-hosting at `/Od` first. Once optimization is available, exercise `/Od` and `/O2` in CI, each with and without `/Z7`.

**Acceptance is behavioral.** Run the same regression suite with all three compilers. Check required diagnostics, link and run valid programs on Windows ARM64, verify expected results and exercise calls in both directions with MSVC. A failed rebuild, miscompilation or ABI violation fails the bootstrap. Differences in object bytes, instruction selection, register allocation or code layout are acceptable across stages, hosts and toolchains.

### Build settings

Windows on Arm is the only development and test host. MSVC builds Stage 1 and `ncc` builds Stages 2 and 3. Clang 18.1.3, from the same LLVM Windows ARM64 release as the gates, is an independent second compiler of the same sources (Q-34): `clang --target=aarch64-pc-windows-msvc -std=c2x -Wall -Wextra -Werror -Wshadow -Wno-unused-parameter`, with `-fms-runtime-lib=static` so that its objects name the same static CRT as `cl`'s default `/MT` (the `clang` driver records no default library otherwise), linked with `LINK.EXE`, plus a build that adds `-fsanitize=undefined -fsanitize-trap=undefined`. Both run the same unit, link, behavioral and ABI tests as the MSVC build. Neither is a bootstrap stage. AddressSanitizer runs on a fourth build, MSVC for an x64 host with `/fsanitize=address` (`HOST=x64`), under emulation on the same Arm host; it runs the unit tests and the acceptance compiles, and its objects are still ARM64 (Q-31). `build.cmd` is the single build registry and entry point, and takes the compiler, output directory and extra flags from `CC`, `BUILD` and `OPT`. Keep its source coverage, NC-Boot and warning policy aligned across MSVC and Clang in each compiler's native options. The UCRT permits `_CRT_SECURE_NO_WARNINGS` for the ISO functions used here. Do not lower the language standard, disable warnings as errors or suppress a diagnostic to make a build pass.

Use these commands as the corresponding build and test entry points become available.

```bat
rem From an ARM64 Native Tools Command Prompt for VS 2026, at the repository root.
rem Build build\ncc.exe, build\ncc-test.exe and the tools in src\tools.
build.cmd
rem Unit tests, including the encoder's llvm-mc goldens (Q-37).
build.cmd test
rem LLVM's readers, the listing differential against llvm-objdump, lld-link and native runs.
build.cmd test-link
rem The first executable test verbatim, then every tests\accept pair: LINK.EXE and native runs at /Od and /O2.
tests\windows\accept.cmd
```

```bat
rem Clang and UBSan builds use separate output directories (Q-34). Run each in its own command prompt.
set CC=C:\LLVM\bin\clang.exe
set BUILD=build-clang
build.cmd test

set CC=C:\LLVM\bin\clang.exe
set BUILD=build-ubsan
set OPT=-fsanitize=undefined -fsanitize-trap=undefined
build.cmd test
```

```bat
rem AddressSanitizer (Q-31): an x64-hosted ncc that still writes ARM64 objects, run under emulation.
rem From vcvarsall.bat arm64_x64; then run tests\windows\accept.cmd from an arm64 prompt with
rem BUILD=build-asan and UWCHECK set to an ARM64 build's ncc-uwcheck.exe.
set BUILD=build-asan
set HOST=x64
set OPT=/fsanitize=address /Z7
build.cmd test
```

**Report every skipped test.** Read the output even when the process exits successfully. For example, a missing `llvm-objdump` or `lld-link` makes `build.cmd test-link` report `link test SKIPPED`. In an active build job, a skip caused by a missing required tool is a CI defect. The source-free checkout exception in §6 applies only to entire build jobs.

**Windows acceptance requires native execution.** For changes to object emission, relocations, unwind data, CodeView or generated code, run `build.cmd test-link` and `tests/windows/accept.cmd` on Windows on Arm. The latter links with `LINK.EXE` and runs the programs; once functions have frames it also checks every function against `RtlVirtualUnwind` (Design/14). Use `lld-link`, LLVM readers and our unwinder as independent cross-checks. Report which checks ran locally. On a PR, report whether the `windows-arm64` job ran and passed on its head.

**Run the checkers before you push** (§6): `build.cmd check-format`, `build.cmd tidy`, `build.cmd check-tree`. The first two need LLVM 18.1.3 and refuse to run under another version.

**Report what you actually did.** State the host, toolchain versions, configurations, stages completed, test results and skips. Report Windows acceptance separately from the LLVM cross-checks.

### Optimization goals

- **Generated program speed.** Aim to outperform MSVC `cl /O2` on representative Windows ARM64 workloads. Compare `ncc /O2` and `cl /O2` on the same hardware with matching target, CRT and floating-point settings. Choose the workloads before tuning. Verify results, warm up, alternate run order and repeat. Report per-workload median times, variation and code sizes. For each workload, divide the runtime of the ncc-built program by the runtime of the MSVC-built program. Claim an overall win when the geometric mean of these ratios is below 1.0 by more than measurement noise.
- **Compiler speed.** Aim for self-hosted Stages 2 and 3 to compile faster than the MSVC-built Stage 1. Build all three at `/O2`, then time each compiling the same source corpus with the same flags. Exclude link time and report these results separately.
- **Correctness comes first.** Preserve C semantics and the Windows ARM64 ABI at every optimization level. Compare `/Od` and `/O2` on well-defined inputs. Inspect hot functions using `/FA` listings or `-S` assembly and independent disassembly. Report regressions and keep minimized test cases. Performance goals guide optimization work independently of bootstrap acceptance.

---

## 4. Layout and formatting

[`.clang-format`](.clang-format) is the authority for C layout: 2-space indent, 140 columns, Allman braces, pointer bound left (`Arena* _arena`), includes never reordered. [`.editorconfig`](.editorconfig) covers everything clang-format does not — line endings, UTF-8, final newline, trailing whitespace, the tab-indented Makefile and the other non-C formats — and repeats the two numbers an editor needs before the first save. [`.gitattributes`](.gitattributes) pins the working-tree line ending of each format so that every checkout on every host holds the same bytes: CRLF for C, the `.def` tables and the `cmd` scripts; LF for the Makefile, shell, YAML and Markdown.

**Use the repository's `.clang-format` settings.** If `build.cmd check-format` fails, run the formatter on the files you touched and include the result with the change.

- **Do not reformat what your task did not touch.** A drive-by reformat produces pure churn and buries your actual change.
- **Include order is grouped by hand**, which is why `SortIncludes` is `Never`: in a `.c`, its own header first (R10), then other project headers, then the standard library. The own-header-first position is the header's self-containment check, and in the include-with-parameters pattern (`#define HMAP_K …` then `#include "core/hmap.inc"`) the position of an include is part of its meaning. A formatter reordering these behind a change's back is a correctness risk, not a style preference.
- **X-macro tables are hand-aligned and never formatted.** A run of hand-aligned rows inside a `.c` or `.h` is fenced with `// clang-format off` / `// clang-format on`, and nothing else is.
- Do not silence a diagnostic with `#pragma warning(disable: …)`, any other compiler-specific pragma or a new warning-suppression switch to make a build pass. Fix the cause, or report it. (Those pragmas are compiler-specific, and NC-Boot does not allow them anyway.)

---

## 5. Rules for this codebase

These are conformance rules with a design source. Each cites it; if the design changes, the rule changes with it.

**R12 — Compiler sources are NC-Boot** ([Design/13](Design/13-self-hosting-bootstrap.md) §1). Use the subset of C23 that Visual Studio 2026’s MSVC C compiler, `ncc` itself and Clang 18 (§3, Q-34) can compile. Verify features with the installed MSVC toolset in C mode. Start with portable C17. The NC-Boot additions are `bool`, `nullptr`, `static_assert`, `alignas`/`alignof`, `typeof`, standard attributes, fixed-underlying-type enums, `{}` initializers, `#elifdef` and `__VA_OPT__` where supported. Treat examples in §1 as naming and layout guidance subject to this rule.

Exclude `_BitInt`, `auto` inference, VLAs, `alloca`, `#embed`, `_Complex`, `_Float16`, `[[unsequenced]]`, `[[reproducible]]`, `constexpr` objects and `long` from compiler sources. Confine compiler extensions to the shims in `core/compiler.h`. The implementation subset does not limit the language features accepted in user programs. `libncrt` (`runtime/`) and the shipped headers (`include/`) follow the target ABI.

**R13 — Memory is arenas** (Design/02 §3). Three lifetimes — session, translation unit, function — with the function arena reset after each function. There is no individual `free` in the compiler proper. Heap memory comes only from `nc_xrealloc`/`nc_xfree`, for the growable vectors that are not arena-owned. No other allocator, pool or free list without a design decision (§6).

**R14 — No third-party dependencies** (D-07). The Windows bootstrap uses the compiler for each stage (§3), Visual Studio's linker, the CRT and the Windows SDK. Keep each target buildable with direct compiler and linker invocations. `build.cmd` is a convenience. Do not require Python, CMake, TableGen, a package manager or third-party compiler libraries. If you believe a dependency is unavoidable, propose it in your report with its benefits and costs. The tests may use `llvm-mc`, `lld-link`, `llvm-readobj`, `llvm-objdump`, `llvm-pdbutil` and `llvm-dlltool`. Report missing tools as skips and keep these tools out of the bootstrap.

**Third-party code in the shipped runtime** follows the owner's decision (Q-23). Use CORE-MATH first, musl otherwise, both MIT, attributed in `runtime/THIRD_PARTY.md`. Test inputs from GPL suites are used but never shipped (Q-01). Anything else under a licence needs the owner's approval before it lands, with the licence text travelling with the bytes.

**R15 — Preserve target behavior across hosts and builds.** Emit data in a defined order, keep host pointer values out of output and sort keys, and use per-function counters for temporary names. Set the COFF `TimeDateStamp` to zero or a content hash and honor `SOURCE_DATE_EPOCH` for `__DATE__` and `__TIME__`.

Judge generated code by the required C behavior, object format and Windows ABI (§3). Byte identity of objects, executables or listings is never a bootstrap or optimization requirement. Keep exact checks for specified encodings and format fields, including the encoder's `llvm-mc` goldens and the listing differential against `llvm-objdump` (Q-37).

**R16 — References are handles** (Design/02 §3). IR values, blocks, MIR instructions and virtual registers are 32-bit indices into per-function arrays, not pointers, so that side tables are plain vectors indexed by id and printing is deterministic. AST nodes may be pointers, because the AST is immutable after sema.

**R17 — A string you do not write is `const`.** In C a string literal has type `char[N]`, but writing through it is undefined behaviour, and it lives in a read-only section. A parameter or field that holds text it does not modify is `const char*`; a cast that drops `const` to pass one is a defect, not a fix.

**R18 — Errors are diagnostics; invariants are assertions** (Design/02 §3). Anything the *user* got wrong is a diagnostic with a stable id (`NC1234`) from the diagnostics table, rendered in MSVC format (`file(line,col): error NC1234: …`) so Visual Studio and MSBuild can parse it, and compilation continues where the front end can recover. Anything the *compiler* got wrong is `NC_ASSERT` / `NC_UNREACHABLE`, which is fatal in every build — never `<assert.h>`, which `NDEBUG` removes.

**R19 and up are reserved.** A new rule here needs a source in `Design/` to cite. Do not invent one, and do not import one from another tree: a rule with no source behind it is a rule nobody can settle an argument with.

---

## 6. Working rules

**Stay in scope.** Do what the task asks. Adjacent code that offends you is not part of the task — note it in your report and move on. Unrequested "while I was in there" changes are the main way a young tree acquires regressions it cannot bisect.

**The way of working is decided** (Q-02): Claude implements, the owner reviews. Work arrives as pull requests scoped to one component spec.

**Record decisions in `Design/`, not beside it.** An engineering decision — a file format, a subsystem's shape, an exception to a rule here — is recorded in [`Design/16-open-questions.md`](Design/16-open-questions.md) under the next free `Q-` number, with its consequence and the documents it touched, and the affected numbered document is updated **in the same commit** as the change that implements it. A question you cannot settle goes into the *Open* table rather than into the code as an assumption. Figures in the design are measured, not estimated — if you quote one, say how you measured it. A decision nobody wrote down gets re-litigated every few months by whoever forgot it.

**The checkers.** Three gates, each a `build.cmd` target, so that no tool beyond the ones CI already installs is needed:

- `build.cmd check-format` — `clang-format --dry-run --Werror` over every tracked `.c` and `.h`, pinned to clang-format 18.1.3 from LLVM's Windows ARM64 release.
- `build.cmd tidy` — clang-tidy over every `.c` under `src/` and `tests/` for Windows ARM64 against the Windows SDK and UCRT headers, pinned to clang-tidy 18.1.3 (Q-28) and gated from its first run (Q-33). clang-tidy parses the sources with its own front end, so a construct it cannot parse fails this gate even where MSVC accepts it.
- `build.cmd check-tree` — R2's banned affixes, R7's file and directory names, R11's spelling families, the enumerator shape, and the two registries in §2 (a source directory missing from `build.cmd` or a test entry point missing from `test_main.c`). Build the checker in `src/tools` with MSVC so D-07 holds for the checker too.

A gate that fires is a defect in the code, not in the gate: fix the code. Moving the LLVM pin is a change of its own, with the tree re-measured under the new version (Q-28).

**CI policy.** [`.github/workflows/ci.yml`](.github/workflows/ci.yml) runs on pushes and pull requests. The `check` job checks Markdown and workflow whitespace and inspects the tracked build inputs. When the checkout contains no compiler tree or build files, it records the reason in the job summary and skips the native builds. A green result in that state covers repository checks only. A partial build tree must surface missing inputs. Never use `continue-on-error` to hide a failing check.

- **`windows-arm64`** selects Visual Studio 2026 and the native ARM64 MSVC tools and installs LLVM 18.1.3 for the gates and cross-checks. It runs unit tests and link tests natively, then `check-tree`, `check-format` and `tidy`, then builds and tests with Clang, plain and with UBSan in trap mode (Q-34), then with the x64 AddressSanitizer build (Q-31). The acceptance script, `tests/windows/accept.cmd`, runs the first executable test verbatim and every `tests/accept` pair at `/Od` and `/O2`, linked with `LINK.EXE` and run natively, for the MSVC, Clang, UBSan and AddressSanitizer builds of `ncc`. Add the §3 bootstrap matrix as self-hosting becomes available. Report it separately from acceptance.

**Commits and PRs.** Branch off `main`; small, focused commits with an imperative subject describing the change, not the process. One change per PR. CI must be green. Never commit build output.

---

## 7. Before you hand work back

- [ ] Naming conforms to §1 — `PascalCase` functions led by their module, `_` on parameters, `g_` on globals, `UPPER_CASE` constants, `PascalCase` enumerators of named enums, no `I`/`C`/`Base`/`_t` affixes, lowercase file names.
- [ ] Only the lines the task required were changed; no reformatting, no drive-by fixes.
- [ ] A new source directory is in `build.cmd`; a new test entry point is in `test.h` **and** `test_main.c`'s table.
- [ ] Language and warning settings remain in force for MSVC, Clang and `ncc`. No diagnostic was suppressed to make a build pass.
- [ ] The code is NC-Boot (R12), and no platform header appears outside the OS layer.
- [ ] No new third-party dependency (R14). Target behavior and ABI remain correct across hosts and builds (R15).
- [ ] The checkers pass: `build.cmd check-format`, `build.cmd tidy`, `build.cmd check-tree`.
- [ ] Report the Visual Studio 2026 Stage 1 build and self-hosted Stage 2 and 3 test results for every applicable configuration, including skips.
- [ ] Report the Clang and Clang UBSan builds and tests separately. For optimization work, report generated program speed and compiler speed separately (§3).
- [ ] If it touches object emission, unwind, CodeView or generated code: `build.cmd test-link` was run, and the report says whether Windows acceptance was.
- [ ] `Design/` is updated in the same commit if the change *was* a decision.
- [ ] Your report states plainly what you verified, on which host and compilers, what you assumed, and any rule here you had to bend.

---

## 8. The phase-0 conversion (historical)

The comparisons and build settings below describe that conversion only. Apply §3 and R15 to current builds.

The phase-0 sources — `src/` and `tests/`, about 5,000 lines — were written before these conventions arrived, and did not follow them. Functions were `snake_case` with a module prefix (`arena_init`, `coff_align_flags`, `nc_fatal`); the enumerators of named enums were prefixed `UPPER_CASE` (`CC_EQ`, `K_XSP`, `TK_LABEL`); parameters carried no `_`; fields were `snake_case`; file-scope `const` tables were lowercase; and the layout was 4-space K&R with the pointer bound right. Measured first on 2026-11-23 with clang-format and clang-tidy 22.1.8: **all 29 `.c` and `.h` files differed from `.clang-format`**, and clang-tidy reported **more than 2,300 naming findings** and 16 others. That count was a lower bound, because it was taken on a Windows host without the UCRT headers on the include path, so some translation units only partly parsed.

**The conversion was one dedicated change, before phase-1 code landed**: every identifier renamed to §1, every file reformatted to §4, the non-naming clang-tidy findings fixed, and `make check-format`, `make tidy` and `make check-tree` wired into CI in the same change, so that the tree cannot drift back. Renames were mechanical but not blind — R4's external spellings stayed, and the enumerators that are format values (`IMAGE_*`, `S_*`, `LF_*`) stayed `UPPER_CASE`. The design documents were not rewritten for it: they name things, not spellings.

Re-measured on Linux under the pinned clang-tidy 18.1.3 (Q-28), with the mingw-w64 headers for the `_WIN32` half, the pre-conversion tree — 30 files, 5,243 lines — had **2,706 naming findings and 18 others**, plus 180 from the one check Q-28 excludes; all 30 files differed from `.clang-format`. The conversion was checked to change no behaviour: the phase-0 objects, listings and pseudo-sources are byte-identical to those of the pre-conversion tree, the linked image is identical under `/Brepro`, GCC-built and Clang-built tools emit identical objects, and the unit-test output is identical check for check.

**What it closed**: `core/compiler.h` now exists, and `core/core.h` reaches `__builtin_clzll` and friends only through its shims (R12); `build.cmd` now has `-Wshadow` (§3).

**What it left open**: two headers export more than one module word (R9), which a rename cannot fix without inventing a split the design has not made. That is Q-29, settled when phase 1 defines MIR.
