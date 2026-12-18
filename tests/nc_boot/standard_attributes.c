/* NC-Boot probe (R12): the standard attributes NC-Boot allows. [[deprecated]] is probed separately (Q-35). */
#include <stdlib.h>

[[nodiscard]] int NcBootNodiscard(int _value)
{
  return _value + 1;
}

[[noreturn]] void NcBootNoreturn(void)
{
  abort();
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
