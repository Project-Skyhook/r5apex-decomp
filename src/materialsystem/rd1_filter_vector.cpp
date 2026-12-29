// Source Engine materialsystem: NormalizeFilterVector implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cfloat>

struct TextureVector2D
{
    float x, y;
};

// @decomp va=0x14041f910 symbol=NormalizeFilterVector_14041F910 status=cleaned name=NormalizeFilterVector subsys=rendering
extern "C" DECOMP_NOINLINE float NormalizeFilterVector_14041F910(TextureVector2D* vector)
{
    const float y = vector->y;
    const float x = vector->x;
    const float sum = y * y + x * x;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
    const float inverse = 1.0f / (length + FLT_MIN);
    vector->x *= inverse;
    vector->y *= inverse;
    return length;
}

