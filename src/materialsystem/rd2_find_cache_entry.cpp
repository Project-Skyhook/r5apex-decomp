// Source Engine materialsystem: FindCacheEntry implementation.
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct CacheEntry
{
    byte reserved[16];
    u64 key;
    byte padding[8];
};

extern "C" const u32* g_CacheIndices_167D57B78;
extern "C" const s32* volatile g_CacheSlots_167D57B80;
extern "C" u32 g_CacheMask_167D57B98;
extern "C" CacheEntry g_CacheEntries_167240B30[];

struct CacheKey
{
    u64 key;
    byte reserved[24];
};

extern "C" CacheKey g_CacheKeys_167240B40[];

static FORCEINLINE u32 MixWord(u32 word)
{
    return _rotl(word * 0xcc9e2d51u, 15) * 0x1b873593u;
}

static FORCEINLINE u32 HashKey(u64 key)
{
    u32 hash = (_rotl(MixWord(static_cast<u32>(key)), 13) + 0xfaddaf14u) * 5;
    hash ^= MixWord(static_cast<u32>(key >> 32));
    hash = (_rotl(hash, 13) + 0xfaddaf14u) * 5;
    hash ^= 8;
    hash = (hash ^ (hash >> 16)) * 0x85ebca6bu;
    hash = (hash ^ (hash >> 13)) * 0xc2b2ae35u;
    return hash ^ (hash >> 16);
}
}

// @decomp va=0x14043cf10 symbol=FindCacheEntry_14043CF10 status=cleaned name=FindCacheEntry subsys=rendering
extern "C" DECOMP_NOINLINE CacheEntry* FindCacheEntry_14043CF10(u64 key)
{
    const u32* indices = g_CacheIndices_167D57B78;
    const u32* entryIndex;
    u32 slot = HashKey(key);
    for (;;)
    {
        slot &= g_CacheMask_167D57B98;
        const s32 index = g_CacheSlots_167D57B80[slot];
        if (index >= 0)
        {
            entryIndex = &indices[index];
            if (g_CacheKeys_167240B40[*entryIndex].key == key)
                break;
        }
        else if (index == -1)
        {
            entryIndex = nullptr;
            break;
        }
        ++slot;
    }
    // Callers pass keys that already have an entry.
    return &g_CacheEntries_167240B30[*entryIndex];
}
