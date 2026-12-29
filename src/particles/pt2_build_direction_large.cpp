// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: BuildDirection implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Direction
{
    float magnitude;
    Vector normal;
};
extern "C" volatile Vector g_ZeroDirection_167215060;
extern "C" const float g_One_1415BB7F4;
}

// @decomp va=0x140b38ac0 symbol=BuildDirection_140B38AC0 status=cleaned name=BuildDirection subsys=particles
extern "C" DECOMP_NOINLINE void BuildDirection_140B38AC0(Direction* output, const Vector* input)
{
    const float squared = input->x * input->x + input->y * input->y + input->z * input->z;
    if (squared == 0.0f)
    {
        output->magnitude = 0.0f;
        output->normal.x = g_ZeroDirection_167215060.x;
        output->normal.y = g_ZeroDirection_167215060.y;
        output->normal.z = g_ZeroDirection_167215060.z;
    }
    else
    {
        const float one = g_One_1415BB7F4;
        const float magnitude = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
        output->magnitude = magnitude;
        _ReadWriteBarrier();
        const float inverse = one / magnitude;
        const float x = inverse * input->x;
        const float y = inverse * input->y;
        const float z = inverse * input->z;
        _ReadWriteBarrier();
        output->normal.x = x;
        output->normal.y = y;
        output->normal.z = z;
    }
}



