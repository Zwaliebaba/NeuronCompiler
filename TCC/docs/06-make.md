# MAKE.EXE: matching reconstruction

MAKE.EXE is Borland MAKE 2.0 (27,142 bytes, dated Aug 29 1988), from the Turbo C 2.0 distribution. Its application code has been rebuilt as C source under `make/src/`. The original TCC.EXE compiles every module to the original bytes. The original TLINK 2.0 links those objects with Turbo C 2.0's `C0C.OBJ` and `CC.LIB` into a MAKE.EXE that is **byte-identical to the original**: header, load image and relocation table.

```sh
sh make/verify.sh            # compile every module in DOSBox and compare code and data with MAKE.EXE
sh make/relink.sh            # verify, then link with TLINK and cmp against MAKE.EXE
```

`relink.sh` takes the Turbo C 2.0 directory from `TC20`, which defaults to `C:/Users/zwali/OneDrive/TCC20`.

## How it was built

| | |
|---|---|
| Compiler | Turbo C 2.0 `tcc -c -mc -p -O -Z -d -a` |
| Model | compact: near code in one segment, far data pointers |
| Calling convention | Pascal (`-p`) for the application. Varargs functions (`print`, `error`, `fatal`), `main` and the bsearch comparators are declared `cdecl`. The run-time library is cdecl. |
| Link | `tlink c0c expr input exec rules macros main make util errmsg vprint fnsplit, make, make, cc`, with no options |
| Image | code at 1000:0000. DGROUP is 15B4. Ghidra shows the first 0xCC6 bytes of DGROUP as a block called CODE_1. |

How each flag was established:
- **`-mc -p -O -Z`**: four probe functions.
- **`-d`**: merged string tails. `"if"` is the tail of `"elif"`, `"dir"` is the tail of `"chdir"`, and `""` is the NUL of an earlier literal.
- **`-a`**: the bit-field access in `curtime` (exec) only matches with word alignment.
- **`-G` is off**: turning it on makes hundreds of bytes differ.

## Layout

| Range | What |
|---|---|
| 1000:0000–01BB | `C0C.OBJ`, unchanged |
| 1000:01BC–40CE | MAKE's 11 modules, rebuilt in `make/src/` (`make/modules.txt` has the exact ranges) |
| 1000:40CF– | 49 `CC.LIB` modules, unchanged. `make/libmap.txt` maps them, found with `make/tools/libmatch.py` |

MAKE uses no stdio. It reads files with `_open`/`_read` and prints through its own small printf (`vprint`), which writes with `bdos`.

| Module | Funcs | Contents |
|---|---|---|
| `expr.c` | 8 | `!if` constant-expression evaluator: a table-driven precedence parser over `long` |
| `input.c` | 13 | macro expansion of rule, command and `!if` lines into `Expbuf`. Also defines all 32 error-message texts (020C–0571). |
| `exec.c` | 8 | file ages; running commands, through COMSPEC for DOS built-ins and `.bat` files, otherwise a PATH search for `.com`/`.exe`/`.bat` |
| `rules.c` | 24 | makefile parsing (`process`, `interprule`, `interpcmd`) and the `!` directives (`control`, `parsecntrl`, `!include`/`!if`/`!elif`/`!else`/`!endif`/`!undef`/`!error`) |
| `macros.c` | 15 | macro hash table, targets, implicit-rule extensions and dependencies |
| `main.c` | 12 | `main`, `builtins.mak`, usage text, the buffered makefile reader, `_stklen`/`_heaplen` |
| `make.c` | 6 | the make engine: recursive make, time comparison, running a rule's commands, `.OBJ` dependency records (`-a`) |
| `util.c` | 3 | the command-line option table and `option()` |
| `errmsg.c` | 3 | `fatal`, `error`, `print` |
| `vprint.c` | 1 | the formatter: `%s %d %c %x`, with `l` |
| `fnsplit.c` | 3 | an older copy of `fnsplit`/`fnmerge`, not CC.LIB's. It is compiled with MAKE's flags. |

`make/names.txt` lists every function and global with its address. These names are applied in the Ghidra program `/MAKE.EXE`.

## What is certain and what is not

**Certain:** every byte. That covers code, initialized data, the `_BSS` layout, every relocation target (checked with `tcc_fixcheck.py`: 0 mismatches) and the linked image.

**Not provable from the bytes:**
- **Module boundaries.** A boundary is only visible where something marks it: literals, initialized data, a `-d`-merged tail, a word-alignment pad byte in `_DATA`, or a duplicated static helper. The open cases:
  - **`rules.c`:** one source file. control's `return "";` points into rules' literal pool, which `-d` only does within a file.
  - **`util`/`errmsg`/`vprint`:** three files, because of pad bytes at 0AF7 and 0B07.
  - **The message texts:** they could be a data-only module of their own.
  - **The empty function at 1069:** it could start `exec.c` rather than end `input.c`.
  - **The makefile reader (3017–31E1):** it could be its own module.
- **Names.** A few come from MAKE's debug strings: `process`, `interprule`, `interpcmd`, `control`, `parsecntrl`, `define`, `undefine`, `inclib`, `isdef`, `definefile`, `defineedepend`, `defineextension`, `make`, `Pullp`, `Lex`. The rest are invented. Names of uninitialized globals are chosen so that TCC's hash order reproduces the `_BSS` layout (rule 102).
- **Unreferenced storage:**
  - `unused_0696` (an initialized zero word);
  - `xflag` 2B9E;
  - `unused_2baa`, which fills the space up to the library's `__atexittbl` at 2BAE;
  - two empty functions at 0E9A and 1069.

  These must exist somewhere. Where they sit in the source is a choice.
- **One unnatural construct per known case.** Some `goto` shapes were needed to reproduce the jump layout:
  - `term` in expr;
  - `objtime` in make, which also warns "Unreachable code";
  - `findpath` in exec.

  The original probably had them too.
- **The original has a bug.** In `get_name` (input), `p--; while (p >= Tokenbuf && *p == ' ') ;` never moves `p`.

## New matching rules (continuing 04-reconstruction.md)

102. **Uninitialized globals go into `_BSS` in identifier-hash order, not declaration order.**
     - TCC walks `ident_hash[0..1023]` at the end of the file. The bucket is `((len<<5) + name[0] + (name[len-1]<<2)) & 0x3ff`, ascending; within a bucket the first declared comes first. File-scope statics are included.
     - So a module's `_BSS` layout constrains its variable names.
     - `extern` declarations seen earlier (for example from `make.h`) do not change the layout. Keep their order the same as the definitions so ties still resolve the same way.
103. **With `-p`, global data gets Pascal names too** (upper case, no underscore).
     - C0 and library data used from C must be declared `cdecl`: `extern char **cdecl _argv; extern unsigned char cdecl _osmajor; extern char cdecl _ctype[];`.
     - `_stklen`/`_heaplen` can be initialized `cdecl` globals of an application module.
     - Two publics that differ only in case (`options` the function and `options` the table) collide.
104. **Module boundaries in DGROUP.**
     - Each module's `_DATA` starts word-aligned, so a `00` pad byte between two literal pools marks a boundary.
     - With `-d`, a `""` or a suffix literal that points into another literal proves that both are in the same source file.
     - A module's initialized globals precede its literals, and an initialized `static` local belongs with them.
105. **A lone `C3` between functions is `void f(void) {}`.** A function with no parameters or locals gets no frame. It is not padding.
106. **Bit-fields that cross a byte boundary.**
     - Without `-a`, TCC accesses a high-byte bit-field bytewise (`and word ptr [bp-0Bh]`, shift 3).
     - With `-a` it uses the word (`and word ptr [bp-0Ch],07FFh; mov cx,0Bh; shl`).
107. **A 4-byte struct is returned in DX:AX**, the same as an `unsigned long` (`struct ftime curtime()`).
108. **A far-pointer difference is 32-bit** (`ptrdiff_t` is long in compact model): `mov ax,[p]; xor dx,dx; sub ax,[s]; sbb dx,0`.
     - Against an array: `mov ax,off; mov dx,ds; mov dx,[p]; mov bx,dx; xor cx,cx; sub bx,ax; sbb cx,0`.
     - When both operands are `register` locals: `sub ax,dx; xor dx,dx; sbb dx,dx`.
109. **`dst[n - 1]` with `n` unsigned** computes the index first (`mov ax,[n]; dec ax; add bx,ax`). With `n` an `int` it gives `add bx,[n]; dec bx`.
110. **`a = arr; b = arr;` vs `a = b = arr;`.** Two separate stores of a DGROUP array address give immediate stores (`mov [x+2],ds; mov [x],imm`). The chained form goes through ES:BX.
111. **`h = 0; shift = h;`** gives `mov si,di; mov [bp-2],si`. The chain `shift = h = 0` adds `mov ax,si`.
112. **`return g = 13;`** in an `int` function stores through AX (`mov ax,0Dh; mov [g],ax`). `g = 13; return;` stores the immediate.
113. **A `while` loop entered straight at its test** (`cmp; jz TEST; jmp DONE; BODY`) needs `if (c) goto next; goto done; do { … next: ; } while (…); done:`. TCC does not thread a jcc to a while's entry jump.
114. **A shared `return x;` placed after the final `return 0;`** is `goto found; … return 0; found: return x;`.
115. **`for (;;) { switch (…) { … default: continue; } break; }`** leaves no back-jump after the switch.
116. **`if (*p) do { … } while (*p);`** gives a loop tested at the top (`jz` out) and at the bottom (`jnz` back) with no initial `jmp`.
117. **`c = next(); while (c != -1) { …; c = next(); }`** with `continue`s that skip the read: cross-jumping turns the first read into a `jmp` to the read at the bottom.
118. **`va_arg` is TC's `(*((type *)(ap))++)`.**

Rules 11 (`short` for an `int` kept in memory), 51 (cross-jumping), 59 (`register` far pointers), 73 (no frame) and 79 (`goto` shapes) from 04-reconstruction.md were confirmed again on MAKE.

## Files

| File | |
|---|---|
| `make/src/*.c`, `make/src/make.h` | the source: one shared header, and each module holds its own statics |
| `make/modules.txt` | module table: code range, function count, data start, `_BSS` range |
| `make/verify.sh`, `make/relink.sh` | rebuild and compare (they wrap `recon/tools/verify.sh` and `objcmp.py` with `EXE`/`DGROUP`/`FLAGS` set) |
| `make/names.txt` | address → name for every application function and global (applied in Ghidra) |
| `make/libmap.txt`, `make/libnames.txt` | the CC.LIB and C0C modules and publics found in the image |
| `make/tools/omflib.py`, `make/tools/libmatch.py` | OMF object and library reader; library-module finder |
