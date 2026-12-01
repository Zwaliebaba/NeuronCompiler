# Turbo C 2.0: experiments with the real compiler

Test programs compiled with the original TCC.EXE under DOSBox 0.74-3, to check what the Ghidra analysis inferred. Everything needed to repeat them is in [`experiments/`](../experiments):

- `T1.C` … `T4.C`, `INC/HDR.H`: the test sources (CRLF line endings; TCC miscounts lines otherwise);
- `dosrun.sh`: runs DOS commands in DOSBox with that folder as `C:` and prints their output (copy TCC.EXE into the folder first);
- `omfdump.py`: prints the records of an OMF object;
- `*.ASM`, `*.omf.txt`: the listings and object dumps the results below come from.

DOSBox trap: a batch file started with `-c` does not return to the rest of the `-c` chain, so `dosrun.sh` puts `EXIT` at the end of the batch and redirects each command's output inside it.

## Results

| # | Test | Result | Confirms |
|---|---|---|---|
| 1 | `T1.C`, `tcc -c` | THEADR, translator comment, E9 dependency comments, LNAMES, 3 SEGDEFs, GRPDEF, PUBDEF, one LEDATA, MODEND | the object writer's record order |
| 2 | `T2.C`: `struct { int a:3; int b:5; int c:8; int d; } = {1,2,3,0x1234}` | `db 17`, `db 3`, `dw 4660` | bit-fields are packed and emitted a byte at a time (`init_bits_*`) |
| 3 | `T2.C`: `struct { char c; int i; }` | `db 120`, `dw 7`: no padding without `-a` | `opt_word_align` |
| 4 | `T2.C`: `static int k` in a function | `inc word ptr DGROUP:b@` | static locals are segment offsets, not named labels |
| 5 | `T2.C`: `return x;` and `return;` in one function | W174 "Both return and return of a value used" | `return_kinds` |
| 6 | `T2.C`: a call to `__cli__` without declaring it | fatal "Bad call of in-line function" | intrinsics need a declaration |
| 7 | `T2.C`, data SEGDEF length | 0x23 = 0x0F initialized data + 0x14 string/constant pool | `segdef_records` lengths |
| 8 | `T2.C`, `double` arithmetic | `EXTDEF FIDRQQ` | `float_used` |
| 9 | `T2.C`, `-v` | 101 debug comments; first type index 0x18 | `omf_next_type_index` |
| 10 | `T2.C`, default vs `-O -Z -G` | jumps to the next label removed, jump chains threaded; a known zero reused (`mov si,di`); `inc sp` ×2 instead of `pop cx` | `optimize_jumps`, `regtrack` |
| 11 | `T2.C`, `switch` | dense cases → CS jump table; sparse cases → compare chain | `gen_switch` |
| 12 | `T2.C`, calls | `pascal`: upper-case name, left-to-right, `ret 4`; `far` call in the same segment: `push cs` + near call; `interrupt`: all registers saved, DS loaded | calling conventions |
| 13 | `T3.C`, `int y; #define y (y + 1)`, `return y;` | `mov ax,_y; inc ax` | a macro does not expand inside its own expansion |
| 14 | `T3.C`, `__DATE__`, `__TIME__`, `__LINE__`, `#line` | `"Dec 01 2026"` (zero-padded day), `"07:44:49"`, 8, 100 | `compile_date`, `compile_time` |
| 15 | `T3.C`, `-mh -d` | `T3_TEXT`/`T3_DATA`, no DGROUP, no BSS, DS loaded per function; the two `"same"` literals merged | `ds_not_dgroup`, `opt_merge_strings` |
| 16 | `T4.C`, `if` around a 0x186-byte body | `7F 03 E9 86 01`: inverted short `jg` over a near `jmp` | code-queue branch sizing |
