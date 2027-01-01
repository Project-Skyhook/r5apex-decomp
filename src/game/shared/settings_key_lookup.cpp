#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct Item
{
    byte reserved[16];
    const char* text;
    byte gap[8];
    unsigned key;
    byte tail[0x24];
};
struct Bucket
{
    Item** items;
    size_t capacity, growth;
    int count;
};
struct Map
{
    Bucket* buckets;
    size_t capacity, growth;
    int count;
    int reserved;
    bool (*equal)(Item* const*, Item* const*);
    u32 (*hash)(Item* const*);
    bool powerOfTwo;
    u32 mask;
};
static_assert(offsetof(Item, key) == 0x20, "Hash and comparison key");
static_assert(offsetof(Item, text) == 0x10, "Text pointer");
static_assert(sizeof(Bucket) == 0x20, "Bucket stride");
extern "C" Map client_14233A730;
extern "C" Map server_1427CDCD0;
static FORCEINLINE const char** Lookup(Map& map, const char** out, unsigned key)
{
    // Both maps hash and compare only the key.
    Item probe;
    probe.key = key;
    Item* needle = &probe;
    u32 hash = map.hash(&needle);
    u32 bucket = map.powerOfTwo ? hash & map.mask : hash % map.count;
    Bucket& b = map.buckets[int(bucket)];
    int n = PointerOps::ThroughSimd(&b)->count;
    int i = 0;
    for (; i < n; ++i)
        if (map.equal(&b.items[i], &needle))
            break;
    int index = i != n ? i : 0;
    u32 handle = IndexOps::ThroughCarry(i) != n ? (bucket << 16) | unsigned(index) : ~0u;
    int high = int(handle >> 16);
    if (high < map.count)
    {
        Bucket& found = *PointerOps::ThroughSimd(map.buckets + high);
        int low = u16(handle);
        if (low < found.count)
        {
            Item* item = found.items[u16(IndexOps::ThroughCarry(handle))];
            if (item)
            {
                *PointerOps::ThroughSimd(out) = item->text;
                return PointerOps::ThroughCarry(out);
            }
        }
    }
    *PointerOps::ThroughSimd(out) = "";
    return PointerOps::ThroughCarry(out);
}
}

// @decomp va=0x1408b3880 symbol=LookupString_1408B3880 status=cleaned subsys=client_entities
extern "C" const char** LookupString_1408B3880(const char** out, unsigned key)
{
    return Lookup(client_14233A730, out, key);
}

// @decomp va=0x140c479f0 symbol=LookupString_140C479F0 status=cleaned subsys=server_and_world
extern "C" const char** LookupString_140C479F0(const char** out, unsigned key)
{
    return Lookup(server_1427CDCD0, out, key);
}
