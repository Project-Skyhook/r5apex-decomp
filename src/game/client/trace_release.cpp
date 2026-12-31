// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include "game/shared/entity_handle.h"

namespace
{
struct Slot
{
    byte pad[0x44];
    s32 state;
    volatile long refs;
    byte reserved[0x34];
    byte lock[0x40];
    byte rest[0x180];
};
static_assert(sizeof(Slot) == 0x240, "Trace slot stride");
struct TracePool
{
    byte pad[0x10000];
    Slot slots[8192];
    byte tail[3];
};
extern "C" TracePool g_Pool_1647D8C00;
extern "C" byte g_PoolLock_164C68C60[];
extern "C" byte g_FreePool_164C68C40[];
extern "C" void ReturnIndex_140436450(void*, u32);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}

// @decomp va=0x1408ad630 symbol=ReleaseTrace_1408AD630 status=cleaned name=ReleaseTrace subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseTrace_1408AD630(u32* handle)
{
    auto* location = PointerOps::ThroughSimd(handle);
    const u32 token = *static_cast<volatile u32*>(location);
    if (!EntityHandles::IsAssigned(token))
        return;

    const u64 index = token & 0x1fff;
    Slot* slot = &g_Pool_1647D8C00.slots[index];
    if (_InterlockedExchangeAdd(&slot->refs, -1) == 1)
    {
        if (slot->state == 1)
        {
            AcquireSRWLockExclusive(slot->lock);
            slot->state = 0;
            ReleaseSRWLockExclusive(slot->lock);
        }
        else
        {
            slot->state = 0;
        }
        constexpr size_t releaseByteOffset = 0x10242;
        reinterpret_cast<byte*>(&g_Pool_1647D8C00)[releaseByteOffset + index * sizeof(Slot)] = 0x1d;
        AcquireSRWLockExclusive(g_PoolLock_164C68C60);
        ReturnIndex_140436450(g_FreePool_164C68C40, token & 0x1fff);
        ReleaseSRWLockExclusive(g_PoolLock_164C68C60);
    }
    *location = ~0u;
}
