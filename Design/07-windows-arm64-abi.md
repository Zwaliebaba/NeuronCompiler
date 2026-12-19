# 07 — Windows ARM64 ABI

The subset of the Microsoft ARM64 calling convention that `ncc` implements, and what it leaves for later. The reference is Microsoft's *Overview of ARM64 ABI conventions*; where this document and that one differ, that one wins and this one has a defect. Frames, stack slots and unwind data are in [09](09-frames-and-unwind.md).

## §1 Registers

| Registers | Role | Use in `ncc` |
|---|---|---|
| `x0`–`x7` | Arguments and result | Allocated; fixed at a call and at entry |
| `x8`–`x15` | Caller-saved scratch | Allocated; clobbered by every call |
| `x16`, `x17` | Intra-procedure-call scratch (veneers, `__chkstk`) | Never allocated |
| `x18` | Reserved by the platform (TEB) | Never touched |
| `x19`–`x28` | Callee-saved | Allocated after `x0`–`x15`; saved by the frame ([09](09-frames-and-unwind.md) §2) |
| `x29`, `x30` | Frame pointer, link register | Frame record only |
| `sp` | Stack pointer, 16-byte aligned at every call | Moved by the prologue and epilogue only |

`x8` is also the indirect-result register for a returned aggregate; aggregates arrive with M6 ([15](15-roadmap.md)) and until then it is ordinary scratch. The floating-point and SIMD registers are not used yet.

## §2 Arguments and results

Integer arguments 0–7 travel in `x0`–`x7`. Argument 8 and later travel in consecutive 8-byte slots at the caller's `sp`, argument 8 at `[sp]`, whatever their width. A result travels in `x0`.

Only the bits of an argument or result's own width are defined: the ABI leaves the bits above a `char`, `short` or `int` unspecified, in a register and in a stack slot. Both sides therefore re-extend. A callee sign- or zero-extends a narrow parameter on entry, and a caller sign- or zero-extends a narrow result after the call, because the other side may be MSVC, which need not extend. A stack argument narrower than 64 bits is stored with `str w` into the low half of its 8-byte slot.

## §3 Calls

A call evaluates every argument first, in order, then stores the stack arguments into the outgoing area at `sp`, then copies the register arguments into `x0`–`x7`, then branches with `bl`. Nothing is evaluated between the copies and the branch, so the copies cannot be clobbered. The register allocator sees the call as reading `x0`…`x(n-1)` and writing `x0`–`x15`, which keeps a value live across a call out of the caller-saved registers ([06](06-arm64-backend.md) §4).

The callee is named by symbol. `bl` carries an `IMAGE_REL_ARM64_BRANCH26` relocation; a callee not defined in the translation unit is an undefined external symbol ([08](08-coff-object-writer.md) §3). The outgoing area is the largest that any call in the function needs, rounded up to 16 bytes, and is allocated once by the prologue.

Calling a function through a pointer, variadic calls and arguments or results that are aggregates or floating point are not implemented yet (M6).

## §4 Checking it

The ABI is checked behaviorally in both directions with MSVC: `tests/accept/calls.c` is compiled by `ncc`, `tests/accept/calls_driver.c` by `cl.exe`, and each calls the other with register and stack arguments, narrow results whose upper bits are deliberately not an extension, `void` calls and values kept across calls ([14](14-testing-strategy.md)).
