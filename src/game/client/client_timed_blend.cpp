// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Blend
{
    byte pad[0xb3c];
    float start;
    float duration;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
extern "C" Globals* g_Globals_14171F448;
}

// @decomp va=0x14062c810 symbol=GetTimedBlendProgress_14062C810 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float GetTimedBlendProgress_14062C810(const Blend* self)
{
    const auto duration = _mm_load_ss(&self->duration);
    const auto one = _mm_set_ss(1.0f);
    auto result = _mm_setzero_ps();
    if (_mm_cvtss_f32(duration) == _mm_cvtss_f32(result))
        return _mm_cvtss_f32(one);
    const auto fraction = _mm_set_ss((g_Globals_14171F448->time - self->start) / _mm_cvtss_f32(duration));
    if (_mm_comigt_ss(result, fraction))
        return _mm_cvtss_f32(result);
    result = _mm_move_ss(result, one);
    result = _mm_min_ss(result, fraction);
    return _mm_cvtss_f32(result);
}
