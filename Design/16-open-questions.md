# 16 — Open questions and decision log

Every engineering decision is recorded here under the next free `Q-` number, with its consequence and the documents it touched, in the same commit as the change that implements it (`AGENTS.md` §6). A question that cannot be settled yet goes into the *Open* table rather than into the code as an assumption. Numbers are never reused or renumbered.

This checkout holds no earlier `Design/` documents. `AGENTS.md` cites Q-01, Q-02, Q-23, Q-28 and Q-29, so those numbers are taken, but their entries are not reproduced here because their text is not in this tree. New entries continue from Q-30.

## Decided

### Q-30 — Windows on Arm is the only build host; Clang and GCC no longer build `ncc`

Decided by the owner on 2026-12-18.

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

## Open

| Id | Question | Raised by | Blocks |
|---|---|---|---|
| Q-31 | What replaces AddressSanitizer and UndefinedBehaviorSanitizer for the compiler on Windows ARM64? Establish whether Visual Studio 2026's `/fsanitize=address` supports ARM64 before relying on it; otherwise decide whether the loss is accepted. | Q-30 | Nothing yet. Until settled, memory-safety defects in the compiler surface later and less precisely. |
| Q-32 | Does the OS layer keep a POSIX half (`core/os_posix.c`, Design/02 §2 and Design/13 §5) now that no POSIX host builds it? | Q-30 | The planned split of `src/core/os.c`. |
| Q-33 | Re-measure the Q-28 clang-tidy 18.1.3 baseline, including its one excluded check, against the Windows SDK and UCRT headers rather than mingw-w64. | Q-30 | Relying on `build.cmd tidy` results once sources land. |
