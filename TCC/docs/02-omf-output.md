# Turbo C 2.0: what goes into a `.OBJ`

TCC writes Intel OMF objects directly; it does not need an assembler unless the source has `asm` statements or `-B` is given. This describes the record stream as produced by the object back end (`obj_*` in segment 177a, `omf_*` in 1891) and as observed in real output.

Tags as in [01-pipeline.md](01-pipeline.md): **[V]** seen in TCC output, **[S]** read from the code, **[I]** inferred. The dumps come from [`experiments/omfdump.py`](../experiments/omfdump.py); the full dumps are in `experiments/*.omf.txt`.

## 1. Record order

For `int add(int a, int b) { return a + b; }`, compiled with `tcc -c` (small model): [V]

```text
THEADR  t1.c
COMENT  class 00   "TC86 Borland Turbo C 2.0"
COMENT  class E9   fc 3c 81 5d 04 "t1.c"        DOS time, DOS date, name
COMENT  class E9   (empty)                      end of the dependency list
LNAMES  "", _TEXT, CODE, _DATA, DATA, _BSS, BSS, DGROUP, DGROUP
SEGDEF  acbp 28  len 000D  _TEXT  CODE          byte-aligned, public
SEGDEF  acbp 48  len 0000  _DATA  DATA          word-aligned, public
SEGDEF  acbp 48  len 0000  _BSS   BSS
GRPDEF  DGROUP = _DATA, _BSS
PUBDEF  _add @ _TEXT:0000
LEDATA  _TEXT:0000  55 8b ec 8b 46 04 03 46 06 eb 00 5d c3
MODEND
```

The larger test ([T2.C](../experiments/T2.C)) adds `EXTDEF FIDRQQ, LXMUL@`, one `PUBDEF` per public symbol, `LEDATA`/`FIXUPP` pairs for `_DATA`, and one `LEDATA`/`FIXUPP` pair holding all 283 bytes of code. [V]

| Record | Written by | Notes |
|---|---|---|
| `THEADR` | `obj_write_header` | Source file name as given on the command line, lower case. [S, V] |
| `COMENT` 00 | `obj_write_header` | Translator string `TC86 Borland Turbo C 2.0`. [S, V] |
| `COMENT` E9 | `omf_write_file_info` | One per source and include file: 4-byte DOS timestamp (`get_file_timestamp`) and the name; an empty E9 ends the list. TLINK and MAKE use it to check dependencies. A file opened twice is written once (`OmfSource.alias`). [S, V] |
| `LNAMES` | `obj_write_header` | Segment, class and group names. The group name appears twice, as the data group and as the BSS group, each with its own index. [V] |
| `SEGDEF` | `obj_end_module` | Three **prebuilt record images** (`segdef_records`, 3420:1C36), written byte for byte after the length field is filled in: code = `code_offset`, data = `data_size + string_pool_size`, BSS = `bss_size`. [S, V] |
| `GRPDEF` | `obj_end_module` | Segments whose group names match share a group index (`omf_seg_groups`); by default `DGROUP = _DATA + _BSS`. [S, V] |
| `EXTDEF` | `obj_end_module` | Referenced externals and runtime helpers. `FIDRQQ` appears whenever floating point is used (`float_used`): it pulls in the 8087 emulator or the real-8087 fixup library. [S, V] |
| `PUBDEF` | `obj_end_module` | One record per public symbol, in symbol-table order (not source order; deterministic). [V] |
| `LEDATA` + `FIXUPP` | `omf_write_segment_data` | Code and data are **buffered in memory blocks for the whole module** (`omf_new_data_block`) and written after the PUBDEFs, at most 1 KB per LEDATA, each followed by its fixups. [S, V] |
| `LINNUM` | `omf_write_line_records` | With `-y` or `-v`: (line, offset) pairs, kept sorted per file (`omf_add_line_number`). [S, V] |
| `COMENT` E0–EA | `omf_write_*_debug` | With `-v`: Borland debug records for Turbo Debugger. [V] |
| `MODEND` | `obj_end_module` | Also a prebuilt image (`modend_record`). [S, V] |

## 2. A fixup, decoded

`_str2` (`char *str2 = "hello";`) is a word in `_DATA` that holds the offset of a string literal. Its fixup in the `_DATA` LEDATA is `c4 0b 14 01 02`: [V]

| Bytes | Meaning |
|---|---|
| `c4 0b` | fixup, segment-relative, location = 16-bit offset, at offset 0x0B of the LEDATA |
| `14` | frame method F1 (group), target method T4 (segment, no displacement) |
| `01` | frame datum: group 1 = DGROUP |
| `02` | target datum: segment 2 = `_DATA` |

So the stored value is "offset of the literal relative to DGROUP", which is the `dw DGROUP:s@+6` in the `-S` listing. String literals and floating-point constants share one pool at the end of `_DATA` (label `s@`); `-d` merges identical literals. [V]

## 3. Debug information (`-v`)

With `-v`, 101 comment records were added for the test file, by class: [V]

| Class | Count | Seen as |
|---|---|---|
| E3 | 15 | type definitions; the first index is 0x18 (`omf_next_type_index`), lower indices are built-in types |
| E0, E1, E2 | 2, 16, 2 | symbol records (external, public) and structure members |
| E5 / E7 | 22 / 22 | scope begin and scope end (code offsets), one pair per block |
| E6 | 17 | local symbols of a scope |
| E8, EA | 1, 1 | source file and compile parameters [I] |

The class meanings follow Borland's debug-comment convention; E3, E5/E7 and the 0x18 starting index are confirmed against the code (`omf_write_type_debug`, `omf_write_scope_debug`, `begin_compile`), the rest is from the record contents. [S, I]

## 4. Memory models

The segment layout is fixed per model: [S, V]

| Model | Code | Data | DGROUP |
|---|---|---|---|
| tiny, small, compact | `_TEXT` | `_DATA`, `_BSS` | `_DATA` + `_BSS` |
| medium, large | `<module>_TEXT` | `_DATA`, `_BSS` | `_DATA` + `_BSS` |
| huge | `<module>_TEXT` | `<module>_DATA` | none; no separate BSS, and every function loads DS itself |

In the huge model the compiler cannot assume DS = DGROUP (`ds_not_dgroup`), so each function starts with `mov ax,T3_DATA; mov ds,ax`. The `-zX` options rename segments, classes and groups (`opt_zC_code_seg` …). [S, V]

## 5. Why the writer is shaped like this

- **Fixed skeleton, variable payload.** Because a TCC object always has the same three segments and one group, those records are static byte images with one length field patched in. Only symbols, data, fixups and debug records are generated.
- **Buffer the module, then write.** OMF wants segment lengths (SEGDEF), externals and publics before the data records that refer to them. Buffering the whole module's bytes in 1 KB blocks lets the writer emit records in that order after a single code-generation pass, at the cost of holding the module's code in memory.
- **Same stream as the listing.** The object back end consumes exactly the `CodeItem` stream the assembler back end prints, so `-S` output is a faithful listing of the object (labels like `@1`, `d@`, `b@`, `s@` are the listing's names for what are plain segment offsets in the object).
