/* NC-Boot probe (R12): `bool`, `true` and `false` as C23 keywords, with no header. */
bool NcBootBool(int _value)
{
  bool isSet = _value != 0;
  return isSet ? true : false;
}
