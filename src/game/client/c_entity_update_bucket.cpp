#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    byte reserved[0x8d8];
    u16 updateSlots[8];
};

struct Bucket
{
    volatile long count;
    Entity* entries[0x8000];
};
extern "C" Bucket g_Buckets_167F60940[];
}

// @decomp va=0x140623900 symbol=RegisterInBucket_140623900 status=cleaned name=RegisterInBucket subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterInBucket_140623900(Entity* entity, int group)
{
    const auto slotOffset = 0x8d8 + static_cast<s64>(group) * static_cast<s64>(sizeof(u16));
    auto& slot = *reinterpret_cast<u16*>(reinterpret_cast<byte*>(entity) + slotOffset);
    if (slot == 0xffff)
    {
        Bucket& bucket = g_Buckets_167F60940[group];
        const int index = _InterlockedExchangeAdd(&bucket.count, 1);
        const s64 entryIndex = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index));
        g_Buckets_167F60940[group].entries[entryIndex] = entity;
        slot = static_cast<u16>(index);
    }
}
