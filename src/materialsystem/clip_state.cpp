// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Clip
{
    __m128 planes[2];
};

extern "C" Clip g_PriorClip_167208A30;
extern "C" Clip g_ActiveClip_167208A70;
extern "C" Clip g_PendingClip_167208AB0;
extern "C" float g_PriorA_14D403978;
extern "C" float g_PriorB_14D403A2C;
extern "C" float g_NextA_14D40397C;
extern "C" float g_NextB_14D403A24;
extern "C" bool g_HoldA_14D3F143F;
extern "C" bool g_HoldB_14D403A28;
extern "C" float g_ElapsedA_14D4038AC;
extern "C" float g_ElapsedB_14D403A20;
}

// @decomp va=0x14041e2e0 symbol=Render_UpdateClipState_14041E2E0 status=cleaned name=Render_UpdateClipState subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UpdateClipState_14041E2E0(const Clip& clip, float a, float b)
{
    float oldA = g_PriorA_14D403978;
    float oldB = g_PriorB_14D403A2C;
    if (oldA == 0.0f && oldB == 0.0f)
        g_PriorClip_167208A30 = g_ActiveClip_167208A70;
    g_PendingClip_167208AB0 = clip;
    g_NextA_14D40397C = a;
    g_NextB_14D403A24 = b;
    auto& active = g_ActiveClip_167208A70.planes[1];
    if (a == 0.0f && !g_HoldA_14D3F143F)
    {
        active.m128_f32[0] = clip.planes[1].m128_f32[0];
        active.m128_f32[1] = clip.planes[1].m128_f32[1];
    }
    if (b == 0.0f && !g_HoldB_14D403A28)
    {
        active.m128_f32[2] = clip.planes[1].m128_f32[2];
        active.m128_f32[3] = clip.planes[1].m128_f32[3];
    }
    if (oldA == 0.0f)
        g_ElapsedA_14D4038AC = 0.0f;
    if (oldB == 0.0f)
        g_ElapsedB_14D403A20 = 0.0f;
}
