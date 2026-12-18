/* NC-Boot probe (R12): the C23 `typeof` operator. */
int NcBootTypeof(int _value)
{
  typeof(_value) copy = _value;
  typeof(int) other = copy + 1;
  return other;
}
