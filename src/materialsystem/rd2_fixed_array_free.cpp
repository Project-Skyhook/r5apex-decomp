// Source Engine materialsystem: RFixedArray_FreeSlot implementation.
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct FixedArray
{
    u32 head;
    u32 tail;
    u32 stride;
    u32 capacity;
    byte* storage;
    u32 used;
};

static FORCEINLINE u32 SlotRange(u32 capacity)
{
    unsigned long highest;
    const u32 width = _BitScanReverse(&highest, capacity - 1) ? highest + 1 : 0;
    return 1u << (width + 1);
}

static FORCEINLINE u32& Slot(FixedArray* array, u32 index)
{
    return *reinterpret_cast<u32*>(array->storage + array->stride * index);
}
}

// @decomp va=0x140436450 symbol=RFixedArray_FreeSlot status=cleaned name=RFixedArray_FreeSlot subsys=rendering
extern "C" DECOMP_NOINLINE void RFixedArray_FreeSlot(FixedArray* array, u32 handle)
{
    const u32 capacity = array->capacity;
    const u32 range = SlotRange(capacity);
    const u32 mask = range - 1;
    const u32 index = handle & mask;
    Slot(array, index) = (handle & ~mask) + range + capacity;
    u32* tail = array->head == capacity ? &array->head : &Slot(array, array->tail);
    *tail = (*tail & ~mask) | index;
    --array->used;
    array->tail = index;
}
