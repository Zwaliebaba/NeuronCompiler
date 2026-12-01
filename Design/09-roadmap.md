# 09 — Roadmap

Each phase ends with an exit criterion that a test checks. A phase is done when its criterion passes in CI, not when its code is written.

| Phase | Builds | Exit criterion |
|-------|--------|----------------|
| 0 — Skeleton | `core`, the driver, the assembly writer with its section and unwind directives, `arm64.def` with a first dozen instructions. A hard-coded function goes through the writer, the assembler and `link.exe`. | `return 42` built by the pipeline runs on Windows on ARM64 in CI, and its unwind data passes `llvm-readobj --unwind`. |
| 1 — Preprocessor | source manager, lexer, preprocessor, `-E`. | The C standard's macro examples and a corpus of real headers preprocess to the same tokens as `clang -E`. |
| 2 — Front end | parser, types, scopes, constant folding, layout, initializers, diagnostics. No code generation. | `ncc`'s own sources, Lua and SQLite parse with no false errors; the layout corpus matches Clang (08 §4). |
| 3 — Code generation | function buffer, expression and statement code generation with all locals in stack slots, calls, the full calling convention, frames, relaxation, data. Optimizations off: this is `-O0`. | c-testsuite passes; the ABI and unwind suites pass. |
| 4 — Self-hosting | `ncc`'s headers and `libncrt`, the bootstrap. | Stage 2 and stage 3 produce identical assembly; Lua runs its test suite. |
| 5 — Code quality | jump optimizer, register variables, Sethi–Ullman ordering, value tracking, peepholes, jump tables. This is `-O1`. | Run-time benchmarks against `clang -O0` and `-O1`, recorded in 01 §2; SQLite passes its tests. **Decision point:** build the optimizer IR (02 §6) or not, from these numbers. |
| 6 — C23 | the C23 features in the order of 01 §3. | Each feature has execution tests; `-std=c23` becomes the default when the list through step 3 is complete. |
| 7 — Debugging | CodeView symbol and type records for variables. | Locals and parameters visible in the Visual Studio debugger. |

Phases 1 and 2 need no Windows machine. Phase 0 is first so that the end of the pipeline (assembler, linker, unwind, CI on Windows) is proven before anything depends on it.
