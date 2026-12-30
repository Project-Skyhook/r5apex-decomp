// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
// Locked collision queries use the spatial offset at byte eight in engine thread storage.
#include "tier0/platform.h"

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_SpatialThreadHeader")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$Spatial", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_SpatialThreadHeader[8] = {};
    __declspec(selectany) __declspec(allocate(".tlsdata$Spatial")) u32 g_SpatialThreadOffset = 0;
#pragma comment(linker, "/alternatename:g_tlsDepthOffset=g_SpatialThreadOffset")
}

namespace CollisionQuery
{
struct SpatialSlot
{
    u8 pad_00[0x18648];
    u8 m_bDepth;            // +0x18648
};

extern "C" u8 g_SpatialBase_14234C4A0[];
extern "C" u8 g_SpatialLock_142364AE0;
extern "C" void** g_pEntMutexes_14D4EB6E8;

extern "C" void (*g_pfnAcquireSpatial_141296840)(void* lock);
extern "C" void (*g_pfnReleaseSpatial_141296848)(void* lock);
extern "C" void (*g_pfnAcquireEntLock_1412969C0)(void* mutex);
extern "C" void (*g_pfnReleaseEntLock_1412969B0)(void* mutex);

extern "C" __declspec(thread) u32 g_tlsDepthOffset;

struct EntWithDirtyIdx
{
    u8 pad_00[0x58];
    s16 m_nDirtyIdx;        // +0x58
};

struct QueryOwner
{
    u8 pad_00[0x08];
    EntWithDirtyIdx* m_pEnt; // +0x08
};

extern "C" void QueryOwner_ComputeBounds_140B74C30(QueryOwner* self, void* outMin, void* outMax);

struct ScopedSpatialLock
{
    FORCEINLINE ScopedSpatialLock()
    {
        SpatialSlot* slot = reinterpret_cast<SpatialSlot*>(g_SpatialBase_14234C4A0 + g_tlsDepthOffset);
        if (slot->m_bDepth == 0)
            g_pfnAcquireSpatial_141296840(&g_SpatialLock_142364AE0);
        slot->m_bDepth += 2;
    }

    FORCEINLINE ~ScopedSpatialLock()
    {
        SpatialSlot* slot = reinterpret_cast<SpatialSlot*>(g_SpatialBase_14234C4A0 + g_tlsDepthOffset);
        slot->m_bDepth -= 2;
        if (slot->m_bDepth == 0)
            g_pfnReleaseSpatial_141296848(&g_SpatialLock_142364AE0);
    }
};

static FORCEINLINE void* GetEntMutex(EntWithDirtyIdx* ent)
{
    s16 idx = ent->m_nDirtyIdx;
    return g_pEntMutexes_14D4EB6E8[(idx != -1) ? idx : 0];
}

// @decomp va=0x140b74a20 symbol=QueryOwner_GetBoundsLocked_140B74A20 status=cleaned name=QueryOwner_GetBoundsLocked subsys=particles
extern "C" DECOMP_NOINLINE void QueryOwner_GetBoundsLocked_140B74A20(QueryOwner* self, void* outMin, void* outMax)
{
    ScopedSpatialLock lock;
    g_pfnAcquireEntLock_1412969C0(GetEntMutex(self->m_pEnt));
    QueryOwner_ComputeBounds_140B74C30(self, outMin, outMax);
    g_pfnReleaseEntLock_1412969B0(GetEntMutex(self->m_pEnt));
}

struct BoundsPair
{
    float minX, minY, minZ, minW;
    float maxX, maxY, maxZ, maxW;
};

// @decomp va=0x140b74b20 symbol=QueryOwner_GetPackedBounds_140B74B20 status=cleaned name=CCollisionProperty::GetPackedBounds subsys=particles
extern "C" DECOMP_NOINLINE void QueryOwner_GetPackedBounds_140B74B20(QueryOwner* self, BoundsPair* out)
{
    ScopedSpatialLock lock;
    g_pfnAcquireEntLock_1412969C0(GetEntMutex(self->m_pEnt));
    QueryOwner_ComputeBounds_140B74C30(self, &out->minX, &out->maxX);
    out->minW = 1.0f;
    out->maxW = 1.0f;
    g_pfnReleaseEntLock_1412969B0(GetEntMutex(self->m_pEnt));
}
}
