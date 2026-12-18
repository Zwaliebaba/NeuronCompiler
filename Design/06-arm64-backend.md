# 06 — ARM64 back end

The back end turns a verified NIR function into encoded AArch64 instructions and the matching listing. It never sees the AST.

## §1 Instruction table

`target/arm64/arm64.def` is the single source of opcodes: one row per instruction form, giving the opcode id (LLVM's spelling, `AGENTS.md` R4), the fixed encoding bits, the operand form and the mnemonic. The enum `A64Op`, the encoder and the printer are all expanded from it.

## §2 Machine IR

A `A64Insn` is an opcode and up to four register operands, an immediate and a condition. Registers are `u32`: 0–31 are physical (31 is `xzr`/`sp` by operand form), 64 and above are virtual. Width is part of the opcode (`ADDWrs` vs `ADDXrs`).

## §3 Instruction selection

Selection walks the block in order and emits one or more instructions per NIR value. It folds a single-use multiply into `madd`/`msub`, uses the 12-bit immediate forms of `add`, `sub` and `cmp`, the immediate forms of shifts, and the zero register for a constant 0. Remainder is `udiv`/`sdiv` then `msub`. Comparisons are `cmp` then `cset`; `Select` is `cmp` against zero then `csel`. Constants are built with `movz`/`movn` and `movk`.

Parameters 0–7 arrive in `x0`–`x7`; later parameters are loaded from the caller's outgoing area at `[sp, #8 * (index - 8)]`, which is valid because a first-slice function never moves `sp`. Narrow parameters are re-extended on entry, because the ABI leaves their upper bits unspecified. The return value goes to `x0`.

## §4 Register allocation

The first slice allocates a single block by linear scan over `x0`–`x15`. `x16`–`x18` are never used (`x18` is reserved by the platform), and `x19`–`x28` need a frame. A parameter's register is held until the parameter is copied, and each copy prefers its own register, so the copies vanish; the returned value prefers `x0`. A move whose source and destination match is deleted. If the 16 registers are not enough, the function is reported as NC2030 rather than spilled: spilling needs a frame and unwind data ([15](15-roadmap.md)).

## §5 Encoding and listing

The encoder checks every field range with `NC_ASSERT` and writes little-endian 32-bit words. The listing prints the same instruction stream in LLVM's syntax, including LLVM's preferred aliases (`mov`, `mul`, `cmp`, `cset`, `neg`, `mvn`, `sxtb`, `lsl`), so that it can be compared with `llvm-objdump` text.

## §6 Not yet implemented

Frames, callee-saved registers, spilling, calls, `.pdata`/`.xdata` unwind records ([09], to be written), memory operations, floating point and optimization passes.
