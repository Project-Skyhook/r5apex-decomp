// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
// Locked collision queries use the spatial offset at byte eight in engine thread storage.
#include "tier0/platform.h"
#include <intrin.h>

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

namespace CollisionWrite
{
struct SpatialSlot
{
    u8 pad_00[0x18648];
    u8 m_bDepth;            // +0x18648
};

extern "C" u8 g_SpatialBase_14234C4A0[];
extern "C" u8 g_SpatialLock_142364AE0;

extern "C" __declspec(thread) u32 g_tlsDepthOffset;
extern "C" void (*AcquireSpatial_141296960)(void*);
extern "C" void (*ReleaseSpatial_141296968)(void*);

struct CollisionOwner
{
    u8 reserved[8];
    u8* owner;
    u8 gap[0x2f - 0x10];
    volatile char queued;
    u8 pad;
    u8 depth;
    u16 entry;
    u8 pad2[2];
    u16 handle;
    u16 mask;
};
extern "C" u8 g_Partition_14C01BB10;
extern "C" void RemoveHandle_1402EE9D0(void*, u16);
extern "C" void SetPartitionState_140B74FF0(CollisionOwner*, bool);

static FORCEINLINE SpatialSlot& CurrentSlot()
{
    return *reinterpret_cast<SpatialSlot*>(g_SpatialBase_14234C4A0 + g_tlsDepthOffset);
}

struct SpatialWriteLock
{
    FORCEINLINE SpatialWriteLock()
    {
        CurrentSlot().m_bDepth = 1;
        AcquireSpatial_141296960(&g_SpatialLock_142364AE0);
    }

    FORCEINLINE ~SpatialWriteLock()
    {
        CurrentSlot().m_bDepth = 0;
        ReleaseSpatial_141296968(&g_SpatialLock_142364AE0);
    }
};


extern "C" volatile long g_PartitionChangeCount_142364AD8;
extern "C" volatile short g_PartitionMask_142364AD0;

// @decomp va=0x140b74d70 symbol=ReleasePartitionHandle_140B74D70 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ReleasePartitionHandle_140B74D70(CollisionOwner* self)
{
    if (self->handle)
    {
        SpatialWriteLock lock;
        RemoveHandle_1402EE9D0(&g_Partition_14C01BB10, self->handle);
        self->handle = 0;
    }
}

// @decomp va=0x140b75090 symbol=BeginPartitionUpdate_140B75090 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void BeginPartitionUpdate_140B75090(CollisionOwner* self)
{
    if (!self->depth++)
    {
        SpatialWriteLock lock;
        if (self->handle)
            SetPartitionState_140B74FF0(self, false);
    }
}

// @decomp va=0x140b75390 symbol=QueuePartitionChange_140B75390 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void QueuePartitionChange_140B75390(CollisionOwner* self)
{
    if (self->depth)
        return;
    bool acquired;
    if (CurrentSlot().m_bDepth)
        acquired = false;
    else
    {
        CurrentSlot().m_bDepth = 1;
        AcquireSpatial_141296960(&g_SpatialLock_142364AE0);
        acquired = true;
    }
    u32 id = *reinterpret_cast<u32*>(self->owner + 8);
    if (id != ~0u && self->mask && !_InterlockedExchange8(&self->queued, 1))
    {
        u16 mask = self->mask;
        u32 entry = _InterlockedExchangeAdd(&g_PartitionChangeCount_142364AD8, 1);
        reinterpret_cast<u16*>(g_SpatialBase_14234C4A0 + 0x10400)[entry] = mask;
        reinterpret_cast<u32*>(g_SpatialBase_14234C4A0)[entry] = id;
        self->entry = u16(entry);
        _InterlockedOr16(&g_PartitionMask_142364AD0, self->mask);
    }
    if (acquired)
    {
        CurrentSlot().m_bDepth = 0;
        ReleaseSpatial_141296968(&g_SpatialLock_142364AE0);
    }
}
}
