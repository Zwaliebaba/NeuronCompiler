#include "text.h"
#include "memory.h"
#include <ctype.h>
#include <string.h>

char* TextUppercase(const char* _text)
{
  if (!_text)
    return nullptr;
  size_t sizeBytes = strlen(_text) + 1;
  char* result = MemoryAlloc(sizeBytes);
  for (size_t i = 0; i < sizeBytes; i++)
    result[i] = (char)toupper((unsigned char)_text[i]);
  return result;
}
