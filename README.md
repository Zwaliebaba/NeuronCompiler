# NeuronCompiler

A self-hosting C23 compiler, written in C23, that targets Windows on ARM64 and
emits COFF objects for `link.exe` from Visual Studio 2026. The design is in
[`Design/`](Design/README.md); start there.

## Status

The tree was restarted from scratch on 2026-12-18. Milestones M1 (the first
executable test) and M3 (frames and calls) of the [roadmap](Design/15-roadmap.md)
are done, and M2 (control flow) is in progress. The whole pipeline exists for an
integer subset of C with `if`, loops, `switch` and `goto`, calls in both directions
with MSVC, stack frames, spilling, and the `.pdata` and `.xdata` unwind records. What `ncc` accepts is tracked clause by clause in the
[conformance matrix](Design/17-conformance-matrix.md); anything else is rejected
with a stable diagnostic and no object is written.

| Component | Where | What it does |
|-----------|-------|--------------|
| Core library | `src/core` | Arenas, vectors, byte buffers, the Windows OS layer, diagnostics in MSVC format |
| Front end | `src/front` | Lexer, recursive-descent parser, typed AST, semantic checks |
| NIR | `src/ir` | Typed SSA with blocks, phis and calls; lowering from the AST with SSA construction and constant folding |
| ARM64 back end | `src/target/arm64` | Instruction selection, linear-scan allocation with spilling, frames and unwind data, the encoder and the listing, all from `arm64.def` |
| COFF writer | `src/obj/coff` | `IMAGE_FILE_MACHINE_ARM64` objects with `.text`, `.xdata`, `.pdata`, `.drectve`, relocations and external symbols |
| Driver | `src/driver` | `cl.exe`-style options: `/c`, `/std:c23`, `/std:c2y`, `/Od`, `/O2`, `/MT[d]`, `/MD[d]`, `/FA`, `/Fa`, `/Fo`, `-S` |
| Tools | `src/tools` | `ncc-listing-diff` compares a listing with `llvm-objdump`; `ncc-uwcheck` checks unwind data against `RtlVirtualUnwind`; `ncc-check-tree` is the tree checker |

Not yet: memory, globals, floating point, the preprocessor, CodeView and
self-hosting.

## Building and testing (Windows on Arm)

Windows on Arm is the only build host. From an *ARM64 Native Tools Command
Prompt for VS 2026*, `build.cmd` builds everything with MSVC. Clang 18.1.3 is a
second compiler of the same sources, plain and with UBSan in trap mode. The
tests also use `llvm-readobj`, `llvm-objdump`, `llvm-pdbutil`, `llvm-dlltool`
and `lld-link` from LLVM's Windows ARM64 release. Tests that need a missing
tool are reported as skipped.

```bat
build.cmd
```

```bat
build.cmd test
```

```bat
build.cmd test-link
```

`build.cmd test` runs the unit tests, which include encoding every instruction
form against golden rows generated with `llvm-mc` (Q-37) and compiling C source to
exact instruction sequences and diagnostics. `build.cmd test-link` compiles every
`tests/accept` input with `/FA`, checks the machine type with `llvm-readobj`,
compares the listing with `llvm-objdump`, links each with its driver using
`lld-link` and runs it.

The Clang builds use separate output directories:

```bat
set CC=C:\LLVM\bin\clang.exe
set BUILD=build-clang
build.cmd test
```

```bat
set CC=C:\LLVM\bin\clang.exe
set BUILD=build-ubsan
set OPT=-fsanitize=undefined -fsanitize-trap=undefined
build.cmd test
```

## Windows on Arm acceptance

From the same command prompt, with `build.cmd` already run:

```bat
tests\windows\accept.cmd
```

This runs the first executable test from [`compiler_prompt.md`](compiler_prompt.md)
verbatim: `ncc` compiles `mix.c`, `cl` compiles the driver, `link.exe` links them
and the program runs. It then compiles every `tests/accept` input with `ncc` at
`/Od` and `/O2`, links each with its `cl`-compiled driver and runs it.
