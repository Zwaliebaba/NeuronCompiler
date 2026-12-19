# NeuronCompiler design

This directory says **what** is built. [`AGENTS.md`](../AGENTS.md) says **how** code is written here, and [`compiler_prompt.md`](../compiler_prompt.md) holds the owner's requirements that this design answers. Where a document here names an identifier, it names the thing, not its spelling.

The design was re-established from scratch on 2026-12-18 at the owner's direction. Earlier `Design/` trees exist in Git history and are not part of this design.

## Baseline decisions

These hold for every component. Changing one is a decision of its own, recorded in [16](16-open-questions.md).

| Id | Decision |
|---|---|
| D-01 | **Bootstrap.** Visual Studio 2026 MSVC (`cl.exe /TC`) builds Stage 1. Stage 1 `ncc` builds Stage 2 and Stage 2 builds Stage 3, each from the full compiler source and with no external compiler, preprocessor or assembler. `LINK.EXE /MACHINE:ARM64` links every stage ([13](13-self-hosting-bootstrap.md)). |
| D-02 | **Language.** `ncc` accepts C23 and an experimental `/std:c2y` mode pinned to WG14 N3998. Microsoft extensions are accepted where needed for the Windows SDK and UCRT headers and stay distinguishable from ISO features. The compiler's own sources use NC-Boot (`AGENTS.md` R12). |
| D-03 | **Pipeline.** Source → tokens → AST → semantic checks → NIR, a typed SSA intermediate representation → machine IR → encoded instructions → COFF. Front-end types do not reach the optimizer and AST nodes do not reach the back end ([02](02-architecture.md)). |
| D-04 | **Output.** `ncc` writes ARM64 COFF objects itself, and prints the same final instruction stream as an assembly listing (`/FA`, `-S`). It does not run an assembler. |
| D-05 | **Target.** Native Windows ARM64 only: `IMAGE_FILE_MACHINE_ARM64` (`0xAA64`), the Microsoft ARM64 ABI, LLP64. No ARM64EC, ARM64X or x64. |
| D-06 | **Interface.** The driver takes `cl.exe`-style options, and diagnostics are rendered in MSVC format with stable `NC` ids so that Visual Studio and MSBuild can parse them ([12](12-driver.md)). |
| D-07 | **No dependencies.** The compiler needs only the C library, a C compiler for Stage 1 and `LINK.EXE`. Every source compiles with a plain compiler invocation, because includes are relative and there are no include directories. Every table lives in one `.def` file and is expanded where it is needed. |

## Documents

| Doc | Subject |
|---|---|
| [02](02-architecture.md) | Architecture: process model, repository layout and layering, core facilities |
| [03](03-front-end.md) | Front end: source, lexer, parser, semantic analysis |
| [05](05-ir.md) | NIR, the typed SSA intermediate representation |
| [06](06-arm64-backend.md) | ARM64 back end: instruction selection, register allocation, encoding, listing |
| [07](07-windows-arm64-abi.md) | The Windows ARM64 ABI subset: registers, arguments, calls |
| [08](08-coff-object-writer.md) | COFF object writer |
| [09](09-frames-and-unwind.md) | Frames, prologues and epilogues, `.pdata` and `.xdata` |
| [12](12-driver.md) | Driver, options and diagnostics |
| [13](13-self-hosting-bootstrap.md) | Self-hosting bootstrap, NC-Boot and the OS layer |
| [14](14-testing-strategy.md) | Testing strategy and oracles |
| [15](15-roadmap.md) | Roadmap |
| [16](16-open-questions.md) | Decision log and open questions |
| [17](17-conformance-matrix.md) | Language, header and runtime conformance matrix |

Numbers missing from the list are reserved for components not yet specified: 04 MSVC compatibility, 10 CodeView, 11 runtime and headers. Structured exception handling will extend 09.
