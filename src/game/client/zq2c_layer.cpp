// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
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
struct Globals { byte pad[0x10]; float now; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    void StartTransition_140841E50(float,float*,float*,float*);
    void StopTransition_140841DA0(float,float*,float*,float*);
}
static DECOMP_NOINLINE float Evaluate_1407D4E20(float value,float start,float end)
{
    if (start == end)
        return value != 0.0f ? 1.0f : 0.0f;
    const __m128 ratio = _mm_div_ss(_mm_set_ss(g_Globals_14171F448->now-start),_mm_set_ss(end-start));
    const __m128 norm = _mm_min_ss(_mm_max_ss(ratio,_mm_setzero_ps()),_mm_set_ss(1.0f));
    if (0.0f > value)
        return _mm_cvtss_f32(_mm_sub_ss(_mm_mul_ss(norm,_mm_set_ss(value)),_mm_set_ss(value)));
    return _mm_cvtss_f32(_mm_add_ss(_mm_mul_ss(_mm_sub_ss(_mm_set_ss(1.0f),_mm_set_ss(value)),norm),_mm_set_ss(value)));
}
}

// @decomp va=0x140618670 symbol=SetLayerTransition_140618670 status=cleaned name=SetLayerTransition subsys=client_entities
extern "C" void SetLayerTransition_140618670(Transition* self,bool activate)
{
    const float now = g_Globals_14171F448->now;
    float first = now > self->endB ? Evaluate_1407D4E20(self->valueB,self->startB,self->stopB)
                                  : Evaluate_1407D4E20(self->previousB,self->timeB,self->endB);
    bool changing = first != 0.0f;
    if (!changing)
    {
        const float second = now > self->endA ? Evaluate_1407D4E20(self->valueA,self->startA,self->stopA)
                                             : Evaluate_1407D4E20(self->previousA,self->timeA,self->endA);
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
            StartTransition_140841E50(self->enterDuration,&self->valueA,&self->startA,&self->stopA);
            self->active = true;
        }
        if (static_cast<byte>(second))
        {
            StartTransition_140841E50(self->enterDuration,&self->valueB,&self->startB,&self->stopB);
            self->active = true;
        }
    }
    else
    {
        const auto mode = self->modes[self->mode];
        const auto second = mode >> 8;
        if (static_cast<byte>(mode))
        {
            StopTransition_140841DA0(self->exitDuration,&self->valueA,&self->startA,&self->stopA);
            self->active = false;
            if (self->invalidateTime > 0.0f)
            {
                self->invalidateTime = 0.0f;
                self->cache = 0;
            }
        }
        if (static_cast<byte>(second))
        {
            StopTransition_140841DA0(self->exitDuration,&self->valueB,&self->startB,&self->stopB);
            self->active = false;
            if (self->invalidateTime > 0.0f)
            {
                self->invalidateTime = 0.0f;
                self->cache = 0;
            }
        }
    }
}
