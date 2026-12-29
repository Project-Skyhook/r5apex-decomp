// Source Engine: Reserves capacity in a dynamic array of string pairs.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StringPair
{
    char* name;
    char* value;
};
struct PairAllocator
{
    void* (*allocate)(PairAllocator*, size_t, unsigned);
};
struct PairList
{
    StringPair* entries;
    unsigned size, capacity, minGrow, maxGrow;
    PairAllocator* allocator;
};
}
extern "C" void FreePairs_14029F900(PairAllocator*, StringPair*, size_t);

// @decomp va=0x14029a5e0 symbol=ReservePairs_14029A5E0 status=cleaned name=ReservePairs subsys=engine_core
extern "C" DECOMP_NOINLINE void ReservePairs_14029A5E0(PairList* list, unsigned capacity)
{
    unsigned old = list->capacity;
    if (capacity <= old)
        return;
    auto* pairs = static_cast<StringPair*>(list->allocator->allocate(list->allocator, sizeof(StringPair) * capacity, 8));
    unsigned i = 0;
    for (; i < old; ++i)
    {
        auto& src = list->entries[i];
        pairs[i].name = src.name;
        if (src.name)
            _InterlockedExchangeAdd(reinterpret_cast<long*>(src.name - 8), 1);
        pairs[i].value = src.value;
        if (src.value)
            _InterlockedExchangeAdd(reinterpret_cast<long*>(src.value - 8), 1);
    }
    for (i = old; i < capacity; ++i)
    {
        pairs[i].name = nullptr;
        pairs[i].value = nullptr;
    }
    FreePairs_14029F900(list->allocator, list->entries, old);
    list->entries = pairs;
    list->capacity = capacity;
}
