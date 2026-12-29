// @decomp-ltcg
// @decomp-flags /fp:precise
// Client highlight fade-in/fade-out helpers (LTCG, /fp:precise).
#include "tier0/platform.h"
#include <cfloat>
#include <intrin.h>

static __forceinline float ClampMinSS_hf(float minVal, float val)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(minVal), _mm_set_ss(val)));
}

struct GlobalVars_hf
{
    u8 pad00[0x10];
    float curTime;
};

extern "C" {
    extern GlobalVars_hf* g_pGlobals_hf;
    void __cdecl Warning_1408ddb70(const char* fmt, ...);
}

static volatile float g_hlBlendSink_hf;

// Leaf float helper: preserves rdx, r8, r9 (clobbers only rax and xmm0..xmm5).
static DECOMP_NOINLINE float sub_1407d4e20(float alpha, float startTime, float endTime)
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

extern "C" __declspec(dllexport) float __keep_hl_blend_hf(float a, float s, float e)
{
    float r = sub_1407d4e20(a, s, e);
    g_hlBlendSink_hf = r;
    return r;
}

// @decomp va=0x140841e50 size=146 status=cleaned symbol=Highlight_StartFadeIn_841e50
extern "C" DECOMP_NOINLINE void Highlight_StartFadeIn_841e50(float duration, float* pAlpha, float* pStart, float* pEnd)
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
        cur = sub_1407d4e20(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = cur;
    float d = ClampMinSS_hf(0.01f, duration);
    *pStart = g_pGlobals_hf->curTime;
    *pEnd = d + g_pGlobals_hf->curTime;
}

// @decomp va=0x140841da0 size=163 status=cleaned symbol=Highlight_StartFadeOut_841da0
extern "C" DECOMP_NOINLINE void Highlight_StartFadeOut_841da0(float duration, float* pAlpha, float* pStart, float* pEnd)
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
        cur = sub_1407d4e20(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = -cur;
    float d = ClampMinSS_hf(0.01f, duration);
    *pStart = g_pGlobals_hf->curTime;
    *pEnd = d + g_pGlobals_hf->curTime;
}
