#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C"
{
    extern byte* g_RingData_14C1DF2E0;
    extern u32 g_RingSize_14C1DF2E8;
    extern volatile long g_RingRead_1635A714C;
    extern volatile long g_RingWrite_1635A7150;
    extern u32 g_RingFrame_1635A7154;
    extern u32 g_FrameEnds_1635A7158[64];
}

static FORCEINLINE byte* Allocate(u32 bytes)
{
    u32 count = (bytes + 15) & ~15u;
    u32 cursor = g_RingWrite_1635A7150;
    for (;;)
    {
        u32 mask = g_RingSize_14C1DF2E8 - 1;
        u32 remaining = -cursor & mask;
        u32 start = remaining < count ? cursor + remaining : cursor;
        u32 offset = start & mask;
        u32 current = _InterlockedCompareExchange(&g_RingWrite_1635A7150, start + count, cursor);
        if (current == cursor)
        {
            (void)g_RingRead_1635A714C;
            return g_RingData_14C1DF2E0 + offset;
        }
        cursor = current;
        _mm_pause();
    }
}
}

// @decomp va=0x1403df6a0 symbol=Context_AllocateRing_1403DF6A0 status=cleaned name=RenderContext::AllocateRing subsys=rendering
extern "C" DECOMP_NOINLINE byte* Context_AllocateRing_1403DF6A0(void*, u32 bytes)
{
    return Allocate(bytes);
}

// @decomp va=0x1403df700 symbol=AllocateRing_1403DF700 status=cleaned name=AllocateRing subsys=rendering
extern "C" DECOMP_NOINLINE byte* AllocateRing_1403DF700(u32 bytes)
{
    return Allocate(bytes);
}

// @decomp va=0x1403df760 symbol=MarkRingFrame_1403DF760 status=cleaned name=MarkRingFrame subsys=rendering
extern "C" DECOMP_NOINLINE u32 MarkRingFrame_1403DF760()
{
    u32 frame = g_RingFrame_1635A7154++;
    g_FrameEnds_1635A7158[frame & 63] = g_RingWrite_1635A7150;
    return frame;
}
