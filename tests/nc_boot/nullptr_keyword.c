/* NC-Boot probe (R12): the C23 `nullptr` constant. */
int NcBootNullptr(const char* _text)
{
  const char* none = nullptr;
  return _text == none;
}
