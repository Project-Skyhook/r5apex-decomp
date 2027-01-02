// @decomp-flags /Os
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1407b9cb0 size=53 status=cleaned symbol=NormalizeValue_7b9cb0
extern "C" DECOMP_NOINLINE f32 NormalizeValue_7b9cb0(s32 val, bool alt)
{
    f32 v = static_cast<f32>(val);
    f32 result = 0.0f;
    if (alt)
        v /= 200.0f;
    else
        v /= 400.0f;
    if (!(v < result))
        result = 1.0f < v ? 1.0f : v;
    return result;
}
