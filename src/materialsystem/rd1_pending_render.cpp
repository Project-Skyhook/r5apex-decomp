// Source Engine materialsystem: FinishPendingRenderMapping implementation.
#include "tier0/platform.h"

namespace
{
struct InterfaceObject
{
    void** methods;
};
extern "C" bool g_RenderSyncMode_14C1DB0DF;
extern "C" u32 g_PendingRenderJob_14D3FC4C0;
extern "C" InterfaceObject* g_pD3D11Ctx_14d3f7f10;
extern "C" InterfaceObject* g_PendingRenderResource_1671FB930;
extern "C" void* g_PendingRenderStorage_14D3FC4B8;
extern "C" void WaitForJob_14045BF20(u32, u64, u64);
}

// @decomp va=0x140405690 symbol=FinishPendingRenderMapping_140405690 status=cleaned name=FinishPendingRenderMapping subsys=rendering
extern "C" DECOMP_NOINLINE void FinishPendingRenderMapping_140405690()
{
    const u32 job = g_PendingRenderJob_14D3FC4C0;
    if (g_RenderSyncMode_14C1DB0DF)
    {
        if (job)
        {
            WaitForJob_14045BF20(job, 0, ~0ULL);
            g_PendingRenderJob_14D3FC4C0 = 0;
        }
        return;
    }

    if (job)
    {
        WaitForJob_14045BF20(job, 0, ~0ULL);
        g_PendingRenderJob_14D3FC4C0 = 0;
        auto* context = g_pD3D11Ctx_14d3f7f10;
        auto* resource = g_PendingRenderResource_1671FB930;
        reinterpret_cast<void (*)(InterfaceObject*, InterfaceObject*, u32)>(context->methods[0x78 / 8])(context, resource, 0);
        resource = g_PendingRenderResource_1671FB930;
        reinterpret_cast<void (*)(InterfaceObject*)>(resource->methods[0x10 / 8])(resource);
    }
    g_PendingRenderStorage_14D3FC4B8 = nullptr;
}


