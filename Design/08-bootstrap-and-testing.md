# 08 — Bootstrap and testing

## 1. The implementation dialect

`ncc` is written in the C that `ncc` compiles at the phase where it first compiles itself (phase 4, 09). That is C17 without the features it is slowest to reach:

- **Allowed:** C17 as `ncc` implements it in phase 3, including `_Static_assert`, designated initializers, compound literals, `//` comments, `stdint.h` types, `_Alignof`, anonymous unions.
- **Not allowed:** VLAs, `_Complex`, `_Atomic`, `_Generic`, `_Thread_local`, bit-fields in the compiler's own data structures, compiler extensions and `__attribute__`, `long` (its size differs between hosts), floating point except in literal conversion, `#pragma` other than `#pragma once`, and any C23 feature until `ncc` implements it.
- **Library:** only the C standard library, through `ncc`'s own headers once self-hosting. Platform calls are confined to one OS-layer file per platform, which declares the few functions it needs itself (no `windows.h`, no `unistd.h` outside that file).

The dialect widens as `ncc` grows, never ahead of it.

## 2. Build

The build needs only a C compiler (Q-03). Every source compiles with a plain `cc -std=c17 -c file.c` and the objects link into `ncc`. The `Makefile` and `build.cmd` are conveniences that list the source directories. Stage-0 compilers are Clang ≥ 18 and GCC ≥ 13, with `-Wall -Wextra -Werror`, and the result must be the same with either.

## 3. Bootstrap

| Stage | Built by | Runs on | Output |
|-------|----------|---------|--------|
| 1 | Clang or GCC | the development host | an `ncc` that writes Windows ARM64 assembly |
| 2 | stage 1 (`ncc -S`, then the LLVM assembler and a linker) | Windows on ARM64 | `ncc.exe` |
| 3 | stage 2 compiling its own sources | Windows on ARM64 | `ncc.exe` |

The check is that stage 2 and stage 3 produce **byte-identical assembly** for the compiler's own sources, and the stage-3 compiler produces identical assembly again. Because the output is text, a failure is a readable `diff`. Stage 1 runs on any host, so stage-2 assembly can be produced and compared on Linux; only running stage 2 needs Windows.

## 4. Tests

| Suite | What it checks | Where it runs |
|-------|----------------|---------------|
| Unit | core data structures, number conversion, interning, hash tables | any host |
| Lexer and preprocessor | `-E` output against expected text, including the C standard's macro examples | any host |
| Diagnostics | each error id is produced by a minimal program, with the right location | any host |
| Golden assembly | `-S` output for small programs against checked-in `.s` files; a change in code generation shows up as a reviewable diff | any host |
| Layout | `sizeof`, `_Alignof` and `offsetof` for a corpus of structs, bit-fields and `#pragma pack`, compared with `clang --target=aarch64-pc-windows-msvc` | any host with Clang |
| ABI | for each argument and result class (sizes 1–32, HFAs, mixed, variadic), a caller compiled by `ncc` calls a callee compiled by Clang and the reverse, and every value is checked | Windows on ARM64 |
| Unwind | every function's unwind data is checked with `llvm-readobj --unwind` and by walking each frame with `RtlVirtualUnwind` | any host / Windows on ARM64 |
| Execution | c-testsuite, the GCC torture tests (used for testing only, never shipped, as they are GPL), and `ncc`'s own regression tests, compiled, run and compared with expected output | Windows on ARM64 |
| Differential | random programs from Csmith compiled by `ncc` and by Clang; the checksums they print must match | Windows on ARM64 |

CI runs the host suites on Linux with both stage-0 compilers and the Windows suites on GitHub's `windows-11-arm` runner. A test that cannot run because a tool is missing reports itself as skipped, and CI treats a skip as a failure.

## 5. Programs

Real programs are the measure of G2, in rough order of difficulty: `ncc` itself, Lua, SQLite (with its own test harness), zlib, and a selection of single-file libraries. Each enters CI when it first works and stays there.
