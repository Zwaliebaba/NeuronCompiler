# 01 — Goals and scope

## 1. What the compiler is for

`ncc` is a C compiler that one person can read end to end. It compiles itself, it compiles ordinary C programs for Windows on ARM64, and it is fast. It is a teaching-sized, working compiler, not a research optimizer. When simplicity and generated-code quality conflict, simplicity wins in v1, and the conflict is recorded so a later phase can revisit it.

## 2. Goals

| ID | Goal | How it is checked |
|----|------|-------------------|
| G1 | **Self-hosting.** `ncc` compiles its own sources into a working Windows ARM64 `ncc`. | Bootstrap: stage-2 and stage-3 assembly output byte-identical (08 §3). |
| G2 | **Real C17 programs.** Unmodified portable C17 programs build and pass their own tests. | Lua, SQLite and the other programs in 08 §5. |
| G3 | **ABI-exact.** Objects from `ncc` link and interoperate with objects from `cl` and `clang` in both directions. | ABI cross-call tests (08 §4), unwind checks. |
| G4 | **Fast compilation.** Compiling is dominated by reading input and writing output, not by analysis. | Measured per phase against `clang -O0 -S` on the same input; the numbers go into this document once measured. |
| G5 | **Small.** The whole compiler stays small enough to read: no generators, no dependencies, one pass per function. | Line count reported each phase; growth needs a reason. |
| G6 | **Reasonable code.** At its default level `ncc` produces code clearly better than a naive tree walk: registers for locals, no redundant jumps, real ARM64 addressing modes. | Run-time benchmarks against `clang -O0` and `clang -O1`, from phase 5 (09). |
| G7 | **Deterministic.** The same input and command line produce the same bytes on every host. | Two runs and two hosts compared in CI. |

G6 is deliberately modest. Turbo C showed that per-function buffering, a jump optimizer, automatic register variables and register value tracking take a tree-walking compiler a long way. ARM64's 31 general registers make the same techniques go further than they did on the 8086. Anything beyond that waits for the optimizer seam (02 §6).

## 3. Language

**v1 is C17** (ISO/IEC 9899:2018) as a hosted implementation, minus the features C17 itself makes optional. The predefined macros announce what is missing:

| Feature | v1 | Macro |
|---------|----|-------|
| Variable-length arrays | no | `__STDC_NO_VLA__` |
| `_Complex` | no | `__STDC_NO_COMPLEX__` |
| `_Atomic`, `<stdatomic.h>` | no | `__STDC_NO_ATOMICS__` |
| `<threads.h>` | no | `__STDC_NO_THREADS__` |
| Annex K (bounds-checked library) | no | `__STDC_LIB_EXT1__` undefined |
| `_Generic`, `_Static_assert`, `_Alignas`/`_Alignof`, `_Noreturn`, anonymous structs and unions, `_Thread_local` | yes | |

`long double` is `double`, as on every Windows compiler. `_Thread_local` is in v1 because the UCRT and real programs use it, and Windows TLS needs only a known access sequence (05 §6).

**C23 follows in cheapest-first order** (phase 6, 09). The order is the cost in a one-pass design:

1. Lexical and preprocessor items: digit separators, binary literals, `u8` character constants, `#elifdef`/`#elifndef`, `#warning`, `__has_include`, `__has_c_attribute`, `__VA_OPT__`.
2. Keywords: `bool`/`true`/`false`, `nullptr` and `nullptr_t`, `static_assert` and `alignas`/`alignof`/`thread_local` as keywords, single-argument `static_assert`.
3. Declarations: `[[...]]` attributes (`nodiscard`, `maybe_unused`, `deprecated`, `fallthrough`, `noreturn`), `typeof`/`typeof_unqual`, enums with a fixed underlying type, empty initializer `{}`, labels before declarations and at the end of blocks, `()` meaning `(void)`, removal of K&R definitions.
4. Larger items: `constexpr` objects, `auto` type inference, `#embed`, `unreachable()`, the `<stdbit.h>` and `<stdckdint.h>` headers.
5. Last, and only if a real program needs it: `_BitInt(N)`, decimal floating point (not planned).

**Microsoft extensions** are limited to what declaring the UCRT and Win32 functions needs: `__declspec(dllimport)`, `__declspec(noreturn)`, `__int64`, `__cdecl` and `__stdcall` (both accepted and ignored on ARM64) and `#pragma pack`. Compiling `windows.h` is not a v1 goal; see Q-04.

## 4. Non-goals

- C++, Objective-C, or any front end other than C.
- Any target other than Windows on ARM64: no x64, no ARM64EC, no ARM64X, no ELF or Mach-O.
- An integrated assembler or linker in v1 (B-03).
- An SSA optimizer in v1 (B-05). The design keeps a place for one (02 §6) and does not promise it.
- `__try`/`__except` structured exception handling and inline assembly in v1.
- Full debug information in v1: line tables yes, variables and types later (06 §7).

## 5. Risks

| Risk | Why it matters | Mitigation |
|------|----------------|------------|
| The assembler rejects or silently changes what `ncc` writes. | `ncc`'s branch relaxation and unwind data depend on the assembler doing exactly what the text says. | `ncc` writes only instructions of known size and no pseudo-instructions (06 §2); every object is checked with `llvm-readobj --unwind` in tests. |
| UCRT headers need MSVC extensions. | Using the SDK's headers would drag much of MSVC's dialect into v1. | `ncc` ships its own C library headers over the UCRT (07 §4, Q-04). |
| Code quality of a tree-walking compiler is too low to be useful. | G6. | Benchmarks from phase 5; the IR seam is designed in now. |
| Unwind data is wrong. | Wrong unwind data does not show until an exception, `longjmp` or a debugger walks the stack. The UCRT's `longjmp` on ARM64 unwinds, so the compiler itself depends on it. | Canonical frame shapes only (05 §5), checked against `RtlVirtualUnwind` on Windows in CI. |
| Self-hosting slips behind features. | Every feature the compiler's own sources use must work before G1. | The implementation dialect (08 §1) is fixed early and kept small. |
