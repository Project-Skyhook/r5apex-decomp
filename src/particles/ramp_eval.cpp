#pragma float_control(precise, on, push)
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" float Fmod_141201d94(float, float);
struct Ramp
{
    u8 reserved[0x1c];
    float base;
    float start;
    float rate;
    u8 wrap;
};
}

// @decomp va=0x140b42220 symbol=Ramp_Eval_140B42220 status=cleaned name=Ramp_Eval subsys=particles
extern "C" DECOMP_NOINLINE float Ramp_Eval_140B42220(const Ramp* self, float time)
{
    const bool wrapping = self->wrap != 0;
    const float diff = time - self->start;
    const float rate = self->rate;
    const float acc = diff * rate + self->base;
    const float one = 1.0f;
    if (wrapping)
    {
        if (rate >= 0.0f)
        {
            if (acc >= one)
                return Fmod_141201d94(acc, one);
        }
        else if (acc < 0.0f)
        {
            return Fmod_141201d94(acc, 1.0f);
        }
    }
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(acc), _mm_setzero_ps()), _mm_set_ss(one)));
}

#pragma float_control(pop)
