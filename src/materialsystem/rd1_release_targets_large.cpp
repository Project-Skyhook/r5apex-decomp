// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine materialsystem: ReleaseRenderTargets implementation.
#include "tier0/platform.h"

namespace
{
struct Targets
{
    byte reserved[0x980];
    bool active;
    u16 handle[9];
};
struct Context
{
    struct Methods
    {
        void* slots[20];
        void (*Reset)(Context*, int);
    }* methods;
};
struct Graphics
{
    struct Methods
    {
        void* slots[8];
        void (*SetTextures)(Graphics*, int, int, void**);
    }* methods;
};
extern "C" __declspec(thread) Context* g_RenderContext_18;
extern "C" Graphics* g_Graphics_14D3F7F10;
extern "C" unsigned g_ReleaseCount_14D403070;
extern "C" void CopyRTSlot(u16, u16);
extern "C" void ReleaseTexHandle_140410F80(u16, bool);

static FORCEINLINE void Clear(u16 slot, u16& handle)
{
    CopyRTSlot(slot, 0);
    u16 old = handle;
    ++g_ReleaseCount_14D403070;
    ReleaseTexHandle_140410F80(old, true);
    handle = 0;
}
}

// @decomp va=0x1403c2060 symbol=ReleaseRenderTargets_1403C2060 status=cleaned name=ReleaseRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseRenderTargets_1403C2060(Targets* targets)
{
    if (!targets->active)
        return;

    CopyRTSlot(8, 0);
    CopyRTSlot(9, 0);
    Context* context = g_RenderContext_18;
    context->methods->Reset(context, -1);
    CopyRTSlot(35, 0);
    CopyRTSlot(36, 0);
    Clear(2, targets->handle[6]);
    Clear(3, targets->handle[7]);
    Clear(4, targets->handle[2]);
    Clear(5, targets->handle[3]);
    Clear(6, targets->handle[5]);
    Clear(1, targets->handle[1]);
    Clear(0, targets->handle[0]);
    Clear(7, targets->handle[4]);

    void* texture = nullptr;
    g_Graphics_14D3F7F10->methods->SetTextures(g_Graphics_14D3F7F10, 64, 1, &texture);
    Clear(34, targets->handle[8]);
    targets->active = false;
}
