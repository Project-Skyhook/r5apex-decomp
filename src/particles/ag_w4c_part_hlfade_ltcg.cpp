// @decomp-ltcg
// @decomp-flags /fp:precise
// Source Engine highlight fade-in/fade-out helpers (LTCG, /fp:precise).

#include "tier0/platform.h"
#include <cfloat>
#include <intrin.h>

static FORCEINLINE float ClampMinSS(float minVal, float val)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(minVal), _mm_set_ss(val)));
}

struct GlobalVars
{
    u8    pad_00[0x10];
    float curTime;
};

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;

void __cdecl Warning_1408ddb70(const char* fmt, ...);
}

static volatile float g_hlBlendSink;

// Leaf float helper: clobbers only rax and xmm0..xmm5 (preserves rdx, r8, r9).
static DECOMP_NOINLINE float sub_140b5a160(float alpha, float startTime, float endTime)
{
    float d = endTime - startTime;
    float t = (alpha - startTime) / d;
    if (t < 0.0f)
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    if (alpha < 0.0f)
        return alpha * t - alpha;
    return (1.0f - alpha) * t + alpha;
}

extern "C" __declspec(dllexport) float __keep_hl_blend(float a, float s, float e)
{
    float r = sub_140b5a160(a, s, e);
    g_hlBlendSink = r;
    return r;
}

// @decomp va=0x140bc28b0 symbol=Highlight_StartFadeIn_140BC28B0 status=cleaned name=sub_140bc28b0 subsys=particles
extern "C" DECOMP_NOINLINE void Highlight_StartFadeIn_140BC28B0(float duration, float* pAlpha, float* pStart, float* pEnd)
{
    if (duration < 0.0f)
    {
        Warning_1408ddb70("Highlight: fade duration should be positive. Actual value is %g.\n", static_cast<double>(duration));
        return;
    }
    float cur;
    if (*pStart == *pEnd)
        cur = 0.0f;
    else
        cur = sub_140b5a160(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = cur;
    float d = ClampMinSS(0.01f, duration);
    *pStart = g_pGlobals_14d4ec368->curTime;
    *pEnd = d + g_pGlobals_14d4ec368->curTime;
}

// @decomp va=0x140bc2800 symbol=Highlight_StartFadeOut_140BC2800 status=cleaned name=sub_140bc2800 subsys=particles
extern "C" DECOMP_NOINLINE void Highlight_StartFadeOut_140BC2800(float duration, float* pAlpha, float* pStart, float* pEnd)
{
    if (duration < 0.0f)
    {
        Warning_1408ddb70("Highlight: fade duration should be positive. Actual value is %g.\n", static_cast<double>(duration));
        return;
    }
    float cur;
    if (*pStart == *pEnd)
        cur = 1.0f;
    else
        cur = sub_140b5a160(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = -cur;
    float d = ClampMinSS(0.01f, duration);
    *pStart = g_pGlobals_14d4ec368->curTime;
    *pEnd = d + g_pGlobals_14d4ec368->curTime;
}
