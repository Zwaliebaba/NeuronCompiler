/* lex.c */
#include "lex.h"

#include <string.h>

typedef enum LexMode
{
  LexModeAll,
  LexModeC2y
} LexMode;

typedef struct LexSpelling
{
  const char* text;
  u16 kind;  /* LexKind */
  u8 length; /* bytes */
  u8 mode;   /* LexMode */
} LexSpelling;

// clang-format off
static const LexSpelling LEX_KEYWORDS[] = {
#define LEX_KEYWORD(name, spelling, mode) {spelling, (u16)LexKindKw##name, (u8)(sizeof spelling - 1u), (u8)LexMode##mode},
#include "token.def"
#undef LEX_KEYWORD
};

static const LexSpelling LEX_PUNCTS[] = {
#define LEX_PUNCT(name, spelling) {spelling, (u16)LexKindPunct##name, (u8)(sizeof spelling - 1u), (u8)LexModeAll},
#include "token.def"
#undef LEX_PUNCT
};
// clang-format on

enum
{
  LEX_KEYWORD_COUNT = (int)(sizeof LEX_KEYWORDS / sizeof LEX_KEYWORDS[0]),
  LEX_PUNCT_COUNT = (int)(sizeof LEX_PUNCTS / sizeof LEX_PUNCTS[0])
};

void LexInit(Lexer* _lexer, const Source* _source, Arena* _arena, Diag* _diag, LexLanguage _language)
{
  memset(_lexer, 0, sizeof *_lexer);
  _lexer->source = _source;
  _lexer->arena = _arena;
  _lexer->diag = _diag;
  _lexer->language = (u8)_language;
  _lexer->atLineStart = 1;
}

void LexReport(const Source* _source, Diag* _diag, u32 _offset, DiagId _id, const char* _argument)
{
  u32 line = 0;
  u32 column = 0;
  SourceLocate(_source, _offset, &line, &column);
  DiagReport(_diag, _source->fileName, line, column, _id, _argument);
}

const char* LexKindSpelling(LexKind _kind)
{
  switch (_kind)
  {
  case LexKindEof:
    return "end of file";
  case LexKindIdent:
    return "identifier";
  case LexKindNumber:
    return "constant";
  default:
    break;
  }
  for (int i = 0; i < LEX_KEYWORD_COUNT; i++)
  {
    if (LEX_KEYWORDS[i].kind == (u16)_kind)
    {
      return LEX_KEYWORDS[i].text;
    }
  }
  const char* spelling = nullptr;
  for (int i = 0; i < LEX_PUNCT_COUNT && spelling == nullptr; i++)
  {
    if (LEX_PUNCTS[i].kind == (u16)_kind)
    {
      spelling = LEX_PUNCTS[i].text;
    }
  }
  NC_ASSERT(spelling != nullptr);
  return spelling;
}

/* True if `_text` begins with the `_length` bytes of `_prefix`. Stops at the first mismatch, so it
 * never reads past the NUL that ends the source. */
static bool StartsWith(const u8* _text, const char* _prefix, u32 _length)
{
  for (u32 i = 0; i < _length; i++)
  {
    if (_text[i] != (u8)_prefix[i])
    {
      return false;
    }
  }
  return true;
}

static bool IsIdentStart(u8 _c)
{
  return (_c >= 'a' && _c <= 'z') || (_c >= 'A' && _c <= 'Z') || _c == '_';
}

static bool IsDigit(u8 _c)
{
  return _c >= '0' && _c <= '9';
}

static bool IsIdentContinue(u8 _c)
{
  return IsIdentStart(_c) || IsDigit(_c);
}

/* Value of `_c` as a digit in base 16, or 16 if it is not one. */
static u32 DigitValue(u8 _c)
{
  if (_c >= '0' && _c <= '9')
  {
    return (u32)(_c - '0');
  }
  if (_c >= 'a' && _c <= 'f')
  {
    return (u32)(_c - 'a') + 10u;
  }
  if (_c >= 'A' && _c <= 'F')
  {
    return (u32)(_c - 'A') + 10u;
  }
  return 16u;
}

/* Skips whitespace, comments and line splices, and reports an unterminated comment. */
static void SkipSpace(Lexer* _lexer)
{
  const u8* text = _lexer->source->text;
  for (;;)
  {
    u8 c = text[_lexer->pos];
    if (c == '\n')
    {
      _lexer->atLineStart = 1;
      _lexer->pos++;
    }
    else if (c == ' ' || c == '\t' || c == '\r' || c == '\v' || c == '\f')
    {
      _lexer->pos++;
    }
    else if (c == '\\' && (text[_lexer->pos + 1u] == '\n' || (text[_lexer->pos + 1u] == '\r' && text[_lexer->pos + 2u] == '\n')))
    {
      _lexer->pos += text[_lexer->pos + 1u] == '\n' ? 2u : 3u;
    }
    else if (c == '/' && text[_lexer->pos + 1u] == '/')
    {
      while (text[_lexer->pos] != 0 && text[_lexer->pos] != '\n')
      {
        _lexer->pos++;
      }
    }
    else if (c == '/' && text[_lexer->pos + 1u] == '*')
    {
      u32 start = _lexer->pos;
      _lexer->pos += 2u;
      while (text[_lexer->pos] != 0 && !(text[_lexer->pos] == '*' && text[_lexer->pos + 1u] == '/'))
      {
        _lexer->pos++;
      }
      if (text[_lexer->pos] == 0)
      {
        LexReport(_lexer->source, _lexer->diag, start, DiagIdUnterminatedComment, nullptr);
        return;
      }
      _lexer->pos += 2u;
    }
    else
    {
      return;
    }
  }
}

/* Skips the rest of a preprocessing directive, honouring line splices. */
static void SkipDirective(Lexer* _lexer)
{
  const u8* text = _lexer->source->text;
  while (text[_lexer->pos] != 0 && text[_lexer->pos] != '\n')
  {
    if (text[_lexer->pos] == '\\' && text[_lexer->pos + 1u] == '\n')
    {
      _lexer->pos++;
    }
    _lexer->pos++;
  }
}

/* Chooses the type of an integer constant by C23 §6.4.4.1 for the LLP64 target, where int and long
 * are 32 bits and long long is 64. Returns false if no type in the list holds the value. */
static bool ChooseIntType(u64 _value, bool _decimal, bool _unsignedSuffix, u32 _longCount, LexIntType* _type)
{
  static const LexIntType CANDIDATES[] = {LexIntTypeInt,          LexIntTypeUnsignedInt, LexIntTypeLong,
                                          LexIntTypeUnsignedLong, LexIntTypeLongLong,    LexIntTypeUnsignedLongLong};
  u32 first = _longCount == 0 ? 0u : (_longCount == 1 ? 2u : 4u);
  for (u32 i = first; i < 6u; i++)
  {
    LexIntType type = CANDIDATES[i];
    bool isUnsigned = (i % 2u) == 1u;
    if (_unsignedSuffix && !isUnsigned)
    {
      continue;
    }
    if (_decimal && !_unsignedSuffix && isUnsigned)
    {
      continue;
    }
    bool is64 = i >= 4u;
    u64 limit = is64 ? (isUnsigned ? UINT64_MAX : (u64)INT64_MAX) : (isUnsigned ? (u64)UINT32_MAX : (u64)INT32_MAX);
    if (_value <= limit)
    {
      *_type = type;
      return true;
    }
  }
  return false;
}

static LexToken LexNumber(Lexer* _lexer, LexToken _token)
{
  const u8* text = _lexer->source->text;
  u32 start = _lexer->pos;
  /* A pp-number: digits, letters, underscores, periods, digit separators, and signs after e/p. */
  u32 end = start;
  for (;;)
  {
    u8 c = text[end];
    if (IsIdentContinue(c) || c == '.')
    {
      end++;
    }
    else if (c == '\'' && IsIdentContinue(text[end + 1u]))
    {
      end++;
    }
    else if ((c == '+' || c == '-') && end > start &&
             (text[end - 1u] == 'e' || text[end - 1u] == 'E' || text[end - 1u] == 'p' || text[end - 1u] == 'P'))
    {
      end++;
    }
    else
    {
      break;
    }
  }
  _lexer->pos = end;
  _token.kind = (u16)LexKindNumber;
  _token.length = end - start;
  char* spelling = ArenaStrndup(_lexer->arena, (const char*)text + start, end - start);

  u32 base = 10;
  u32 i = start;
  if (text[i] == '0' && (text[i + 1u] == 'x' || text[i + 1u] == 'X'))
  {
    base = 16;
    i += 2u;
  }
  else if (text[i] == '0' && (text[i + 1u] == 'b' || text[i + 1u] == 'B'))
  {
    base = 2;
    i += 2u;
  }
  else if (text[i] == '0')
  {
    base = 8;
  }

  u64 value = 0;
  bool overflow = false;
  u32 digits = 0;
  bool lastWasSeparator = false;
  for (; i < end; i++)
  {
    u8 c = text[i];
    if (c == '\'')
    {
      if (digits == 0 || lastWasSeparator)
      {
        break;
      }
      lastWasSeparator = true;
      continue;
    }
    u32 digit = DigitValue(c);
    if (digit >= base)
    {
      break;
    }
    lastWasSeparator = false;
    if (value > (UINT64_MAX - digit) / base)
    {
      overflow = true;
    }
    value = value * base + digit;
    digits++;
  }

  /* What remains must be an integer suffix: u, l, ll in either order and case. */
  bool unsignedSuffix = false;
  u32 longCount = 0;
  bool valid = (digits != 0 || base == 8) && !lastWasSeparator;
  while (valid && i < end)
  {
    u8 c = text[i];
    if ((c == 'u' || c == 'U') && !unsignedSuffix)
    {
      unsignedSuffix = true;
      i++;
    }
    else if ((c == 'l' || c == 'L') && longCount == 0)
    {
      if (i + 1u < end && text[i + 1u] == c)
      {
        longCount = 2;
        i += 2u;
      }
      else
      {
        longCount = 1;
        i++;
      }
    }
    else
    {
      valid = false;
    }
  }

  for (u32 j = start; j < end; j++)
  {
    if (text[j] == '.' || ((text[j] == 'e' || text[j] == 'E') && base == 10) || text[j] == 'p' || text[j] == 'P')
    {
      LexReport(_lexer->source, _lexer->diag, start, DiagIdLiteralNotSupported, "floating");
      _token.value = 0;
      return _token;
    }
  }
  if (!valid)
  {
    LexReport(_lexer->source, _lexer->diag, start, DiagIdInvalidNumber, spelling);
    return _token;
  }
  LexIntType type = LexIntTypeInt;
  if (overflow || !ChooseIntType(value, base == 10, unsignedSuffix, longCount, &type))
  {
    LexReport(_lexer->source, _lexer->diag, start, DiagIdNumberTooLarge, spelling);
    return _token;
  }
  _token.value = value;
  _token.intType = (u8)type;
  return _token;
}

LexToken LexNext(Lexer* _lexer)
{
  const u8* text = _lexer->source->text;
  for (;;)
  {
    SkipSpace(_lexer);
    LexToken token;
    memset(&token, 0, sizeof token);
    token.offset = _lexer->pos;
    token.atLineStart = _lexer->atLineStart;
    _lexer->atLineStart = 0;
    u8 c = text[_lexer->pos];

    if (c == 0)
    {
      if (_lexer->pos < _lexer->source->sizeBytes)
      {
        LexReport(_lexer->source, _lexer->diag, _lexer->pos, DiagIdNotSupported, "a NUL character in the source");
        _lexer->pos++;
        continue;
      }
      token.kind = (u16)LexKindEof;
      return token;
    }

    if (c == '#' && token.atLineStart)
    {
      LexReport(_lexer->source, _lexer->diag, _lexer->pos, DiagIdDirectiveNotSupported, nullptr);
      SkipDirective(_lexer);
      continue;
    }

    if (IsIdentStart(c))
    {
      u32 start = _lexer->pos;
      while (IsIdentContinue(text[_lexer->pos]))
      {
        _lexer->pos++;
      }
      u32 length = _lexer->pos - start;
      if ((c == 'L' || c == 'u' || c == 'U') && (text[_lexer->pos] == '\'' || text[_lexer->pos] == '"') && length <= 2u)
      {
        continue; /* an encoding prefix: the literal that follows is reported below */
      }
      token.length = length;
      token.kind = (u16)LexKindIdent;
      for (int k = 0; k < LEX_KEYWORD_COUNT; k++)
      {
        const LexSpelling* keyword = &LEX_KEYWORDS[k];
        if (keyword->length == length && memcmp(keyword->text, text + start, length) == 0)
        {
          if (keyword->mode == (u8)LexModeAll || _lexer->language == (u8)LexLanguageC2y)
          {
            token.kind = keyword->kind;
          }
          break;
        }
      }
      if (token.kind == (u16)LexKindIdent)
      {
        token.text = ArenaStrndup(_lexer->arena, (const char*)text + start, length);
      }
      return token;
    }

    if (IsDigit(c) || (c == '.' && IsDigit(text[_lexer->pos + 1u])))
    {
      return LexNumber(_lexer, token);
    }

    if (c == '\'' || c == '"')
    {
      LexReport(_lexer->source, _lexer->diag, _lexer->pos, DiagIdLiteralNotSupported, "character and string");
      u8 quote = c;
      _lexer->pos++;
      while (text[_lexer->pos] != 0 && text[_lexer->pos] != quote && text[_lexer->pos] != '\n')
      {
        if (text[_lexer->pos] == '\\' && text[_lexer->pos + 1u] != 0)
        {
          _lexer->pos++;
        }
        _lexer->pos++;
      }
      if (text[_lexer->pos] == quote)
      {
        _lexer->pos++;
      }
      continue;
    }

    for (int k = 0; k < LEX_PUNCT_COUNT; k++)
    {
      const LexSpelling* punct = &LEX_PUNCTS[k];
      if (StartsWith(text + _lexer->pos, punct->text, punct->length))
      {
        token.kind = punct->kind;
        token.length = punct->length;
        _lexer->pos += punct->length;
        return token;
      }
    }

    u32 line = 0;
    u32 column = 0;
    SourceLocate(_lexer->source, _lexer->pos, &line, &column);
    DiagReport(_lexer->diag, _lexer->source->fileName, line, column, DiagIdUnexpectedCharacter, (unsigned)c);
    _lexer->pos++;
  }
}
