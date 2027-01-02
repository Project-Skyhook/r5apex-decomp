#include "tier0/index_bits.h"
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Resource
{
    u64 state[4];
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

// @decomp va=0x1403f3d80 symbol=ResetResourceState_1403F3D80 status=cleaned name=ResetResourceState subsys=rendering
extern "C" DECOMP_NOINLINE void ResetResourceState_1403F3D80(const u16* ids, u32 count)
{
    if (!count)
        return;
    auto manager = g_ResourceManager_14C1DF458;
    for (u32 i = 0; i < count; ++i)
    {
        Resource* resource = manager->entries[IndexOps::ThroughSimd(ids[i])].resource;
        memset(resource->state, 0, sizeof(*resource));
    }
}
