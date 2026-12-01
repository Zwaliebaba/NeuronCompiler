# 03 — Front end

## 1. Source manager

Each file is read whole into the session arena and terminated with a NUL. There is no small input buffer and no refill path, as there was in Turbo C, because memory is no longer the constraint. A file is identified by a 16-bit file id; a source location is a 32-bit packed value (file id and offset), turned into line and column only when a diagnostic or a line directive needs them, using a per-file table of line starts.

`#include` searches the including file's directory for `"..."`, then the `-I` directories in order, then `ncc`'s own `include/`. Files are opened once per path: `#pragma once` and the classic include-guard pattern (`#ifndef X` / `#define X` … `#endif` around the whole file) are both detected, and a guarded file whose macro is still defined is not reopened.

## 2. Lexer

The lexer is hand-written and produces one token per call; there is no separate tokenizing pass. A token holds its kind, its flags (whitespace before it, first on its line), its location and a payload: an interned identifier, a number's spelling, or a string literal's bytes. Line splices (`\` before a newline) are handled in the character reader, so the rest of the lexer never sees them. Trigraphs are not supported (removed in C23, rare before).

Numbers are lexed as *pp-numbers* and converted when the parser needs a value. Integer conversion follows C17 §6.4.4.1 with the LLP64 sizes from §6. Floating-point literals are converted by `ncc`'s own correctly rounded routine, not the host's `strtod`, so the result does not depend on the host (02 §4).

## 3. Identifiers and scopes

Identifiers are interned in one hash table, so equal names are equal pointers. Each `Ident` carries the current bindings for its name:

```c
typedef struct Ident
{
  const char* name;
  u32 hash;
  u16 lengthBytes;
  u16 keyword;          // keyword id, or 0
  struct Macro* macro;  // current macro definition, or null
  struct Symbol* symbol; // innermost ordinary identifier in scope
  struct Symbol* tag;   // innermost struct/union/enum tag in scope
} Ident;
```

Each `Symbol` points to the binding it shadows. Entering a scope pushes; leaving a scope walks that scope's symbols and restores each `Ident`'s previous binding. A name lookup is therefore one hash probe at lexing time and one pointer read at parse time. This is Turbo C's shadow-chain design (`Ident.binding` and `Symbol.shadowed` in TCC), kept because nothing is cheaper. Labels have their own per-function table.

## 4. Preprocessor

The preprocessor sits between the lexer and the parser and works on tokens. It is fully conforming: object-like and function-like macros, `#` and `##`, variadic macros with `__VA_ARGS__` and (C23) `__VA_OPT__`, `#if` with full integer constant expressions in `intmax_t`/`uintmax_t`, `defined`, `__has_include`, `#line`, `#error`, `#pragma` and `_Pragma`.

Expansion uses a stack of token sources: a file, or a macro's replacement list with its arguments substituted. Rescanning reads from the top of that stack, so a macro body is read like more input. That idea comes from Turbo C, which pushes macro text as a new input source. `ncc` pushes *tokens* instead of text, because the C standard defines `#`, `##` and rescanning on tokens, and text rescanning gets their corner cases wrong. Recursion is prevented the standard way: while a macro's expansion is on the stack, the macro is disabled, and an identifier token met in that state is marked so that it never expands later (the "painted blue" rule).

`-E` writes the token stream back as text, with line markers.

Predefined macros include `__STDC__`, `__STDC_VERSION__` (`201710L` in C17 mode, `202311L` in C23 mode), `__STDC_HOSTED__`, the `__STDC_NO_*__` macros from 01 §3, `_WIN32`, `_WIN64`, `_M_ARM64`, `__aarch64__`, `__ncc__` (the version), and `__DATE__`/`__TIME__` (02 §4). `_MSC_VER` is not defined: headers that test it would expect all of MSVC.

## 5. Parser and semantics

The parser is recursive descent, with precedence climbing for binary operators. Semantic analysis happens as each construct is parsed. When an expression tree is built, it is already typed, every implicit conversion (integer promotion, usual arithmetic conversions, array and function decay, lvalue conversion) is an explicit `Cast` node, and constant subexpressions are folded. The code generator therefore never applies a C conversion rule itself.

Declarators are parsed into a short chain of derivations (pointer, array, function) and then turned into a type, the way Turbo C does it (`Declarator` records and `build_declarator_type`). The type-name ambiguity (`(T)*x`) is resolved by asking whether the identifier is currently bound to a typedef.

Statements are not compiled as they are parsed: they are appended to the function buffer (04 §1). Control flow is lowered into labels and jumps as it is parsed. `while` becomes a label, a conditional jump and a back jump; `switch` becomes a selector and a case table; `break` and `continue` become jumps to the enclosing loop's labels.

## 6. Types

Types are interned. Pointer, array and function types are looked up in a hash table keyed on their parts, so two structurally identical derived types are one object and type identity is pointer equality. Turbo C does the same (`intern_type`). Struct, union and enum types are nominal: each tag declaration creates a new type. Qualifiers are part of the interned type.

`types_compatible` implements C17 §6.2.7 on top of that: qualifiers, arrays of unknown size, and functions without prototypes (accepted in C17 mode, diagnosed in C23 mode).

**Data layout** follows Microsoft's ARM64 ABI (05 §1). Struct layout is natural alignment, and `#pragma pack` lowers it. Bit-fields follow MSVC's rules, not the System V rules: a bit-field is allocated in a unit of its declared type; a bit-field whose declared type has a different size from the previous one starts a new unit; a field that does not fit in the current unit starts the next one; an unnamed zero-width bit-field closes the unit. These rules decide `sizeof` and member offsets, so they are tested against `clang --target=aarch64-pc-windows-msvc` on a corpus of structs (08 §4).

## 7. Initializers and data

An initializer for an object with static storage is turned into a data image: a byte array and a list of relocations (`symbol + offset` at a byte position), built by a small designated-initializer engine that handles brace elision, designators and string literals for character arrays. The image goes straight to the data emitter (06 §5); nothing is kept once it is written.

Initializers of automatic objects become statements in the function buffer: element stores in the common case, or a zeroing `memset` followed by stores when most of the object is zero.

String literals are pooled per translation unit, and identical literals share one label.
