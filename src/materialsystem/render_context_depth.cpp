// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Viewport
{
    float x, y, width, height, minZ, maxZ;
};
struct RenderContext
{
    byte pad00[0xac];
    Viewport viewport;
};
struct DeviceContext
{
    struct Methods
    {
        void* pad[44];
        void (*SetViewports)(DeviceContext*, u32, const Viewport*);
    }* methods;
};

extern "C" __declspec(align(16)) Viewport g_Viewport_14D3FC800;
extern "C" unsigned g_Width_14D3FC818, g_Height_14D3FC81C;
extern "C" DeviceContext* g_Context_14D3F7F10;
extern "C" u32 g_DirtyFlags_141989D64;
}

// @decomp va=0x1403d31d0 symbol=CMatRenderContext_DepthRange status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_DepthRange(RenderContext* self, float minZ, float maxZ)
{
    if (self->viewport.minZ == minZ && self->viewport.maxZ == maxZ)
        return;
    self->viewport.minZ = minZ;
    self->viewport.maxZ = maxZ;
    Viewport vp = self->viewport;
    const float width = float(g_Width_14D3FC818);
    if (!(vp.width < width))
        vp.width = width;
    const float height = float(g_Height_14D3FC81C);
    if (!(vp.height < height))
        vp.height = height;
    const u32* a = reinterpret_cast<const u32*>(&vp);
    const u32* b = reinterpret_cast<const u32*>(&g_Viewport_14D3FC800);
    const u32 diff = (a[0] ^ b[0]) | (a[1] ^ b[1]) | (a[2] ^ b[2]) | (a[3] ^ b[3]) | (a[4] ^ b[4]) | (a[5] ^ b[5]);
    if (diff)
    {
        g_Context_14D3F7F10->methods->SetViewports(g_Context_14D3F7F10, 1, &vp);
        g_DirtyFlags_141989D64 |= 4;
        g_Viewport_14D3FC800 = vp;
    }
}
