// Source Engine materialsystem: CMatRenderContext::QueueRenderView and CMaterialSystem::ReloadMaterialTextures helpers.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u32 g_ViewIdx_1671fc7cc;
extern "C" void* g_Views_1671fc7b8[];
// @decomp va=0x1403d4c00 symbol=QueueRenderView_1403D4C00 status=cleaned name=CMatRenderContext::QueueRenderView subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderView_1403D4C00(void*, void* view)
{
    g_Views_1671fc7b8[g_ViewIdx_1671fc7cc & 1] = view;
    _ReadWriteBarrier();
    ++g_ViewIdx_1671fc7cc;
}

extern "C" int ContextMode_14171A9B4;
extern "C" u32 g_ReloadFlag_1635A72B8;
extern "C" void Flush_1403DF090();
extern "C" void RefreshRenderState_1403E54B0();
extern "C" void ReloadTextures_1403E52A0(unsigned, void (*)());

struct MaterialReloadState
{
    u8 padding[0x9f5];
    bool pendingReload;
};
// @decomp va=0x1403c0cb0 symbol=ReloadMaterialTextures_1403C0CB0 status=cleaned name=CMaterialSystem::ReloadMaterialTextures subsys=rendering
extern "C" DECOMP_NOINLINE void ReloadMaterialTextures_1403C0CB0(MaterialReloadState* state, bool enabled, void (*callback)())
{
    if (ContextMode_14171A9B4 == 1)
    {
        g_ReloadFlag_1635A72B8 = 1;
        Flush_1403DF090();
        state->pendingReload = true;
    }
    RefreshRenderState_1403E54B0();
    ReloadTextures_1403E52A0(enabled, callback);
}
