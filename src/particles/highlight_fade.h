#pragma once
#include "mathlib/highlight_fade.h"

namespace HighlightFade
{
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
    return Interpolate(target, t);
}
}
