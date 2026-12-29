// Source Engine engine: GetCache implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Entry
{
    size_t key, value;
};
struct Cache
{
    unsigned count, capacity;
    Entry* entries;
    unsigned* buckets;
    unsigned first, second, third, fourth;
    unsigned mask;
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, unsigned);
};
extern "C" Allocator g_Allocator_14171C180;
extern "C" ConVar* g_Enabled_141744268;
static Cache* g_Cache_1696A9CE0;

static FORCEINLINE unsigned LeadingZeros(unsigned value)
{
    unsigned long index;
    return _BitScanReverse(&index, value) ? 31 - index : 32;
}

static FORCEINLINE void* Alloc(size_t size, unsigned alignment)
{
    return g_Allocator_14171C180.Allocate(&g_Allocator_14171C180, size, alignment);
}
}

// @decomp va=0x1402763c0 symbol=GetCache_1402763C0 status=cleaned name=GetCache subsys=engine_core
extern "C" DECOMP_NOINLINE Cache* GetCache_1402763C0()
{
    if (!g_Enabled_141744268->value)
        return nullptr;
    if (!g_Cache_1696A9CE0)
    {
        Cache* cache = g_Cache_1696A9CE0 = static_cast<Cache*>(Alloc(sizeof(Cache), 8));
        size_t size = size_t(0x80000000u) >> (LeadingZeros(125) - 1);
        Entry* entries = static_cast<Entry*>(Alloc(100 * sizeof(Entry), 8));
        unsigned* buckets = static_cast<unsigned*>(Alloc(size * sizeof(unsigned), 4));
        cache->count = 0;
        cache->capacity = 100;
        cache->entries = entries;
        cache->buckets = buckets;
        unsigned count = 0x80000000u >> (LeadingZeros(125) - 1);
        cache->mask = count - 1;
        memset(buckets, -1, count * sizeof(unsigned));
        cache->first = cache->second = 0;
        cache->third = cache->fourth = 0;
    }
    return g_Cache_1696A9CE0;
}
