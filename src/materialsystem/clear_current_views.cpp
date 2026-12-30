#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct DeviceContext
{
    struct Methods
    {
        void* unused[50];
        void (*ClearRenderTargetView)(DeviceContext*, void*, const float*);
        void* reserved[2];
        void (*ClearDepthStencilView)(DeviceContext*, void*, u32, float, u8);
    }* methods;
};

extern "C" DeviceContext* g_Context_14D3F7F10;
extern "C" float g_ClearColor_1671FC5D0[4];
extern "C" void* g_ColorView_14D3FC768;
extern "C" void* g_DepthView_14D3FC7A8;
extern "C" byte* g_RenderState_14171AE80;
extern "C" void* g_BackBufferView_14D3F7F20;
extern "C" u32 g_TargetState_14D3FC75C[2];
}

// @decomp va=0x140404380 symbol=ClearCurrentViews_140404380 status=cleaned name=ClearCurrentViews subsys=rendering
extern "C" DECOMP_NOINLINE void ClearCurrentViews_140404380(bool color, bool depth, bool stencil)
{
    if (color)
    {
        auto* ctx = g_Context_14D3F7F10;
        ctx->methods->ClearRenderTargetView(ctx, g_ColorView_14D3FC768, g_ClearColor_1671FC5D0);
    }
    u32 maskInput = (u32(stencil) << 1) | u32(depth);
    unsigned maskBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(maskInput)));
    u32 mask = static_cast<u32>(maskBits);
    if (mask)
    {
        _ReadBarrier();
        void* view = g_DepthView_14D3FC7A8;
        if (view)
        {
            const float z = !g_RenderState_14171AE80[0xd3c50] ? 1.0f : 0.0f;
            auto* ctx = g_Context_14D3F7F10;
            ctx->methods->ClearDepthStencilView(ctx, view, mask, z, 0);
        }
    }
    if (g_ColorView_14D3FC768 == g_BackBufferView_14D3F7F20 && (color || depth))
    {
        g_TargetState_14D3FC75C[0] = 0;
        g_TargetState_14D3FC75C[1] = 0;
    }
}
