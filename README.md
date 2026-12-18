# NeuronCompiler

A self-hosting C23 compiler, written in C23, that targets Windows on ARM64 and
emits COFF objects for `link.exe` from Visual Studio 2026. The design is in
[`Design/`](Design/README.md); start there.

## Status

Phase 0 of the [roadmap](Design/15-roadmap.md) is implemented. That is the back-end
tail of the pipeline, driven by hand-built machine code rather than a front end:

| Component | Where | What it does |
|-----------|-------|--------------|
| Core library | `src/core` | Arenas, typed vectors, byte buffers, CRC-32, host OS layer |
| ARM64 instruction table | `src/target/arm64/arm64.def` | 224 instructions; the single source of opcodes, encodings and printing |
| Encoder and printer | `src/target/arm64/a64_enc.c`, `a64_print.c` | Binary encoding with COFF relocations; LLVM-syntax listing |
| Frames and unwind data | `src/target/arm64/unwind.c` | Canonical prologues and epilogues, packed `.pdata` or full `.xdata`, and a verifier that unwinds from every prologue and epilogue instruction |
| Module emission | `src/target/arm64/a64_module.c` | Pseudo expansion, branch relaxation, COMDAT text with associative unwind and debug sections |
| COFF writer | `src/obj/coff` | Regular and bigobj formats, relocation overflow, `.drectve`, `@feat.00` |
| CodeView | `src/debug/codeview` | Object and compiler records, function symbols, line tables, type records |
| `ncc-uwcheck` | `src/tools/uwcheck.c` | Reads the unwind data back out of a linked `.exe` and unwinds from every prologue and epilogue instruction; on Windows also with the OS's own `RtlVirtualUnwind` |
| `p0demo` | `src/tools/p0demo.c` | Builds two demo programs: one without a CRT (kernel32 only), one for the MSVC CRT (`printf`, TLS) |

There is no C front end yet. That is phase 1.

## Building and testing (Windows on Arm)

Windows on Arm is the only build host. From an *ARM64 Native Tools Command
Prompt for VS 2026*, `build.cmd` builds everything with MSVC. Clang 18.1.3 is a
second compiler of the same sources, plain and with UBSan in trap mode. The
tests also use `llvm-mc`, `llvm-readobj`, `llvm-objdump`, `llvm-pdbutil`, `llvm-dlltool`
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

`build.cmd test` runs the unit tests. These include encoding every instruction form
and comparing the bytes with `llvm-mc`, and sweeping 38,016 frame shapes through
the unwind verifier, with mutation tests that check it rejects broken code.
`build.cmd test-link` generates the demo objects and checks they are reproducible.
It then links the no-CRT program with `lld-link`, inspects the image, unwind data and
PDB with LLVM's tools, and runs `ncc-uwcheck --strict` on the linked image.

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

From the same command prompt:

```bat
tests\windows\p0-accept.cmd
```

This builds the tools with MSVC via `build.cmd`, links both demo programs
with `link.exe`, runs them and checks their output. It then cross-checks every
function's unwind data against `RtlVirtualUnwind`. Instead of building first,
you can pass a directory containing `p0_nocrt.obj` and `p0_crt.obj` from an
earlier build or the CI artifact.
