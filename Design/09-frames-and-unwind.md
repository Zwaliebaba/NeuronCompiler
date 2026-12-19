# 09 — Frames and unwind data

How a function's stack frame is laid out, how its prologue and epilogue are built, and how its `.pdata` and `.xdata` records are derived from the same plan, so that the code and the unwind data cannot disagree. The calling convention is in [07](07-windows-arm64-abi.md). `target/arm64/a64_frame.c` implements this document; Q-38 records the decision.

## §1 When a function has a frame

A function gets a frame if it calls, if the register allocator gave it a callee-saved register (`x19`–`x28`), or if it spills. Any other function is a leaf without a frame: it never moves `sp`, never writes `x19`–`x30`, and has no `.pdata` entry. The unwinder treats a function without `.pdata` as such a leaf and takes the return address from `x30`, which is exactly right for it.

## §2 Layout

Every frame is chained, in the shape the packed unwind format calls `CR = 11`:

```
caller's sp ->  x19 ... x(18+n)       saveBytes  = align16(8n)
                spill slots           [x29, #16 + 8k]
x29 -------->   x29, x30              localBytes = align16(16 + 8 * slots)
                outgoing arguments    outBytes   = largest call's need, align16
sp --------->
```

The callee-saved registers are always a run from `x19`, because the allocator tries them in order and saves the run up to the highest it used. The prologue stores them first, allocating `saveBytes` with the first store (`str x19, [sp, #-16]!` for one register, `stp x19, x20, [sp, #-saveBytes]!` and `stp`/`str` at positive offsets for more). It then allocates the local area together with the frame record: `stp x29, x30, [sp, #-localBytes]!` when `localBytes` is at most 496, and `sub sp, sp, #localBytes` then `stp x29, x30, [sp]` above that (512 itself is raised to 528, because `ldp`'s post-index cannot reach 512). Then `mov x29, sp`, and `sub sp, sp, #outBytes` if any call passes stack arguments. The epilogue is the prologue in reverse, instruction for instruction, preceded by `mov sp, x29` when there is an outgoing area, and every function has exactly one epilogue, at its end, followed by `ret`.

A frame of 4096 bytes or more would need stack probes (`__chkstk`), which are not implemented. Such a function is reported as NC2031 and no object is written. The ninth and later incoming arguments must also be in reach of a scaled load from `x29`, which the same limit guarantees.

## §3 Stack slots

Spill slot `k` is at `[x29, #16 + 8k]`, above the frame record and below the saved registers, and is addressed with a scaled `ldr`/`str` from `x29`. Incoming argument `i ≥ 8` is at `[x29, #saveBytes + localBytes + 8(i - 8)]`, or at `[sp, #8(i - 8)]` in a leaf without a frame. Instruction selection emits these loads with a placeholder base and byte offset, and `A64FinishFrame` rewrites them once the layout is known. Outgoing stack arguments are stored at `[sp, #8(j - 8)]`, which is the bottom of the frame because `sp` does not move inside the body.

## §4 Unwind data

Each function with a frame has one `.pdata` entry: its start, by an `IMAGE_REL_ARM64_ADDR32NB` relocation to its symbol, and a second word.

- **Packed** (`Flag = 1`), when there is no outgoing area and the function is at most 2047 instructions: `RegI = n`, `CR = 11`, `FrameSize = (saveBytes + localBytes) / 16`, and the length in instructions. The prologue and epilogue above are exactly the canonical sequences the packed format implies.
- **Full**, otherwise: the second word is the RVA of a record in `.xdata`, by an `ADDR32NB` relocation to the `.xdata` section symbol with the record's offset stored in place. The record uses `E = 1` with one epilogue at the end, as LLVM emits it. The prologue's codes, in reverse order of the instructions, are `alloc_s`/`alloc_m` for the outgoing area, `set_fp`, then `save_fplr_x` (or `alloc_m` and `save_fplr` for the long form), then the saved registers (`save_reg_x`, `save_r19r20_x`, `save_regp`, `save_reg`), then `end`. The epilogue's codes are the same list from `set_fp` on, which stands for `mov sp, x29`. The code bytes are padded to a word with `nop` (`E3`). LLVM writes runs of `save_regp` as `save_next`; `ncc` does not, and both describe the same frame.

The packed words and records were checked against LLVM 18's for 880 frame shapes: 0–10 saved registers, eight spill counts from 0 to 200 including both sides of the 496/512 boundary, five outgoing areas from 0 to 1024 bytes and two body lengths. `llvm-mc` assembled the same prologue and epilogue with LLVM's `.seh_*` directives, and its `.pdata` and `.xdata` were compared with a transliteration of `a64_frame.c`. They agree in every shape once LLVM's `save_next` is taken into account. The listing shows each function's unwind data as a comment in the first column, `// unwind f: frame 16 bytes, packed 00e00019`, which `ncc-listing-diff` ignores.

## §5 Verification

Three checks, from the most specific to the most realistic ([14](14-testing-strategy.md)):

1. Unit tests check the instruction sequences, the packed words and the `.xdata` records of chosen shapes against LLVM-derived values.
2. `ncc-uwcheck` (`src/tools/uwcheck.c`) loads an `ncc` object, lays out its sections, applies the `.pdata` relocations and emulates every function instruction by instruction on a scratch stack. Before each instruction of a function with `.pdata`, it calls `RtlVirtualUnwind` on the emulated state and requires the caller's `sp`, return address, `x29` and `x19`–`x28` back exactly. At the `ret`, every function must have restored them. It runs on every acceptance object in `build.cmd test-link` and `tests/windows/accept.cmd`. With `--self-test` it then corrupts each function's unwind data in turn (FrameSize in a packed word; in a record, the code after `set_fp`, which sizes the frame record's allocation) and requires every corruption to be reported; `build.cmd test-link` runs that on the calls input, so the check is known to be able to fail. A record's first code, the outgoing area's allocation, is deliberately not the one corrupted: `set_fp` restores `sp` from `x29` before the unwinder needs that size, so no unwind at any instruction depends on it, and a wrong value there is harmless and undetectable. It is the one tool that includes `windows.h` (`AGENTS.md` §2).
3. At run time, `tests/accept/calls_driver.c` walks its own stack with `RtlCaptureStackBackTrace` from inside a call made by two nested `ncc` functions and requires `RtlLookupFunctionEntry` to find both of them and `main`, in order.

## §6 Not yet implemented

Stack probes and frames of 4096 bytes or more, deferred by the owner to M6, where arrays and structures make large frames common; more than one epilogue, floating-point callee-saved registers (`d8`–`d15`), dynamic allocation (`alloca`, VLAs), structured exception handling and the `.xdata` exception-handler fields.
