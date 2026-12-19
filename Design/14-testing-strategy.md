# 14 — Testing strategy and oracles

A compiler test is only as good as its oracle, the independent answer it is compared with. This document lists the oracles `ncc` is tested against, the suites that use them and where each runs. Acceptance is behavioral (`AGENTS.md` §3): a test checks what a program does, what a diagnostic says, or a field whose value a specification fixes. It never checks that two compilers produced the same bytes.

## 1. Oracles

| Oracle | What it decides | Used by |
|---|---|---|
| LLVM's ARM64 assembler and disassembler, 18.1.3 | The encoding of every instruction form the encoder writes, and the text the listing prints for it | Golden rows in `tests/unit/test_a64.c`; `ncc-listing-diff` in `build.cmd test-link` |
| The C standard, applied by hand | The value of an expression in a well-defined program | Expected results in `tests/unit/test_compile.c` and the reference functions in `tests/accept/*_driver.c` |
| MSVC `cl.exe` | The same function compiled by another compiler, and the ABI on the other side of a call | `tests/accept/*_driver.c`, compiled with `cl` and linked against `ncc` objects |
| `LINK.EXE` and native execution on Windows on Arm | That the object is acceptable to the real linker, and that the program it links runs and exits with 0 | `tests/windows/accept.cmd` |
| `llvm-readobj`, `dumpbin` | Header fields fixed by the PE/COFF specification: machine type, section flags, relocations | `build.cmd test-link`, `tests/windows/accept.cmd` |
| `lld-link` | A second linker, as a cross-check on the first | `build.cmd test-link` |
| `RtlVirtualUnwind`, `RtlCaptureStackBackTrace` | That unwind data describes the frame the code builds, at every instruction | `ncc-uwcheck` in `build.cmd test-link` and `tests/windows/accept.cmd`; the stack walk in `tests/accept/calls_driver.c` (Q-40) |

LLVM 18.1.3's Windows ARM64 release ships no `llvm-mc` (Q-37). The encoder's golden rows are therefore generated outside CI with `llvm-mc` 18 and checked in, and CI compares the listing of every compiled acceptance input against `llvm-objdump` instead, instruction by instruction. The two together cover both directions: the goldens pin the encoder to the assembler, and the listing differential pins the printed text to the bytes that were actually written.

## 2. Suites

**Unit tests** (`tests/unit/`, `build.cmd test`) run in-process in `ncc-test.exe`. They cover the core facilities, the lexer, the encoder against its goldens, and the compiler end to end from source text to the printed instruction sequence, the object layout and the exact text of each diagnostic. A compile test that expects an instruction sequence states it in full, so a change in selection or allocation is visible in review; such an expectation is a regression guard, not a requirement, and is updated when a better sequence is correct.

**Link tests** (`build.cmd test-link`) compile every `tests/accept/<name>.c` with `ncc /O2 /FA`, check the machine type, run the listing differential, run `ncc-uwcheck` on the object, link the object with its `<name>_driver.c` (compiled by `cl`) using `lld-link`, and run the program.

**Acceptance** (`tests/windows/accept.cmd`) runs the first executable test from `compiler_prompt.md` verbatim, then every `tests/accept` pair at `/Od` and `/O2`, checked with `ncc-uwcheck`, linked with `LINK.EXE` and run natively. A driver computes each result twice, once through the `ncc` function and once through a reference copy compiled by `cl`, over a table of inputs that includes the wraparound and sign boundaries, and returns nonzero on the first mismatch.

**Diagnostics** are tested by text: the unit tests check the stable id, the position and the message.

**The tree checker** (`build.cmd check-tree`) checks every tracked file, then checks itself: it is run on a scratch tree built from `tests/tree/`, with one defect per rule, and must report every rule's code. A gate that can pass while checking nothing is not a gate.

**NC-Boot probes** (`tests/nc_boot/`, `tests/windows/nc_boot.cmd`) measure which language features the Stage 1 compiler and Clang accept (Q-35).

## 3. Rules

A test that varies only names or constants is not enough to rule out special-casing; each acceptance input also varies the shape of the expression. Every fixed defect keeps a minimized regression test. A required tool that is missing is reported as a skip, and a skip in an active CI job is a defect (`AGENTS.md` §3). The Clang and UBSan builds of `ncc` run the same unit, link and acceptance suites as the MSVC build (Q-34). An x64 build with AddressSanitizer, run under emulation on the Arm runner, runs the unit and acceptance suites (Q-31). `ncc-uwcheck --self-test` proves on the calls input that the unwind check can fail: it corrupts each function's unwind data in turn and requires every corruption to be reported (Q-40).
