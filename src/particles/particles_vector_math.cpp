// @decomp-flags /fp:precise
#include "tier0/platform.h"

// The scalar component comes first in these quaternions (w, x, y, z).

// @decomp va=0x140f79450 symbol=MultiplyQuaternion_140F79450 status=cleaned name=sub_140f79450 subsys=particles
extern "C" DECOMP_NOINLINE void MultiplyQuaternion_140F79450(float* __restrict out, const float* a, const float* b)
{
    out[0] = a[0] * b[0] - a[1] * b[1] - a[2] * b[2] - a[3] * b[3];
    out[1] = a[1] * b[0] + a[0] * b[1] + a[2] * b[3] - a[3] * b[2];
    out[2] = a[2] * b[0] + a[0] * b[2] + a[3] * b[1] - a[1] * b[3];
    out[3] = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
}

// @decomp va=0x140f79580 symbol=MultiplyConjugateQuaternion_140F79580 status=cleaned name=sub_140f79580 subsys=particles
extern "C" DECOMP_NOINLINE void MultiplyConjugateQuaternion_140F79580(float* __restrict out, const float* a, const float* b)
{
    out[0] = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    out[1] = a[0] * b[1] - a[1] * b[0] - a[2] * b[3] + a[3] * b[2];
    out[2] = a[0] * b[2] - a[2] * b[0] - a[3] * b[1] + a[1] * b[3];
    out[3] = a[0] * b[3] - a[3] * b[0] - a[1] * b[2] + a[2] * b[1];
}
