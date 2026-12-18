/* NC-Boot probe (R12, Q-35): the spellings NC-Boot uses where MSVC 19.52 lacks the C23 keyword. */
#include <stdalign.h>
#include <stdbool.h>

typedef struct NcBootHeaderAligned
{
  alignas(16) unsigned char bytes[16];
} NcBootHeaderAligned;

static_assert(alignof(NcBootHeaderAligned) == 16, "alignas raises the alignment");

bool NcBootHeaderBool(int _value)
{
  return _value != 0 ? true : false;
}
