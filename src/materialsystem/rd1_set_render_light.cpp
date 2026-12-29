// Source Engine materialsystem: CMatRenderContext::SetRenderLight implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct LightState
{
    u8 padding[0x5c];
    u32 flags;
    u8 padding2[0x20];
};
struct RenderState
{
    u8 padding[0x12cfa0];
    LightState lights[0x10000];
};
extern "C" u32 g_MaxLightSlot_141cfab80;
extern "C" RenderState g_RenderState_141989BE0;
extern "C" void UpdateLight_1404097f0(LightState*, void*);
}

// @decomp va=0x1403d11f0 symbol=SetRenderLight_1403D11F0 status=cleaned name=CMatRenderContext::SetRenderLight subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderLight_1403D11F0(void*, u16 index, void* data)
{
    const u64 slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(index)));
    auto& light = g_RenderState_141989BE0.lights[slot];
    if (index < 32)
        light.flags |= 1;
    _ReadWriteBarrier();

    if (light.flags & 1)
    {
        const u32 needed = static_cast<u32>(index) + 1;
        const u32 oldMax = g_MaxLightSlot_141cfab80;
        g_MaxLightSlot_141cfab80 = oldMax <= needed ? needed : oldMax;
        UpdateLight_1404097f0(&light, data);
    }
}
