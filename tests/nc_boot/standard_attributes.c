/* NC-Boot probe (R12): standard attributes. */
#include <stdlib.h>

[[nodiscard]] int NcBootNodiscard(int _value)
{
  return _value + 1;
}

[[noreturn]] void NcBootNoreturn(void)
{
  abort();
}

[[deprecated("probe only")]] int NcBootDeprecated(void)
{
  return 0;
}

int NcBootFallthrough(int _value, [[maybe_unused]] int _unused)
{
  int result = 0;
  switch (_value)
  {
  case 0:
    result += 1;
    [[fallthrough]];
  case 1:
    result += 2;
    break;
  default:
    break;
  }
  return result;
}
