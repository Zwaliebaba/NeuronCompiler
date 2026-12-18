/* NC-Boot probe (informational): `alignas` and `alignof` as C23 keywords, with no header. MSVC 19.52 rejects them (Q-35); NC-Boot spells them through <stdalign.h>. */
typedef struct NcBootAligned
{
  alignas(16) unsigned char bytes[16];
} NcBootAligned;

static_assert(alignof(NcBootAligned) == 16, "alignas raises the alignment");

int NcBootAlign(void)
{
  return (int)alignof(int);
}
