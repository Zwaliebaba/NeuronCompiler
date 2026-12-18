/* vec.c */
#include "vec.h"

void* VecReserve(void* _items, u32* _capacity, size_t _elementBytes, u32 _minCount)
{
  if (_minCount <= *_capacity)
  {
    return _items;
  }
  u32 capacity = *_capacity < 8u ? 8u : *_capacity;
  while (capacity < _minCount)
  {
    NC_ASSERT(capacity <= UINT32_MAX / 2u);
    capacity *= 2u;
  }
  *_capacity = capacity;
  return NcRealloc(_items, _elementBytes * (size_t)capacity);
}
