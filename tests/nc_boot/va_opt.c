/* NC-Boot probe (R12): `__VA_OPT__` in a variadic macro. */
static int NcBootSum(int _count, ...)
{
  return _count;
}

#define NC_BOOT_CALL(n, ...) NcBootSum(n __VA_OPT__(, ) __VA_ARGS__)

int NcBootVaOpt(void)
{
  return NC_BOOT_CALL(0) + NC_BOOT_CALL(2, 1, 2);
}
