// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <float.h>

// @decomp va=0x140f79130 symbol=IsRotation_140F79130 status=matched name=sub_140f79130 subsys=particles
extern "C" DECOMP_NOINLINE bool IsRotation_140F79130(const float* m)
{
    float det = (m[4] * m[9] - m[5] * m[8]) * m[2]
              + (m[1] * m[8] - m[0] * m[9]) * m[6]
              + (m[0] * m[5] - m[1] * m[4]) * m[10];
    return float(fabs(double(det - 1.0f))) < 20.0f * FLT_EPSILON &&
        m[3] == 0.0f && m[7] == 0.0f && m[11] == 0.0f;
}
