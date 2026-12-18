/* lex.h — tokens and the lexer (Design/03 §2). */
#ifndef NC_LEX_H
#define NC_LEX_H

#include "../core/arena.h"
#include "../core/core.h"
#include "../core/diag.h"
#include "source.h"

typedef enum LexKind
{
  LexKindEof,
  LexKindIdent,
  LexKindNumber,
#define LEX_KEYWORD(name, spelling, mode) LexKindKw##name,
#define LEX_PUNCT(name, spelling) LexKindPunct##name,
#include "token.def"
#undef LEX_KEYWORD
#undef LEX_PUNCT
  LexKindCount
} LexKind;

typedef enum LexLanguage
{
  LexLanguageC23,
  LexLanguageC2y
} LexLanguage;

/* The type an integer constant has by C23 §6.4.4.1, before any target mapping. */
typedef enum LexIntType
{
  LexIntTypeInt,
  LexIntTypeUnsignedInt,
  LexIntTypeLong,
  LexIntTypeUnsignedLong,
  LexIntTypeLongLong,
  LexIntTypeUnsignedLongLong
} LexIntType;

typedef struct LexToken
{
  u16 kind;   /* LexKind */
  u8 intType; /* LexIntType, for LexKindNumber */
  u8 atLineStart;
  u32 offset;       /* byte offset of the first character */
  u32 length;       /* in bytes */
  const char* text; /* identifier spelling, arena-owned; nullptr otherwise */
  u64 value;        /* for LexKindNumber */
} LexToken;

typedef struct Lexer
{
  const Source* source;
  Arena* arena;
  Diag* diag;
  u32 pos;
  u8 language; /* LexLanguage */
  u8 atLineStart;
} Lexer;

void LexInit(Lexer* _lexer, const Source* _source, Arena* _arena, Diag* _diag, LexLanguage _language);
/* Returns the next token. Errors are reported and skipped, so the result is always a token. */
LexToken LexNext(Lexer* _lexer);
/* The spelling of a keyword or punctuator, or a description of any other kind. */
const char* LexKindSpelling(LexKind _kind);
/* Reports `_id` at `_offset` in the lexer's source, passing one string argument (or none). */
void LexReport(const Source* _source, Diag* _diag, u32 _offset, DiagId _id, const char* _argument);

#endif
