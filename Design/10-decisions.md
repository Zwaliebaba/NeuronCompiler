# 10 — Decisions

Every engineering decision is recorded here under the next free number: what was decided, why, and which documents it touched. An open question stays in the open table until the owner settles it; the design states its recommendation and does not treat it as decided.

## Baseline (decided by the owner, 2026-12-01)

| ID | Decision |
|----|----------|
| B-01 | Source language C17, growing to C23. |
| B-02 | Target Windows on ARM64 only. |
| B-03 | Output assembly text for an external assembler; no integrated assembler or object writer. |
| B-04 | Implementation in C, self-hosting. |
| B-05 | Turbo C-style architecture: one pass per function from trees to instructions, no IR in v1, with a seam for one later. |

The previous design (an SSA optimizer and direct COFF emission, decisions D-01 to D-07 and Q-01 to Q-29) is withdrawn. Its numbering is not continued, and none of its decisions binds this design.

## Open: recommended by the design, awaiting confirmation

| ID | Question | Recommendation | Why | Affects |
|----|----------|----------------|-----|---------|
| Q-01 | Which assembler? | LLVM (`clang -c` or `llvm-mc`), GNU syntax. | ARM64 SEH and CodeView line directives, runs on every host, same syntax as `clang -S`. `armasm64` has a different syntax and unwind macros. | 06 §1 |
| Q-02 | Which linker and C runtime? | `link.exe` (or `lld-link`) with the UCRT and the dynamic CRT. | The standard Windows runtime; no runtime to write. | 07 §2 |
| Q-03 | What may the build need? | A C compiler only. Tests may use LLVM tools, Clang and Windows. | Keeps G5 and the bootstrap simple. | 08 §2 |
| Q-04 | Which C library headers? | `ncc`'s own headers over the UCRT, plus `libncrt` for the functions the UCRT defines only inline. | The SDK headers need much of MSVC's dialect (SAL, `__declspec`, inline `printf`). | 01 §3, 07 §4–5 |
| Q-05 | Command-line style? | GCC style. A `cl`-style front (`ncc-cl`) for MSBuild can come later. | Matches the LLVM tools it drives and the test tooling. | 07 §1 |
| Q-06 | Default optimization level? | `-O1` (jump optimizer, register variables, value tracking, peepholes) by default; `-O0` for debugging. | These cost little compile time; Turbo C left them off by default only because of 640 KB. | 04 §2, 07 §1 |
| Q-07 | One COMDAT section per function by default? | Yes. | Lets `link /OPT:REF` remove unused functions, as `cl /Gy` does; costs only section headers. | 06 §3 |
| Q-08 | Tentative definitions: `.bss` definitions or common symbols? | `.bss` definitions; duplicate tentative definitions in two files are a link error. | What C17 specifies for strictly conforming programs and what `cl` and GCC ≥ 10 do. | 06 §5 |
| Q-09 | Macro expansion on tokens or on text? | Tokens, with disabled macros and painted identifiers. | Conformance for `#`, `##` and rescanning. Turbo C's text approach is simpler but not conforming. | 03 §4 |
| Q-10 | Evaluation order of arguments and operands? | Left to right. | Readable output and reproducible behavior; C permits any order. | 05 §3 |

## Decided

None yet beyond the baseline.
