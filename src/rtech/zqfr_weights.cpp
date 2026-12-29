// Color correction: sets lookup weight values.
// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "tier0/platform.h"

// @decomp va=0x1403a8f30 symbol=SetColorLookupWeights status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetColorLookupWeights(u8* self, float base, float a, float b, float c, float d)
{
    self[0x34] = 1;
    float* weights = reinterpret_cast<float*>(self + 0x38);
    weights[0] = base;
    weights[1] = a;
    static_cast<volatile float*>(weights)[2] = b;
    static_cast<volatile float*>(weights)[3] = c;
    weights[4] = d;
}
