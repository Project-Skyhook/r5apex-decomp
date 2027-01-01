#include "tier0/platform.h"

namespace
{
struct ResourceViewEntry
{
    void* view;
    u8 pad08[0x18];
};

struct UavContext
{
    struct Dispatch
    {
        void* unknown[68];
        void (*SetUnorderedAccessViews)(UavContext*, u32, u32, void* const*, const u32*);
    }* dispatch;
};

extern "C" ResourceViewEntry g_ResourceViews_167198990[];
extern "C" UavContext* g_DeviceContext_14D3F7F10;
}

// @decomp va=0x1403f09c0 symbol=BindComputeViews_1403F09C0 status=cleaned name=BindComputeViews subsys=rendering
extern "C" DECOMP_NOINLINE void BindComputeViews_1403F09C0(void*, u32 slot, u32 count, const s32* handles)
{
    // The compute pass binds one handle. Each view occupies one of eight UAV slots.
    void* views[8];
    const u64 end = count;
    u64 i = 0;
    if (end)
    {
        do
        {
            const s32 handle = handles[i];
            if (handle != -1)
                views[i] = g_ResourceViews_167198990[handle & 0x7ff].view;
            else
                views[i] = nullptr;
        } while (++i < end);
    }

    auto* context = g_DeviceContext_14D3F7F10;
    context->dispatch->SetUnorderedAccessViews(context, slot, count, views, nullptr);
}
