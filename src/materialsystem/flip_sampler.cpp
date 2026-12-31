// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SamplerSlot
{
    void* obj;
    u8 pad08[0x18];
};
extern "C" s32 g_SamplerFlip_141CFAB94;
extern "C" s32 g_FlipSamplerIds_141CFAB8C[2];
extern "C" SamplerSlot g_FlipSamplerSlots_167198988[];
extern "C" void* g_D3DContext_14D3F7F10;
}

// @decomp va=0x140409de0 symbol=Render_BindFlipSampler status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_BindFlipSampler()
{
    const s32 handle = g_FlipSamplerIds_141CFAB8C[g_SamplerFlip_141CFAB94 & 1];
    const s32 id = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    void* samplers[8];
    if (id != -1)
        samplers[0] = g_FlipSamplerSlots_167198988[id & 0x7ff].obj;
    else
        samplers[0] = nullptr;

    void* ctx = g_D3DContext_14D3F7F10;
    void** vt = *reinterpret_cast<void***>(ctx);
    reinterpret_cast<void (__fastcall*)(void*, s32, s32, void**)>(vt[0x40 / 8])(ctx, 0x47, 1, samplers);
    ++g_SamplerFlip_141CFAB94;
}
