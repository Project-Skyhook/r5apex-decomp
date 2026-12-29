// Particles/spatial query: Acquire spatial lock for thread slot index.
#include "tier0/platform.h"

extern "C" u8 g_spatialDepths_142364ae8[];
extern "C" u8 g_spatialLock_142364ae0;
extern "C" void (*g_pfnAcquireSpatial_141296840)(void* lock);

// @decomp va=0x140b718a0 symbol=SpatialLock_Acquire_140B718A0 status=cleaned name=sub_140b718a0 subsys=particles
extern "C" DECOMP_NOINLINE void SpatialLock_Acquire_140B718A0(u32 slotIdx)
{
    if (g_spatialDepths_142364ae8[slotIdx] == 0)
        g_pfnAcquireSpatial_141296840(&g_spatialLock_142364ae0);
    g_spatialDepths_142364ae8[slotIdx] += 2;
}
