// Rendering: evaluates a gain curve using precomputed bias power tables.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
extern "C" const float g_BiasPowers_14130B6C0[];
extern "C" float Powf_1411C57C0(float base, float power);

static FORCEINLINE u32 BiasIndex(float bias, __m128 unit, float half)
{
    __m128 index = _mm_max_ss(_mm_set_ss(bias), _mm_setzero_ps());
    index = _mm_min_ss(index, unit);
    return static_cast<u32>(_mm_cvtss_f32(index) * 40.0f + half);
}
}

// @decomp va=0x14042d710 symbol=EvaluateGainCurve_14042D710 status=cleaned name=EvaluateGainCurve subsys=rendering
extern "C" DECOMP_NOINLINE float EvaluateGainCurve_14042D710(float value, float gain)
{
    const float unit = 1.0f;
    const __m128 upper = _mm_set_ss(unit);
    const float half = 0.5f;
    const float doubled = value * 2.0f;
    if (value < half)
        return Powf_1411C57C0(doubled, g_BiasPowers_14130B6C0[BiasIndex(unit - gain, upper, half)]) * half;
    return unit - Powf_1411C57C0(2.0f - doubled, g_BiasPowers_14130B6C0[BiasIndex(unit - gain, upper, half)]) * half;
}
