// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x1404270a0 symbol=CrossProduct_1404270A0 status=cleaned name=sub_1404270a0 subsys=rendering
extern "C" DECOMP_NOINLINE float* CrossProduct_1404270A0(float* __restrict out, const float* a, const float* b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
    return out;
}
