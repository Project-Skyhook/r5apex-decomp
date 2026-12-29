// Source Engine: Normalizes a combat collision plane normal and distance.
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>

namespace
{
struct Shape
{
    byte pad[0x78];
    float* rotation;
    float* position;
    byte pad2[0x2E90 - 0x88];
    float parameters[4];
};
}

// @decomp va=0x140a81a90 symbol=NormalizePlane_140A81A90 status=cleaned name=NormalizePlane subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void NormalizePlane_140A81A90(Shape* plane)
{
    float* p = plane->parameters;
    float lengthSq = p[0] * p[0] + p[1] * p[1] + p[2] * p[2];
    if (lengthSq > 0)
    {
        float scale = 1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSq)));
        p[0] *= scale;
        p[1] *= scale;
        p[2] *= scale;
        _ReadWriteBarrier();
        p[3] *= scale;
    }
    else
    {
        p[0] = 1.0f;
        p[1] = p[2] = p[3] = 0.0f;
    }
}
