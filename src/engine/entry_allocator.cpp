// Source Engine: Allocates and clears a 128-entry aligned pointer/payload block.

#include "tier0/platform.h"
#include <utility>

namespace
{
struct Entry { void* object; u64 payload; };
struct Allocator
{
    Entry* (*allocate)(Allocator*, size_t, size_t);
};

template<size_t... I>
static FORCEINLINE void ClearObjects(Entry* entries, std::index_sequence<I...>)
{
    int reset[] = { (entries[I].object = nullptr, 0)... };
    (void)reset;
}
}

extern "C" Allocator g_entryAllocator_14171C180;

// @decomp va=0x140459ac0 symbol=AllocateEntries_140459AC0 status=cleaned name=AllocateEntries_140459AC0 subsys=engine_core
extern "C" DECOMP_NOINLINE Entry* AllocateEntries_140459AC0()
{
    Entry* entries = g_entryAllocator_14171C180.allocate(&g_entryAllocator_14171C180, 128 * sizeof(Entry), 8);
    if (entries)
        ClearObjects(entries, std::make_index_sequence<128>{});
    return entries;
}
