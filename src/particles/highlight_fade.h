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
extern "C" Globals* g_pGlobals_14d4ec368;

#ifdef HIGHLIGHT_FADE_LOCAL
static
#else
extern "C"
#endif
DECOMP_NOINLINE float FadeCurve_Eval_140B5A160(float target, float startTime, float endTime)
{
    if (startTime == endTime)
        return (target == 0.0f) ? 0.0f : 1.0f;
    float t = (g_pGlobals_14d4ec368->curTime - startTime) / (endTime - startTime);
    t = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&t), _mm_set_ss(0.0f)));
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    return target < 0.0f ? t * target - target : (1.0f - target) * t + target;
}
}
