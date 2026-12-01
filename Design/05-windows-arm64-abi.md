# 05 — Windows ARM64 ABI

The reference is Microsoft's *Overview of ARM64 ABI conventions* (learn.microsoft.com/cpp/build/arm64-windows-abi-conventions) and *ARM64 exception handling*. Where they are silent, the behavior of `cl` and of `clang --target=aarch64-pc-windows-msvc` is the reference, and the ABI tests (08 §4) check `ncc` against both.

## 1. Data model

| Type | Size | Alignment | Notes |
|------|------|-----------|-------|
| `char` | 1 | 1 | signed, as with `cl` (`/J` is not supported) |
| `short` | 2 | 2 | |
| `int`, `long` | 4 | 4 | LLP64: `long` stays 32-bit |
| `long long`, pointers | 8 | 8 | |
| `float`, `double` | 4, 8 | 4, 8 | |
| `long double` | 8 | 8 | same as `double` |
| `_Bool` | 1 | 1 | |
| `wchar_t` | 2 | 2 | `unsigned short`, UTF-16 |
| `size_t`, `ptrdiff_t`, `intptr_t` | 8 | 8 | `unsigned long long`, `long long` |

The machine is little-endian and handles misaligned accesses to normal memory.

## 2. Registers

| Registers | Role |
|-----------|------|
| `x0`–`x7` | arguments and results; caller-saved |
| `x8` | address of a returned structure; caller-saved |
| `x9`–`x15` | caller-saved: `ncc`'s expression temporaries |
| `x16`, `x17` | caller-saved and clobbered by linker veneers; `ncc` uses them only inside fixed sequences, never across a call or branch |
| `x18` | the TEB pointer; never written |
| `x19`–`x28` | callee-saved: `ncc`'s register variables |
| `x29` | frame pointer, always maintained |
| `x30` | link register |
| `v0`–`v7` | floating-point arguments and results; caller-saved |
| `v8`–`v15` | low 64 bits callee-saved: `ncc`'s floating-point register variables |
| `v16`–`v31` | caller-saved: floating-point temporaries |

## 3. Calls

Arguments are assigned in order:

- integers and pointers to the next of `x0`–`x7`;
- `float` and `double` to the next of `v0`–`v7`;
- a homogeneous floating-point aggregate (a struct of two to four members that are all `float` or all `double`) to consecutive `v` registers if enough are left, otherwise to the stack;
- other structures of up to 16 bytes to one or two consecutive `x` registers if enough are left, otherwise to the stack;
- structures larger than 16 bytes are copied by the caller and passed as a pointer to the copy;
- anything that does not fit goes to the stack in 8-byte slots, at `[sp]` upwards at the call.

**Variadic functions are different.** For the variable arguments, and for every argument of a variadic function, floating-point registers are not used and aggregates get no special treatment. Arguments are laid out as if on a stack whose first 64 bytes are loaded into `x0`–`x7`. A `double` passed to `printf` therefore goes in an `x` register. A variadic function stores `x0`–`x7` into a 64-byte area directly below its incoming stack arguments, so all its arguments are contiguous, and `va_list` is a plain `char*` that walks them.

**Results** are returned in `x0`, or `v0` for floating point. A homogeneous floating-point aggregate goes in `v0`–`v3`, other structures of up to 8 bytes in `x0` and up to 16 bytes in `x0` and `x1`. Larger structures are returned through memory: the caller passes the address in `x8`.

Arguments are evaluated left to right. C leaves the order unspecified; fixing it makes the output easier to follow and easier to compare.

## 4. Unwind requirement

Windows unwinds the stack for exceptions, debuggers, profilers and the UCRT's `longjmp`, using the `.pdata` and `.xdata` tables. A function without correct tables breaks all four, so every function that has a frame gets unwind data. `ncc` writes it as assembler directives (06 §6) and the assembler encodes it.

Leaf functions that use no stack, save no registers and do not change `sp` need no unwind data and get none.

## 5. Frame layout

The frame is chosen from a small set of **canonical shapes**, each of which has a direct description in Windows unwind codes. A prologue that is not one of these shapes is never emitted. From high to low addresses:

```text
        +--------------------------------+  caller's sp, 16-byte aligned
        | incoming stack arguments       |
        +--------------------------------+
        | home area x0-x7 (variadic)     |  64 bytes
        | saved x19-x28 (pairs)          |
        | saved d8-d15 (pairs)           |
        +--------------------------------+
        | locals and spill slots         |
        | saved x29, x30                 |  <- x29
        +--------------------------------+
        | outgoing stack arguments       |  <- sp (only if a call needs them)
        +--------------------------------+
```

The common shape:

```asm
    stp     x19, x20, [sp, #-32]!
    .seh_save_regp_x x19, 32
    stp     x21, x22, [sp, #16]
    .seh_save_regp x21, 16
    stp     x29, x30, [sp, #-48]!
    .seh_save_fplr_x 48
    mov     x29, sp
    .seh_set_fp
    .seh_endprologue
```

The epilogue is the mirror image, between `.seh_startepilogue` and `.seh_endepilogue`. Rules:

- The stack pointer stays 16-byte aligned.
- `x29` always points at the saved `x29`/`x30` pair, so the frame chain is valid at every optimization level.
- Frames of 4 KB or more probe the stack: `mov x15, #(size / 16)`, `bl __chkstk`, `sub sp, sp, x15, lsl #4`. `__chkstk` comes from the CRT libraries.
- A function returns through one epilogue; `return` statements jump to it. Duplicating the epilogue at each return is a phase-5 option.

## 6. Thread-local storage

`_Thread_local` objects are placed in `.tls$` and accessed through the TEB: load the thread's TLS array from `x18`, index it with the module's `_tls_index`, and add the object's offset within the TLS section (`:secrel_hi12:` and `:secrel_lo12:`). The sequence is copied from `cl` output and checked by an execution test.
