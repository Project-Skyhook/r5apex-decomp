#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderVector { float x, y, z; };
struct RenderSpan { byte pad[16]; int first, reserved, count; };
}

extern "C" s64 g_RenderReferences_167ED7BB8;
extern "C" RenderVector g_RenderPosition_167208AF0;
extern "C" RenderVector g_RenderDirection_167208B00;

// @decomp va=0x140441b60 size=9 symbol=AcquireRenderReference status=cleaned
extern "C" DECOMP_NOINLINE void AcquireRenderReference()
{
    _InterlockedIncrement64(&g_RenderReferences_167ED7BB8);
}

// @decomp va=0x140441b70 size=9 symbol=ReleaseRenderReference status=cleaned
extern "C" DECOMP_NOINLINE void ReleaseRenderReference()
{
    _InterlockedDecrement64(&g_RenderReferences_167ED7BB8);
}

// @decomp va=0x140441b80 size=12 symbol=HasRenderReferences status=cleaned
extern "C" DECOMP_NOINLINE bool HasRenderReferences()
{
    return g_RenderReferences_167ED7BB8 != 0;
}

// @decomp va=0x14041fa20 size=22 symbol=SetRenderPosition status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderPosition(const RenderVector& position)
{
    RenderVector value = position;
    _ReadBarrier();
    g_RenderPosition_167208AF0 = value;
}

// @decomp va=0x14041fa80 size=25 symbol=SetRenderDirection status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderDirection(float x, float y, float z)
{
    g_RenderDirection_167208B00.x = x;
    g_RenderDirection_167208B00.y = y;
    g_RenderDirection_167208B00.z = z;
}

// @decomp va=0x14043c850 size=7 symbol=SetRenderSpanEnd status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderSpanEnd(RenderSpan* span, int end)
{
    span->count = end - span->first;
}

extern "C" byte g_RenderActive_14C1DB060;

// @decomp va=0x1403c4b30 size=8 symbol=SetRenderActive status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderActive()
{
    g_RenderActive_14C1DB060 = 1;
}

// @decomp va=0x1403c4b40 size=8 symbol=ClearRenderActive status=cleaned
extern "C" DECOMP_NOINLINE void ClearRenderActive()
{
    g_RenderActive_14C1DB060 = 0;
}

extern "C" byte g_RenderRequest_14C1DB063;

// @decomp va=0x1403c4b50 size=8 symbol=SetRenderRequest status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderRequest()
{
    g_RenderRequest_14C1DB063 = 1;
}

extern "C" byte g_RenderPending_14C1DB061;

// @decomp va=0x1403c4b60 size=8 symbol=SetRenderPending status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderPending()
{
    g_RenderPending_14C1DB061 = 1;
}
