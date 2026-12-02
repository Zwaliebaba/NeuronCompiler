# Rebuilding TCC's C source by matching recompilation

The goal is C source that the original TCC.EXE compiles back into **the same bytes** as TCC.EXE. Proof is mechanical, not a judgement call: rebuild a module, then compare it with the binary. Tags are as in [01-pipeline.md](01-pipeline.md); everything below is **[V]** unless marked otherwise.

## Status

**All 46 compiler modules are rebuilt.** Each one compiles with the original TCC.EXE (`tcc -c -ml -p -O -Z -G -d`) to code that is identical to TCC.EXE: 139,936 bytes in all, 0 bytes different. The 27 modules with initialized data also match there, 13,365 bytes of `_DATA`, 0 different. Every one of the 8,674 relocations points at the same function or global (plus addend) as in TCC.EXE. The two that `fixcheck` lists as "unnamed" are `main`'s segment fixups to the `INT 18h` dispatcher at 1000:00C8, and they are correct.

Check it with `sh recon/tools/verify.sh` (all modules, exit 0), then `tcc_fixcheck.py` in Ghidra on each `recon/dos/<module>.fix.json`.

| Module | Segment | Code bytes | Data | Relocations |
|---|---|---|---|---|
| [`statinit`](../recon/src/statinit.c) | 102e | 507 | none | 52 |
| [`insn`](../recon/src/insn.c) | 104e | 4173 | 504 bytes at 3420:0020 | 286 |
| [`symbol`](../recon/src/symbol.c) | 1153 | 2974 | none | 75 |
| [`frame`](../recon/src/frame.c) | 120d | 3223 | 10 bytes at 3420:0228 | 206 |
| [`asmstmt`](../recon/src/asmstmt.c) | 12d6 | 2376 | 2068 bytes at 3420:02FC | 294 |
| [`asmout`](../recon/src/asmout.c) | 136b | 6302 | 1820 bytes at 3420:0B10 | 583 |
| [`operand`](../recon/src/operand.c) | 14f5 | 8838 | 1993 bytes at 3420:122C | 339 |
| [`intrin`](../recon/src/intrin.c) | 171d | 1490 | 130 bytes at 3420:19F6 | 59 |
| [`objout`](../recon/src/objout.c) | 177a | 4466 | 389 bytes at 3420:1A78 | 365 |
| [`omf`](../recon/src/omf.c) | 1891 | 8860 | 162 bytes at 3420:1BFE | 533 |
| [`genexpr`](../recon/src/genexpr.c) | 1abb | 14085 | 1477 bytes at 3420:1CA0 | 719 |
| [`predef`](../recon/src/predef.c) | 1e2b | 1340 | 387 bytes at 3420:2268 | 202 |
| [`memory`](../recon/src/memory.c) | 1e7f | 1450 | 14 bytes at 3420:23EC | 105 |
| [`ftime`](../recon/src/ftime.c) | 1eda | 47 | none | 1 |
| [`options`](../recon/src/options.c) | 1edd | 2522 | 359 bytes at 3420:23FA | 196 |
| [`main`](../recon/src/main.c) | 1f7a | 4115 | 2165 bytes at 3420:2562 | 308 |
| [`strlit`](../recon/src/strlit.c) | 207b | 244 | none | 6 |
| [`message`](../recon/src/message.c) | 208b | 457 | 17 bytes at 3420:2DD8 | 52 |
| [`jumpopt`](../recon/src/jumpopt.c) | 20a7 | 4164 | none | 67 |
| [`regalloc`](../recon/src/regalloc.c) | 21ab | 1645 | none | 72 |
| [`genstmt`](../recon/src/genstmt.c) | 2212 | 3357 | 90 bytes at 3420:2DEA | 133 |
| [`codeq`](../recon/src/codeq.c) | 22e4 | 1687 | none | 106 |
| [`labels`](../recon/src/labels.c) | 234d | 438 | none | 19 |
| [`tags`](../recon/src/tags.c) | 2369 | 1818 | none | 40 |
| [`lower`](../recon/src/lower.c) | 23da | 2951 | 13 bytes at 3420:2E4A | 161 |
| [`expand`](../recon/src/expand.c) | 2493 | 657 | 35 bytes at 3420:2E58 | 26 |
| [`macro`](../recon/src/macro.c) | 24bc | 656 | none | 17 |
| [`pp`](../recon/src/pp.c) | 24e5 | 3204 | 191 bytes at 3420:2E7C | 283 |
| [`ppinput`](../recon/src/ppinput.c) | 25ad | 528 | none | 53 |
| [`source`](../recon/src/source.c) | 25ce | 2112 | 18 bytes at 3420:2F3C | 163 |
| [`ident`](../recon/src/ident.c) | 2652 | 349 | none | 13 |
| [`types`](../recon/src/types.c) | 2668 | 2175 | 143 bytes at 3420:2F4E | 57 |
| [`structgn`](../recon/src/structgn.c) | 26f0 | 1382 | 22 bytes at 3420:2FDE | 64 |
| [`tree`](../recon/src/tree.c) | 2746 | 2190 | none | 36 |
| [`decl`](../recon/src/decl.c) | 27cf | 4581 | none | 395 |
| [`lex`](../recon/src/lex.c) | 28ee | 5133 | 950 bytes at 3420:2FFE | 690 |
| [`initzr`](../recon/src/initzr.c) | 2a2e | 2162 | none | 139 |
| [`declartr`](../recon/src/declartr.c) | 2ab5 | 2385 | none | 151 |
| [`compile`](../recon/src/compile.c) | 2b4b | 795 | none | 85 |
| [`branch`](../recon/src/branch.c) | 2b7c | 2927 | 6 bytes at 3420:499A | 174 |
| [`outfile`](../recon/src/outfile.c) | 2c33 | 194 | none | 32 |
| [`stmt`](../recon/src/stmt.c) | 2c3f | 3817 | 56 bytes at 3420:49A2 | 314 |
| [`call`](../recon/src/call.c) | 2d2e | 1818 | none | 106 |
| [`fold`](../recon/src/fold.c) | 2d9f | 5465 | 2 bytes at 3420:49DA | 234 |
| [`expr`](../recon/src/expr.c) | 2ef5 | 3212 | 96 bytes at 3420:49DC | 206 |
| [`check`](../recon/src/check.c) | 2fbe | 10665 | 248 bytes at 3420:4A3C | 457 |

Segment order is link order. The run-time library (segments 1000, 101e and 3258 onwards) is Borland's and is not part of the compiler source. [`recon/modules.txt`](../recon/modules.txt) has each module's code start, code size, function count and data start.

## How TCC.EXE was built

`tcc -c -ml -p -O -Z -G -d`: large model, Pascal calling convention, jump optimization, register-load suppression, favouring speed, and merging duplicate strings. Six things show this:

- every call uses `RETF n` with no cleanup by the caller (Pascal);
- after a cdecl call the stack is restored with `inc sp` pairs instead of `pop cx`;
- registers are reused across statements (`mov bx,ax` where `les bx,[bp-4]` would otherwise appear);
- there are almost no jumps to the next instruction;
- plain `char` is signed (CBW everywhere);
- in a module's `_DATA` each string occurs once, and a string that is the tail of another (`"data"` in `"_data"`, `""` in the first NUL) shares its bytes. That is `-d`, found in `predef`, whose data matches only with it; it changes no code bytes.

There are no stack checks (`-N` off), no 186 instructions (`-1` off) and no floating point (`-f-`). All three modules match byte for byte with these flags.

TCC's private run-time library was compiled Pascal as well: `movmem(src, dest, n)`, `setmem`, `_creat`, `_write`, `_close`, `unlink`, `longjmp` and `vprintf` (Ghidra had called it `__vprinter`). Only variadic functions are cdecl: `printf`, `fatal`, `error` and `warning`.

## Tools

| Tool | What it does |
|---|---|
| `recon/tools/tccbuild.sh "<flags>" mod…` | copies `recon/src/<mod>.c` and every `recon/src/*.h` (as CRLF) and TCC.EXE into `recon/dos/`, and compiles under DOSBox 0.74-3 |
| `recon/tools/objcmp.py OBJ SEG:OFF [--data=OFF] [--fixups=JSON]` | compares the object's code segment (and optionally its `_DATA`) with TCC.EXE; bytes under relocations are masked and exported to JSON |
| `recon/tools/verify.sh [mod…]` | builds and compares every module in `recon/src`; the exit status is 0 only if everything matches |
| `ghidra_scripts/tcc_fixcheck.py` (in Ghidra) | checks every masked relocation against what the original uses at that address: the same function, the same global plus addend, the same offset in the module's own code or data |
| `ghidra_scripts/tcc_listing.py` (in Ghidra) | annotated disassembly of one segment: the starting point for writing a module |
| `ghidra_scripts/tcc_header.py` (in Ghidra) | `gen_header()` regenerates `recon/src/tccgen.h` (see *Shared declarations*) |
| `ghidra_scripts/tcc_export.py` (in Ghidra) | writes `recon/raw/<module>.c` (raw decompiler output, for reference only) |

A module counts as reconstructed when `verify.sh` reports 0 differences in its code (and its data, if it has any) and `tcc_fixcheck` reports 0 mismatches.

## Shared declarations

Every module starts with `#include "tcc.h"` and declares nothing else that is shared. The declarations are in two files:

- **`recon/src/tcc.h`, written by hand, holds verified declarations only.** Every type, global and prototype in it is used by a module that matches. A declaration moves here when the first matching module uses it, and is corrected if the match needs a change. It holds `Type`, `Node`, `Label`, `va_list`/`va_start`, `jmp_buf`, the private library's Pascal prototypes, and everything that `tree`, `outfile` and `message` define or call.
- **`recon/src/tccgen.h`, generated from Ghidra, holds provisional declarations for everything else.** That is all `/TCC` structs, enumerators as constants, the DGROUP globals and every far function. It is included at the end of `tcc.h` and skips any name that `tcc.h` declares.
  - It is regenerated by `tcc_header.py`. Never edit it by hand. Fix Ghidra and regenerate instead.
  - Struct bodies are emitted in dependency order, enum-typed fields as `char`/`int`, and 2-byte pointers as `near`.
  - TCC 2.0 compiles the pair without a warning. It uses about 87 KB of the compiler's memory, which leaves about 360 KB free.

**[V]** All three modules still match after the change: the same code bytes, the same `_DATA`, and fixcheck finds 36/36, 32/32 and 52/52 relocations correct.

## Rules for writing source that matches

These were learned from the three modules. Each was tested by compiling variants.

1. **One source file per code segment.** A module's code starts at its first function and ends where the next module's first function begins. The few bytes before the first function belong to the previous module, because segment bases are rounded down to a paragraph.
2. **Locals are laid out in reverse.** The *last* declared local gets the slot nearest BP. To reproduce a frame with `sym` at `[bp-4]` and `x` at `[bp-10h]`, declare `x` first and `sym` last.
3. **Register variables are chosen automatically.** With `-r`, which is on by default, TCC puts frequently used locals and parameters into SI/DI by itself. `tree.c` matches with or without `register`.
   - A parameter whose address is taken (for example by `va_start`) cannot live in a register. When the original keeps such a parameter in SI, the source copied it to a local (`int n = msgno;`), as `fatal` does.
4. **Helpers used only inside a module are `static ... near`** (near CALL, `RET n`). Calls to far functions in the same segment come out as `push cs; call near` without anything in the source.
5. **Pointer comparisons.** A far-pointer relational comparison compares offsets only. Comparing a near pointer with the end of a DGROUP array gives `cmp word ptr [p],imm` only with an explicit `(char near *)` cast. Without the cast TCC widens both sides to far.
6. **`if`/`else` versus `?:`.** Two stores with a jump between them means `if (…) a = x; else a = y;` was written. One store after the jump means `?:`.
7. **Chained assignments store right to left.** `l->user_next = l->user_prev = l;` stores `user_prev` first.
8. **Data.** A module's `_DATA` holds its initialized globals in declaration order, then its string literals. Each module's `_DATA` is word-aligned and follows the previous module's in link order. Uninitialized globals go to `_BSS`. Strings that one module uses but another defines (`"Error"`, `" in function %s"`) are extern arrays in that other module, not literals.
9. **`-Z` makes a return of a value already in AX free.** `out_create` ends with `out_handle = _creat(path, 0); out_ptr = out_buf; return out_handle;` and the `return` emits no code, because AX still holds `out_handle`. So a function whose last statement leaves the right value in AX may still have been written to return it. Look at the callers: if they test AX, the function returns `int`.
10. **Identical `return` sequences are merged (`-O` cross-jumping).** A `return x;` in the middle of a function often compiles to a bare `jmp` into an identical `return x;` further down, or into the function's final return. Write the `return` where the logic has it; don't try to reproduce the jump. Seen in `labels`, `ident` and `statinit`.
11. **Ints go into registers automatically; shorts don't.** TCC puts `int` locals and parameters into SI/DI even without `register`. A heavily used variable that stays in memory (`cmp word ptr [bp+6],…` again and again) was declared `short`, as in `ppinput`'s `pp_skip_to_eol(short c)`. `-r-` is not the answer, because it also disables explicit `register`.
12. **Loop shape tells the loop kind.** `for` and `while` put the test at the bottom, after an initial `jmp`. A test at the top with an unconditional jump back is a label, an `if` and a `goto` (`strlit`). `for (;;)` has no test at all.
13. **`x--; if (x < 0)` differs from `if (--x < 0)`.** The second uses the flags from `dec` directly. The first tests again with `or reg,reg`.
14. **A `char` parameter in a prototype is pushed without `cbw`.** Through an unprototyped function pointer the argument is promoted with `cbw` first. So the Backend slots were declared with prototypes (`emit_byte(char)`, `emit_word(int)`), which shows wherever bytes are pushed straight from memory.
15. **Inline `asm` means the module was built through TASM.** A function with `push ds`/`cld`/`cmpsb` and other instructions TCC never generates contains `asm` statements, and the source has `#pragma inline`. TCC then writes assembly and runs TASM on it. `tccbuild.sh` copies TASM.EXE (1.01) into the build directory for that; it encodes like the TASM Borland used, down to the `EB xx 90` it leaves when a forward `jmp` turns out short. Turbo C 2.0 doesn't allow labels inside `asm` statements, so inline jumps go to C labels (`compare: asm cmpsb` … `asm jnz differ`).
16. **Indexed arrays show up as constant elements.** `string_pool_first` and `data_size` are elements of per-segment arrays (`seg_first_block[SEG_STRING]`, `seg_size[SEG_DATA]`). This is visible wherever another function indexes the same table with a variable (`cur_segment*4 + 7456h`). Declare the array, because the relocation's base symbol and addend must match.
17. **Assignments inside a test compile differently.** `if ((p = q->x) != 0)` loads `mov dx,…; mov ax,…` and then stores. A separate `p = q->x; if (p != 0)` gives `les bx,…; mov [bp-x],es; mov [bp-y],bx`. (`macro`)
18. **`return a && b;` is not merged with an earlier `return 1;`.** The `if (a && b) return 1; return 0;` form is. Both produce `mov ax,1; jmp end / xor ax,ax`; the difference shows only through cross-jumping. (`macro`)
19. **`if (…) { … } else return x;` places the return after the then-block,** with a `jmp` over it. A `jcc`/`jmp` pair at function entry that lands on code identical to a later `return` is an early `return` duplicated in the source. (`macro`, `expand`)
20. **A `char` local takes one byte; the next local starts at an even offset.** For example, `c` at [bp-5], padding at [bp-6], and a pointer at [bp-0Ah]. (`expand`)
21. **An explicit `register` takes SI ahead of automatic ones.** If two `int`s land in SI and DI the wrong way round, put `register` on the one the original keeps in SI. Swapping the declaration order doesn't help, and neither does declaring both `register`. (`compile`)
22. **Signedness shows in how a value widens.** `cbw` means `char`; `mov ah,0` means `unsigned char`. This is the quickest check on a global's declared type. (`compile`, `macro`)
23. **`switch` bodies may be placed out of case order.** The comparisons come in sorted order, but the code follows the source: `case 5: …; case 2: case 4: …` falls from case 5 into the shared body. (`predef`)
24. **Write a compound update as two statements.** `size++; size &= ~1;` gives `inc si; and si,-2`. `size = (size + 1) & ~1` goes through AX instead. (`memory`)
25. **Huge pointers call the library.** A relational compare is `PCMP@` and arithmetic is `PADD@`/`PADA@`/`PSBP@`. An inline 32-bit unsigned compare means the source compared `(unsigned long)` casts. `MK_FP(seg,0)` with an unsigned `seg` gives `mov dx,si; xor ax,ax`. (`memory`)
26. **Uninitialized globals are not placed in `_BSS` in declaration order.** A global whose `_BSS` position doesn't fit is probably defined in another module. (`memory`)
27. **Definition order is code order.** A static helper that the original places after its caller needs a forward `static … near` prototype. A far function in the same segment is called with `push cs; call near` only if it is defined earlier; otherwise it is a `CALLF` with a relocation. (`tags`, `regalloc`)
28. **The call site decides a parameter's type.** A constant pushed as `mov ax,imm` (B8 xx 00) means `int`; `mov al,imm` means `char`. A callee that reads only the low byte may still be `int`. (`codeq`, `structgn`)
29. **A shift of a signed `char` uses SHR only with an explicit `(unsigned)` cast.** Otherwise it is SAR, even when the destination is unsigned. (`tags`)
30. **Comparison chains.** `switch (x) { case 1: case 2: case 4: … }` gives `mov ax,si; cmp ax,1; jz …`; `if (a||b||c)` compares SI directly. Case and `default` order in the source is code order, including fall-through into `default`. (`structgn`)
31. **`if (c != K) { …; return n; } return 0;` puts `return 0` after the main body** and reaches it with a forward `jz`. Written as `if (c == K) return 0; …`, the return compiles in place. (`structgn`)
32. **`-Z` reuses a register that already holds a constant.** `found = 1; total -= 1;` gives `mov si,1; sub [mem],si`. (`codeq`)
33. **With both operands of `&` in memory, the right operand is loaded into AX.** `if (pref & mask)` gives `mov ax,[mask]; test [pref],ax`. (`regalloc`)
34. **Through a near pointer, a DGROUP array is accessed via SI and DS.** `RegDesc near *r = &reg_desc[i]` gives that form. Indexing `reg_desc[i].f` directly gives `shl bx,4; add bx,base; mov ax,ds; mov es,ax; es:[bx+f]`. (`regalloc`)
35. **A far-pointer result tested in place gives `or dx,ax`; assigned first gives `or ax,dx`.** `if ((p = f()) == 0)` produces the first, `p = f(); if (p == 0)` the second, and the code after it differs too. The original almost always uses the separate statement. (`initzr`, `asmstmt`; refines 17)
36. **Among locals without `register`, the first declared gets the free register.** For example, `int file; int line;` puts `file` in DI. A local that stays in memory although the original has it in a register needs `register`. (`initzr`, `asmstmt`)
37. **An `int` shift count loads only its low byte** (`mov cl,byte ptr …`), so no `char` cast is needed. A `switch` jump table fills gaps with the default target. (`initzr`)
38. **The types of a callback's parameters show at its call sites.** `emit(*p)` without `cbw` means `void (*)(char)`, and every function passed as that callback must take `char`. (`source`)
39. **A module can contain dead code.** For example `mov ax,-1; ret` between two functions, with no frame. objcmp shows it as a shift of the following function. (`source`)
40. **A loop with its test only at the bottom and no initial `jmp` is `do … while`.** A `default:` placed before a `case` shares that case's code by fall-through. (`source`)
41. **Signed versus unsigned shows in the library helper.** A `long >>` calls `LXRSH@`; `unsigned long >>` calls `LXURSH@`, and fixcheck flags the difference. (`asmstmt`)
42. **An `int` argument to an `unsigned char` parameter is `mov ax,si; push ax`; to an `int` parameter it is `push si`.** (`asmstmt`)
43. **`static Type *near f()` declares a near function returning a far pointer.** `static Type near *f()` declares a far function returning a near pointer. (`types`)
44. **`tbl[k - 1]` folds the -1 into the displacement.** The code is identical to `tbl[k]` with a base one lower; only the data layout and fixcheck can tell them apart. (`types`)
45. **A store to a local that is never read can still be a variable in the source.** It keeps its frame slot, e.g. `switch (kw = mods & 0xff)`. Locals in sibling blocks share frame slots. (`declartr`)
46. **Zeroing an `int` and a pointer in one chain goes through `cwd`.** `params = mode = 0` gives `mov ax,di; cwd; …`; written as two statements, `-Z` reuses the zeroed register. (`declartr`)
47. **The recursion guard is `if ((char near *)_SP < (char *)stack_limit) fatal(6);`** (`declartr`)
48. **A `switch` whose jump table points every entry at one body is `case A: … case F: body; break; default: …`.** Cross-jumping also merges whole `else` tails written twice in different cases. (`branch`)
49. **A block's unreferenced members still have to be defined**, with their initial values, or `_DATA` shifts. A near-pointer field in a static table can be initialized from `&global` (a 2-byte offset fixup). (`options`)
50. **An assignment inside a test against a register variable costs a copy:** `mov si,ax; mov ax,si; cmp ax,-1`. Written as a separate statement it is `mov si,ax; cmp si,-1`. One `int` reused for unrelated jobs is one register variable. (`options`)
51. **Cross-jumping keeps the later copy.** An earlier identical tail becomes a forward `jmp` into it. When a later block jumps *back* into an earlier identical tail, the source had a `goto` to a label on the earlier code. (`symbol`, `lower`)
52. **`jge L; jmp ret` comes from a conditional `goto`; `jl ret; jmp L` comes from `if (a < b) return;`.** (`lower`)
53. **Cases that only `return` have no code.** Their jump-table entries point straight at the epilogue or the shared final return. (`lower`)
54. **A 2-D DGROUP array indexed by variables gives the far form** (`mul`/shift, `add bx,base; mov ax,ds; mov es,ax; …`). Constant indices fold into one displacement, so a constant-indexed access is written against the real array, not a label inside it. (`lower`)
55. **The constant in a comparison is the one in the source.** TCC does not normalize `x < 0x2000` to `x <= 0x1fff` or back. Unsigned `> 0` gives `cmp 0; jbe`, `>= 1` gives `cmp 1; jb`. Read the bound straight off the `cmp`. (`frame`, `genstmt`, `stmt`, `pp`)
56. **A byte compare between two globals shows the signedness of both.** `jle` means `char`, `jbe` means `unsigned char`. (`frame`)
57. **A word table read with `mov ax` means the function returns `int`.** An `unsigned char` return gives `mov al`. (`genstmt`)
58. **A chained zero store to far pointers goes through ES:BX.** `head = tail = 0` stores immediates to `tail` and `xor bx,bx; mov es,bx` for `head`, and `-Z` reuses BX afterwards. (`genstmt`)
59. **`register` on a far-pointer local changes how it is compared,** even though it stays in memory. (`pp`)
60. **An auto array with an initializer leaves a hidden copy in `_DATA`.** It sits after the module's initialized globals and before its string literals, and is copied with `SCOPY@`. (`pp`)
61. **A `huge` function is `push ds; mov ax,DGROUP; mov ds,ax … pop ds; retf`**, with no BP frame when it has no locals. (`main`)
62. **`push ds` before the condition of a `?:` argument means each arm was cast `(char near *)`.** A near pointer into a stack array is pushed as `push ds; push si`. (`main`)
63. **`-d` merges only backwards.** A later literal can reuse the tail of an earlier one, never the other way round. Initialized `char[]` globals take no part. (`main`)
64. **TCC's own register allocator is in `frame`.** Its weight is uses − 1 for a local, uses − 2 for a parameter, and + 0x8000 for `register`. A tie goes to the later symbol, and local slots are given from the end of the symbol list. That is why rules 2, 21 and 36 hold. (`frame`)
65. **Unsigned fields show in the jumps.** `l->refs <= 0` on an `unsigned` field gives `cmp …,0; jbe`/`ja`; on an `int` it gives `jle`/`jg`. Two bytes changed between the two builds. (`jumpopt`)
66. **Rule 51 is a tendency, not a law.** Cross-jumping walks the label's ring of users newest first, so an identical `x; break;` tail later in a function can jump *back* to an earlier copy with no `goto` in the source. Write the natural source first; add a `goto` only when the natural form puts the shared copy on the wrong side. (`jumpopt`, `objout`)
67. **A `case` label inside an `if` block** reproduces a then-block that falls straight into the next case's code with the else-block placed after it: `if (c) { …; case OP_SUB: a -= b; } else …; break;`. TCC never moves an else-block on its own. (`fold`)
68. **`(unsigned)(a >> 16)` on a long takes the high word directly**, with no `LXRSH@` call. `a & 0xffff` on a long stays `and ax,-1; and dx,0`. (`fold`)
69. **Threaded jumps tell a duplicated tail from a real jump.** TCC inverts a `jcc` whose target is a `jmp`. An un-inverted `jnz L; jmp X; L: jmp Y` in the original means the code at `L` was real code when the jumps were threaded, and only later became a `jmp` by cross-jumping: the source duplicated that tail. (`expr`)
70. **An unused `register int`** gives a `push si … pop si` with no use of SI. A plain unused local gives nothing. (`decl`)
71. **A parameter's declared width reaches into the caller.** With an `unsigned char` parameter TCC narrows an `int` argument expression to a byte operation (`or al,dl`); with `int` it is `mov ah,0; or ax,di`. A `char` argument gets `cbw` only for an `int` parameter, and a cast does not add one. When the callee needs a byte but the callers push a word, define the function old-style (`f(t, flags) Type *t; unsigned char flags; {`) and prototype it with `int`. (`decl`, `objout`)
72. **A cdecl function passes on its own varargs with `(&msgno)[1]`**, which pushes `[bp+8]` and up directly. (`decl`)
73. **An empty function with parameters still gets `push bp; mov bp,sp; pop bp`**; one with no parameters or locals gets no frame. `#pragma argsused` is ignored by TCC 2.0. (`objout`)
74. **Within an if-chain, cross-jumping keeps the copy in the first branch**, whether that copy is earlier or later in the function: in `gen_insn` one duplicated block became a forward `jmp` and its twin a backward one, both from plain blocks. A `goto` there costs 2 extra bytes. (`insn`)
75. **A parameter that is sometimes a number and sometimes a node is declared `Node *`.** `gen_insn`'s operands compile through `les bx` only as far pointers; as `long` they go through DX:AX. Callers pass constants as `(Node *)I_MOV`; an `int` cast to a far pointer is `cwd`, `(Node *)(unsigned)x` is `xor dx,dx`. (`insn`)
76. **`switch (k = e) { case 1: case 7: … }` ends with `jz body; jmp short other`**, where the equivalent `if (k == 1 || …)` ends with `jnz other`. (`insn`)
77. **Inline asm that touches SI or DI makes TCC save them**, even in a near function with no BP frame. (`insn`)
78. **Gaps in a switch that still reach an error body are written as cases.** If the range check jumps past the switch but the table's gap entries go to `fatal(0)`, list those values: `case 5: case 73: case 81: fatal(0);`. Writing `case 81: default:` shrinks the table, because TCC drops a trailing case that shares the default label. (`genexpr`)
79. **A then-block that is only `goto` gives `jnz X; jmp L` even when L is in short range**: `if (mask & 8) goto set_long; goto fload;`. (`genexpr`)
80. **Locals in separate case blocks share frame slots below the function's own locals**, whatever their types; within a block the first-declared variable gets the lowest address. (`genexpr`)
81. **Rule 64 has exceptions on ties.** In `gen_convert`, `int from; int to;` (two uses each) put `from` in DI; the reverse order put `to` there. Try both orders. (`genexpr`)
82. **`if (v <= max) break; goto L;` leaves an unthreaded `ja T; … T: jmp L`**; `if (v > max) goto L;` gives a direct `ja L`. (`lex`)
83. **Constant folding decides add or sub:** `c += 10 - 'a'` is `add si,-57h`; `c = c - 'a' + 10` goes through AX; `c -= '0'` is `sub si,30h`. (`lex`)
84. **A `char[N]` initialized with a string of exactly N characters has no NUL**, so the next global can start at an odd address. (`lex`)
85. **Inline asm:** `asm jmp short lbl` to a C label is `EB xx` with no NOP; `asm xlat byte ptr es:[bx]` is `26 D7`. (`lex`)
86. **When every copy of a tail ends in a `jmp`, cross-jumping can keep the earlier one without a `goto`.** Rule 51's backward-jump-means-`goto` holds when the later copy would fall through to the shared label. (`omf`)
87. **A far `char *` difference passed as an argument is computed in 32 bits**: `add ax,0Ch; xor dx,dx; sub ax,[bp-4]; sbb dx,0`. (`omf`)
88. **A function whose only local is a `register int` gets no BP frame**, just `push si`. (`omf`)
89. **String literals in a global initializer sit in the literal pool where the global is declared.** `_DATA` holds the initialized globals first, then every literal in source order; a table's strings appear at the table's position among the functions. So `_DATA` tells where between two functions a table was declared. (`asmout`)
90. **Rule 13 holds for memory variables.** `len--; if (len <= 1)` is `dec [bp+6]; cmp word [bp+6],1`; `if (--len <= 1)` goes through AX and is 3 bytes longer. (`asmout`)
91. **Rule 44 does not fold `- 1` into a call result.** `tbl[f(x) - 1]` keeps an explicit `dec bx`. (`asmout`)
92. **0 differ is not enough for a switch: run fixcheck.** objcmp masks jump-table words, so a case with no code of its own can sit on the wrong case value and still compare equal. Only fixcheck sees the wrong table entry. (`check`)
93. **A `?:` inside an `if` condition is evaluated to 0/1** (`mov ax,1; jmp; xor ax,ax; or ax,ax`). An error-or-warning choice that compiles to jumps was nested `if`/`else` with both calls written out; cross-jumping merges the copies. (`check`)
94. **`n = f(); return n;` emits only the stores**; the reload `mov dx,[n]; mov ax,[n]` appears once, at the jump target, so cases that jump to a shared reload were written `n = …; return n;`, not `break`. (`check`)
95. **A switch whose cases all `return`, with no `default`, leaves a `jmp` to the next instruction.** (`check`)
96. **TCC chooses the switch strategy from the case values alone**: a compare against a middle value, `jg` to the upper half, and a small jump table for a dense low range. Listing the right values reproduces it. (`check`)
97. **A constant offset in an index folds only outside the brackets.** `&float_ops[op->op] - OP_ADD` folds the offset into the displacement; `float_ops[op->op - OP_ADD]` emits `add ax,-0Dh` before the `mul`, 3 bytes more. (`operand`)
98. **`if (x != K || v != 16L) return 0; return 1;`** ends `jz T; xor ax,ax; jmp E; T: mov ax,1`. The nested-`if` and `return !(…)` forms differ. (`operand`)
99. **`jb T; ja F; cmp lo,-1; jbe T` comes from a negated test in an `||` chain**: `if (m->op != OP_ICONST || (unsigned long)v > 0xffff)`. (`operand`)
100. **`(int)0x8100` silences "Constant out of range in comparison"** for an `int` and leaves the code unchanged. (`operand`)
101. **Names.** Under `-p` every external name is upper-cased in the object (`ARENA_ALLOC`, `LABEL_COUNTER`); cdecl names keep the underscore (`_fatal`). This does not affect the code bytes.

## Ghidra changes made for this

- **Prototypes.** 205 compiler functions that had none now have one.
  - Parameter bytes come from each function's `RET n`; slot sizes from the decompiler's view of the stack.
  - The return type comes from how callers use AX and DX after the call (`ghidra_scripts/tcc_sig.py`). On already-typed functions this agrees about 90% of the time.
  - 8 of those were then upgraded to struct pointers by `tcc_types.py`.
  - **Review of the 30 prototypes that disagreed with how callers use AX/DX.** The return-use heuristic in `tcc_sig.py` now counts `mov al,…` after a call as discarding AX, which removed most false alarms. Each remaining case was decided from the function's return paths and its callers.
    - **20 corrected:**
      - These return `Node*`, because they tail-call a function that returns `Node*` and their callers store DX:AX: `gen_into_dxax` (tail-calls `gen_value`), `gen_long_helper_op`, and `narrow_expression` (tail-calls `narrow_tree`).
      - These return `int`:
        - `reg_lo_half` and `reg_hi_half` return the register number at offset +0Ah. Callers `cwd` it or push AX.
        - `stmt_if_false_jump` and `stmt_do_while_jump` pass on `gen_cond_jump_false`'s result, and `parse_statement` tests it for a negative value.
        - `out_create`: confirmed by compiling, see rule 9.
      - These return `void`. They end by tail-calling a `void` output routine and no caller uses AX: `asm_put_int`, `asm_put_signed_offset`, `data_emit_byte`, `obj_slot10_emit_word`, `obj_fixup_helper`, `omf_put_index`, `omf_begin_record`, `omf_end_record` and `scan_identifier`.
      - `declare_symbol` is really `void error_redeclared(char *name)`: it only reports E70 "Redeclaration of '%s'".
      - `declare_prototype_param` returns a far pointer in DX:AX (`void*`), not a `long`.
    - **14 kept:**
      - `parse_asm_operand`, `gen_cond_jump_false`, `delete_jumps_to_label`, `define_macro` and `parse_declaration` load an explicit value before every `RET`. Some callers ignore it, which is legal C.
      - `find_library` returns `char*`: callers ignore the result, so the binary cannot decide between `char*` and `void`.
      - Library functions keep their standard types: `atol`, `_close`, `lseek`, `strcat`, `strcpy`, `strncpy` and `printf`.
    - Of the 449 typed functions with enough call sites to judge, 435 now agree with the heuristic. The other 14 are the cases above.
- **Names.**
  - New globals: `saved_options`, `no_expand_next`, `ident_is_disabled_macro`, `punct_token`/`punct_assign_token`/`punct_double_token`, `ld_one`, `fatal_str`/`error_str`/`warning_str`/`in_function_fmt`, `top_level_jmpbuf`, `warning_enabled`.
  - Renamed function: `vprintf`.
  - The program was checked in.
- **Corrections from the matched modules.** Each module's match fixed what Ghidra had wrong: prototypes (parameter count, order, near/far, `int` vs `char`), struct layouts (`Type` is 16 bytes, `Symbol.sclass`/`segkind` are signed, `RegTrack` starts with two near pointers), table bounds and start addresses (`regtrack[26]` at 0020, `omf_seg_groups[5]` at 1BFE, `asm_seg_groups[5]` at 0CDC, `reg_desc[36]`), about 40 newly named tables, and functions Ghidra had missed or split (`code_flush_all`, `obj_slot00_begin_proc`, `asm_slot00_begin_proc`, `asm_slot09_emit_nop_seq`, `obj_end_module_stub`). `warning_enabled` turned out to be `warning_flags - 0xA2` (rule 44); the 4 bytes at 5038 are `lex_source_5038`. Ghidra was checked in after each batch.

## Status: complete, relinked

**TCC.EXE is rebuilt completely and relinks byte-identically.** `sh recon/tools/relink.sh` does the whole check:
1. Builds the 49 application modules in `recon/src/` and the 50 startup and library modules in `recon/lib/`.
2. Checks that every one of them matches, with 0 bytes different.
3. Links them with the original TLINK 2.0.
4. Compares the result with TCC.EXE: header, all 2,937 relocations and the image are identical.

What made the relink possible:
- **`kindtab.c`:** the data-only module of per-TypeKind tables at 3420:0232–02FB.
- **`globals.c` and `globals2.c`:** two data-only modules. `globals.c` holds the message table and string pool 33B4–47C3; between them they define most of the large `_BSS` block 50DA–74AF.
- **Every uninitialized global is now defined in its owning module.** Names were chosen so that TCC's hash ordering of `_BSS` reproduces the addresses (rule 102); 84 globals were renamed for this. The ownership table is in the agent report summarised in `docs/07-tcc-runtime.md`.
- **The startup code and private run-time library:** see `docs/07-tcc-runtime.md`.

Remaining cosmetics:
- Some names forced by the hash windows are clumsy (`curtypepool`, `first_func_x748b`, `codequeued`). They can be swapped for nicer names that hash into the same window.
- The 16 `unused_*` gap variables are unreferenced storage whose real names are unknown.
- `tccgen.h` was edited by hand for the relink (renames, `cdecl _envseg`, `warning_table[35]`). Regenerate it from Ghidra only after checking that the output matches.
