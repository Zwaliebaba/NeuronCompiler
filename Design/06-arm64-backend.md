# 06 — ARM64 back end

The back end turns a verified NIR function into encoded AArch64 instructions and the matching listing. It never sees the AST.

## §1 Instruction table

`target/arm64/arm64.def` is the single source of opcodes: one row per instruction form, giving the opcode id (LLVM's spelling, `AGENTS.md` R4), the fixed encoding bits, the operand form and the mnemonic. The enum `A64Op`, the encoder and the printer are all expanded from it.

## §2 Machine IR

A `A64Insn` is an opcode and up to four register operands, an immediate and a condition. Registers are `u32`: 0–31 are physical (31 is `xzr`/`sp` by operand form), 64 and above are virtual. Width is part of the opcode (`ADDWrs` vs `ADDXrs`).

## §3 Instruction selection

Selection walks the blocks in layout order, starting each but the entry with a `Label` pseudo-instruction, and emits one or more instructions per live NIR value. Every value that needs a register gets its virtual register before any is selected, because a phi's argument may be selected after the copy that reads it. A phi is implemented by copies at the end of each predecessor, which `NirFinish` guarantees has one successor. The copies on one edge are a parallel assignment: when one phi's argument is another phi of the same block, every argument goes through a temporary first. A `Jump` to the next block is omitted. A `Branch` falls through to whichever successor is next, and inverts its condition to do so. A comparison used only by the branch that ends its block is folded into it, as `cbz`/`cbnz` against zero or `cmp` then `b.cond`; any other condition is tested with `cbz`/`cbnz`. A multiply folds into an add or subtract only within one block. It folds a single-use multiply into `madd`/`msub`, uses the 12-bit immediate forms of `add`, `sub` and `cmp`, the immediate forms of shifts, and the zero register for a constant 0. Remainder is `udiv`/`sdiv` then `msub`. Comparisons are `cmp` then `cset`; `Select` is `cmp` against zero then `csel`. Constants are built with `movz`/`movn` and `movk`.

Parameters 0–7 arrive in `x0`–`x7`; later parameters are loaded from the caller's outgoing area, at an offset that the frame fixes once it is known ([09](09-frames-and-unwind.md) §3). Narrow parameters are re-extended on entry, because the ABI leaves their upper bits unspecified. The return value goes to `x0`. A call is selected as [07](07-windows-arm64-abi.md) §3 describes: arguments first, then the stack stores, the register copies and `bl`, then a copy of `x0` into the result.

## §4 Register allocation

A function is allocated by linear scan over `x0`–`x15` and then `x19`–`x28` (Q-39). Liveness across blocks comes from the blocks the `Label` instructions delimit and the usual backward dataflow over them. A virtual register's interval is the hull of its writes, its reads, and the starts and ends of the blocks it is live into and out of (Q-42). A phi's register is written in every predecessor, so it has several writes. `x16`–`x18` are never used (`x18` is reserved by the platform). The registers the ABI fixes are fixed live ranges: a parameter's register until the parameter is copied, an argument register from its copy to the `bl`, and `x0`–`x15` at every `bl`, which keeps a value live across a call in `x19`–`x28` or a spill slot. Each copy prefers its source's register, so most copies vanish; the returned value prefers `x0`. A move whose source and destination match is deleted. When no register is free, the interval that ends furthest away is spilled to a slot in the frame and its uses and definitions are rewritten through temporaries, which are never spilled, and the scan runs again. The frame is then laid out from the registers and slots used ([09](09-frames-and-unwind.md)).

## §5 Encoding and listing

The encoder checks every field range with `NC_ASSERT` and writes little-endian 32-bit words. The listing prints the same instruction stream in LLVM's syntax, including LLVM's preferred aliases (`mov`, `mul`, `cmp`, `cset`, `neg`, `mvn`, `sxtb`, `lsl`, and `mov` to and from `sp`), so that it can be compared with `llvm-objdump` text. A `bl` prints its callee's name where `llvm-objdump` prints the relocated target. A branch prints the label of its target block, `.LBB<n>_<b>`, where `n` is the function's position in the unit and `b` its block number, and the listing prints those labels before the instructions they mark. `llvm-objdump` prints an address instead, so `ncc-listing-diff` compares only the mnemonic and the encoding of `bl`, `b`, `b.cond`, `cbz` and `cbnz`. Branch offsets are resolved when the frame is finished, after the prologue is in place and the labels are removed. A conditional branch reaches ±1 MiB, which no function comes near yet; a larger function fails an assertion rather than being miscompiled, until branch relaxation is needed.

## §6 Not yet implemented

Memory operations, floating point, live-range splitting (an interval is one hull, however much of it is a hole), branch relaxation, jump tables for `switch`, and optimization passes.
