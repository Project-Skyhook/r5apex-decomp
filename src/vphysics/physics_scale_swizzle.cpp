// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VectorOutput
{
    byte pad00[0x8];
    float* out;
};
extern "C" const float g_Scale_14171DC18;
}

// @decomp va=0x14058b510 symbol=Physics_ScaleSwizzle status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void Physics_ScaleSwizzle(VectorOutput* self, const float* in)
{
    const float y = in[1];
    const float scale = g_Scale_14171DC18;
    _ReadBarrier();
    float* out = self->out;
    out[0] = scale * in[0];
    const float scaledY = scale * y;
    const float scaledZ = scale * in[2];
    out[2] = scaledY;
    out[1] = static_cast<float>(-static_cast<double>(scaledZ));
}
