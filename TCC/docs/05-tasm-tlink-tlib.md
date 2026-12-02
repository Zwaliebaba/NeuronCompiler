# TASM, TLINK and TLIB: what they are written in, and how they can be reconstructed

The three other Borland tools in this folder were analyzed in Ghidra for the first time on 2026-12-01. In summary:

| Tool | Version | Written in | Reconstruction that can be checked byte for byte |
|---|---|---|---|
| TASM.EXE | Turbo Assembler 1.01 (1989) | hand-written assembly | assembly, rebuilt with TASM: entry code matched |
| TLINK.EXE | Turbo Link 2.0 (1988) | hand-written assembly | assembly, rebuilt with TASM: entry code matched |
| TLIB.EXE | TLIB 2.0 (1988) | **C, compiled with Turbo C** | **C, recompiled with TCC: 3 functions matched** |

## TASM.EXE

TASM.EXE is **Turbo Assembler 1.01** (95,910 bytes, dated 1989-05-02, "Copyright (c) 1988, 1989 Borland International"). It is in the Ghidra project as `/TASM.EXE`, which on 2026-12-01 was auto-analyzed for the first time. Tags are as in [01-pipeline.md](01-pipeline.md).

### It is hand-written assembly, not C **[V]**

| Measure (592 functions found by Ghidra) | Turbo C output (TCC.EXE) | TASM.EXE |
|---|---|---|
| Functions that open with `push bp; mov bp,sp` | nearly all | **0** |
| `RET n` / `RETF n` (parameters on the stack) | throughout (Pascal) | **0**: arguments arrive in registers |
| `jz`/`jnz`/`jc`/`jnc` immediately after a `CALL` (results returned in flags) | never | 165 |
| `STC`/`CLC` used to set a return flag | never | 73 |
| `XLAT` / `JCXZ` / `LOOP` | not generated | 20 / 106 / 26 |
| `LEA` in the main code segment | common | 0 |

There is more evidence of the same kind:

- BP is a scratch register (`mov bp,ds … mov ds,bp`), and ES holds values from one routine to the next.
- The entry point (2289:0C01) is a 40-instruction startup routine of TASM's own. It sets DS = SS = DGROUP, records the PSP, checks the DOS version and scans the environment. It is not Turbo C's `c0`.
- None of the Turbo C run-time strings occur in the file.
- There are only 319 relocations for 95 KB. A large-model C program has one for nearly every call.

**So there is no C source to recover.** A C reconstruction of TASM cannot be checked the way TCC's is, by recompiling to the same bytes: no C compiler produces this code.

### Layout **[V]** unless marked

| Ghidra block | Range | What it is |
|---|---|---|
| `CODE_0` | 1000:0000–F44E (62.5 KB) | main code: parser, expression evaluator, code generation, listing. Near routines with register arguments, plus 41 far entry points |
| `CODE_1` | 1F44:000F–344F (13 KB) | services that are called far: file I/O through `INT 21h` (19 `INT`s), buffers, string moves (91 string instructions) |
| `CODE_2` | 2289:0000–18DF (6 KB) | startup and the command line (`TASM [options] source [,object] [,listing] [,xref]`, `TASM.CFG`); about 1.3 KB of it is data (the option table) |
| `CODE_3` | 2417:0000–2F35 (12 KB) | **mislabelled: this is DGROUP's initialized data, not code.** It holds the directive keyword tables (`SEGMENT`, `ENDS`, `MACRO`, `STRUC`, `IDEAL`, `QUIRKS` …), the error messages and the 8087-emulator fixup names (`FIARQQ` … `FJSRQQ`). The messages are stored as fragments ("Too many", "s in "…) and assembled at run time |
| `DATA` | 2417:2F36–44C5 | rest of DGROUP: uninitialized data, with the stack at the top (SS:SP = DGROUP:44BA) |

Calls cross between the code segments in both directions: 47 far calls go from 1000 to 1F44 and 23 from 1F44 back to 1000. Dispatch goes through tables: 16 `call [mem]` and 12 `jmp [mem]`, mostly from keyword to handler. Because of those tables, auto-analysis has disassembled only 23 KB of `CODE_0`'s 62.5 KB. Most of the rest is reachable only through the tables and still has to be found. **[I]**

### Feasibility of a byte-exact reconstruction in assembly **[V]**

TASM 1.01 reassembles its own startup code byte for byte. The test used the 69 bytes at 2289:0C01–0C56, written as TASM source and assembled by TASM.EXE under DOSBox 0.74-3. Every encoding choice matched (`A1`/`A3` for accumulator moves, `C7 06` for memory immediates, segment-override prefixes), and the only differing word is the segment value that the loader relocates. TLINK 2.0 from Turbo C 2.0 is in the folder too, so the whole executable could be rebuilt and compared, as was done for TCC's modules.

### Ways to reconstruct it

1. **Assembly reconstruction that matches byte for byte.** Write TASM-syntax source per segment, assemble it with TASM.EXE, link it with TLINK, and compare with the original EXE. The proof is the same as for TCC's matching modules. It forces complete code coverage, every data item identified and every routine named.
2. **A C port that behaves identically.** Rewrite each routine in C, turning register arguments into parameters and flag results into return values. It is checked by assembling a set of test `.ASM` files with both the original and the port, and comparing the `.OBJ`, `.LST` and `.XRF` output byte for byte. This is a re-implementation guided by the binary, not a recovery of the original source.
3. **Both, in that order (recommended).** The assembly reconstruction becomes the reference for the C port. Modules can then be swapped one at a time, with C linked in through small assembly stubs that adapt the register convention, while the output of the test set stays identical.

## TLINK.EXE

Turbo Link 2.0 is 21,717 bytes and has one code segment and a single relocation. **It is hand-written assembly too [V]:**

- Ghidra found 74 functions, and none has a BP frame. There is no `RET n`, and only one call is followed by stack cleanup.
- Ten `STC`/`CLC` set flag results, and 11 calls are followed by a flag test.
- Its startup is its own (1000:4B93). It points `INT 23h` (Ctrl-C) at its own handler, sizes memory from the PSP, and on failure prints its own message with `INT 21h/09h` and exits with code 2.
- Only 7.7 KB of its 21 KB has been disassembled so far. **[I]** Most of the rest is probably reachable only through dispatch tables, as in TASM.

TASM 1.01 reassembles TLINK's entry code (1000:4B93–4BE1, 79 bytes) to identical bytes. **[V]** So the same choice applies as for TASM: a byte-exact rebuild in assembly, a C port that behaves the same, or both. TLINK is a quarter of TASM's size and is the cheaper one to finish. A C port would be checked by linking a set of test objects with the original and with the port and comparing the `.EXE` and `.MAP` files.

## TLIB.EXE

TLIB 2.0 is 31,104 bytes. **It is a Turbo C program [V]:**

- It contains the run-time library's copyright string "Turbo-C - Copyright (c) 1988 Borland Intl.", and "Divide error" and "Abnormal program termination".
- The entry at 1000:0000 is Turbo C's `c0` startup.
- 170 of its 200 functions have a BP frame, and 402 calls are followed by caller cleanup (C convention, not Pascal).
- `main` is at 1000:0868.

**It is compact model, built with `tcc -c -mc -O -Z` [V]:** near code, far data. Three application functions were written in C and recompiled with TCC.EXE under DOSBox, and they matched byte for byte apart from relocated bytes:

- 1000:2516 is `fwrite(&c, 1, 1, fp)`.
- 1000:2532 is `fwrite(&w, 2, 1, fp)`.
- 1000:1D8E is a `qsort` comparator, `strcmp((*a)->name, (*b)->name)` with `name` at offset 6.

The fwrite pair needs `-Z`, the comparator needs `-O`, and both need `-mc`. Whether `-G` was used is still open. The callees' identities (`fwrite`, `strcmp`) are **[I]** until their relocations are checked.

So TLIB can be reconstructed exactly as TCC is, with the existing tools: `recon/tools/objcmp.py` already takes `--exe=TLIB.EXE`. Roughly the application code is 1000:01BF up to the start of the linked run-time library, and DGROUP is `CODE_1` (166D:0000, 4 KB, mislabelled as code by Ghidra).
