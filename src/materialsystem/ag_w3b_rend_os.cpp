// @decomp-flags /Os
// Source Engine materialsystem: compact size-optimized queued render context accessor.
#include "tier0/platform.h"

namespace
{
struct QueuedCtx_ro
{
    u8 pad00[0x58];
    u8* stackBase; // +0x58
    u8 pad60[0x10];
    s32 depth;     // +0x70
};
} // namespace

// @decomp va=0x1403d2a60 symbol=CMatQueuedRenderContext_vfunc12 status=cleaned name=CMatQueuedRenderContext::vfunc_12 subsys=rendering
extern "C" DECOMP_NOINLINE void* CMatQueuedRenderContext_vfunc12(QueuedCtx_ro* self)
{
    if (self->depth > 0)
    {
        return *reinterpret_cast<void**>(self->stackBase + static_cast<s64>(self->depth) * 0xa0 - 0xa0);
    }
    return nullptr;
}
