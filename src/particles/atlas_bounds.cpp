// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AtlasRegion
{
    u8 reserved[0x14];
    u32 x;
    u32 y;
    u32 size;
};
}

// @decomp va=0x140af3db0 symbol=ComputeAtlasBounds_140AF3DB0 status=cleaned name=ComputeAtlasBounds subsys=particles
extern "C" DECOMP_NOINLINE void ComputeAtlasBounds_140AF3DB0(float* bounds, const AtlasRegion* region, float direction)
{
    const float left = static_cast<float>(region->x * (1.0 / 2048.0));
    const auto size = region->size;
    const double height = size * (1.0 / 1024.0);
    const float top = static_cast<float>(1.0 - region->y * (1.0 / 1024.0) - height);
    const float right = static_cast<float>(left + size * (1.0 / 2048.0));
    const float bottom = static_cast<float>(top + height);
    float first = right;
    float last;
    if (0.0f > direction)
        last = left;
    else
    {
        last = right;
        first = left;
    }
    bounds[0] = first;
    bounds[1] = top;
    bounds[2] = last;
    bounds[3] = bottom;
    _ReadWriteBarrier();
}
