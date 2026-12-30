// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "mathlib/highlight_fade.h"
#include <cfloat>

namespace ClientHighlight
{
extern "C" HighlightFade::Globals* g_Globals_14171F448;
extern "C" void Warning_1408ddb70(const char* fmt, ...);

// @decomp va=0x1407d4e20 linkage=internal symbol=Evaluate_1407D4E20 status=cleaned name=Highlight_EvaluateFade subsys=client_entities
static DECOMP_NOINLINE float Evaluate_1407D4E20(float target, float startTime, float endTime)
{
    if (startTime == endTime)
        return (target == 0.0f) ? 0.0f : 1.0f;
    float t = (g_Globals_14171F448->curTime - startTime) / (endTime - startTime);
    return HighlightFade::Interpolate(target, t);
}

static FORCEINLINE float ClampMinSS(float minVal, float val)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(minVal), _mm_set_ss(val)));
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
        cur = Evaluate_1407D4E20(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = cur;
    float d = ClampMinSS(0.01f, duration);
    *pStart = g_Globals_14171F448->curTime;
    *pEnd = d + g_Globals_14171F448->curTime;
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
        cur = Evaluate_1407D4E20(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = -cur;
    float d = ClampMinSS(0.01f, duration);
    *pStart = g_Globals_14171F448->curTime;
    *pEnd = d + g_Globals_14171F448->curTime;
}

struct Transition
{
    byte pad0[0x278];
    unsigned modes[16];
    float previousA, previousB;
    float timeA, timeB;
    float endA, endB;
    float valueA, valueB;
    float startA, startB;
    float stopA, stopB;
    float invalidateTime;
    byte pad1[4];
    float enterDuration, exitDuration;
    byte pad2[0x310-0x2f8];
    int mode;
    byte pad3[0x320-0x314];
    int cache;
    byte pad4[0x380-0x324];
    bool active;
};

// @decomp va=0x140618670 symbol=SetLayerTransition_140618670 status=cleaned name=SetLayerTransition subsys=client_entities
extern "C" void SetLayerTransition_140618670(Transition* self,bool activate)
{
    const float now = g_Globals_14171F448->curTime;
    float first = now > self->endB ? Evaluate_1407D4E20(self->valueB, self->startB, self->stopB)
                                  : Evaluate_1407D4E20(self->previousB, self->timeB, self->endB);
    bool changing = first != 0.0f;
    if (!changing)
    {
        const float second = now > self->endA ? Evaluate_1407D4E20(self->valueA, self->startA, self->stopA)
                                             : Evaluate_1407D4E20(self->previousA, self->timeA, self->endA);
        changing = second != 0.0f;
    }
    const bool current = self->active;
    if (current == activate && changing && activate)
        return;
    if (!current && activate)
    {
        const auto mode = self->modes[self->mode];
        const auto second = mode >> 8;
        if (static_cast<byte>(mode))
        {
            Highlight_StartFadeIn_841e50(self->enterDuration, &self->valueA, &self->startA, &self->stopA);
            self->active = true;
        }
        if (static_cast<byte>(second))
        {
            Highlight_StartFadeIn_841e50(self->enterDuration, &self->valueB, &self->startB, &self->stopB);
            self->active = true;
        }
    }
    else
    {
        const auto mode = self->modes[self->mode];
        const auto second = mode >> 8;
        if (static_cast<byte>(mode))
        {
            Highlight_StartFadeOut_841da0(self->exitDuration, &self->valueA, &self->startA, &self->stopA);
            self->active = false;
            if (self->invalidateTime > 0.0f)
            {
                self->invalidateTime = 0.0f;
                self->cache = 0;
            }
        }
        if (static_cast<byte>(second))
        {
            Highlight_StartFadeOut_841da0(self->exitDuration, &self->valueB, &self->startB, &self->stopB);
            self->active = false;
            if (self->invalidateTime > 0.0f)
            {
                self->invalidateTime = 0.0f;
                self->cache = 0;
            }
        }
    }
}
} // namespace ClientHighlight
