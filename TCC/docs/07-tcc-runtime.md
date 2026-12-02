# TCC.EXE: startup code and private run-time library

TCC.EXE was **not** linked with the run-time library that Turbo C 2.0 ships (`CL.LIB`). `make/tools/libmatch_any.py` searches the image for every CL.LIB module and finds only six: the long shifts `LXLSH@`, `LXRSH@`, `LXURSH@` and the huge-pointer helpers `PADA@`, `PADD@`, `PSBP@`. TCC's startup code is not `C0L.OBJ` either: only 5 of its 335 bytes are the same. The rest is a private library: 7.3 KB of code in 49 modules, plus a startup module and two data-only modules. All of it has been rebuilt as source in `recon/lib/` that compiles or assembles to the original bytes.

```sh
sh recon/tools/libverify.sh          # build every module in recon/lib and compare code and _DATA with TCC.EXE
sh recon/tools/relink.sh             # build everything, link with TLINK 2.0, compare with TCC.EXE
```

`recon/libmodules.txt` lists the modules in link order. For each one it gives the language, the code address and the `_DATA` address.

## How it was built

| Kind | Tool | Modules |
|---|---|---|
| `c` | `tcc -c -ml -p -O -Z -G -d`, the application's flags. Modules with `asm` statements use `#pragma inline`, which makes tcc call TASM. | strings, `printf`, DOS wrappers, `fnsplit`, `getenv`, `searchpath`, … |
| `cnz` | the same flags **without `-Z`** | the six long-double modules `ldarith`, `ldcmp`, `ldconv`, `ldint`, `ldpow10`, `ldscan` |
| `asm` | `tasm /mx` (TASM 1.01) | `c0`, the long helpers `ldiv`/`llsh`/`lrsh`/`lursh`/`lxmul`, `pada`/`padd`/`psbp`/`scopy`, `setcarry`, `ltoa10` |

The library uses the Pascal calling convention like the application: upper-case names, callee pops. `printf`, `_chmod`, `exit` and the `@` helpers are cdecl.

**The original was assembled differently.** Four instructions are encoded with a word immediate (`81 /r iw`) where TASM 1.01 chooses the short sign-extended form (`83 /r ib`):
- `and di,0FFFEh` in c0;
- `or di,0Ch` and `xor di,4` in `LDIV@`;
- `or dx,0FFE0h` in `ldconv`.

The source writes these four with `db`. Everything else, including the `EB xx 90` forward jumps, TASM 1.01 reproduces.

## Startup (`lib/c0.asm`)

A private startup, much smaller than Borland's `C0.ASM` (from `STARTUP.ARC`). It has no `_setargv`/`_setenvp`, no 8087 or version check, no interrupt-vector saving, no memory shrink, and no `environ`/`_argc`/`_argv`/`_osmajor`/`_stklen`. What it does:
1. Sets DS=ES=SS=DGROUP and SP=8E40.
2. Copies the PSP command tail onto the stack and splits it into far `argv` pointers.
3. Zeroes `_BSS` (4CCE–7633).
4. Calls `_main(argc, argv)`, then falls into `exit`.

`exit` restores INT 18h if `SAVED_INT18` is set and calls INT 21h function 4Ch. It flushes nothing, because TCC has no stdio.

Its segment declarations fix the link layout:

| Segment | Placement | Contents |
|---|---|---|
| `C0_TEXT` | first | startup code |
| `_TEXT` | separate frame 101E | the long helpers |
| `_DATA` | DGROUP 0000–001F | `errno` (0000), `__heapbase`, `__heaptop`, `__brklvl`, `__psp` (001C), `__envseg` (001E) |
| `_BSS`, `_BSSEND` | DGROUP | uninitialized data, end marker |
| `_STACK` | not in DGROUP | 1800h bytes; gives the header's SS:SP = 2B84:1800 |
| `_HEAP` | DGROUP 8E40 | zero length; the start of the heap |

## The library modules (image order)

| Range | Modules |
|---|---|
| 3258–3309 | software 80-bit long double, used for constant folding without an 8087: `ldarith` (add/sub/mul/div), `ldcmp`, `ldconv` (to float/double), `ldint` (to/from long and int64), `ldpow10` (tables at 3420:4B34), `ldscan` |
| 331B–33B9 | `atol`, `backslsh`, `bdos`, `bdosptr`, `fnsplit` (with `CopyIt`, `_stpcpy`, `fnmerge`), `bsearch`, `chmod`, `close`, `creat`, `dosexec`, `findfirs`, `getdate`, `getenv`, `getvect`, `longjmp`, `lseek`, `lxmul`, `movmem`, `open`, `pada`, `padd`, `psbp`, `read`, `scopy`, `searchp`, `setcarry` |
| 33B9–3411 | `setmem`, `strcat`, `strchr`, `strcmp`, `strcpy`, `stricmp`, `strlen`, `tolower`, `unlink`, `write`, `printf` (TCC's small formatter, the same source as MAKE's `vprint`), `ltoa10` |
| data only | `ctype` (`_ctype` at 3420:4BB8, an older table than CL.LIB's: CR is not white space) |

**Observations:**
- **Module order:** it follows the alphabetical order of a sorted library. The exception is `fnsplit`, whose real module name is unknown.
- **No `__IOerror`:** the DOS wrappers store the DOS error code from AX directly into `errno` (DGROUP:0000) and return -1.
- **`_BSS`:** `dosexec` 7530–7533 (saved SS:SP), `getenv` 7534–75B3, `searchp` 75B4–7633.

## Matching rules found in the library

- **`-Z` is off in the long-double modules.** With it, `__ld_is_nan` loses its repeated `les bx,[bp+4]`.
- **A `jcc` that lands on a `jmp`.** With `-O`, a C `goto` would be threaded, so an unthreaded `jcc` landing on a `jmp` is an `asm jmp`.
- **SI/DI saves around inline asm.** TCC saves SI and DI only when the asm text names `si` or `di`; a bare `movsw` does not count. Asm that uses DI makes TCC save both SI and DI.
- **Calls from inline asm.** A call to an external or later function needs `asm call far ptr f`. A call to an earlier far function in the same file gives a `9A` call.
- **`return _AX;` emits no code.** It may follow a label, and `return -1; ok: return _AX;` leaves `mov ax,-1; jmp $+2`.
- **Pseudo-registers.**
  - `x = _SP;` gives `mov [x],sp`; `mov ax,sp; mov [x],ax` needs asm.
  - `_AX = _BX; _DX = _ES;` gives the `mov ax,bx; mov dx,es` order. `return MK_FP(_ES,_BX)` reverses it.
- **Returns.**
  - `return 0;` for a far pointer gives `xor dx,dx; mov ax,dx`.
  - `return *p == (char)c ? p : 0;` keeps a duplicated tail that `if/return` would cross-jump away.
- **`-Z` and two pseudo-register stores.** Under `-Z`, two stores through the same far pointer share one `les`; CL.LIB's `getdate` loads twice, so CL.LIB itself was built without `-Z`.

## Status

Every module matches: 0 bytes differ in code and `_DATA`, and fixcheck finds no mismatches.

**TCC.EXE relinks byte-identically.** `sh recon/tools/relink.sh` links `c0`, the long helpers, the 49 application modules and the library modules in `libmodules.txt` order with TLINK 2.0 (no options needed; `/m /s /x /d /c /l /3` don't change the image, `/i` does), and `cmp` finds no difference: header (minalloc 418h, maxalloc FFFFh, SS:SP 2B84:1800, checksum 0), 2,937 relocations, image. Before that could work, 173 globals that every module only declared `extern` had to be defined in their owning modules, with hash-ordered names (rule 102). c0.asm also gained a `STACK_LIMIT` label (DGROUP:78FC) in `_STACK`.

**Unknown from the bytes:**
- the module and source file names;
- the startup's code-segment name;
- whether a few all-asm modules were `.c` with inline asm or `.asm`;
- the names of unreferenced helpers (`__ltoa10`, …).
