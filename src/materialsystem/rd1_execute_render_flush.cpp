// Source Engine materialsystem: ExecuteRenderFlush implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct DeviceContext
{
    void** methods;
};
struct RenderConfig
{
    u8 reserved[0x6c];
    int enabled;
};
extern "C" void* g_Query_1671fc760;
extern "C" DeviceContext* g_pD3D11Ctx_14d3f7f10;
extern "C" RenderConfig* g_SyncQueryWait_141985C88;
extern "C" RenderConfig* g_SyncQueryHelpJobs_141F075A8;
extern "C" bool D3D11_IsSyncQueryComplete();
extern "C" bool Help_14045BAC0(bool (*)(), void*, u64, u64);
}

// @decomp va=0x1404079f0 symbol=ExecuteRenderFlush_1404079F0 status=cleaned name=ExecuteRenderFlush subsys=rendering
extern "C" DECOMP_NOINLINE void ExecuteRenderFlush_1404079F0()
{
    void* query = g_Query_1671fc760;
    if (!query)
        return;

    using End = void (*)(DeviceContext*, void*);
    using GetData = int (*)(DeviceContext*, void*, void*, u32, u32);
    auto* context = g_pD3D11Ctx_14d3f7f10;
    reinterpret_cast<End>(context->methods[0xe0 / 8])(context, query);
    context = g_pD3D11Ctx_14d3f7f10;
    if (reinterpret_cast<GetData>(context->methods[0xe8 / 8])(context, g_Query_1671fc760, nullptr, 0, 0) != 1)
        return;

    if (!g_SyncQueryWait_141985C88->enabled)
    {
        _mm_pause();
        return;
    }

    while (!Help_14045BAC0(D3D11_IsSyncQueryComplete, nullptr, ~0ULL,
        -static_cast<u64>(g_SyncQueryHelpJobs_141F075A8->enabled != 0)))
    {
        context = g_pD3D11Ctx_14d3f7f10;
        if (reinterpret_cast<GetData>(context->methods[0xe8 / 8])(context, g_Query_1671fc760, nullptr, 0, 0) != 1)
            break;
        _mm_pause();
    }
}
