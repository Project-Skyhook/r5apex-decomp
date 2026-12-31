// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Context
{
    struct Methods
    {
        void* pad00[201];
        void (*Flush)(Context*);
    }* methods;
};
struct Ring
{
    byte* next;
    byte* limit;
    byte reserved[64];
    size_t alignment;
    byte padding[16];
};
extern "C" int g_Index_14C1DB0D4, g_Failures_1696A9FA8;
extern "C" Ring g_Rings_1635A6FD0[];
extern "C" bool Grow_140479980(Ring*, byte*);
}

// @decomp va=0x1403d2ab0 symbol=RenderContext_Allocate status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE byte* RenderContext_Allocate(Context* self, int length)
{
    auto* ring = &g_Rings_1635A6FD0[g_Index_14C1DB0D4];
    byte* start = ring->next;
    size_t amount = size_t(length);
    size_t alignment = _mm_cvtsi128_si64(_mm_cvtsi64_si128(ring->alignment));
    size_t bytes = amount <= alignment ? alignment : amount;
    byte* end = start + ((bytes + alignment - 1) & ~(alignment - 1));
    if (end <= ring->limit || Grow_140479980(ring, end))
        ring->next = end;
    else
        start = nullptr;
    if (!start)
    {
        const int failures = g_Failures_1696A9FA8;
        if (failures < 10)
            g_Failures_1696A9FA8 = failures + 1;
    }
    self->methods->Flush(self);
    return start;
}
