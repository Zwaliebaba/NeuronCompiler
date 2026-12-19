/* listing_diff.c — compares an ncc listing with llvm-objdump's disassembly of the same object, so the
 * listing is checked against an independent disassembler (Design/06 §5, compiler_prompt.md). Each
 * instruction must agree in offset, encoding and text, except that a bl names its callee in the listing
 * and its relocated target in the disassembly, and a branch names a label in the listing and an address
 * in the disassembly, so only the mnemonic of a bl, b, b.cond, cbz or cbnz is compared; the encoding
 * covers the rest. Not part of ncc.
 *
 *   ncc-listing-diff <listing.asm> <objdump.txt>
 *
 * Exit status: 0 if they agree, 1 if not, 2 on a usage or I/O error. */
#include "../core/compiler.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
  LISTING_DIFF_LINE_BYTES = 512,
  LISTING_DIFF_TEXT_BYTES = 128,
  LISTING_DIFF_MAX_ENTRIES = 65536
};

typedef struct ListingDiffEntry
{
  uint32_t offsetBytes;
  uint32_t word;
  char text[LISTING_DIFF_TEXT_BYTES];
} ListingDiffEntry;

static bool ListingDiffIsHex(char _c)
{
  return (_c >= '0' && _c <= '9') || (_c >= 'a' && _c <= 'f');
}

/* Parses `_count` hex digits; returns false if any is not one. */
static bool ListingDiffParseHex(const char* _text, uint32_t _count, uint32_t* _value)
{
  uint32_t value = 0;
  for (uint32_t i = 0; i < _count; i++)
  {
    char c = _text[i];
    if (!ListingDiffIsHex(c))
    {
      return false;
    }
    value = value * 16u + (uint32_t)(c <= '9' ? c - '0' : c - 'a' + 10);
  }
  *_value = value;
  return true;
}

/* Copies the text up to `_end` with each run of blanks as one space, without a comment, trimmed. */
static void ListingDiffNormalize(const char* _start, const char* _end, char* _out)
{
  uint32_t length = 0;
  bool pendingSpace = false;
  for (const char* c = _start; c < _end && *c != 0; c++)
  {
    if (c[0] == '/' && c + 1 < _end && c[1] == '/')
    {
      break;
    }
    if (*c == ' ' || *c == '\t' || *c == '\r' || *c == '\n')
    {
      pendingSpace = length != 0;
      continue;
    }
    if (length + 2u >= (uint32_t)LISTING_DIFF_TEXT_BYTES)
    {
      break;
    }
    if (pendingSpace)
    {
      _out[length++] = ' ';
      pendingSpace = false;
    }
    _out[length++] = *c;
  }
  _out[length] = 0;
}

/* An ncc listing line: "\t<text>   // OOOOOO: WWWWWWWW". */
static bool ListingDiffParseListing(const char* _line, ListingDiffEntry* _entry)
{
  const char* comment = strstr(_line, "// ");
  if (comment == nullptr || _line[0] != '\t')
  {
    return false;
  }
  const char* fields = comment + 3;
  if (!ListingDiffParseHex(fields, 6, &_entry->offsetBytes) || fields[6] != ':' || fields[7] != ' ' ||
      !ListingDiffParseHex(fields + 8, 8, &_entry->word))
  {
    return false;
  }
  ListingDiffNormalize(_line, comment, _entry->text);
  return true;
}

/* An llvm-objdump line: "<spaces><offset>: <8 hex digits><spaces>\t<text>". */
static bool ListingDiffParseObjdump(const char* _line, ListingDiffEntry* _entry)
{
  const char* c = _line;
  while (*c == ' ')
  {
    c++;
  }
  const char* digits = c;
  while (ListingDiffIsHex(*c))
  {
    c++;
  }
  uint32_t digitCount = (uint32_t)(c - digits);
  if (digitCount == 0 || digitCount > 8u || c[0] != ':' || c[1] != ' ')
  {
    return false;
  }
  if (!ListingDiffParseHex(digits, digitCount, &_entry->offsetBytes) || !ListingDiffParseHex(c + 2, 8, &_entry->word))
  {
    return false;
  }
  const char* text = strchr(c + 10, '\t');
  if (text == nullptr)
  {
    return false;
  }
  ListingDiffNormalize(text, text + strlen(text), _entry->text);
  return true;
}

static bool ListingDiffIsBranch(const char* _text)
{
  return strncmp(_text, "bl ", 3) == 0 || strncmp(_text, "b ", 2) == 0 || strncmp(_text, "b.", 2) == 0 || strncmp(_text, "cbz ", 4) == 0 ||
         strncmp(_text, "cbnz ", 5) == 0;
}

static bool ListingDiffSameText(const char* _listing, const char* _objdump)
{
  if (ListingDiffIsBranch(_listing) && ListingDiffIsBranch(_objdump))
  {
    size_t mnemonicBytes = strcspn(_listing, " ");
    return strcspn(_objdump, " ") == mnemonicBytes && strncmp(_listing, _objdump, mnemonicBytes) == 0;
  }
  return strcmp(_listing, _objdump) == 0;
}

/* Reads every entry of one file into `_entries`; returns the count, or -1 if the file cannot be read. */
static int ListingDiffRead(const char* _path, bool _isListing, ListingDiffEntry* _entries)
{
  FILE* file = fopen(_path, "rb");
  if (file == nullptr)
  {
    fprintf(stderr, "ncc-listing-diff: cannot open '%s'\n", _path);
    return -1;
  }
  char line[LISTING_DIFF_LINE_BYTES];
  int count = 0;
  while (fgets(line, (int)sizeof line, file) != nullptr && count < (int)LISTING_DIFF_MAX_ENTRIES)
  {
    bool parsed = _isListing ? ListingDiffParseListing(line, &_entries[count]) : ListingDiffParseObjdump(line, &_entries[count]);
    if (parsed)
    {
      count++;
    }
  }
  fclose(file);
  return count;
}

int main(int argc, char** argv)
{
  if (argc != 3)
  {
    fprintf(stderr, "usage: ncc-listing-diff <listing.asm> <objdump.txt>\n");
    return 2;
  }
  ListingDiffEntry* listing = (ListingDiffEntry*)calloc(LISTING_DIFF_MAX_ENTRIES, sizeof(ListingDiffEntry));
  ListingDiffEntry* objdump = (ListingDiffEntry*)calloc(LISTING_DIFF_MAX_ENTRIES, sizeof(ListingDiffEntry));
  int status = 2;
  if (listing != nullptr && objdump != nullptr)
  {
    int listingCount = ListingDiffRead(argv[1], true, listing);
    int objdumpCount = ListingDiffRead(argv[2], false, objdump);
    if (listingCount >= 0 && objdumpCount >= 0)
    {
      int mismatches = 0;
      if (listingCount != objdumpCount || listingCount == 0)
      {
        printf("ncc-listing-diff: %d instructions in the listing, %d in the disassembly\n", listingCount, objdumpCount);
        mismatches++;
      }
      int common = listingCount < objdumpCount ? listingCount : objdumpCount;
      for (int i = 0; i < common; i++)
      {
        const ListingDiffEntry* a = &listing[i];
        const ListingDiffEntry* b = &objdump[i];
        if (a->offsetBytes != b->offsetBytes || a->word != b->word || !ListingDiffSameText(a->text, b->text))
        {
          printf("ncc-listing-diff: %06x %08x '%s' differs from objdump %06x %08x '%s'\n", (unsigned)a->offsetBytes, (unsigned)a->word,
                 a->text, (unsigned)b->offsetBytes, (unsigned)b->word, b->text);
          mismatches++;
        }
      }
      printf("ncc-listing-diff: %s: %d instructions, %d mismatches\n", argv[1], listingCount, mismatches);
      status = mismatches == 0 ? 0 : 1;
    }
  }
  else
  {
    fprintf(stderr, "ncc-listing-diff: out of memory\n");
  }
  free(listing);
  free(objdump);
  return status;
}
