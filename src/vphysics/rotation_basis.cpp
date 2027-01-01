// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cfloat>
#include <cmath>
#include <xmmintrin.h>

extern "C"
{
static DECOMP_NOINLINE bool IsRotation_140F79130(const float* m)
{
    const float det = (m[4] * m[9] - m[5] * m[8]) * m[2]
                    + (m[1] * m[8] - m[0] * m[9]) * m[6]
                    + (m[0] * m[5] - m[1] * m[4]) * m[10];

    return static_cast<float>(std::fabs(static_cast<double>(det - 1.0f))) < 20.0f * FLT_EPSILON &&
           m[3] == 0.0f && m[7] == 0.0f && m[11] == 0.0f;
}
}

static FORCEINLINE float SquareRoot(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));
}

// @decomp va=0x140f79210 symbol=BuildRotationBasis_140F79210 status=cleaned name=BuildRotationBasis subsys=physics
extern "C" DECOMP_NOINLINE void BuildRotationBasis_140F79210(float* rotation, float ax, float ay, float az, float bx, float by, float bz)
{
    // Reorthogonalize once if rounding leaves a non-unit determinant.
    int attempts = 2;
    do
    {
        const float lengthA = SquareRoot((ax * ax + ay * ay) + az * az);
        if (lengthA <= 0.0f)
            return;

        const float scaleA = 1.0f / lengthA;
        ax *= scaleA;
        ay *= scaleA;
        az *= scaleA;
        const float dot = (ax * bx + ay * by) + az * bz;
        bx -= dot * ax;
        by -= dot * ay;
        bz -= dot * az;

        const float lengthB = SquareRoot((bx * bx + by * by) + bz * bz);
        if (lengthB <= 0.0f)
            return;

        const float scaleB = 1.0f / lengthB;
        rotation[0] = ax;
        rotation[11] = 0.0f;
        rotation[7] = 0.0f;
        rotation[3] = 0.0f;
        rotation[4] = ay;
        by *= scaleB;
        bz *= scaleB;
        bx *= scaleB;
        rotation[8] = az;
        rotation[1] = bx;
        rotation[5] = by;
        rotation[2] = ay * bz - az * by;
        rotation[9] = bz;
        rotation[6] = az * bx - ax * bz;
        rotation[10] = ax * by - ay * bx;

        if (IsRotation_140F79130(rotation))
            return;
    } while (--attempts);

    rotation[0] = 1.0f;
    rotation[1] = 0.0f;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    rotation[4] = 0.0f;
    rotation[5] = 1.0f;
    rotation[6] = 0.0f;
    rotation[7] = 0.0f;
    rotation[8] = 0.0f;
    rotation[9] = 0.0f;
    rotation[10] = 1.0f;
    rotation[11] = 0.0f;
}
