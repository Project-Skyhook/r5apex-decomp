#include <intrin.h>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Matrix
{
    float m[3][4];
};

static FORCEINLINE void Exchange(float& a, float& b)
{
    const float old = a;
    a = b;
    b = old;
}
}

// @decomp va=0x14042b580 symbol=InvertUniformScaledTransform_14042B580 status=cleaned name=InvertUniformScaledTransform subsys=rendering
extern "C" DECOMP_NOINLINE void InvertUniformScaledTransform_14042B580(const Matrix& input, Matrix& output)
{
    if (&input == &output)
    {
        Exchange(output.m[0][1], output.m[1][0]);
        Exchange(output.m[0][2], output.m[2][0]);
        Exchange(output.m[1][2], output.m[2][1]);
    }
    else
    {
        output.m[0][0] = input.m[0][0];
        output.m[0][1] = input.m[1][0];
        output.m[0][2] = input.m[2][0];
        output.m[1][0] = input.m[0][1];
        output.m[1][1] = input.m[1][1];
        output.m[1][2] = input.m[2][1];
        output.m[2][0] = input.m[0][2];
        output.m[2][1] = input.m[1][2];
        output.m[2][2] = input.m[2][2];
    }

    const float z = input.m[0][2];
    const float y = input.m[0][1];
    const float x = input.m[0][0];
    const float scale = 1.0f / (y * y + x * x + z * z);
    output.m[0][0] *= scale;
    volatile Matrix& scaled = output;
    scaled.m[0][1] *= scale;
    scaled.m[0][2] *= scale;
    scaled.m[1][0] *= scale;
    scaled.m[1][1] *= scale;
    scaled.m[1][2] *= scale;
    scaled.m[2][0] *= scale;
    scaled.m[2][1] *= scale;
    scaled.m[2][2] *= scale;

    const float ty = static_cast<const volatile Matrix&>(input).m[1][3];
    const float tx = static_cast<const volatile Matrix&>(input).m[0][3];
    const float py = ty * output.m[0][1];
    const float px = tx * reinterpret_cast<Matrix*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&output))))->m[0][0];
    const float tz = input.m[2][3];
    const float pz = tz * output.m[0][2];
    scaled.m[0][3] = -(px + py + pz);

    const float y1 = ty * output.m[1][1];
    const float x1 = tx * output.m[1][0];
    const float z1 = tz * output.m[1][2];
    scaled.m[1][3] = -(y1 + x1 + z1);

    const float y2 = ty * output.m[2][1];
    const float x2 = tx * output.m[2][0];
    const float z2 = tz * output.m[2][2];
    scaled.m[2][3] = -(y2 + x2 + z2);
}

