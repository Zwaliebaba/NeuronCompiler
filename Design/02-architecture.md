# 02 — Architecture

## §1 Process model

One `ncc` process compiles one translation unit at a time on one thread. There is no global compiler state beyond the session arena and the diagnostics sink, and both are passed explicitly. A failed translation unit writes no object (D-06, [12](12-driver.md)).

## §2 Repository layout and layering

| Directory | Module words | Contents |
|---|---|---|
| `src/core` | `Arena`, `Buf`, `Vec`, `Diag`, `Os`, `Nc` | Arenas, growable vectors, byte buffers, diagnostics, the OS layer, assertions. Below everything. |
| `src/front` | `Source`, `Lex`, `Ast`, `Type`, `Parse`, `Sema` | Source loading, tokens, the AST, C types, parsing and semantic checks. |
| `src/ir` | `Nir`, `Lower` | NIR and its verifier and printer ([05](05-ir.md)); lowering from the checked AST. |
| `src/target/arm64` | `A64` | Instruction table, selection, register allocation, encoding and listing ([06](06-arm64-backend.md)). |
| `src/obj/coff` | `Coff` | COFF object writer ([08](08-coff-object-writer.md)). |
| `src/driver` | `Driver` | Options, the pipeline, output files ([12](12-driver.md)). |
| `src/tools` | per tool | Repository tools such as the tree checker. Not part of `ncc`. |

Dependencies point forward only: `core` ← `front` ← `ir` ← `target` ← `obj` ← `driver`, with two edges that skip a layer: `ir/lower.c` reads the checked AST, and the driver calls every stage. **The back end never sees the AST, and NIR never refers to front-end types.** `lower.c` is the one place that knows both, which is why it sits at the boundary.

## §3 Core facilities

**Memory is arenas.** Three lifetimes: session (options, interned strings, diagnostics), translation unit (tokens, AST, types) and function (NIR, machine IR, allocation state), the last reset after each function. Nothing in the compiler proper is freed individually. Growable vectors whose final size is unknown use `NcRealloc`/`NcFree` from `core.h`, and their owner frees them when its lifetime ends.

**References are handles.** NIR values, NIR blocks, machine instructions and virtual registers are `u32` indices into per-function arrays, so that side tables are plain arrays indexed by id and printing order is deterministic. AST nodes and types are arena pointers, because the AST is immutable after semantic analysis.

**Tables are X-macros.** Diagnostics (`core/diag.def`), keywords and punctuators (`front/token.def`), NIR opcodes (`ir/nir.def`) and the ARM64 instruction table (`target/arm64/arm64.def`) are each one `.def` file, expanded into enums, name arrays, encoders and printers.

**Errors are diagnostics; invariants are assertions.** A user error is reported through `DiagReport` with an id from `diag.def` and compilation continues where the front end can recover. A compiler defect is `NC_ASSERT` or `NC_UNREACHABLE`, which abort in every build.

**Determinism (R15).** Output depends only on the input and options: no host pointers in output or sort keys, no timestamps (the COFF `TimeDateStamp` is zero), and no host `long` or locale-dependent conversion.
