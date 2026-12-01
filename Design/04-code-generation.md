# 04 — Code generation

Code generation turns one function's buffer of typed trees into a list of ARM64 instructions. It is the Turbo C design adapted to a register-rich, fixed-width machine: per-function buffering, a jump optimizer over the buffered statements, register variables chosen from use counts, a tree-walking expression generator with a small allocator, register value tracking, and branch relaxation over a per-function instruction buffer.

## 1. The function buffer

While a function is parsed, its body becomes a doubly linked list of statements in the function arena:

| Statement | Contents |
|-----------|----------|
| `Expr` | a tree evaluated for its effect |
| `CondJump` | a condition tree, a sense (jump if true or false) and a target label |
| `Jump` | a target label |
| `Label` | a label with its count of users |
| `Switch` | a selector tree, a sorted case table and a default label |
| `Return` | an optional value tree |
| `ScopeBegin`, `ScopeEnd` | the boundaries of a block, for local variables in debug output |
| `Line` | a source line marker |

Each local variable also records a **use count weighted by loop depth**: a use inside one loop counts 8, inside two loops 64, capped. TCC kept the same kind of weight (`loop_weight_enter`/`loop_weight_leave`). The counts are known before any code is generated, because the whole function is buffered.

## 2. Jump optimizer

The jump optimizer rewrites the statement list until nothing changes:

- a jump to a jump is retargeted to the final target;
- a jump or conditional jump to the next statement is deleted;
- a conditional jump over an unconditional jump becomes the inverted conditional jump;
- statements after an unconditional jump, up to the next label that is used, are deleted;
- labels with no users are deleted;
- identical statement tails ending in the same jump or return are merged (cross-jumping).

Turbo C's `optimize_jumps` does the same set. The DOSBox experiments showed the result: `je @2 / @2: jmp @1` becomes `je @1`, and the jump to the epilogue after the last statement disappears. The optimizer runs at `-O1`, the default (Q-06). `-O0` turns it off so that the code follows the source line by line in a debugger.

## 3. Register variables

Before code generation, scalar locals and parameters whose address is never taken are ranked by weighted use count. The best ones get callee-saved registers: up to ten integer variables in `x19`–`x28` and up to eight floating-point variables in `d8`–`d15`. The rest live in stack slots. A variable that lives in a register lives there for the whole function; there is no live-range splitting.

This is Turbo C's automatic `SI`/`DI` register variables, with ten registers instead of two. Leaf functions with few variables can instead put them in caller-saved registers, which saves the prologue stores; that is a phase-5 refinement.

## 4. Expression code generation

The generator walks a tree bottom-up and produces a value in a register. The register class is integer (`x`/`w`) or floating point (`d`/`s`).

**Evaluation order and registers.** Before generating a tree, each node gets a Sethi–Ullman number, the number of registers its subtree needs. The operand that needs more is generated first, which keeps the number of live temporaries at the minimum. Temporaries come from the caller-saved registers that are not argument registers: `x9`–`x15` for integers and `v16`–`v31` for floating point. When an argument register is free it can be used as well. If a temporary is needed and none is free, the least recently used one is stored to a spill slot in the frame and reloaded when its value is next needed. Turbo C's `get_reg` and `spill_lru_register` work the same way.

**Calls inside expressions.** Temporaries do not survive a call. Before a call, the generator stores any live temporaries to spill slots; after the call, it reloads them when they are next used. Arguments are evaluated into temporaries, then moved into `x0`–`x7` and `v0`–`v7` (or stored to the outgoing-argument area) just before the `bl`. Nested calls are evaluated before the outer call's register arguments are set up.

**Instruction selection** is done by matching small patterns while walking the tree:

| Tree | Instruction |
|------|-------------|
| `*(p + i*8)`, `*(p + 16)` | `ldr x0, [x1, x2, lsl #3]`, `ldr x0, [x1, #16]` |
| `a + (b << 3)` | `add x0, x1, x2, lsl #3` |
| `a + b*c` | `madd` |
| `if (x == 0)`, `if (x != 0)` | `cbz`, `cbnz` |
| `if (x & (1 << k))` | `tbnz` |
| `if (a < b)` | `cmp` + `b.lt` |
| `c ? x : y` with simple operands | `cmp` + `csel` |
| `(x >> k) & mask` | `ubfx` |
| constants | `mov`/`movz` + `movk` sequence, or `orr` with a logical immediate |
| bit-field load and store | `ubfx`/`sbfx` and `bfi` |

The generator emits only instructions of known size (06 §2). Every constant is materialized by `ncc` itself.

**Conditions.** A condition tree is generated in *branch mode*: `&&`, `||` and `!` become jumps without ever producing a 0 or 1, and comparisons become `cmp` followed by `b.cond`. A condition used as a value is materialized with `cset`.

**No runtime helpers for arithmetic.** ARM64 has division, 64-bit multiplication and floating-point conversions, so there is nothing like Turbo C's `LXMUL@` and `F_LDIV@`. The remaining library calls are `memcpy` and `memset` for large structure copies and initializers, and `__chkstk` for large frames (05 §5).

## 5. Register value tracking

Within a basic block, the generator remembers what each register holds: a constant, the value of a local variable's stack slot, or the address of a global. When a value it needs is already in a register, it reuses that register instead of loading again. The record is cleared at labels and calls. A store through a pointer clears every remembered stack slot whose address has been taken, and every global. Turbo C has the same mechanism behind `-Z` (`regtrack`); the experiments showed it turning `xor si,si` into `mov si,di`. In `ncc` it is on at `-O1`.

## 6. `switch`

A `switch` with at least four cases whose density (cases ÷ range) is at least 40% becomes a jump table placed directly after the function body, holding 32-bit offsets relative to the table:

```asm
    sub     w9, w0, #LOW
    cmp     w9, #(HIGH - LOW)
    b.hi    .Ldefault
    adr     x10, .Ljt
    ldrsw   x11, [x10, w9, uxtw #2]
    add     x10, x10, x11
    br      x10
```

Sparse switches become a binary search over the sorted cases. Fewer than four cases become a chain of compares. Turbo C makes the same choice between a jump table and a compare chain.

## 7. The instruction buffer

Generated instructions go into a per-function array of `MInsn` records, not straight to the output:

```c
typedef struct MInsn
{
  A64Op op;        // from arm64.def, or a pseudo: label, line, scope
  u8 numOperands;
  u8 cond;         // condition code for b.cond, csel, cset
  MOperand operands[4]; // register, immediate, symbol+offset, label, frame slot
  u32 srcLoc;
} MInsn;
```

The instruction table `arm64.def` lists every instruction `ncc` emits, once, with its operand kinds and its assembly syntax. The opcode enumeration and the printer are both generated from it by X-macro expansion.

Frame slots are symbolic until the frame is laid out. A spill slot or local is `[frame slot n]` in the buffer and becomes `[sp, #offset]` or `[x29, #offset]` once the frame size is known.

## 8. After the function is generated

The rest of the pipeline works on the buffer alone:

1. **Peephole pass.** Remove `mov x0, x0`. Turn a load of a slot just stored from the same register into nothing, or into a move from another register. Turn two adjacent loads or stores of consecutive slots into `ldp`/`stp`. Drop a `cmp x0, #0` after an instruction that already set the flags for `x0`.
2. **Frame layout** (05 §5). The frame is laid out now, once the callee-saved registers used, the spill slots and the largest outgoing-argument area are known. Frame slots become offsets, and the prologue, epilogues and unwind directives are inserted.
3. **Branch relaxation.** Every instruction is 4 bytes, so offsets are exact. A conditional branch (`b.cond`, `cbz`, `cbnz`: ±1 MiB) or a test branch (`tbz`, `tbnz`: ±32 KiB) whose target is out of range is replaced by the inverted branch over an unconditional `b`. Offsets are recomputed until nothing changes; offsets only grow, so the loop ends. Turbo C does the 8086 version of this (an inverted short `jg` over a near `jmp`) in a streaming queue with minimum and maximum sizes. `ncc` has the whole function and exact sizes, so it uses a simple fixed-point loop instead. A branch to the next instruction is deleted.
4. **Writing** (06). The buffer is printed, then the function arena is released.
