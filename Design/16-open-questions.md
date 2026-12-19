# 16 — Open questions and decision log

Every engineering decision is recorded here under the next free `Q-` number, with its consequence and the documents it touched, in the same commit as the change that implements it (`AGENTS.md` §6). A question that cannot be settled yet goes into the *Open* table rather than into the code as an assumption. Numbers are never reused or renumbered.

This checkout holds no earlier `Design/` documents. `AGENTS.md` cites Q-01, Q-02, Q-23, Q-28 and Q-29, so those numbers are taken, but their entries are not reproduced here because their text is not in this tree. New entries continue from Q-30.

## Decided

### Q-30 — Windows on Arm is the only build host; Clang and GCC no longer build `ncc`

Decided by the owner on 2026-12-18. Amended by Q-34, which brings Clang back as a second compiler on Windows ARM64.

**Question.** Should Clang ≥ 18 and GCC ≥ 13 remain portability compilers for the compiler's own sources, with Linux and macOS as development hosts?

**Decision.** No.

- MSVC builds Stage 1 and `ncc` builds Stages 2 and 3. No other C compiler builds any part of the tree, the tree checker included.
- Windows on Arm is the only development and test host. The Linux and macOS hosts are withdrawn, and with them `make`, the GCC and sanitizer builds, `make check-windows` (Clang against the mingw-w64 headers) and the `linux` CI job.
- `build.cmd` is the single build registry and entry point, with the targets `test`, `test-link`, `check-tree`, `check-format` and `tidy`. The Makefile is no longer a registry.
- clang-format and clang-tidy stay as the format and naming gates at the Q-28 pin, 18.1.3, now taken from LLVM's Windows ARM64 release. `llvm-mc`, `lld-link`, `llvm-readobj`, `llvm-objdump`, `llvm-pdbutil` and `llvm-dlltool` stay as independent test cross-checks under R14. These are tools run against the tree and its output, not compilers of it.
- `clang-cl /O2` is dropped from the generated-program speed comparison. MSVC `cl /O2` is the only baseline, which matches the success metric, the geometric mean of `ncc time / MSVC time`.

**Consequences.**

- R12 now defines NC-Boot as what MSVC and `ncc` accept. clang-tidy still parses every source with its own front end, though, so a construct it cannot parse fails `build.cmd tidy` even where MSVC accepts it. In practice NC-Boot remains bounded by clang-tidy 18.1.3's parser.
- R15 loses its earliest check. Building the compiler with two further compilers on an LP64 host exposed reliance on host `long`, the signedness of plain `char` and the host `strtod`. The first evidence of host independence is now Stages 2 and 3 running the regression suite. Until then, R15 is held by review and targeted unit tests.
- The compiler loses AddressSanitizer and UndefinedBehaviorSanitizer coverage (Q-31).
- The POSIX half of the OS layer no longer has a host that builds it (Q-32).
- clang-tidy's Windows pass reads the Windows SDK and UCRT headers instead of mingw-w64, so the Q-28 baseline no longer describes the configuration that runs (Q-33).
- The `build.cmd` target names were chosen with this decision. `build.cmd` does not exist in this checkout, so the CI `windows-arm64` job is skipped until it lands.
- `AGENTS.md` §8 is unchanged: it records the phase-0 conversion as it ran, on Linux with GCC and Clang.

**Documents touched.** `AGENTS.md` §1 (enforcement), §2 (includes, build registry, test registration), §3 (stage table, build settings, commands, skips, acceptance, checkers, optimization goals), §4 (diagnostic pragmas), §5 (R12, R14, R15), §6 (checkers, CI policy) and §7 (checklist); `compiler_prompt.md`; `README.md`; `.github/workflows/ci.yml`. Three documents are absent from this checkout and must be brought in line when restored: `Design/README.md` (D-07, which `AGENTS.md` cited for a plain `cc -std=c2x` compile of every source), `Design/02-architecture.md` §2–§3 and `Design/13-self-hosting-bootstrap.md` §1 and §5.

### Q-32 — The OS layer is Windows-only

Decided by the owner on 2026-12-18. Raised by Q-30.

**Question.** With Windows on Arm the only host (Q-30), nothing builds or tests the POSIX half of the OS layer. Does it stay, and does the planned split into `core/os_win32.c` and `core/os_posix.c` go ahead?

**Decision.** No. The POSIX half is dropped and the split is cancelled. The OS layer is `src/core/os.c`, written for Windows only, with no `#if defined(_WIN32)` around it. It remains the only place that declares Win32 functions, and the compiler still does not include `windows.h`.

**Consequences.** Code that no build compiles goes stale without anyone seeing it, so removing it is cheaper than keeping it correct. If a non-Windows host is ever wanted again, that is a new decision that reopens Q-30, not a matter of reviving this half. `src/core/os.c` is not in this checkout, so the code change lands with the sources.

**Documents touched.** `AGENTS.md` §2 (platform headers). To be brought in line when restored: `Design/02-architecture.md` §2 and `Design/13-self-hosting-bootstrap.md` §5, which name the split.

### Q-33 — clang-tidy runs against the Windows SDK headers and is gated from its first run

Decided by the owner on 2026-12-18. Raised by Q-30.

**Question.** The clang-tidy 18.1.3 pin and its one excluded check (Q-28) were measured on Linux against the mingw-w64 headers. Under Q-30, clang-tidy runs on Windows against the Windows SDK and UCRT headers, which parse differently and can produce different findings. How is the change of baseline handled?

**Decision.** `build.cmd tidy` is a blocking gate from its first run against the Windows SDK and UCRT headers. The finding counts of that first run are recorded here as the new baseline, with the host, the SDK version and the command used. New findings are fixed in code (`AGENTS.md` §6). The check Q-28 excludes stays excluded unless that measurement shows a reason to change it, which would be a decision of its own.

**Consequences.** There is no grace period: the first change that brings in sources must pass tidy as well as compile under MSVC. The mingw-w64 headers are no longer used anywhere.

**Measurement.** Pending. No sources exist in this checkout yet. Fill this in from the first `windows-arm64` run that lints sources.

**Documents touched.** `AGENTS.md` §6 (the `tidy` gate).

### Q-34 — Clang returns as a second compiler of `ncc`, on Windows ARM64 only

Decided by the owner on 2026-12-18. Amends Q-30 and settles the UBSan half of Q-31.

**Question.** Q-30 left MSVC as the only compiler of the tree. Should Clang come back, and on which host?

**Decision.** Clang returns as an independent second compiler of the same sources, on Windows on Arm only. Q-30's single host stands, and so do Q-32 and Q-33. GCC, the Linux and macOS hosts, the Makefile, `make check-windows` and `clang-cl /O2` as a speed baseline stay withdrawn.

- The version is Clang 18.1.3, from the same LLVM Windows ARM64 release that supplies the format and lint gates, so there is one LLVM install and one pin (Q-28).
- It compiles with `clang --target=aarch64-pc-windows-msvc -std=c2x -Wall -Wextra -Werror -Wshadow -Wno-unused-parameter`, the warning set the portability builds used before Q-30, and links with `LINK.EXE`. `build.cmd` takes the compiler, output directory and extra flags from `CC`, `BUILD` and `OPT`, as the Makefile did. Clang builds go to `build-clang`.
- A second Clang build adds `-fsanitize=undefined -fsanitize-trap=undefined` and goes to `build-ubsan`. Trap mode needs no sanitizer runtime, which matters because LLVM 18.1.3's Windows ARM64 package ships only the `builtins` and `profile` runtimes (checked by listing `LLVM-18.1.3-woa64.exe`).
- Both Clang builds run the same unit, link, behavioral and ABI tests as the MSVC build. Neither is a bootstrap stage: Stage 1 is still MSVC alone (`AGENTS.md` §3).

**Consequences.**

- R12 again bounds NC-Boot by three compilers: MSVC, `ncc` and Clang 18. A construct one of them rejects is outside NC-Boot.
- Clang catches reliance on MSVC behavior, such as extensions, warnings MSVC does not give, and differences in implementation-defined behavior between the two compilers. It does not restore Q-30's lost host-independence check. Both compilers target the same LLP64 Windows ARM64 data model, where `long` is 32 bits and plain `char` is signed, so a dependence on either still goes unnoticed until Stages 2 and 3.
- A UBSan trap stops the process with no report, so the culprit is found in the debugger from the trapping instruction, not from a message.
- ASan is still unavailable on Windows ARM64: MSVC's `/fsanitize=address` is x86 and x64 only, and LLVM 18.1.3 ships no ARM64 Windows runtime. Q-31 stays open for it.

**Documents touched.** `AGENTS.md` §3 (build settings, commands), §5 (R12), §6 (CI policy) and §7 (checklist); `compiler_prompt.md`; `README.md`; `.github/workflows/ci.yml`. To be brought in line when restored: `Design/13-self-hosting-bootstrap.md` §1 (NC-Boot).

### Q-35 — The NC-Boot subset, as measured

Decided on 2026-12-18 by measurement, for the owner's review. Settles the open part of `AGENTS.md` R12.

**Question.** R12 lists the C23 additions NC-Boot may use "where supported". Which of them do the Stage 1 compiler and Clang 18.1.3 actually accept?

**Measurement.** `tests/windows/nc_boot.cmd` compiles one probe per feature with warnings as errors, in the `nc-boot` CI job on `windows-11-arm`. MSVC 19.52.37032 (Visual Studio 2026 Enterprise, `/std:clatest`, `__STDC_VERSION__` 202312L) and Clang 18.1.3 were measured on 2026-12-18. Clang accepted every probe. MSVC accepted `static_assert` with and without a message, `typeof`, `[[nodiscard]]`, `[[noreturn]]`, `[[maybe_unused]]`, `[[fallthrough]]`, the empty initializer `{}`, `#elifdef`/`#elifndef`, `__VA_OPT__` and binary literals with digit separators. It rejected the keywords `bool`/`true`/`false`, `nullptr`, `alignas` and `alignof` (C2061, C2065), enumerations with a fixed underlying type (C2059), `[[deprecated]]` (C5030, not recognized) and unnamed parameters in a definition (C2055).

**Decision.** NC-Boot is portable C17 plus the features MSVC accepted above, except binary literals and digit separators, which R12 does not list. Where MSVC lacks the C23 keyword, NC-Boot uses a spelling both compilers accept: `bool`, `true` and `false` from `<stdbool.h>`; `alignas` and `alignof` from `<stdalign.h>`; and `nullptr` from a shim in `core/compiler.h` that defines it for MSVC only. Enumerations are plain, and a field whose size matters stores the enumerator in a `u8` or `u16`. `[[deprecated]]` and unnamed parameters are not used.

**Consequences.** `AGENTS.md` §1's worked example, which declares `enum ArenaLifetime : u8`, is naming guidance and not NC-Boot (R12 already says so). `ncc` itself must accept these spellings in Stage 2, which C23 requires anyway. The probes for rejected features stay in the tree, marked informational, so that a newer MSVC that accepts them shows up in the log; moving a feature into NC-Boot is a decision of its own.

**Documents touched.** `Design/13-self-hosting-bootstrap.md` §1; `tests/nc_boot/`; `tests/windows/nc_boot.cmd`; `.github/workflows/ci.yml` (the `nc-boot` job).

### Q-36 — The first slice is an integer subset in one block, folded with the target's arithmetic

Decided on 2026-12-18 for the owner's review. Settles the scope of milestone M1 ([15](15-roadmap.md)).

**Question.** The first executable test needs only `Mix`. How much of C should the first slice accept, and how should constant folding treat operations whose result C leaves undefined?

**Decision.** The first slice accepts the integer subset listed in [17](17-conformance-matrix.md): integer parameters and locals, every integer operator, casts, the comma operator and `return`, in a single block. That is enough to vary names, constants and the shape of expressions in further acceptance inputs (`tests/accept/ops.c`), which `compiler_prompt.md` asks for to rule out special-casing. `&&`, `||` and `?:` are lowered without branches, so an operand that would need short-circuiting, one with side effects, is rejected as NC2021 until control flow exists. Everything else is rejected with a stable diagnostic. Constant folding computes the result the ARM64 instruction would: `x / 0` is 0, `x % 0` is `x`, `INT_MIN / -1` is `INT_MIN`, and shift counts are taken modulo the width. C leaves these undefined; choosing the target's answer keeps `/Od` and `/O2` in agreement on a program that executes them, which makes differential testing across levels quieter, and costs nothing because a conforming program never observes it.

**Consequences.** `/Od` and `/O2` select the same code until the optimizer exists (M9). Registers were limited to `x0`–`x15` with no spilling, reported as NC2030; Q-39 lifts that limit and retires NC2030, and Q-38 retires NC2022 for calls.

**Documents touched.** `Design/03-front-end.md`, `05-ir.md`, `06-arm64-backend.md`, `15-roadmap.md`, `17-conformance-matrix.md`.

### Q-37 — The listing differential uses `llvm-objdump`, because LLVM's Windows ARM64 release has no `llvm-mc`

Decided on 2026-12-18 by inspection, for the owner's review. Amends how `AGENTS.md` §3 and R15 describe the encoding differential.

**Question.** `AGENTS.md` names an instruction differential against `llvm-mc`. The LLVM 18.1.3 Windows ARM64 package that CI installs (Q-28) contains `llvm-objdump`, `llvm-readobj`, `lld-link` and `llvm-pdbutil`, but no `llvm-mc`. How is the encoder checked independently in CI?

**Decision.** Two checks replace the one. The encoder's golden rows in `tests/unit/test_a64.c`, one or more per instruction form, are generated with `llvm-mc` 18 and `llvm-objdump` 18 on a development host and checked in; they record the assembler's bytes and the disassembler's text for each form. In CI, `build.cmd test-link` compiles every acceptance input with `/FA` and `ncc-listing-diff` compares the listing, instruction by instruction, with `llvm-objdump -d` of the object: offset, encoding word and normalized text. Building `llvm-mc` from source in CI was rejected as out of proportion to the gain.

**Consequences.** A new instruction form needs a new golden row generated outside CI. A missing `llvm-objdump` in CI is a skip and therefore a CI defect (`AGENTS.md` §3).

**Documents touched.** `Design/14-testing-strategy.md`; `AGENTS.md` §3 and R15; `build.cmd`; `src/tools/listing_diff.c`.

### Q-38 — Frames are chained, planned once, and described by packed or `E = 1` unwind data

Decided on 2026-12-19 for the owner's review. Settles the frame and unwind part of milestone M3, which the owner chose to take before M2 ([15](15-roadmap.md)).

**Question.** M3 needs prologues, epilogues, stack slots and `.pdata`/`.xdata`. Which frame shapes does `ncc` build, and in which unwind form does it describe them?

**Decision.** One frame shape, chained (`CR = 11`), with the callee-saved registers as a run from `x19` at the top, the spill slots above the frame record and the outgoing argument area at the bottom ([09](09-frames-and-unwind.md) §2). The layout is computed once, after register allocation, and the prologue, the epilogue, the stack-slot offsets and the unwind data are all derived from it in `a64_frame.c`, so they cannot disagree. A frame without an outgoing area is described by packed unwind data, whose canonical sequences the prologue and epilogue are; one with an outgoing area, or longer than the packed format allows, gets an `.xdata` record in the `E = 1` form with one epilogue at the end, as LLVM writes it. Runs of `save_regp` are not compressed to `save_next`. A frame of 4096 bytes or more is NC2031 until stack probes exist. A chained frame costs at most three instructions over an unchained one (the frame record's store and load and `mov x29, sp`; a function that calls saves `x30` anyway), and buys a frame-pointer chain that debuggers, profilers and `RtlCaptureStackBackTrace` can follow without unwind data; that trade is revisited with the optimizer (M9).

**Consequences.** Calls are accepted; NC2022 is retired, and NC2053–NC2055 report a wrong argument count, a call of a non-function and a `static` function used but not defined. A leaf that needs no frame keeps no `.pdata`. The listing shows each function's unwind data as a comment.

**Documents touched.** `Design/07-windows-arm64-abi.md` and `Design/09-frames-and-unwind.md` (new), `03-front-end.md` §4, `05-ir.md`, `06-arm64-backend.md`, `08-coff-object-writer.md`, `14-testing-strategy.md`, `15-roadmap.md`, `17-conformance-matrix.md`, `README.md`.

### Q-39 — Register allocation spans calls with fixed ranges and spills the furthest-ending interval

Decided on 2026-12-19 for the owner's review. Amends Q-36's allocator.

**Question.** Q-36's allocator had sixteen registers and no stack. With calls, values live across a call must avoid `x0`–`x15`, and a function may need more registers than it has. How are both handled in a single linear scan?

**Decision.** The physical registers the ABI fixes become fixed live ranges in the scan: `x0`–`x7` from entry to the copy of each parameter, each argument register from its copy to the `bl`, and `x0`–`x15` at every `bl`, which the call writes. An interval is assigned its hint (the register a copy wants), then the register of the value it is copied from, then `x0`–`x15`, then `x19`–`x28`, skipping any register with a fixed range inside the interval. When none is free, the interval that ends furthest away among this one and the holders of registers it could take is spilled to its own 8-byte slot; spills are batched, every use and definition of a spilled value is rewritten through a short temporary with a load or store at `[x29, #16 + 8k]`, and the scan runs again. Temporaries are never spilled, so the loop ends. The callee-saved registers used are the run from `x19` to the highest one taken. This is the classic Poletto–Sarkar heuristic applied to one block, which is all M3 has; splitting intervals and spill-slot sharing wait for M2's blocks and M9's optimizer.

**Consequences.** NC2030 is retired: any number of live values compiles. `/Od` output spills more than it needs to around calls; that is a performance matter for M9, not a correctness one.

**Documents touched.** `Design/06-arm64-backend.md` §4, `Design/09-frames-and-unwind.md` §3, `Design/16` Q-36.

### Q-40 — Unwind data is verified by emulation against `RtlVirtualUnwind`, and by a stack walk at run time

Decided on 2026-12-19 for the owner's review. Settles the M3 oracle in [14](14-testing-strategy.md).

**Question.** `compiler_prompt.md` and [15](15-roadmap.md) require that `RtlVirtualUnwind` accept every function. A program that never unwinds does not exercise its unwind data, and a crash in a test is a poor oracle. How is that requirement checked?

**Decision.** By a tool and by a run. `ncc-uwcheck` loads an `ncc` object as a loader would, emulates every function on a scratch stack and calls `RtlVirtualUnwind` before every instruction of every function that has `.pdata`, requiring the caller's registers back exactly; it also requires every function to restore them at `ret` ([09](09-frames-and-unwind.md) §5). It runs on every acceptance object, at `/Od` and `/O2`, in `build.cmd test-link` and `tests/windows/accept.cmd`. The calls acceptance driver walks its own stack with `RtlCaptureStackBackTrace` through two `ncc` frames and requires `RtlLookupFunctionEntry` to find each of them. The tool includes `windows.h`, the sanctioned exception in `AGENTS.md` §2; the compiler does not. Checking only the unwind data's bytes against LLVM's was rejected as the sole check, because it proves agreement with LLVM's choice of frame, not that `ncc`'s code matches its own data.

**Consequences.** Every instruction form the prologue, the epilogue or the body can use must be known to the emulator or be treated as writing an unknown value to its destination, which the unwinder must never need. A new frame shape (M6's `alloca`, SEH) extends the emulator in the same change.

**Documents touched.** `Design/09-frames-and-unwind.md` §5, `Design/14-testing-strategy.md`, `build.cmd`, `tests/windows/accept.cmd`, `src/tools/uwcheck.c`, `tests/accept/calls_driver.c`.

## Open

| Id | Question | Raised by | Blocks |
|---|---|---|---|
| Q-31 | What replaces AddressSanitizer for the compiler on Windows ARM64? UBSan is covered by Q-34's trap-mode Clang build. ASan is not: Microsoft's documentation for the Visual Studio 2026 toolset limits `/fsanitize=address` to x86 and x64, and LLVM 18.1.3's Windows ARM64 package has no ASan runtime. Check again whenever the Q-28 LLVM pin moves. Other candidates are an x64 MSVC ASan test leg or debug-only arena poisoning (a change to R13). | Q-30, Q-34 | Nothing yet. Until settled, memory-safety defects in the compiler surface later and less precisely. |
