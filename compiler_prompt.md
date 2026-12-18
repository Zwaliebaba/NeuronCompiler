# Build NeuronCompiler for Windows ARM64

Act as the compiler engineer responsible for `ncc`. Implement a self-hosting C compiler that accepts the C2y draft leading to C29, generates optimized AArch64 machine code, and writes ARM64 COFF `.obj` files that Visual Studio `LINK.EXE` can turn into native Windows executables. Aim to outperform Visual Studio 2026's MSVC `/O2` on representative Windows ARM64 workloads while preserving C semantics and ABI compatibility. Provide a readable assembly listing so developers can inspect the code they ship.

## Start in this checkout

Read `AGENTS.md`, inspect the tracked files and working tree, then read `Design/README.md` and the relevant component specifications where present. Check the README's claims against actual files and tests. Preserve existing work. If the referenced sources, build scripts or design are absent, start from the files present. Do not restore deleted trees from Git history without the owner's direction.

Work in small, testable changes scoped to one component at a time. Follow the repository's process for recording design decisions in `Design/` before implementing them. If necessary, create the design index, decision log and first component specification. Ask the owner only about unresolved design decisions that affect the work. Continue with independent tasks in the meantime.

Start implementing the earliest missing component now. Keep the first executable test below as the immediate goal. On subsequent runs, inspect the latest test results and resume from the first unmet criterion.

## Language and implementation

- Write the compiler in the subset of NC-Boot that both Visual Studio 2026's MSVC C compiler and `ncc` can compile. Verify the required language features with the installed MSVC toolset. Keep a Clang 18 build on Windows ARM64 in `-std=c2x` mode with the prescribed warnings, and a second one with UBSan in trap mode, as separate portability checks. Keep the compiler and its build free of third-party dependencies. Implement preprocessing, compilation, optimization, encoding and object emission in `ncc` itself.
- Support C23 and a distinct experimental `/std:c2y` input mode. Pin that mode to [WG14 N3998](https://www.open-std.org/JTC1/SC22/WG14/www/docs/n3998.pdf). Record the draft revision in the documentation and version output. Review [WG14 updates](https://www.open-std.org/JTC1/SC22/WG14/www/projects.html) explicitly before changing the pin. Reserve a final C29 conformance claim for the published standard and verified coverage.
- Maintain a clause-by-clause matrix for language, headers and runtime support. Mark each entry with its status and tests. Keep Microsoft extensions distinguishable from ISO features. For an early draft-specific test, implement `_Countof` per N3998 §6.5.4.5. Check that `_Countof(int[3][7])` yields 3, reject pointer operands, and test the distinction from strict C23.
- Implement source tracking, lexing, macro expansion and includes, parsing, semantic checks, target-aware constant evaluation and a typed AST. Lower to a verified, typed SSA intermediate representation, then to machine instructions. Keep front-end types out of the optimizer and AST nodes out of the back end. For invalid input or unsupported features, issue a stable MSVC-style diagnostic, return failure and leave no partial object.

## Mandatory self-hosting test

**`ncc` must compile its entire source tree into a working copy of itself.** Once the first compiler exists, a clean rebuild must work without invoking another compiler, preprocessor or assembler. Use Visual Studio `LINK.EXE` for linking.

Follow `AGENTS.md` §3 and R15 for the Visual Studio 2026 bootstrap and behavioral acceptance tests. Record these decisions in `Design/`, including the revision to D-01, and keep the build instructions and CI aligned as each stage becomes available.

Automate this bootstrap on Windows ARM64 using a clean output directory for each stage.

1. **Stage 1 — Visual Studio 2026.** From the ARM64 Native Tools Command Prompt, compile all compiler sources as C with MSVC `cl.exe /TC` and link the resulting objects with `LINK.EXE /MACHINE:ARM64` to produce the initial native `ncc.exe`. This build must work without any other C compiler or an existing copy of `ncc`.
2. **Stage 2.** Use stage 1 to preprocess and compile every source file required to build `ncc`. Link the resulting ARM64 objects into a native `ncc.exe`.
3. **Stage 3.** Run the stage-2 `ncc.exe` to rebuild the same compiler from the same sources, headers and flags. Link it and use the resulting executable to compile the test suite.

Run the same regression suite with all three compilers. Verify diagnostics for invalid inputs, link and run valid programs, check their expected behavior and test interoperability with MSVC. Fail the bootstrap on a failed rebuild, miscompilation or ABI violation. Differences in instructions, register allocation, layout or file bytes are acceptable across stages and toolchains. Establish self-hosting at `/Od` first. Once optimization is available, require both `/Od` and `/O2` in CI, each with and without `/Z7` debug information.

## First executable test

Compile this function from `mix.c` with `ncc`. Implement general parameter handling, unsigned arithmetic and returns. Vary names, constants and expressions in additional tests to rule out special-casing.

```c
unsigned Mix(unsigned _x, unsigned _y, unsigned _bias)
{
  return _x * _y + _bias;
}
```

Use this separate `driver.c` to exercise the calling convention and unsigned wraparound.

```c
unsigned Mix(unsigned _x, unsigned _y, unsigned _bias);

int main(void)
{
  return Mix(6u, 7u, 1u) != 43u || Mix(0xffffffffu, 2u, 3u) != 1u;
}
```

Automate the following acceptance test in an ARM64 Native Tools Command Prompt with the built `ncc.exe` on PATH. Run in a clean test output directory containing both inputs. Fail on any command error or nonzero program exit.

```bat
ncc.exe /c /std:c2y /Od /MT /Fomix.obj mix.c || exit /b 1
cl.exe /nologo /TC /MT /c /Fodriver.obj driver.c || exit /b 1
link.exe /nologo /machine:arm64 /subsystem:console /out:mix.exe driver.obj mix.obj || exit /b 1
mix.exe || exit /b 1
```

Once calls and CRT directives work, reverse the compiler roles, then compile **both** translation units with `ncc`. Add `static_assert(_Countof(int[3][7]) == 3);` at file scope in the C2y driver. Repeat at `/Od` and `/O2`. Use normal CRT startup for `main`. Verify the external call relocation and the machine type independently with `dumpbin` or `llvm-readobj`.

## Windows compatibility

- Target native Windows ARM64 exclusively. Follow Microsoft's [ARM64 ABI](https://learn.microsoft.com/en-us/cpp/build/arm64-windows-abi-conventions) for LLP64 layout, register use, 16-byte stack alignment, stack probes, aggregates, floating-point arguments, variadic calls and returns. Reserve x18. Cross-test both call directions with MSVC, including stack-passed arguments and large structure returns.
- Write [COFF](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format) directly with machine type `IMAGE_FILE_MACHINE_ARM64` (`0xAA64`). Implement sections, symbols, data and branch relocations, COMDATs, default-library directives, imports and TLS as needed. Derive prologues, epilogues and [unwind records](https://learn.microsoft.com/en-us/cpp/build/arm64-exception-handling) from the same frame plan. Test packed and full unwind forms with `RtlVirtualUnwind`.
- Support real Windows SDK and UCRT headers, compatible CRT selection, and CodeView records for `LINK.EXE /DEBUG`. Test a multi-file console application with formatted output, global data, a Win32 API call and a large stack frame. Check its output, exit status, unwind behavior and source lines in the debugger.

## Make optimization measurable

1. Establish `/Od` as a correctness baseline. Add constant and copy propagation, dead-code elimination, value numbering, control-flow simplification, alias-aware load elimination, loop-invariant code motion, induction-variable simplification and cost-based inlining for optimized builds. Test each transformation with cases where it must also decline to optimize. Preserve observable behavior, including volatile access, atomics and the selected floating-point rules.
2. Use ARM64 addressing modes, shifted operands, multiply-add, conditional selects and paired loads or stores when profitable. Minimize spills with live-range splitting and register coalescing. Provide `/FA` for a listing alongside the object and `-S` for assembly alone. Print the final instruction stream used for objects and compare it with independent disassembly.
3. **Generated program speed.** Compare `ncc /O2` against `cl /O2` on the same Windows ARM64 hardware with matching target, CRT and floating-point settings. Fix the workload set before tuning. Include representative applications alongside loops, branches, calls and memory operations. Use runtime inputs, verify results, warm up and repeat runs in alternating order. Report median times, variability and code size for every workload. The goal is a geometric mean of `ncc time / MSVC time` below 1.0 by more than measurement noise. Investigate losses and show before-and-after assembly for hot functions.
4. **Compiler speed.** Compare the MSVC-built Stage 1 and self-hosted Stages 2 and 3, all built with `/O2`. Time each compiling the same source corpus with the same options, excluding link time. Aim for the self-hosted compiler to beat the MSVC-built compiler. Report this result separately from generated program speed. Each stage must earn any performance claim through measurement.

Use this measured reference for `Mix`. On Windows ARM64, MSVC 19.52.37032 with `cl /TC /MT /O2 /c mix.c` followed by `dumpbin /disasm mix.obj` produced eight bytes of code. Inspect `ncc /O2` output for avoidable spills, stack frames and moves. Allow any correct instruction sequence and use measurements to judge its quality.

```asm
madd w0, w0, w1, w2
ret
```

## Verification and handoff

Complete the conformance matrix and report the bootstrap results for each configuration. Differentially test well-defined C programs across optimization levels and reference compilers. Run the same behavioral and ABI tests on the Clang-built and UBSan-built copies of `ncc`. Keep minimized regressions.

Keep `build.cmd`, test registries and CI synchronized. Run the build, unit, link, formatting, lint and tree checks in `AGENTS.md`. Use LLVM tools for independent checks. Require a real `LINK.EXE` link and native Windows ARM64 execution before claiming Windows acceptance. Report the component implemented, exact reproduction commands, host and tool versions, passed, failed and skipped tests, remaining language gaps and the next unmet criterion.
