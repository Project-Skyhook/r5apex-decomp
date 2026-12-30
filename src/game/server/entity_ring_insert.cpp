#include "tier0/platform.h"
#include <intrin.h>

extern "C" volatile long g_RingHead_1423844A8;
extern "C" long g_RingTail_1423844A4;
extern "C" u32 g_RingItems_1423744A0[];

// @decomp va=0x140df96a0 size=99 symbol=Entity_PushToRingIfFlagged_140DF96A0 status=cleaned name=shared_vfunc_df96a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_PushToRingIfFlagged_140DF96A0(u8* self)
{
    if ((u8(*reinterpret_cast<u32*>(self + 0xd8) >> 19) & 1) == 0)
        return;
    if (*reinterpret_cast<u8*>(self + 0xcc) != 0)
        return;
    *reinterpret_cast<u8*>(self + 0xcc) = 1;
    long idx = _InterlockedExchangeAdd(&g_RingHead_1423844A8, 1);
    g_RingItems_1423744A0[idx & 0x3fff] = *reinterpret_cast<u32*>(self + 8);
    _WriteBarrier();
    long next = idx + 1;
    long curTail;
    do
    {
        curTail = _InterlockedCompareExchange(&g_RingTail_1423844A4, next, idx);
    } while (static_cast<u32>(idx) >= static_cast<u32>(g_RingTail_1423844A4));
    (void)curTail;
}
