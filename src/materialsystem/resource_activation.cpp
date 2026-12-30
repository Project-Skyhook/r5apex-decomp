#include "tier0/platform.h"

namespace
{
struct Resource
{
    byte pad00[24];
    bool active;
};
struct ResourceEntry
{
    byte pad00[24];
    Resource* resource;
    byte pad20[6];
    u16 counter;
};
struct ResourceManager
{
    byte pad00[48];
    ResourceEntry* entries;
};
extern "C" ResourceManager* g_ResourceManager_14C1DF458;
}

// @decomp va=0x1403f42e0 symbol=DisableResources_1403F42E0 status=cleaned name=DisableResources subsys=rendering
extern "C" DECOMP_NOINLINE void DisableResources_1403F42E0(const u16* ids, u32 count)
{
    if (!count)
        return;
    auto manager = g_ResourceManager_14C1DF458;
    for (u32 i = 0; i < count; ++i)
        manager->entries[ids[i]].resource->active = false;
}

namespace
{
struct PerfEntry
{
    byte pad[0x6c];
    int key;
};
struct PerfBlock
{
    byte pad[0x238];
    PerfEntry entries[1];
};
extern "C" PerfBlock* g_pPerfBlock_14d3f7d30;
}

// @decomp va=0x1403f7e90 symbol=CompareRenderKeys_1403F7E90 status=cleaned name=CompareRenderKeys subsys=rendering
extern "C" DECOMP_NOINLINE int CompareRenderKeys_1403F7E90(const u16* a, const u16* b)
{
    return g_pPerfBlock_14d3f7d30->entries[*b].key - g_pPerfBlock_14d3f7d30->entries[*a].key;
}

// @decomp va=0x1403f4310 symbol=EnableResources_1403F4310 status=cleaned name=EnableResources subsys=rendering
extern "C" DECOMP_NOINLINE void EnableResources_1403F4310(const u16* ids, u32 count, bool reset)
{
    if (!count)
        return;

    auto* manager = g_ResourceManager_14C1DF458;
    size_t remaining = count;
    do
    {
        const u16 id = *ids;
        auto& entry = manager->entries[id];
        if (reset)
            entry.counter = 0;
        entry.resource->active = true;
        ++ids;
    } while (--remaining);
}
