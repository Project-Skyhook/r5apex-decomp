// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x1401ccae0 symbol=Engine_WrapRangeFrac status=cleaned name=sub_1401ccae0 subsys=engine_core
extern "C" DECOMP_NOINLINE float Engine_WrapRangeFrac(const float* obj, float t)
{
    float hi = obj[0x4c / 4];
    if (hi > 1.0f && t < obj[0x40 / 4])
        t += 1.0f;
    float lo = obj[0x48 / 4];
    if (!(lo >= t) && t < hi)
        return (t - lo) / (hi - lo);
    return 0.0f;
}
