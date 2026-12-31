#include "tier0/platform.h"
#include <intrin.h>

struct ResourcePair
{
    void* resource;
    u64 tag;
};

struct ActiveResource
{
    void* resource;
    byte storage[0x2b8];
};

extern "C" u64 g_ActiveResources_167181320;
extern "C" ActiveResource g_ResourceSlots_16717FD00[];

// @decomp va=0x1403e0d30 symbol=ClearActiveResourcePairs_1403E0D30 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void ClearActiveResourcePairs_1403E0D30(ResourcePair* begin, ResourcePair* end)
{
    if (begin == end)
        return;

    const u64 active = g_ActiveResources_167181320;
    do
    {
        const auto* resource = begin->resource;
        u64 remaining = active;
        unsigned long index;
        do
        {
            if (!_BitScanForward64(&index, remaining))
                goto next;
            remaining &= remaining - 1;
        } while (g_ResourceSlots_16717FD00[index].resource != resource);
        begin->resource = nullptr;
next:
        continue;
    } while (++begin != end);
}
