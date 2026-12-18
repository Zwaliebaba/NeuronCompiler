/* NC-Boot probe (R12): `alignas` and `alignof` as C23 keywords, with no header. */
typedef struct NcBootAligned
{
  alignas(16) unsigned char bytes[16];
} NcBootAligned;

static_assert(alignof(NcBootAligned) == 16, "alignas raises the alignment");

int NcBootAlign(void)
{
  return (int)alignof(int);
}
