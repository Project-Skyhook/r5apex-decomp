// Source Engine materialsystem: ReleaseResource implementation.
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Resource
{
    void* data;
    void* context;
    u8 type;
};
struct Handler
{
    void (*release)(void*);
    byte reserved[56];
};

extern "C" Handler g_Handlers_16723FB48[];
extern "C" u32 g_ResourceFreeHead_167D40B30;
extern "C" u32 g_ResourceFreeTail_167D40B34;
extern "C" u32 g_ResourceStride_167D40B38;
extern "C" u32 g_ResourceCapacity_167D40B3C;
extern "C" byte* g_ResourceStorage_167D40B40;
extern "C" u32 g_ResourceUsed_167D40B48;

static FORCEINLINE u32& Slot(u32 index)
{
    return *reinterpret_cast<u32*>(g_ResourceStorage_167D40B40 + index * g_ResourceStride_167D40B38);
}
}

// @decomp va=0x1404406c0 symbol=ReleaseResource_1404406C0 status=cleaned name=ReleaseResource subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseResource_1404406C0(Resource* resource, u32 handle)
{
    auto release = g_Handlers_16723FB48[resource->type].release;
    if (release)
        release(resource->data);

    const u32 capacity = g_ResourceCapacity_167D40B3C;
    unsigned long highest;
    const u32 width = _BitScanReverse(&highest, capacity - 1) ? highest + 1 : 0;
    const u32 range = 1u << (width + 1);
    const u32 mask = range - 1;
    const u32 index = handle & mask;
    Slot(index) = (handle & ~mask) + range + capacity;
    u32* tail = g_ResourceFreeHead_167D40B30 == capacity
        ? &g_ResourceFreeHead_167D40B30
        : reinterpret_cast<u32*>(g_ResourceStorage_167D40B40 + g_ResourceStride_167D40B38 * g_ResourceFreeTail_167D40B34);
    *tail = (*tail & ~mask) | index;
    --g_ResourceUsed_167D40B48;
    g_ResourceFreeTail_167D40B34 = index;
}
