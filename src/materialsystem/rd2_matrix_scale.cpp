// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine materialsystem: MatrixScale implementation.
#include "tier0/platform.h"

#include <intrin.h>
#include <math.h>

namespace
{
extern "C" const float g_UnitScale_1415BB7F4;

struct Matrix3x4
{
    float m[3][4];
};
}

// @decomp va=0x14042acf0 symbol=MatrixScale_14042ACF0 status=cleaned name=MatrixScale subsys=rendering
extern "C" DECOMP_NOINLINE float MatrixScale_14042ACF0(const Matrix3x4& matrix)
{
    const float unitScale = g_UnitScale_1415BB7F4;
    const float lengthSquared = matrix.m[0][0] * matrix.m[0][0] + matrix.m[1][0] * matrix.m[1][0]
                              + matrix.m[2][0] * matrix.m[2][0];
    if (static_cast<float>(fabs(static_cast<double>(lengthSquared - unitScale))) > 0.001f)
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared)));
    return unitScale;
}
