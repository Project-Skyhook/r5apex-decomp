// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals { byte pad00[0x10]; float time; };
extern "C" Globals* g_Globals_14171F448;
struct Player
{
    byte pad00[0x4050];
    float start, duration, initial, target;
};
}

// @decomp va=0x140683d90 linkage=internal caller=SetPlayerBlend_140683E20 symbol=ClientPlayerBlend_140683D90 status=cleaned subsys=client_entities
static DECOMP_NOINLINE float ClientPlayerBlend_140683D90(Player* self)
{
    const float start = self->start;
    const float time = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(g_Globals_14171F448->time), _mm_set_ss(start)));
    const float end = start + self->duration;
    const float target = self->target;
    if (time >= end)
        return target;
    const float initial = self->initial;

    if (start == end)
        return (time - end >= 0.0f) ? target : initial;
    float t = (time - start) / (end - start);
    t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    return initial + (target - initial) * t;
}

// @decomp va=0x140683e20 symbol=SetPlayerBlend_140683E20 status=cleaned name=SetPlayerBlend subsys=client_entities
extern "C" DECOMP_NOINLINE void SetPlayerBlend_140683E20(Player* self, float target, float duration)
{
    if (self->target != target)
    {
        self->initial = ClientPlayerBlend_140683D90(self);
        self->start = g_Globals_14171F448->time;
        self->duration = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(duration), _mm_set_ss(0.0f)));
        self->target = target;
    }
}
