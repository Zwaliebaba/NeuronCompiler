/* vec.h — growable arrays on the heap, for vectors that are not arena-owned (Design/02 §3, R13).
 *
 *   typedef VEC(u32) U32Vec;
 *   U32Vec ids = {0};
 *   VEC_PUSH(&ids, 7u);
 *   VEC_FREE(&ids);
 */
#ifndef NC_VEC_H
#define NC_VEC_H

#include "core.h"

#define VEC(T)    \
  struct          \
  {               \
    T* items;     \
    u32 count;    \
    u32 capacity; \
  }

/* Returns `_items` grown so that it holds at least `_minCount` elements, and updates `*_capacity`. */
[[nodiscard]] void* VecReserve(void* _items, u32* _capacity, size_t _elementBytes, u32 _minCount);

#define VEC_PUSH(v, x) \
  ((v)->items = VecReserve((v)->items, &(v)->capacity, sizeof *(v)->items, (v)->count + 1u), (v)->items[(v)->count++] = (x))

#define VEC_FREE(v) (NcFree((v)->items), (v)->items = nullptr, (v)->count = 0, (v)->capacity = 0)

#endif
