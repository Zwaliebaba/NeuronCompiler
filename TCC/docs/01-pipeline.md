# Turbo C 2.0 (TCC.EXE): how the compiler is put together

This is a map of the Turbo C 2.0 command-line compiler, as recovered from the binary in the Ghidra project `/TCC.EXE` (all 678 functions named, 423 with prototypes). Names below are the ones in that project; addresses are `segment:offset`, and globals are in DGROUP `3420:xxxx`.

Every claim carries a tag saying how it is known:

- **[V]** verified by compiling test programs with the real TCC.EXE in DOSBox ([03-experiments.md](03-experiments.md));
- **[S]** read from the code in Ghidra;
- **[I]** inferred from the code, not confirmed.

## 1. The shape in one paragraph

TCC is a **one-pass compiler per function**. The lexer has the preprocessor built in; the parser does semantic analysis as it goes and builds expression trees; each function's statements are buffered as a list, optionally jump-optimized, then turned into 8086 code by a tree-walking code generator with a small register allocator. Code goes into a **code queue** that decides jump sizes, and from there to one of two interchangeable back ends: an assembler-text writer (`-S`) or an OMF object writer (`-c`). There is no intermediate representation between the expression trees and machine instructions. [S]

```mermaid
flowchart LR
    SRC[source] --> LEX[next_token<br/>lexer + preprocessor]
    LEX --> PARSE[parse_* <br/>parser + semantics]
    PARSE -->|declarations| SYM[symbols, types<br/>scopes]
    PARSE -->|function body| STMT[statement list<br/>stmt_head]
    STMT -->|-O| JOPT[optimize_jumps]
    JOPT --> CG[gen_stmt_list<br/>gen_expr_node]
    STMT --> CG
    CG --> RA[get_reg / spill<br/>regtrack -Z]
    CG --> CQ[code queue<br/>CodeItem]
    CQ --> BE{backend<br/>27 slots}
    BE -->|-S| ASM[asm_* writer<br/>.ASM]
    BE -->|-c| OBJ[obj_* / omf_*<br/>.OBJ]
```

## 2. Driver

`main` (1f7a:002d) saves the INT 18h/23h vectors, reads `TURBOC.CFG` and the command line (`parse_options` → `apply_option`, a `bsearch` over the 37-entry `option_table`), records the compile date and time, compiles each source file (`compile_file_and_report` → `compile_file`), and finally runs TLINK through a response file `turboc.$ln` (`link_program`) unless `-c` was given or errors occurred. The startup object and libraries for the chosen memory model come from `model_files` (`c0s.obj`, `cs.lib`, `maths.lib`, …). With `-B` or `asm` statements the compiler writes assembler and runs TASM (`run_assembler`, assembler name from `-E`). [S]

Fatal errors `longjmp` back to the top level (`top_level_jmpbuf`). The driver prints "Available memory" after each file from a low-water mark that the allocator keeps (`mem_low_water`). [S, V]

## 3. Lexer and preprocessor

There is no separate preprocessing pass. `next_token` (28ee:0037) reads characters straight from the current input buffer (`src_ptr`..`src_end`, refilled by `source_getc_slow`) and handles `#` directives itself through `pp_directive`, which looks the name up in `pp_directive_table` (12 entries) and calls the handler with the first character after the name. [S]

**Inputs are a stack of `Source` records** (`cur_source`): a file (0x41A bytes with a 1 KB buffer), a piece of macro text (22 bytes, handle 0xFFFE) or a static string. `#include` pushes a file and saves the includer's file name, line, OMF file index and `#if` stack in the new record. [S]

**Macros are expanded by pushing their text as a new input source.** At `#define` time `pp_read_line_text` stores the body with each parameter name replaced by a byte `0x80 | index`. At a call, `expand_macro_call` collects the argument texts into a `MacroArg` list and pushes the body; when `source_getc_slow` meets a `0x80|n` byte it pushes argument *n*'s text as another source. While a macro's text is being read, the macro's identifier is temporarily bound to whatever it shadowed, so a self-reference does not expand again; the binding is restored when the source is popped. [S] `#define y (y + 1)` then `return y;` compiles to `mov ax,_y; inc ax`, so the expansion does stop after one level. [V]

**Identifiers are interned** in a 1024-bucket hash table (`ident_hash`, `intern_name`). Each `Ident` has a single `binding` pointer to the innermost visible `Symbol` or `Macro`, and each of those links to the binding it shadows. A lookup is therefore one hash probe plus one pointer, and leaving a scope pops bindings. Macros live in the same chain as ordinary symbols (storage class 12). [S]

`line_mode` makes the lexer return newlines as tokens; it is set while reading directives, macro bodies and `asm` statements, and in `#if` expressions it makes `fold_tree` turn unknown identifiers into 0. [S]

Predefined macros include `__TURBOC__`, `__MSDOS__`, `__FILE__`, `__LINE__`, `__DATE__`, `__TIME__`, the model macro (`__SMALL__` etc. from `model_table`) and `__PASCAL__`/`__CDECL__`. `__DATE__` zero-pads the day (`Dec 01 2026`), where ANSI C specifies a space. [S, V]

## 4. Parser and semantic analysis

Hand-written recursive descent: `parse_translation_unit` → `parse_decl_specifiers` / `parse_declaration`, `parse_statement`, and expressions by precedence climbing (`parse_binary_expr` with the precedence table at 3420:49DC). Semantic checks, implicit conversions (`convert_expr`) and constant folding (`fold_tree`) happen while the tree is built. [S]

**Declarators** are parsed into a chain of `Declarator` nodes (pointer, array, function, modifier), recycled through a free list, and then turned into a type by `build_declarator_type`. `near`/`far`/`huge`, `cdecl`/`pascal` and `interrupt` are carried in the declarator's modifier word. [S]

**Types are interned**: `intern_type` looks a candidate type up in a hash table and returns the existing node when an identical one exists, so type equality is pointer equality. `Type` is 14 bytes: base type, kind, flags, tag and dimension. [S]

**Scopes** are `Scope` records (symbols, tags, child scopes); `Symbol` is 20 bytes (name, shadow link, storage class, flags, offset, type, use count, segment kind). Static locals have no names in the output: they are addressed as offsets from the segment-start labels `d@` and `b@`. [S, V]

Expression trees are 14-byte `Node`s (operator, type, two children). In the code generator the same node doubles as an operand descriptor (register, memory or immediate), which is why some fields have two meanings. [S]

## 5. Per-function buffering and the jump optimizer

The statements of a function are not compiled as they are parsed. `parse_statement` appends records to a doubly linked list (`stmt_head` 5084): expression statements, conditional jumps, jumps, labels, `switch` and scope markers. Labels are `Node`s placed in that list. When the function ends, `gen_function_body` runs: [S]

1. `optimize_jumps` (only with `-O`) works on the list until nothing changes: it retargets jumps to jumps, cross-jumps identical tails onto one label, deletes code after an unconditional jump and removes jumps to the next statement. [S] Without `-O` a `return` produces `jmp short @1` to the very next instruction; with `-O` that jump disappears and `je @2 / @2: jmp @1` becomes `je @1`. [V]
2. `gen_function_prologue`, `gen_stmt_list`, `gen_function_epilogue`. [S]

A function with no locals and no parameters gets no `bp` frame. [V]

## 6. Code generation

`gen_stmt_list` walks the list; expressions go to `gen_expr_node` (1abb:0006), a large dispatcher over (operator, operand kind) through a table of 19 kinds per operator. It emits instructions through `gen_insn` and the `gen_op_*` helpers and calls runtime helpers for what the 8086 cannot do inline (`LXMUL@` for 32-bit multiply, the `F_*` helpers, 8087 instructions with the `FIDRQQ` emulator fixups). [S, V]

**Registers.** `reg_desc` holds a descriptor per register (busy flag, LRU stamp, current value). `get_reg` returns a free register of the wanted class, spilling the least recently used one when none is free. Register variables (`SI`, `DI`) are assigned automatically unless `-r-`. [S, V]

**Register tracking (`-Z`).** `regtrack` (13 × 20 bytes) remembers, for each register, up to two memory locations whose value it holds. A load of a location already in a register becomes a register move, and a store or call forgets the affected entries. [S] With `-Z`, `xor di,di; xor si,si` becomes `xor di,di; mov si,di`. [V]

**`switch`** becomes a jump table in the code segment (`jmp word ptr cs:@17[bx]`) when the cases are dense, and a compare chain otherwise. [V]

**Calls.** Arguments are pushed right to left for `cdecl` and left to right for `pascal`; `pascal` names are upper-cased and the callee pops with `ret n`. A `far` function in the same segment is called with `push cs` followed by a near call. Interrupt functions save every register and load DS. [V]

## 7. The code queue and jump sizing

Generated code does not go straight to the output. Plain bytes accumulate in a 4 KB ring (`work_buf`); everything else (labels, jumps, conditional jumps, fixups, line markers) becomes a 20-byte `CodeItem` in a queue (`code_head`/`code_tail`). Each item carries a minimum and maximum size, and the queue keeps running sums of both (`queue_min_size`, `queue_max_size`). [S]

`code_resolve_and_emit` decides jump sizes as soon as it safely can: a jump to the label that immediately follows is deleted; a jump whose target is known to be within short range is emitted short; otherwise it is emitted long. A conditional jump that is out of range becomes the inverted short jump over a near `jmp`, because the 8086 has no near conditional jump. [S] Branching over a 0x186-byte body produced `7F 03 E9 86 01`: `jg` over a near `jmp`. [V]

Items that are resolved are handed to the back end in order, so the queue only ever holds the unresolved window. This is TCC's branch relaxation: incremental and single-pass rather than iterated to a fixed point. [S]

## 8. Two back ends behind one interface

The code generator calls the back end through `backend` (3420:4F2E), a table of 27 far function pointers. Two tables exist, `asm_backend` (0B10) and `obj_backend` (1A78); whichever back end starts the file copies its own table into `backend` (`asm_begin_file` / `obj_begin_file`). Slots include begin and end module, begin a segment, emit a code item, define a symbol, align, emit inline text and end a function. Both back ends see exactly the same stream, which is why the `-S` listing and the object file always agree. [S]

The object back end is described in [02-omf-output.md](02-omf-output.md).

## 9. Memory

TCC runs in 640 KB, and its memory handling shows it: [S]

- `xalloc` allocates for the rest of the compilation and is never freed (identifiers, type nodes, file names).
- `mem_alloc` / `mem_free` is a first-fit free list (K&R style: `freelist_base` sentinel and `freelist_rover`) for records with a dynamic lifetime (macros, `#if` frames, include sources).
- `arena_alloc` hands out memory from 1 KB chunks. After every top-level declaration, `parse_translation_unit` calls `arena_release_all`, which puts all chunks back on the arena's free list. Trees, statement records, labels and symbols of a function's locals therefore live exactly as long as one external declaration (one function).
- `heap_mark` / `heap_reset_to_mark` reset the far heap once per source file (`compile_file`).
- Fixed-size records are recycled through their own free lists (`declarator_free`, `code_free`, `macro_source_free`).
- The far heap is managed with the runtime's `_heapbase`/`_brklvl`/`_heaptop` pointers (`alloc_far_block`).

## 10. What stands out

- **One representation from parsing to code generation.** Trees go straight to instructions; per-function buffering of *statements* is the only global view, and it is enough for the jump optimizer and for allocating register variables.
- **Interning everywhere.** Identifiers, types and (with `-d`) string literals are deduplicated, which gives cheap equality.
- **Shadow chains instead of scope tables.** Name lookup is one hash probe and one pointer.
- **Macro expansion by pushing input sources.** There is no token-list expansion; macro text is rescanned like a file.
- **Branch sizing in a streaming queue** with min/max sizes, instead of a separate relaxation pass.
- **One code generator with swappable emitters** (text and object) behind a function-pointer table.
