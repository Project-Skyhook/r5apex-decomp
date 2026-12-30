// @decomp-flags /fp:precise
// Cosine easing at the end of a linear fade.
#include "mathlib/sincos_simd.h"

// @decomp va=0x1408a0680 symbol=FadeOutEase_1408A0680 status=cleaned name=FadeOutEase subsys=client_entities
extern "C" DECOMP_NOINLINE float FadeOutEase_1408A0680(float t, float fadeOut)
{
    if (t == 0.0f)
        return 0.0f;
    const float one = 1.0f;
    float edge = one - fadeOut;
    if (t > edge && fadeOut != 0.0f)
    {
        float x = (one - (t - edge) / fadeOut) * 3.1415927410125732f;
        return (one - _mm_cvtss_f32(SinCosRadiansSIMD(x))) * 0.5f;
    }
    return t / edge;
}
