# NeuronCompiler — Design

NeuronCompiler (`ncc`) is a small, fast, self-hosting C compiler for Windows on ARM64. It accepts C17 and grows towards C23, compiles each function in one pass from syntax trees straight to ARM64 instructions, and writes assembly text that an external assembler turns into COFF objects for the system linker.

The architecture follows Turbo C 2.0 more than it follows modern optimizing compilers: no intermediate representation in the first version, per-function buffering of statements, a jump optimizer, a tree-walking code generator with a simple register allocator, and branch relaxation over a per-function instruction buffer. Turbo C compiled a real language in 640 KB with that design; the point here is a compiler that is small enough to understand completely, self-hosts early, and leaves a clean place to add an optimizer later.

This directory is the living design. Documents are numbered in reading order; [10-decisions.md](10-decisions.md) is the decision log and holds every question that is still open.

## Documents

| # | Document | Covers |
|---|----------|--------|
| 01 | [Goals and scope](01-goals-and-scope.md) | What the compiler is for, the language plan from C17 to C23, non-goals, risks |
| 02 | [Architecture](02-architecture.md) | Pipeline, components, memory lifetimes, determinism, the seam for a later IR |
| 03 | [Front end](03-front-end.md) | Lexer, preprocessor, parser, types, scopes, constant evaluation, layout |
| 04 | [Code generation](04-code-generation.md) | Function buffer, jump optimizer, expression code generation, registers, branch relaxation |
| 05 | [Windows ARM64 ABI](05-windows-arm64-abi.md) | Data model, calling convention, frames, unwind, stack probing |
| 06 | [Assembly output](06-assembly-output.md) | Assembler, syntax, sections, symbols, unwind and line directives |
| 07 | [Driver, runtime and headers](07-driver-runtime-headers.md) | Command line, assembling and linking, C library, compiler headers |
| 08 | [Bootstrap and testing](08-bootstrap-and-testing.md) | Implementation dialect, bootstrap stages, test suites |
| 09 | [Roadmap](09-roadmap.md) | Phases and exit criteria |
| 10 | [Decisions](10-decisions.md) | Decision log and open questions |

## Baseline decisions

The first five were made by the owner on 2026-12-01 and the rest of the design assumes them. B-06 to B-08 are proposed by the design and are listed in [10-decisions.md](10-decisions.md) for confirmation.

| ID | Decision | Consequence |
|----|----------|-------------|
| B-01 | **Source language: C17, growing to C23.** | The first complete compiler is a C17 compiler (with C11's optional features left out, see 01 §3); C23 features are added in a planned order, cheapest first. |
| B-02 | **Target: Windows on ARM64** (`aarch64-pc-windows-msvc`). | One back end. The data model, calling convention and unwind format are Microsoft's ARM64 ABI. |
| B-03 | **Output: assembly text for an external assembler.** | `ncc` does not encode instructions or write COFF. The assembler does both, including unwind tables and line tables from directives. |
| B-04 | **Implementation language: C, self-hosting.** | The compiler is written in the subset of C it compiles, built first by Clang or GCC, then by itself. |
| B-05 | **Architecture: Turbo C style, then grow.** | One pass per function from trees to instructions, no IR in v1. Code quality comes from a jump optimizer, register variables, value tracking and peepholes, not from SSA. An IR can be inserted later at a defined seam (02 §6). |
| B-06 | *Proposed:* LLVM's assembler (`clang -c` or `llvm-mc`), GNU syntax. | See 06 §1 and Q-01. |
| B-07 | *Proposed:* link with `link.exe` and the UCRT. | See 07 §2 and Q-02. |
| B-08 | *Proposed:* building `ncc` needs only a C compiler. | No Python, CMake or generators in the build. Tests may use other tools. See Q-03. |

## Status

Design draft 1, December 2026. Nothing is implemented. The previous design (an SSA optimizer writing COFF directly) is withdrawn; its documents and the phase-0 code are no longer in the working tree.
