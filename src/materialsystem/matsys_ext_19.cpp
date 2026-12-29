// @decomp-flags /favor:AMD64
// Source Engine materialsystem: ResetViewLighting implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderFlag
{
    u8 padding[0x6c];
    int enabled;
};
struct Slot
{
    u8 prefix[0x38];
    void* view;
    u8 suffix[0x18];
};
struct Context
{
    void** methods;
};
struct Vector3
{
    float x, y, z;
};
struct ViewLighting
{
    u8 prefix[0x10];
    Vector3 origin;
    u32 pad;
    Vector3 forward;
    u32 pad2;
    Vector3 right;
};

extern "C" RenderFlag* g_ClearLightingTarget_141987F58;
extern "C" u16 g_RTBaseOffset_141322df8;
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" Slot** g_RTTable_167200588;
extern "C" Context* g_pD3D11Ctx_14d3f7f10;
extern "C" u64 g_ViewLightSlots_1671FB870[8];
extern "C" Vector3 g_ViewLightRight_1671FB8B0;
extern "C" Vector3 g_ViewLightForward_1671FB8BC;
extern "C" Vector3 g_ViewLightOrigin_1671FB8C8;
}

// @decomp va=0x1403f98e0 symbol=ResetViewLighting_1403F98E0 status=cleaned name=ResetViewLighting subsys=rendering
extern "C" DECOMP_NOINLINE void ResetViewLighting_1403F98E0(ViewLighting** lighting)
{
    if (g_ClearLightingTarget_141987F58->enabled)
    {
        const s16 handle = static_cast<s16>(g_RTBaseOffset_141322df8 + 40);
        const u32 localHandle = static_cast<u32>(handle - g_RTIndexBias_141322f68);
        const float color[4] = { 1.0f, 0.1f, 0.1f, 1.0f };
        auto* context = g_pD3D11Ctx_14d3f7f10;
        void* view = g_RTTable_167200588[localHandle >> 7][localHandle & 0x7f].view;
        reinterpret_cast<void (*)(Context*, void*, const float*)>(context->methods[0x190 / 8])(context, view, color);
    }

    g_ViewLightSlots_1671FB870[0] = 0;
    g_ViewLightSlots_1671FB870[1] = 0;
    g_ViewLightSlots_1671FB870[2] = 0;
    g_ViewLightSlots_1671FB870[3] = 0;
    g_ViewLightSlots_1671FB870[4] = 0;
    g_ViewLightSlots_1671FB870[5] = 0;
    g_ViewLightSlots_1671FB870[6] = 0;
    g_ViewLightSlots_1671FB870[7] = 0;

    g_ViewLightOrigin_1671FB8C8 = (*lighting)->origin;
    g_ViewLightRight_1671FB8B0 = (*lighting)->right;
    g_ViewLightForward_1671FB8BC = (*lighting)->forward;
}
