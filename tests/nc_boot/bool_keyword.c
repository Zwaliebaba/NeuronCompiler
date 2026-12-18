/* NC-Boot probe (informational): `bool`, `true` and `false` as C23 keywords, with no header. MSVC 19.52 rejects them (Q-35); NC-Boot includes <stdbool.h>. */
bool NcBootBool(int _value)
{
  bool isSet = _value != 0;
  return isSet ? true : false;
}
