// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

#include "studio_draw_queue.h"

namespace
{
static DECOMP_NOINLINE void QueueDraw_140458850(
    void* pFunc,
    void* /*pUnused*/,
    const StudioConfigBlock_t* pConfig,
    u32 nArg9,
    u64 nArg5,
    u32 nArg6,
    u32 nArg7)
{
    Studio_EnqueueDraw(pFunc, nullptr, pConfig, nArg9, nArg5, nArg6, nArg7);
}

struct RenderContext
{
    void* methods;
    StudioConfigBlock_t config;
};
extern "C" void* (*g_StackAlloc_14C1DF320)(u32, u32);
extern "C" byte g_Handler_140453CB0[];
extern "C" byte g_Handler_140454980[];
}

// @decomp va=0x1404581e0 symbol=Studio_QueueVertices37 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_QueueVertices37(RenderContext* self, u32 count, const void* vertices, u32 arg, u32 flags)
{
    const u32 vertexCount = _mm_cvtsi128_si32(_mm_cvtsi32_si128(count));
    StudioConfigBlock_t state = self->config;
    void* copy;
    if (vertices && count)
    {
        copy = g_StackAlloc_14C1DF320(vertexCount * 32, 8);
        memcpy(copy, vertices, size_t(vertexCount) * 32);
    }
    else
        copy = nullptr;
    QueueDraw_140458850(g_Handler_140453CB0, nullptr, &state, vertexCount, u64(copy), arg, flags);
}

// @decomp va=0x140458300 symbol=Studio_QueueVertices38 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_QueueVertices38(RenderContext* self, u32 count, const void* vertices, u32 arg, u32 flags)
{
    if (!count)
        return;
    StudioConfigBlock_t state = self->config;
    void* copy;
    if (vertices)
    {
        copy = g_StackAlloc_14C1DF320(count * 32, 8);
        memcpy(copy, vertices, size_t(count) * 32);
    }
    else
        copy = nullptr;
    QueueDraw_140458850(g_Handler_140454980, nullptr, &state, count, u64(copy), arg, flags);
}
