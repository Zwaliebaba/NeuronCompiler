# 03 — Front end

The front end turns one source file into a checked AST, or into diagnostics. It knows C and nothing about the target beyond the data model in `Type` (LLP64: `char` 8 bits and signed, `short` 16, `int` and `long` 32, `long long` and pointers 64).

## §1 Source

`Source` loads a file into the translation-unit arena as bytes, appends a terminating NUL, and maps a byte offset back to a 1-based line and column for diagnostics. Line splicing (`\` newline) is handled by the lexer.

## §2 Lexer

`Lex` produces tokens on demand from a `Source`: identifiers, keywords and punctuators from `front/token.def`, integer constants with their suffixes, and end of file. Comments become whitespace. Keywords depend on the language mode: `_Countof` is a keyword only under `/std:c2y` (N3998 §6.5.4.5).

**Not yet implemented** ([15](15-roadmap.md)): the preprocessor. A line beginning with `#` is reported as NC2010 and skipped, so a file with directives fails rather than compiling wrongly. Floating, character and string literals are reported as NC2011.

## §3 Parser

`Parse` is a recursive-descent parser over the token stream, producing an AST in the translation-unit arena. The first slice accepts:

- external declarations: function definitions and function declarations, with `static` and `extern`;
- type specifiers for `void`, `bool`/`_Bool`, `char`, `short`, `int`, `long`, `long long`, `signed` and `unsigned` in any valid combination;
- statements: compound statements, declarations of local variables with initializers, expression statements and `return`;
- expressions: integer constants, identifiers, parentheses, casts, unary `+ - ~ !`, prefix and postfix `++ --`, binary `* / % + - << >> < > <= >= == != & ^ |`, `&& || ?:`, assignment and compound assignment, and the comma operator.

Anything else is a syntax error or NC2020 ("not yet supported"), never a silent miscompilation.

## §4 Semantic analysis

`Sema` resolves identifiers in nested block scopes, applies the integer promotions and the usual arithmetic conversions, checks that operands are scalar and that assignment targets are modifiable lvalues, and annotates every expression with its type. Functions must be declared before use; a later declaration must match. Constant expressions are evaluated in the target's types, never the host's.

**Restrictions of the first slice.** Expressions with side effects in the right operand of `&&` and `||`, or in either arm of `?:`, are reported as NC2021, because the first slice of NIR has no control flow ([05](05-ir.md)). Function calls are NC2022 until the back end has frames and unwind data ([06](06-arm64-backend.md)).
