#pragma once
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace WeaponCurve
{
static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float FloatMin(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float Clamp(float val, float lo, float hi)
{
    return FloatMin(FloatMax(val, lo), hi);
}

static FORCEINLINE float EvalSmoothstep(float time, float endTime, float duration)
{
    if (duration <= 0.0f)
        return 1.0f;
    float t = Clamp((time - (endTime - duration)) / duration, 0.0f, 1.0f);
    return (t * t) * (3.0f - (2.0f * t));
}
}
