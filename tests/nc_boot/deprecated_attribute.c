/* NC-Boot probe (informational): the [[deprecated]] attribute. MSVC 19.52 does not recognize it in C (C5030, Q-35). */
[[deprecated("probe only")]] int NcBootDeprecated(void)
{
  return 0;
}
