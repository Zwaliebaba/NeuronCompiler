/* NC-Boot probe (R12): `static_assert` as a C23 keyword, with and without a message, and no header. */
static_assert(sizeof(int) == 4, "int is 32 bits on the target");
static_assert(sizeof(char) == 1);

int NcBootStaticAssert(void)
{
  static_assert(sizeof(short) == 2, "short is 16 bits");
  return 0;
}
