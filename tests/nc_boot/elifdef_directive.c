/* NC-Boot probe (R12): the C23 `#elifdef` and `#elifndef` directives. */
#ifdef NC_BOOT_NOT_DEFINED
#   define NC_BOOT_BRANCH 1
#elifdef __STDC__
#   define NC_BOOT_BRANCH 2
#elifndef NC_BOOT_NOT_DEFINED
#   define NC_BOOT_BRANCH 3
#endif

int NcBootElifdef(void)
{
  return NC_BOOT_BRANCH;
}
