/* NC-Boot probe (informational): the C23 `nullptr` constant. MSVC 19.52 rejects it (Q-35); NC-Boot gets it from the core/compiler.h shim. */
int NcBootNullptr(const char* _text)
{
  const char* none = nullptr;
  return _text == none;
}
