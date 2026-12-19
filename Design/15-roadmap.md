# 15 — Roadmap

Milestones are ordered by the acceptance criteria in `compiler_prompt.md`. Each ends in a test that runs natively on Windows on Arm in CI. A milestone is done when its test passes there, not when its code exists.

| Milestone | Scope | Done when |
|---|---|---|
| **M1 — First slice** | Integer subset of C in one block: parameters, locals, assignment, arithmetic, bitwise, shift, comparison and logical operators, `?:`, casts, comma, `return`. Constant folding with the target's arithmetic. Leaf functions with no frame. COFF with one code section and a `.drectve` for the CRT. `/FA` and `-S` listings. Q-36 records the scope. | `mix.c` passes the first executable test verbatim; `ops.c` passes at `/Od` and `/O2`; every listing matches `llvm-objdump`. |
| **M2 — Control flow** (current) | `if`, loops, `switch`, `goto`, labels; NIR blocks and phis; branches within a function, resolved by the back end without relocations; short-circuit evaluation with side effects. Q-42 records the design. | `flow.c`, the loop-heavy acceptance input, passes at both levels. |
| **M3 — Frames and calls** (done) | Stack frames, spilling, callee-saved registers, calls with `IMAGE_REL_ARM64_BRANCH26`, stack-passed arguments in both directions, `.pdata`/`.xdata` derived from the frame plan, packed and full unwind forms. | Both call directions with MSVC pass; `RtlVirtualUnwind` accepts every function. |
| M4 — Reversed roles | `ncc` compiles the driver too: `main` with CRT startup, the file-scope `static_assert(_Countof(int[3][7]) == 3)` in `/std:c2y`, rejected in `/std:c23`. | The prompt's reversed test passes at `/Od` and `/O2`, with the relocation and machine type checked by `dumpbin`. |
| M5 — Preprocessor | Macro expansion, includes, conditionals, `#embed`; enough Microsoft extensions to read the UCRT and Windows SDK headers. | A program including `<stdio.h>` compiles and runs. |
| M6 — Memory and types | Pointers, arrays, structures, unions, globals with `IMAGE_REL_ARM64_PAGEBASE_REL21`/`PAGEOFFSET_12A`, string literals, floating point, variadic calls, aggregates by value. | The multi-file console application of the prompt runs. |
| M7 — CodeView | `/Z7`: types, symbols and line tables for `LINK.EXE /DEBUG`. | Source lines resolve in the debugger. |
| M8 — Self-hosting | The full compiler source compiles with `ncc`; Stages 2 and 3 at `/Od`, then `/O2`, each with and without `/Z7`. | The bootstrap matrix in CI is green. |
| M9 — Optimization | The passes listed in the prompt, each with tests where it must decline; the benchmark workloads fixed before tuning. | Measured against `cl /O2` as `AGENTS.md` §3 describes. |

The owner took M3 before M2 (Q-38). M3 stayed within one block, and M2 extended its allocator and frames to blocks rather than replacing them (Q-42). The order of M5 and M6 may swap: self-hosting needs both, and whichever a measured gap shows to be the larger blocker goes first. Optimization in M1 is limited to folding and the instruction-selection patterns in [06](06-arm64-backend.md); `/O2` and `/Od` select the same code until M9.
