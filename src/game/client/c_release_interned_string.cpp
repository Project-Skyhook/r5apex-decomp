#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

struct StringPool
{
    void* state;
    void (*release)(StringPool*, u16*);
};

struct InternTable
{
    u16 activeCount;
    u16 pad02;
    u16 bucketCount;
    u16 pad06;
    u16 buckets[4096];
    StringPool pool;
};

extern "C" u32 HashWordString_14046CB70(const char* key);
extern "C" u32 HashByteString_14046CC50(const char* key);

// @decomp va=0x1407a1d70 symbol=ReleaseInternedString_1407A1D70
extern "C" void ReleaseInternedString_1407A1D70(InternTable* table, const char* key)
{
    u16* refCount = reinterpret_cast<u16*>(const_cast<char*>(key) - sizeof(u16));
    StringPool* pool = &PointerOps::ThroughCarry(table)->pool;
    *refCount -= 1;
    if (*refCount != 0)
        return;

    const u16 entry = static_cast<u16>(static_cast<s64>(reinterpret_cast<u64>(refCount) -
                                           reinterpret_cast<u64>(pool)) >> 3);
    using Hash = u32 (*)(const char*);
    const Hash hash = (reinterpret_cast<u64>(key) & 3) ? HashByteString_14046CC50 : HashWordString_14046CB70;
    const u32 value = hash(key);
    const u32 mask = table->bucketCount - 1;
    u32 bucket = value & mask;
    while (PointerOps::ThroughSimd(table)->buckets[bucket] != entry)
        bucket = (bucket + 1) & mask;

    table->buckets[bucket] = 1;
    table->activeCount -= 1;
    pool->release(pool, refCount);
}
