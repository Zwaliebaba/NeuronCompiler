# 02 — Architecture

## 1. Pipeline

`ncc` compiles a translation unit in one pass. Declarations are processed as they are parsed. The body of each function is collected, then compiled to ARM64 instructions and written out before parsing continues with the next declaration. There is no intermediate representation between the syntax trees and machine instructions (B-05).

```mermaid
flowchart LR
    SRC[source files] --> LEX[lexer]
    LEX --> PP[preprocessor<br/>macro expansion]
    PP --> PARSE[parser + semantics]
    PARSE -->|global declarations,<br/>initialized data| DATA[data emitter]
    PARSE -->|function body| FB[function buffer<br/>statements of typed trees]
    FB --> JO[jump optimizer]
    JO --> CG[code generator<br/>trees to ARM64]
    CG --> IB[instruction buffer]
    IB --> PH[peephole, branch relaxation,<br/>frame and unwind]
    PH --> ASM[assembly writer]
    DATA --> ASM
    ASM --> S[.s file]
    S -.->|assembler| OBJ[.obj]
    OBJ -.->|linker| EXE[.exe]
```

The stages and where they come from:

| Stage | Input → output | Turbo C counterpart |
|-------|----------------|---------------------|
| Lexer, preprocessor | bytes → tokens | `next_token` with the preprocessor built in |
| Parser, semantics | tokens → declarations and typed trees | recursive descent with interleaved semantics |
| Function buffer | statements of one function | the statement list (`stmt_head`) |
| Jump optimizer | function buffer → function buffer | `optimize_jumps` |
| Code generator | trees → instructions | `gen_stmt_list`, `gen_expr_node`, `get_reg` |
| Instruction buffer, relaxation | instructions → final instructions | the code queue and `code_resolve_and_emit` |
| Assembly writer | instructions and data → text | the `-S` back end |

Turbo C's second back end, the OMF writer, has no counterpart: the assembler does that job (B-03).

## 2. Components and source layout

```text
src/core/      arena, vectors, hash tables, string interning, diagnostics, OS layer
src/front/     source manager, lexer, preprocessor, parser, types, scopes, constant folding, layout
src/gen/       function buffer, jump optimizer, statement and expression code generation, registers
src/arm64/     arm64.def instruction table, ABI, frame layout, instruction buffer, relaxation
src/emit/      assembly writer: sections, symbols, data, unwind and line directives
src/driver/    command line, running the assembler and linker
include/       headers ncc ships (07 §4)
runtime/       libncrt, compiled by ncc (07 §5)
tests/
```

Dependencies point one way: `core` ← `front` ← `gen` → `arm64` → `emit`, and `driver` on top. Two rules keep the layers honest:

- `arm64` and `emit` never see syntax trees. They see instructions, symbols and data.
- `gen` is the only component that knows both trees and instructions, which makes it the place where an IR would later go (§6).

## 3. Memory

Three lifetimes, all arenas, no individual `free` in the compiler proper:

| Lifetime | Holds | Released |
|----------|-------|----------|
| Session | identifiers, types, global symbols, macros, file contents | at exit |
| Function | trees, statements, labels, local symbols, the instruction buffer | after each function is written |
| Temporary | scratch for one operation (a string being built, a sort) | by the operation, with a mark and reset |

This is Turbo C's design: TCC returns all its 1 KB arena chunks after every top-level declaration (`arena_release_all`). `ncc` does the same with larger chunks. The function arena is the main memory saving, and it makes leaks inside the code generator impossible by construction. Growable arrays that outlive a function (the global symbol list, the string-literal pool) use `realloc` through one wrapper.

A translation unit is one session. `ncc` compiles each file in a fresh process, so no state is shared between files.

## 4. Determinism

The output is a function of the input bytes, the command line and the `ncc` binary, and nothing else (G7):

- No iteration over a hash table produces output. Everything emitted is in source order or sorted on a stable key.
- No pointer value reaches the output or a sort key.
- Labels and temporary names come from per-function counters.
- `__DATE__` and `__TIME__` honor `SOURCE_DATE_EPOCH`.
- No host dependence: no `long` in the compiler, its own decimal-to-binary conversion for floating-point literals, no locale, no `qsort` where equal keys can occur.

Assembly text makes determinism easy to check: two outputs are compared with `diff`.

## 5. Errors

Errors in the user's program are diagnostics with a stable id from one table (`NC1001`…), printed in MSVC format, `file(line,col): error NC1001: message`, so that editors and MSBuild parse them. The parser recovers at statement and declaration boundaries and keeps going. After the first error, code generation stops but parsing continues, so a run reports as many real errors as it can.

Errors in the compiler itself are assertions (`NC_ASSERT`, `NC_UNREACHABLE`), fatal in every build.

## 6. The seam for an optimizer

v1 has no IR. The design keeps one place where an IR can be inserted later without disturbing the rest:

```text
v1:    function buffer ──► code generator ──► instruction buffer ──► relaxation ──► writer
later: function buffer ──► IR builder ──► optimizer ──► instruction selection ──► instruction buffer ──► …
```

To keep that seam real rather than theoretical:

- The function buffer holds complete typed trees with every implicit conversion explicit, so an IR builder needs no access to the parser.
- The instruction buffer's operands can name a virtual register as well as a physical one. v1's code generator uses physical registers only; a later register allocator would run over the same buffer.
- Frame layout, prologue and epilogue, unwind directives, relaxation and the writer depend only on the instruction buffer, never on how it was filled.

Whether the IR is ever built is decided at the end of phase 5, from measurements (09).
