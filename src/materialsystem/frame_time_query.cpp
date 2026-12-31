#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE u64 AddressSum(u64 base, u64 index)
{
    u64 address;
    _addcarry_u64(0, base, index, &address);
    return address;
}

struct Context
{
    struct Methods
    {
        void (*enter)(Context*);
    }* methods;
};
extern "C" int ContextMode_14171A9B4;
extern "C" f64 Render_AvgFrameTime_1403C4A50(Context*);
}

// @decomp va=0x1403c5fb0 symbol=MaterialSystem_AverageFrameTime_1403C5FB0 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE f64 MaterialSystem_AverageFrameTime_1403C5FB0()
{
    // The frame-time query requires an active thread-local render context.
    if (ContextMode_14171A9B4 >= 2)
        return Render_AvgFrameTime_1403C4A50(nullptr);
    auto* slots = reinterpret_cast<u64*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(__readgsqword(0x58))));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x18));
    u64 block = slots[0];
    Context* context = *reinterpret_cast<Context**>(AddressSum(offset, block));
    context->methods->enter(context);
    offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset));
    return Render_AvgFrameTime_1403C4A50(*reinterpret_cast<Context**>(offset + block));
}
