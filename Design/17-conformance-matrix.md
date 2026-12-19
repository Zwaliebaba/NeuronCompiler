# 17 — Language, header and runtime conformance matrix

One row per clause of ISO/IEC 9899:2024 (C23), with the `/std:c2y` additions of WG14 N3998 marked **c2y**. Microsoft extensions are listed separately at the end, so that an ISO claim never rests on one. Status is **Yes** (implemented and tested), **Partial** (the subset named is implemented and tested; the rest is diagnosed as not supported), **No** (diagnosed as not supported) or **N/A**. A row says **Yes** only when the tests named exercise it natively on Windows on Arm.

Anything not yet implemented is rejected with a stable diagnostic and no object is written; `ncc` never compiles an unsupported construct silently.

Last reviewed 2026-12-18, at milestone M1 ([15](15-roadmap.md)).

## Language (clause 6)

| Clause | Subject | Status | Tests | Notes |
|---|---|---|---|---|
| 5.1.1.2 | Translation phases | Partial | `test_lex.c` | Phases 1–3 and 7 for one file: line splices, comments. Phase 4 (preprocessing) is NC2010. Trigraphs were removed in C23. |
| 6.2.5, 6.2.6 | Types and representations | Partial | `test_core.c`, `test_compile.c` | `void`, `bool`, `char`, `short`, `int`, `long`, `long long` and their signed and unsigned forms; LLP64. Floating, complex, pointer, array, structure, union, atomic and `_BitInt` types are NC2020/NC2023. |
| 6.2.1, 6.2.2 | Scopes and linkage | Partial | `test_compile.c` | Block and file scope for functions, parameters and locals; external and internal linkage for functions. File-scope objects are NC2020. |
| 6.3.1 | Arithmetic conversions | Yes | `test_compile.c`, `ops.c` | Integer promotions, usual arithmetic conversions, conversions to `bool`, truncation and extension. |
| 6.4.1, 6.4.2 | Keywords, identifiers | Partial | `test_lex.c` | ASCII identifiers. Universal character names and non-ASCII identifiers are NC2001. |
| 6.4.4.1 | Integer constants | Partial | `test_lex.c` | Decimal, octal, hexadecimal and binary, digit separators, the `u`, `l` and `ll` suffixes and the type-selection table for LLP64. The `wb` suffixes are NC2002 until `_BitInt` exists. |
| 6.4.4.2–6.4.5 | Floating, character, string literals | No | `test_lex.c` | NC2011. |
| 6.4.6 | Punctuators | Yes | `test_lex.c` | Digraphs are not yet recognized. |
| 6.5.2.2 | Function calls | Partial | `test_compile.c`, `calls.c` | Calls of a named function with a prototype and integer arguments, in both directions with MSVC; any number of arguments. Arguments are converted as if by assignment. Calls through pointers and variadic calls are M6. NC2053–NC2055. |
| 6.5.2.4, 6.5.3.1 | Increment and decrement | Yes | `ops.c` | |
| 6.5.3.3 | Unary arithmetic | Yes | `ops.c` | |
| 6.5.3.4, 6.5.3.5 | `sizeof`, `alignof` | No | | NC2023. |
| 6.5.3.6 **c2y** | `_Countof` (N3998 §6.5.4.5) | Partial | `test_lex.c` | A keyword in `/std:c2y` only, an identifier in `/std:c23`. The operator is NC2023 until M4. |
| 6.5.4 | Casts | Partial | `ops.c` | Between the integer types listed above. |
| 6.5.5–6.5.14 | Binary operators | Yes | `test_compile.c`, `ops.c`, `mix.c` | Division and remainder by zero and `INT_MIN / -1` are undefined; constant folding gives the ARM64 instruction's result so `/Od` and `/O2` agree. |
| 6.5.13, 6.5.14 | `&&`, `||` | Partial | `ops.c`, `flow.c` | Integer operands. A right operand with side effects is evaluated only when needed. |
| 6.5.15 | Conditional operator | Partial | `ops.c`, `flow.c` | Integer and `void` arms. Only the chosen arm is evaluated when either has side effects. |
| 6.5.16 | Assignment, compound assignment | Partial | `ops.c` | To parameters and locals. |
| 6.5.17 | Comma operator | Yes | `ops.c` | |
| 6.6 | Constant expressions | Partial | `test_compile.c` | Integer folding in expressions. Integer constant expressions where the grammar requires one (array bounds, `case`, `static_assert`) arrive with those constructs. |
| 6.7.1 | Storage classes | Partial | `test_compile.c` | `static` and `extern` on functions. `auto`, `register`, `thread_local`, `constexpr`, `typedef` are NC2023. |
| 6.7.2 | Type specifiers | Partial | `test_compile.c` | The integer specifiers and `void`. |
| 6.7.4 | Type qualifiers | Partial | | `const` is accepted on scalars. `volatile`, `restrict`, `_Atomic` are NC2023. |
| 6.7.7 | Function declarators | Partial | `test_compile.c` | Prototypes, `(void)` and `()` meaning no parameters. Variadic declarators are NC2020. |
| 6.7.11 | Initialization | Partial | `ops.c` | Scalar locals, with or without braces. |
| 6.7.12 | Attributes | No | | NC2023. |
| 6.7.13 | `static_assert` | No | | NC2023 (M4). |
| 6.8 | Statements | Partial | `test_compile.c`, `flow.c` | Compound, expression, `return`, declarations, empty, `if`, `switch` with `case` and `default`, `while`, `do`, `for`, `goto` with labels, `break`, `continue`. A `switch` is a chain of comparisons. |
| 6.9.1 | Function definitions | Yes | `test_compile.c`, `mix.c`, `ops.c` | Any number of integer parameters; the ninth and later come from the stack. A missing `return` in a non-`void` function is warning NC4001, except in `main`, which returns 0. |
| 6.9.2 | External object definitions | No | | NC2020 (M6). |
| 6.10 | Preprocessing directives | No | `test_lex.c` | NC2010 (M5). |

## Headers and runtime (clause 7)

| Clause | Subject | Status | Notes |
|---|---|---|---|
| 7.1–7.33 | Standard headers | No | `ncc` reads no headers until the preprocessor exists (M5). The CRT is the UCRT, selected by `/MT`, `/MTd`, `/MD` or `/MDd` through `.drectve` ([12](12-driver.md)). |

## Microsoft extensions

| Extension | Status | Notes |
|---|---|---|
| `long` is 32 bits (LLP64) | Yes | The Windows data model, not an extension to ISO C; listed because it differs from LP64 hosts. |
| Everything else | No | Needed for the UCRT and Windows SDK headers at M5; each is listed here when it lands. |
