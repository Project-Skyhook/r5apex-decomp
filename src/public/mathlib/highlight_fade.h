#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace HighlightFade
{
struct Globals
{
    u8 pad[16];
    float curTime;
};

// A negative target fades from its magnitude to zero.
FORCEINLINE float Interpolate(float target, float t)
{
    t = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return target < 0.0f ? t * target - target : (1.0f - target) * t + target;
}
}
