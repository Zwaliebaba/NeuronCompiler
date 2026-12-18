/* check_tree.c — the repository tree checker (AGENTS.md §1, §2, §6): R2 type affixes, R7 file and directory names, R11 spellings,
 * the enumerator shape, and the build and test registries. Built with the compiler under test's own toolchain, never part of ncc. */
#include "../core/compiler.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
  LIST_GROW_MIN_COUNT = 16,
  READ_CHUNK_BYTES = 4096,
  NAME_BUFFER_BYTES = 256
};

/* Spellings R11 bans in identifiers, lowercase for the case-insensitive search. */
static const char* const BANNED_SPELLINGS[] = {"initialis", "serialis", "normalis", "optimis",
                                               "behaviour", "colour",   "centre",   "cancelled"};

static const char* const SOURCE_EXTENSIONS[] = {"c", "h", "def", "inc"};

typedef struct CheckTreeState
{
  const char** flagged; /* distinct paths with a finding */
  size_t flaggedCount;
  size_t flaggedCapacity;
  size_t findingCount;
  char* testHeader; /* tests/unit/test.h, loaded on first use */
  char* testMain;   /* tests/unit/test_main.c, loaded on first use */
  bool suiteFilesLoaded;
  bool ioFailed;
} CheckTreeState;

typedef enum CheckTreeTokenKind
{
  CheckTreeTokenKindIdent,
  CheckTreeTokenKindNumber,
  CheckTreeTokenKindString,
  CheckTreeTokenKindPunct
} CheckTreeTokenKind;

typedef struct CheckTreeToken
{
  size_t offsetBytes;
  size_t lengthBytes;
  int32_t line;
  CheckTreeTokenKind kind;
  bool inPreproc;
} CheckTreeToken;

typedef struct CheckTreeTokens
{
  CheckTreeToken* items;
  size_t count;
  size_t capacity;
} CheckTreeTokens;

typedef struct CheckTreeSpan
{
  const char* text;
  size_t lengthBytes;
} CheckTreeSpan;

typedef struct CheckTreeRegistry
{
  CheckTreeSpan nccDirs;
  CheckTreeSpan testDirs;
  CheckTreeSpan toolDirs;
} CheckTreeRegistry;

typedef struct CheckTreeDirRef
{
  const char* path;
  size_t lengthBytes;
  bool isUnitTest;
} CheckTreeDirRef;

/* ── Memory and files ─────────────────────────────────────────────────────────────────── */

static void* CheckTreeXRealloc(void* _data, size_t _sizeBytes)
{
  void* grown = realloc(_data, _sizeBytes);
  if (grown == nullptr)
  {
    fputs("ncc-check-tree: out of memory\n", stderr);
    exit(2);
  }
  return grown;
}

/* Grows an array of _elemBytes-sized items to hold at least _needed of them; returns the new pointer. */
static void* CheckTreeGrow(void* _data, size_t* _capacity, size_t _elemBytes, size_t _needed)
{
  size_t newCapacity = *_capacity;
  if (_needed <= newCapacity)
  {
    return _data;
  }
  if (newCapacity < (size_t)LIST_GROW_MIN_COUNT)
  {
    newCapacity = (size_t)LIST_GROW_MIN_COUNT;
  }
  while (newCapacity < _needed)
  {
    newCapacity *= 2;
  }
  void* grown = CheckTreeXRealloc(_data, newCapacity * _elemBytes);
  *_capacity = newCapacity;
  return grown;
}

/* Reads a whole file; the result is NUL-terminated and owned by the caller. nullptr if it cannot be read. */
static char* CheckTreeReadFile(const char* _path, size_t* _sizeBytes)
{
  FILE* file = fopen(_path, "rb");
  if (file == nullptr)
  {
    return nullptr;
  }
  size_t capacity = (size_t)READ_CHUNK_BYTES;
  size_t size = 0;
  char* buffer = CheckTreeXRealloc(nullptr, capacity);
  for (;;)
  {
    if (capacity - size < 2)
    {
      capacity *= 2;
      buffer = CheckTreeXRealloc(buffer, capacity);
    }
    size_t got = fread(buffer + size, 1, capacity - size - 1, file);
    if (got == 0)
    {
      break;
    }
    size += got;
  }
  bool failed = ferror(file) != 0;
  fclose(file);
  if (failed)
  {
    free(buffer);
    return nullptr;
  }
  buffer[size] = '\0';
  *_sizeBytes = size;
  return buffer;
}

static char* CheckTreeEmptyBuffer(void)
{
  char* buffer = CheckTreeXRealloc(nullptr, 1);
  buffer[0] = '\0';
  return buffer;
}

/* Yields the next line without its line ending. */
static bool CheckTreeNextLine(const char* _text, size_t _sizeBytes, size_t* _pos, size_t* _start, size_t* _length)
{
  if (*_pos >= _sizeBytes)
  {
    return false;
  }
  size_t start = *_pos;
  size_t end = start;
  while (end < _sizeBytes && _text[end] != '\n')
  {
    end++;
  }
  size_t length = end - start;
  if (length > 0 && _text[start + length - 1] == '\r')
  {
    length--;
  }
  *_start = start;
  *_length = length;
  *_pos = (end < _sizeBytes) ? end + 1 : end;
  return true;
}

/* ── Character and string helpers ─────────────────────────────────────────────────────── */

static bool CheckTreeIsLower(char _c)
{
  return _c >= 'a' && _c <= 'z';
}

static bool CheckTreeIsUpper(char _c)
{
  return _c >= 'A' && _c <= 'Z';
}

static bool CheckTreeIsDigit(char _c)
{
  return _c >= '0' && _c <= '9';
}

static bool CheckTreeIsIdentStart(char _c)
{
  return CheckTreeIsLower(_c) || CheckTreeIsUpper(_c) || _c == '_';
}

static bool CheckTreeIsIdentChar(char _c)
{
  return CheckTreeIsIdentStart(_c) || CheckTreeIsDigit(_c);
}

static char CheckTreeToLower(char _c)
{
  if (CheckTreeIsUpper(_c))
  {
    return (char)(_c - 'A' + 'a');
  }
  return _c;
}

static bool CheckTreeStartsWith(const char* _text, const char* _prefix)
{
  for (size_t i = 0; _prefix[i] != '\0'; i++)
  {
    if (_text[i] != _prefix[i])
    {
      return false;
    }
  }
  return true;
}

static bool CheckTreeEndsWith(const char* _name, size_t _length, const char* _suffix)
{
  size_t suffixLength = strlen(_suffix);
  return _length > suffixLength && memcmp(_name + _length - suffixLength, _suffix, suffixLength) == 0;
}

static bool CheckTreeSpanIs(const char* _text, size_t _length, const char* _word)
{
  return _length == strlen(_word) && memcmp(_text, _word, _length) == 0;
}

static bool CheckTreeEqualsCi(const char* _text, size_t _length, const char* _lowerWord)
{
  if (_length != strlen(_lowerWord))
  {
    return false;
  }
  for (size_t i = 0; i < _length; i++)
  {
    if (CheckTreeToLower(_text[i]) != _lowerWord[i])
    {
      return false;
    }
  }
  return true;
}

static bool CheckTreeContainsCi(const char* _text, size_t _length, const char* _lowerNeedle)
{
  size_t needleLength = strlen(_lowerNeedle);
  if (needleLength == 0 || needleLength > _length)
  {
    return false;
  }
  for (size_t s = 0; s + needleLength <= _length; s++)
  {
    bool match = true;
    for (size_t k = 0; k < needleLength; k++)
    {
      if (CheckTreeToLower(_text[s + k]) != _lowerNeedle[k])
      {
        match = false;
        break;
      }
    }
    if (match)
    {
      return true;
    }
  }
  return false;
}

static bool CheckTreeIsSnake(const char* _text, size_t _length)
{
  if (_length == 0)
  {
    return false;
  }
  for (size_t i = 0; i < _length; i++)
  {
    if (!CheckTreeIsLower(_text[i]) && !CheckTreeIsDigit(_text[i]) && _text[i] != '_')
    {
      return false;
    }
  }
  return true;
}

/* True when _word occurs in the NUL-terminated _text bounded by non-identifier characters. */
static bool CheckTreeHasWord(const char* _text, const char* _word, size_t _length)
{
  if (_length == 0)
  {
    return false;
  }
  size_t textLength = strlen(_text);
  for (size_t i = 0; i + _length <= textLength; i++)
  {
    if (_text[i] != _word[0] || memcmp(_text + i, _word, _length) != 0)
    {
      continue;
    }
    bool leftOk = i == 0 || !CheckTreeIsIdentChar(_text[i - 1]);
    bool rightOk = i + _length == textLength || !CheckTreeIsIdentChar(_text[i + _length]);
    if (leftOk && rightOk)
    {
      return true;
    }
  }
  return false;
}

/* ── Findings ─────────────────────────────────────────────────────────────────────────── */

static void CheckTreeMarkFlagged(CheckTreeState* _state, const char* _path)
{
  for (size_t i = 0; i < _state->flaggedCount; i++)
  {
    if (strcmp(_state->flagged[i], _path) == 0)
    {
      return;
    }
  }
  _state->flagged =
    (const char**)CheckTreeGrow((void*)_state->flagged, &_state->flaggedCapacity, sizeof(const char*), _state->flaggedCount + 1);
  _state->flagged[_state->flaggedCount] = _path;
  _state->flaggedCount++;
}

/* Prints `path(line): error CODE: what 'name' why`; line 0 omits the line, a null name or why omits that part. */
static void CheckTreeEmit(CheckTreeState* _state, const char* _path, int32_t _line, const char* _code, const char* _what, const char* _name,
                          size_t _nameLength, const char* _why)
{
  if (_line > 0)
  {
    printf("%s(%d): error %s: ", _path, (int)_line, _code);
  }
  else
  {
    printf("%s: error %s: ", _path, _code);
  }
  fputs(_what, stdout);
  if (_name != nullptr)
  {
    printf(" '%.*s'", (int)_nameLength, _name);
  }
  if (_why != nullptr)
  {
    printf(" %s", _why);
  }
  fputs("\n", stdout);
  _state->findingCount++;
  CheckTreeMarkFlagged(_state, _path);
}

/* ── Tokenizer ────────────────────────────────────────────────────────────────────────── */

static void CheckTreeAddToken(CheckTreeTokens* _tokens, CheckTreeTokenKind _kind, size_t _offsetBytes, size_t _lengthBytes, int32_t _line,
                              bool _inPreproc)
{
  _tokens->items = CheckTreeGrow(_tokens->items, &_tokens->capacity, sizeof(CheckTreeToken), _tokens->count + 1);
  CheckTreeToken* token = &_tokens->items[_tokens->count];
  token->offsetBytes = _offsetBytes;
  token->lengthBytes = _lengthBytes;
  token->line = _line;
  token->kind = _kind;
  token->inPreproc = _inPreproc;
  _tokens->count++;
}

/* Comments are dropped; strings and character literals become one token; a preprocessor line marks its tokens. */
static void CheckTreeTokenize(const char* _text, size_t _sizeBytes, CheckTreeTokens* _tokens)
{
  size_t i = 0;
  int32_t line = 1;
  bool lineStart = true;
  bool inPreproc = false;
  while (i < _sizeBytes)
  {
    char c = _text[i];
    char next = (i + 1 < _sizeBytes) ? _text[i + 1] : '\0';
    if (c == '\\' && next == '\n')
    {
      i += 2;
      line++;
      continue;
    }
    if (c == '\\' && next == '\r' && i + 2 < _sizeBytes && _text[i + 2] == '\n')
    {
      i += 3;
      line++;
      continue;
    }
    if (c == '\n')
    {
      i++;
      line++;
      lineStart = true;
      inPreproc = false;
      continue;
    }
    if (c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v')
    {
      i++;
      continue;
    }
    if (c == '/' && next == '/')
    {
      while (i < _sizeBytes && _text[i] != '\n')
      {
        i++;
      }
      continue;
    }
    if (c == '/' && next == '*')
    {
      i += 2;
      while (i < _sizeBytes && !(_text[i] == '*' && i + 1 < _sizeBytes && _text[i + 1] == '/'))
      {
        if (_text[i] == '\n')
        {
          line++;
        }
        i++;
      }
      if (i < _sizeBytes)
      {
        i += 2;
      }
      continue;
    }
    if (c == '#' && lineStart)
    {
      inPreproc = true;
      lineStart = false;
      i++;
      continue;
    }
    lineStart = false;
    if (CheckTreeIsIdentStart(c))
    {
      size_t start = i;
      while (i < _sizeBytes && CheckTreeIsIdentChar(_text[i]))
      {
        i++;
      }
      CheckTreeAddToken(_tokens, CheckTreeTokenKindIdent, start, i - start, line, inPreproc);
      continue;
    }
    if (CheckTreeIsDigit(c) || (c == '.' && CheckTreeIsDigit(next)))
    {
      size_t start = i;
      i++;
      while (i < _sizeBytes)
      {
        char d = _text[i];
        char prev = _text[i - 1];
        bool signAfterExponent = (d == '+' || d == '-') && (prev == 'e' || prev == 'E' || prev == 'p' || prev == 'P');
        bool digitSeparator = d == '\'' && i + 1 < _sizeBytes && CheckTreeIsIdentChar(_text[i + 1]);
        if (CheckTreeIsIdentChar(d) || d == '.' || signAfterExponent || digitSeparator)
        {
          i++;
        }
        else
        {
          break;
        }
      }
      CheckTreeAddToken(_tokens, CheckTreeTokenKindNumber, start, i - start, line, inPreproc);
      continue;
    }
    if (c == '"' || c == '\'')
    {
      size_t start = i;
      i++;
      while (i < _sizeBytes)
      {
        char d = _text[i];
        if (d == '\\' && i + 1 < _sizeBytes)
        {
          if (_text[i + 1] == '\n')
          {
            line++;
          }
          i += 2;
          continue;
        }
        if (d == '\n')
        {
          break;
        }
        i++;
        if (d == c)
        {
          break;
        }
      }
      CheckTreeAddToken(_tokens, CheckTreeTokenKindString, start, i - start, line, inPreproc);
      continue;
    }
    CheckTreeAddToken(_tokens, CheckTreeTokenKindPunct, i, 1, line, inPreproc);
    i++;
  }
}

/* Index of the next token outside a preprocessor line, or the token count if there is none. */
static size_t CheckTreeNextCode(const CheckTreeTokens* _tokens, size_t _tokenIndex)
{
  size_t i = _tokenIndex + 1;
  while (i < _tokens->count && _tokens->items[i].inPreproc)
  {
    i++;
  }
  return i;
}

/* Index of the previous token outside a preprocessor line, or the token count if there is none. */
static size_t CheckTreePrevCode(const CheckTreeTokens* _tokens, size_t _tokenIndex)
{
  size_t i = _tokenIndex;
  while (i > 0)
  {
    i--;
    if (!_tokens->items[i].inPreproc)
    {
      return i;
    }
  }
  return _tokens->count;
}

static bool CheckTreeIsWord(const char* _text, const CheckTreeTokens* _tokens, size_t _tokenIndex, const char* _word)
{
  if (_tokenIndex >= _tokens->count)
  {
    return false;
  }
  const CheckTreeToken* token = &_tokens->items[_tokenIndex];
  return token->kind == CheckTreeTokenKindIdent && CheckTreeSpanIs(_text + token->offsetBytes, token->lengthBytes, _word);
}

static bool CheckTreeIsPunct(const char* _text, const CheckTreeTokens* _tokens, size_t _tokenIndex, char _ch)
{
  if (_tokenIndex >= _tokens->count)
  {
    return false;
  }
  const CheckTreeToken* token = &_tokens->items[_tokenIndex];
  return token->kind == CheckTreeTokenKindPunct && _text[token->offsetBytes] == _ch;
}

static bool CheckTreeIsRecordKeyword(const char* _text, const CheckTreeTokens* _tokens, size_t _tokenIndex)
{
  return CheckTreeIsWord(_text, _tokens, _tokenIndex, "struct") || CheckTreeIsWord(_text, _tokens, _tokenIndex, "enum") ||
         CheckTreeIsWord(_text, _tokens, _tokenIndex, "union");
}

/* ── CT001, CT002: directory and file names ───────────────────────────────────────────── */

/* A file name is a snake_case stem and one or more lowercase extensions; _extensionOffset receives the last one's start. */
static bool CheckTreeIsValidFileName(const char* _name, size_t _length, size_t* _extensionOffset)
{
  size_t stemEnd = 0;
  while (stemEnd < _length && _name[stemEnd] != '.')
  {
    stemEnd++;
  }
  if (stemEnd == 0 || stemEnd >= _length || !CheckTreeIsSnake(_name, stemEnd))
  {
    return false;
  }
  size_t segmentStart = stemEnd + 1;
  size_t lastStart = 0;
  for (size_t i = segmentStart; i <= _length; i++)
  {
    if (i == _length || _name[i] == '.')
    {
      if (i == segmentStart)
      {
        return false;
      }
      lastStart = segmentStart;
      segmentStart = i + 1;
    }
    else if (!CheckTreeIsLower(_name[i]) && !CheckTreeIsDigit(_name[i]))
    {
      return false;
    }
  }
  *_extensionOffset = lastStart;
  return true;
}

static void CheckTreeCheckNames(CheckTreeState* _state, const char* _path)
{
  const char* segment = _path;
  for (;;)
  {
    const char* slash = strchr(segment, '/');
    if (slash == nullptr)
    {
      break;
    }
    size_t length = (size_t)(slash - segment);
    if (CheckTreeEqualsCi(segment, length, "build"))
    {
      CheckTreeEmit(_state, _path, 0, "CT001", "directory", segment, length, "must not be named build (AGENTS.md §2)");
    }
    else if (!CheckTreeIsSnake(segment, length))
    {
      CheckTreeEmit(_state, _path, 0, "CT001", "directory", segment, length, "must be lowercase snake_case (R7)");
    }
    segment = slash + 1;
  }
  size_t nameLength = strlen(segment);
  size_t extensionOffset = 0;
  if (!CheckTreeIsValidFileName(segment, nameLength, &extensionOffset))
  {
    CheckTreeEmit(_state, _path, 0, "CT002", "file name", segment, nameLength,
                  "must be lowercase snake_case with a lowercase extension (R7)");
    return;
  }
  if (CheckTreeStartsWith(_path, "src/"))
  {
    const char* extension = segment + extensionOffset;
    size_t extensionLength = nameLength - extensionOffset;
    bool allowed = false;
    for (size_t i = 0; i < sizeof SOURCE_EXTENSIONS / sizeof SOURCE_EXTENSIONS[0]; i++)
    {
      if (CheckTreeSpanIs(extension, extensionLength, SOURCE_EXTENSIONS[i]))
      {
        allowed = true;
      }
    }
    if (!allowed)
    {
      CheckTreeEmit(_state, _path, 0, "CT002", "extension", extension, extensionLength, "is not one of .c .h .def .inc under src/ (R7)");
    }
  }
}

/* ── CT003: type name affixes ─────────────────────────────────────────────────────────── */

static const char* CheckTreeTypeNameDefect(const char* _name, size_t _length)
{
  if (_length >= 3 && (_name[0] == 'C' || _name[0] == 'S' || _name[0] == 'E' || _name[0] == 'I') && CheckTreeIsUpper(_name[1]) &&
      CheckTreeIsLower(_name[2]))
  {
    return "carries a one-letter type prefix (R2)";
  }
  if (CheckTreeEndsWith(_name, _length, "Base"))
  {
    return "carries the banned suffix Base (R2)";
  }
  if (CheckTreeEndsWith(_name, _length, "Impl"))
  {
    return "carries the banned suffix Impl (R2)";
  }
  if (CheckTreeEndsWith(_name, _length, "Vtbl"))
  {
    return "carries the banned suffix Vtbl (R2)";
  }
  if (CheckTreeEndsWith(_name, _length, "_t"))
  {
    return "carries the banned suffix _t (R2)";
  }
  return nullptr;
}

static void CheckTreeCheckTypeName(CheckTreeState* _state, const char* _path, const char* _text, const CheckTreeToken* _token)
{
  const char* name = _text + _token->offsetBytes;
  const char* defect = CheckTreeTypeNameDefect(name, _token->lengthBytes);
  if (defect != nullptr)
  {
    CheckTreeEmit(_state, _path, _token->line, "CT003", "type name", name, _token->lengthBytes, defect);
  }
}

/* Index of the `;` that ends the typedef starting at _tokenIndex, or the token count. */
static size_t CheckTreeFindStatementEnd(const char* _text, const CheckTreeTokens* _tokens, size_t _tokenIndex)
{
  int32_t depth = 0;
  for (size_t k = _tokenIndex + 1; k < _tokens->count; k++)
  {
    const CheckTreeToken* token = &_tokens->items[k];
    if (token->inPreproc || token->kind != CheckTreeTokenKindPunct)
    {
      continue;
    }
    char ch = _text[token->offsetBytes];
    if (ch == '(' || ch == '[' || ch == '{')
    {
      depth++;
    }
    else if (ch == ')' || ch == ']' || ch == '}')
    {
      depth--;
      if (depth < 0)
      {
        return _tokens->count;
      }
    }
    else if (ch == ';' && depth == 0)
    {
      return k;
    }
  }
  return _tokens->count;
}

static void CheckTreeScanTypes(CheckTreeState* _state, const char* _path, const char* _text, const CheckTreeTokens* _tokens)
{
  for (size_t i = 0; i < _tokens->count; i++)
  {
    const CheckTreeToken* token = &_tokens->items[i];
    if (token->inPreproc || token->kind != CheckTreeTokenKindIdent)
    {
      continue;
    }
    if (CheckTreeIsWord(_text, _tokens, i, "typedef"))
    {
      size_t end = CheckTreeFindStatementEnd(_text, _tokens, i);
      if (end >= _tokens->count)
      {
        continue;
      }
      size_t tagIndex = _tokens->count;
      size_t first = CheckTreeNextCode(_tokens, i);
      if (CheckTreeIsRecordKeyword(_text, _tokens, first))
      {
        size_t candidate = CheckTreeNextCode(_tokens, first);
        if (candidate < _tokens->count && _tokens->items[candidate].kind == CheckTreeTokenKindIdent)
        {
          tagIndex = candidate;
          CheckTreeCheckTypeName(_state, _path, _text, &_tokens->items[candidate]);
        }
      }
      size_t nameIndex = CheckTreePrevCode(_tokens, end);
      if (nameIndex < _tokens->count && nameIndex > i && _tokens->items[nameIndex].kind == CheckTreeTokenKindIdent)
      {
        const CheckTreeToken* nameToken = &_tokens->items[nameIndex];
        bool sameAsTag = false;
        if (tagIndex < _tokens->count)
        {
          const CheckTreeToken* tagToken = &_tokens->items[tagIndex];
          sameAsTag = tagToken->lengthBytes == nameToken->lengthBytes &&
                      memcmp(_text + tagToken->offsetBytes, _text + nameToken->offsetBytes, nameToken->lengthBytes) == 0;
        }
        if (!sameAsTag)
        {
          CheckTreeCheckTypeName(_state, _path, _text, nameToken);
        }
      }
    }
    else if (CheckTreeIsRecordKeyword(_text, _tokens, i))
    {
      size_t prev = CheckTreePrevCode(_tokens, i);
      if (CheckTreeIsWord(_text, _tokens, prev, "typedef"))
      {
        continue;
      }
      size_t nameIndex = CheckTreeNextCode(_tokens, i);
      if (nameIndex < _tokens->count && _tokens->items[nameIndex].kind == CheckTreeTokenKindIdent)
      {
        size_t after = CheckTreeNextCode(_tokens, nameIndex);
        if (CheckTreeIsPunct(_text, _tokens, after, '{') || CheckTreeIsPunct(_text, _tokens, after, ':'))
        {
          CheckTreeCheckTypeName(_state, _path, _text, &_tokens->items[nameIndex]);
        }
      }
    }
  }
}

/* ── CT004: spelling families ─────────────────────────────────────────────────────────── */

static void CheckTreeScanSpellings(CheckTreeState* _state, const char* _path, const char* _text, const CheckTreeTokens* _tokens)
{
  for (size_t i = 0; i < _tokens->count; i++)
  {
    const CheckTreeToken* token = &_tokens->items[i];
    if (token->kind != CheckTreeTokenKindIdent)
    {
      continue;
    }
    const char* name = _text + token->offsetBytes;
    for (size_t k = 0; k < sizeof BANNED_SPELLINGS / sizeof BANNED_SPELLINGS[0]; k++)
    {
      if (CheckTreeContainsCi(name, token->lengthBytes, BANNED_SPELLINGS[k]))
      {
        char why[NAME_BUFFER_BYTES];
        snprintf(why, sizeof why, "contains the banned spelling '%s'; use the C standard's spelling (R11)", BANNED_SPELLINGS[k]);
        CheckTreeEmit(_state, _path, token->line, "CT004", "identifier", name, token->lengthBytes, why);
        break;
      }
    }
  }
}

/* ── CT005: enumerator shape ──────────────────────────────────────────────────────────── */

static bool CheckTreeEnumeratorOk(const char* _name, size_t _length, const char* _enumName, size_t _enumNameLength)
{
  if (_enumName == nullptr)
  {
    if (_length == 0 || !CheckTreeIsUpper(_name[0]))
    {
      return false;
    }
    for (size_t i = 1; i < _length; i++)
    {
      if (!CheckTreeIsUpper(_name[i]) && !CheckTreeIsDigit(_name[i]) && _name[i] != '_')
      {
        return false;
      }
    }
    return true;
  }
  if (_length <= _enumNameLength || memcmp(_name, _enumName, _enumNameLength) != 0)
  {
    return false;
  }
  char first = _name[_enumNameLength];
  if (!CheckTreeIsUpper(first) && !CheckTreeIsDigit(first))
  {
    return false;
  }
  for (size_t i = _enumNameLength + 1; i < _length; i++)
  {
    if (!CheckTreeIsIdentChar(_name[i]))
    {
      return false;
    }
  }
  return true;
}

static void CheckTreeScanEnums(CheckTreeState* _state, const char* _path, const char* _text, const CheckTreeTokens* _tokens)
{
  for (size_t i = 0; i < _tokens->count; i++)
  {
    if (_tokens->items[i].inPreproc || !CheckTreeIsWord(_text, _tokens, i, "enum"))
    {
      continue;
    }
    const char* enumName = nullptr;
    size_t enumNameLength = 0;
    size_t cursor = CheckTreeNextCode(_tokens, i);
    if (cursor < _tokens->count && _tokens->items[cursor].kind == CheckTreeTokenKindIdent)
    {
      enumName = _text + _tokens->items[cursor].offsetBytes;
      enumNameLength = _tokens->items[cursor].lengthBytes;
      cursor = CheckTreeNextCode(_tokens, cursor);
    }
    size_t open = _tokens->count;
    if (CheckTreeIsPunct(_text, _tokens, cursor, '{'))
    {
      open = cursor;
    }
    else if (CheckTreeIsPunct(_text, _tokens, cursor, ':'))
    {
      size_t probe = cursor;
      for (size_t steps = 0; steps < 8; steps++)
      {
        probe = CheckTreeNextCode(_tokens, probe);
        if (probe >= _tokens->count)
        {
          break;
        }
        if (CheckTreeIsPunct(_text, _tokens, probe, '{'))
        {
          open = probe;
          break;
        }
        if (_tokens->items[probe].kind == CheckTreeTokenKindPunct)
        {
          break;
        }
      }
    }
    if (open >= _tokens->count)
    {
      continue;
    }
    int32_t depth = 1;
    bool atItemStart = true;
    for (size_t k = open + 1; k < _tokens->count; k++)
    {
      const CheckTreeToken* item = &_tokens->items[k];
      if (item->inPreproc)
      {
        continue;
      }
      if (item->kind == CheckTreeTokenKindPunct)
      {
        char ch = _text[item->offsetBytes];
        if (ch == '(' || ch == '[' || ch == '{')
        {
          if (depth == 1)
          {
            atItemStart = false;
          }
          depth++;
        }
        else if (ch == ')' || ch == ']' || ch == '}')
        {
          depth--;
          if (depth == 0)
          {
            break;
          }
        }
        else if (ch == ',' && depth == 1)
        {
          atItemStart = true;
        }
        else if (depth == 1)
        {
          atItemStart = false;
        }
        continue;
      }
      if (depth != 1 || !atItemStart)
      {
        continue;
      }
      atItemStart = false;
      if (item->kind != CheckTreeTokenKindIdent)
      {
        continue;
      }
      size_t following = CheckTreeNextCode(_tokens, k);
      if (CheckTreeIsPunct(_text, _tokens, following, '('))
      {
        continue; /* a macro invocation, not an enumerator */
      }
      const char* name = _text + item->offsetBytes;
      if (!CheckTreeEnumeratorOk(name, item->lengthBytes, enumName, enumNameLength))
      {
        char why[NAME_BUFFER_BYTES];
        if (enumName != nullptr)
        {
          snprintf(why, sizeof why, "of enum '%.*s' must be the type's name followed by PascalCase (R3)", (int)enumNameLength, enumName);
        }
        else
        {
          snprintf(why, sizeof why, "of an anonymous enum is a constant and must be UPPER_CASE (R3)");
        }
        CheckTreeEmit(_state, _path, item->line, "CT005", "enumerator", name, item->lengthBytes, why);
      }
    }
  }
}

/* ── CT006: build registry ────────────────────────────────────────────────────────────── */

static void CheckTreeParseRegistry(const char* _text, size_t _sizeBytes, CheckTreeRegistry* _registry)
{
  size_t pos = 0;
  size_t start = 0;
  size_t length = 0;
  while (CheckTreeNextLine(_text, _sizeBytes, &pos, &start, &length))
  {
    const char* line = _text + start;
    size_t cursor = 0;
    while (cursor < length && (line[cursor] == ' ' || line[cursor] == '\t'))
    {
      cursor++;
    }
    if (length - cursor < 5 || memcmp(line + cursor, "set \"", 5) != 0)
    {
      continue;
    }
    cursor += 5;
    size_t nameStart = cursor;
    while (cursor < length && line[cursor] != '=' && line[cursor] != '"')
    {
      cursor++;
    }
    if (cursor >= length || line[cursor] != '=')
    {
      continue;
    }
    size_t nameLength = cursor - nameStart;
    cursor++;
    size_t valueStart = cursor;
    while (cursor < length && line[cursor] != '"')
    {
      cursor++;
    }
    CheckTreeSpan value;
    value.text = line + valueStart;
    value.lengthBytes = cursor - valueStart;
    if (CheckTreeSpanIs(line + nameStart, nameLength, "NCC_DIRS"))
    {
      _registry->nccDirs = value;
    }
    else if (CheckTreeSpanIs(line + nameStart, nameLength, "TEST_DIRS"))
    {
      _registry->testDirs = value;
    }
    else if (CheckTreeSpanIs(line + nameStart, nameLength, "TOOL_DIRS"))
    {
      _registry->toolDirs = value;
    }
  }
}

/* True when the space-separated _list names _dir, comparing '/' in _dir as '\'. */
static bool CheckTreeListHasDir(CheckTreeSpan _list, const char* _dir, size_t _dirLength)
{
  size_t i = 0;
  while (i < _list.lengthBytes)
  {
    while (i < _list.lengthBytes && (_list.text[i] == ' ' || _list.text[i] == '\t'))
    {
      i++;
    }
    size_t start = i;
    while (i < _list.lengthBytes && _list.text[i] != ' ' && _list.text[i] != '\t')
    {
      i++;
    }
    if (i - start != _dirLength || _dirLength == 0)
    {
      continue;
    }
    bool match = true;
    for (size_t k = 0; k < _dirLength; k++)
    {
      char expected = (_dir[k] == '/') ? '\\' : _dir[k];
      if (_list.text[start + k] != expected)
      {
        match = false;
        break;
      }
    }
    if (match)
    {
      return true;
    }
  }
  return false;
}

static void CheckTreeCheckBuildRegistry(CheckTreeState* _state, const char** _paths, size_t _pathCount)
{
  CheckTreeDirRef* refs = nullptr;
  size_t refCount = 0;
  size_t refCapacity = 0;
  for (size_t i = 0; i < _pathCount; i++)
  {
    const char* path = _paths[i];
    size_t length = strlen(path);
    if (length < 2 || memcmp(path + length - 2, ".c", 2) != 0)
    {
      continue;
    }
    const char* slash = strrchr(path, '/');
    if (slash == nullptr)
    {
      continue;
    }
    size_t dirLength = (size_t)(slash - path);
    bool isSource = CheckTreeStartsWith(path, "src/");
    bool isUnitTest = CheckTreeSpanIs(path, dirLength, "tests/unit");
    if (!isSource && !isUnitTest)
    {
      continue;
    }
    bool seen = false;
    for (size_t k = 0; k < refCount; k++)
    {
      if (refs[k].lengthBytes == dirLength && memcmp(refs[k].path, path, dirLength) == 0)
      {
        seen = true;
        break;
      }
    }
    if (seen)
    {
      continue;
    }
    refs = CheckTreeGrow(refs, &refCapacity, sizeof(CheckTreeDirRef), refCount + 1);
    refs[refCount].path = path;
    refs[refCount].lengthBytes = dirLength;
    refs[refCount].isUnitTest = isUnitTest;
    refCount++;
  }
  if (refCount == 0)
  {
    free(refs);
    return;
  }
  size_t textSize = 0;
  char* text = CheckTreeReadFile("build.cmd", &textSize);
  if (text == nullptr)
  {
    CheckTreeEmit(_state, "build.cmd", 0, "CT006", "cannot read build.cmd to check the directory registry", nullptr, 0, nullptr);
    free(refs);
    return;
  }
  CheckTreeRegistry registry;
  registry.nccDirs.text = "";
  registry.nccDirs.lengthBytes = 0;
  registry.testDirs = registry.nccDirs;
  registry.toolDirs = registry.nccDirs;
  CheckTreeParseRegistry(text, textSize, &registry);
  for (size_t i = 0; i < refCount; i++)
  {
    const CheckTreeDirRef* ref = &refs[i];
    if (ref->isUnitTest)
    {
      if (!CheckTreeListHasDir(registry.testDirs, ref->path, ref->lengthBytes))
      {
        CheckTreeEmit(_state, "build.cmd", 0, "CT006", "directory", ref->path, ref->lengthBytes,
                      "contains .c files but is not listed in TEST_DIRS (AGENTS.md §2)");
      }
    }
    else if (!CheckTreeListHasDir(registry.nccDirs, ref->path, ref->lengthBytes) &&
             !CheckTreeListHasDir(registry.toolDirs, ref->path, ref->lengthBytes))
    {
      CheckTreeEmit(_state, "build.cmd", 0, "CT006", "directory", ref->path, ref->lengthBytes,
                    "contains .c files but is not listed in NCC_DIRS or TOOL_DIRS (AGENTS.md §2)");
    }
  }
  free(text);
  free(refs);
}

/* ── CT007: test registry ─────────────────────────────────────────────────────────────── */

static char* CheckTreeLoadOrEmpty(CheckTreeState* _state, const char* _path)
{
  size_t sizeBytes = 0;
  char* text = CheckTreeReadFile(_path, &sizeBytes);
  if (text == nullptr)
  {
    CheckTreeEmit(_state, _path, 0, "CT007", "cannot read the test registry file", nullptr, 0, nullptr);
    return CheckTreeEmptyBuffer();
  }
  return text;
}

static void CheckTreeCheckSuites(CheckTreeState* _state, const char* _path, const char* _text, size_t _sizeBytes)
{
  size_t pos = 0;
  size_t start = 0;
  size_t length = 0;
  int32_t lineNumber = 0;
  while (CheckTreeNextLine(_text, _sizeBytes, &pos, &start, &length))
  {
    lineNumber++;
    const char* line = _text + start;
    if (length <= 9 || memcmp(line, "void Test", 9) != 0)
    {
      continue;
    }
    size_t nameEnd = 5;
    while (nameEnd < length && CheckTreeIsIdentChar(line[nameEnd]))
    {
      nameEnd++;
    }
    size_t nameLength = nameEnd - 5;
    if (nameLength <= 4 || nameLength + 32 > (size_t)NAME_BUFFER_BYTES)
    {
      continue;
    }
    if (length - nameEnd < 6 || memcmp(line + nameEnd, "(void)", 6) != 0)
    {
      continue;
    }
    if (memchr(line + nameEnd + 6, ';', length - nameEnd - 6) != nullptr)
    {
      continue; /* a declaration, not a definition */
    }
    if (!_state->suiteFilesLoaded)
    {
      _state->testHeader = CheckTreeLoadOrEmpty(_state, "tests/unit/test.h");
      _state->testMain = CheckTreeLoadOrEmpty(_state, "tests/unit/test_main.c");
      _state->suiteFilesLoaded = true;
    }
    const char* name = line + 5;
    char wanted[NAME_BUFFER_BYTES];
    snprintf(wanted, sizeof wanted, "void %.*s(void);", (int)nameLength, name);
    if (strstr(_state->testHeader, wanted) == nullptr)
    {
      CheckTreeEmit(_state, _path, lineNumber, "CT007", "suite entry point", name, nameLength, "is not declared in tests/unit/test.h");
    }
    if (!CheckTreeHasWord(_state->testMain, name, nameLength))
    {
      CheckTreeEmit(_state, _path, lineNumber, "CT007", "suite entry point", name, nameLength,
                    "is missing from the tests[] table in tests/unit/test_main.c");
    }
  }
}

/* ── Driver ───────────────────────────────────────────────────────────────────────────── */

static bool CheckTreeInScope(const char* _path)
{
  return CheckTreeStartsWith(_path, "src/") || CheckTreeStartsWith(_path, "tests/") || CheckTreeStartsWith(_path, "include/") ||
         CheckTreeStartsWith(_path, "runtime/") || strcmp(_path, "build.cmd") == 0;
}

static void CheckTreeCheckFile(CheckTreeState* _state, const char* _path)
{
  if (!CheckTreeInScope(_path))
  {
    return;
  }
  CheckTreeCheckNames(_state, _path);
  if (!CheckTreeStartsWith(_path, "src/") && !CheckTreeStartsWith(_path, "tests/"))
  {
    return;
  }
  const char* slash = strrchr(_path, '/');
  const char* fileName = (slash != nullptr) ? slash + 1 : _path;
  const char* dot = strrchr(fileName, '.');
  if (dot == nullptr)
  {
    return;
  }
  const char* extension = dot + 1;
  bool isC = strcmp(extension, "c") == 0;
  bool isCode = isC || strcmp(extension, "h") == 0;
  bool isTable = strcmp(extension, "def") == 0 || strcmp(extension, "inc") == 0;
  if (!isCode && !isTable)
  {
    return;
  }
  size_t sizeBytes = 0;
  char* text = CheckTreeReadFile(_path, &sizeBytes);
  if (text == nullptr)
  {
    fprintf(stderr, "ncc-check-tree: cannot read %s\n", _path);
    _state->ioFailed = true;
    return;
  }
  CheckTreeTokens tokens;
  tokens.items = nullptr;
  tokens.count = 0;
  tokens.capacity = 0;
  CheckTreeTokenize(text, sizeBytes, &tokens);
  CheckTreeScanSpellings(_state, _path, text, &tokens);
  if (isCode)
  {
    CheckTreeScanTypes(_state, _path, text, &tokens);
    CheckTreeScanEnums(_state, _path, text, &tokens);
  }
  bool isSuiteFile = isC && CheckTreeStartsWith(_path, "tests/unit/test_") && strchr(_path + strlen("tests/unit/"), '/') == nullptr &&
                     strcmp(_path, "tests/unit/test_main.c") != 0;
  if (isSuiteFile)
  {
    CheckTreeCheckSuites(_state, _path, text, sizeBytes);
  }
  free(tokens.items);
  free(text);
}

int main(int argc, char** argv)
{
  if (argc != 2)
  {
    fputs("usage: ncc-check-tree <file-list>\n", stderr);
    return 2;
  }
  size_t listSize = 0;
  char* listText = CheckTreeReadFile(argv[1], &listSize);
  if (listText == nullptr)
  {
    fprintf(stderr, "ncc-check-tree: cannot read %s\n", argv[1]);
    return 2;
  }
  const char** paths = nullptr;
  size_t pathCount = 0;
  size_t pathCapacity = 0;
  size_t pos = 0;
  size_t start = 0;
  size_t length = 0;
  while (CheckTreeNextLine(listText, listSize, &pos, &start, &length))
  {
    if (length == 0)
    {
      continue;
    }
    listText[start + length] = '\0';
    paths = (const char**)CheckTreeGrow((void*)paths, &pathCapacity, sizeof(const char*), pathCount + 1);
    paths[pathCount] = listText + start;
    pathCount++;
  }

  if (pathCount == 0)
  {
    fprintf(stderr, "ncc-check-tree: %s lists no files\n", argv[1]);
    free(listText);
    return 2;
  }

  CheckTreeState state;
  state.flagged = nullptr;
  state.flaggedCount = 0;
  state.flaggedCapacity = 0;
  state.findingCount = 0;
  state.testHeader = nullptr;
  state.testMain = nullptr;
  state.suiteFilesLoaded = false;
  state.ioFailed = false;

  for (size_t i = 0; i < pathCount; i++)
  {
    CheckTreeCheckFile(&state, paths[i]);
  }
  CheckTreeCheckBuildRegistry(&state, paths, pathCount);

  printf("ncc-check-tree: %zu files checked, %zu findings in %zu of them\n", pathCount, state.findingCount, state.flaggedCount);

  int status = 0;
  if (state.ioFailed)
  {
    status = 2;
  }
  else if (state.findingCount > 0)
  {
    status = 1;
  }
  free((void*)state.flagged);
  free(state.testHeader);
  free(state.testMain);
  free((void*)paths);
  free(listText);
  return status;
}
