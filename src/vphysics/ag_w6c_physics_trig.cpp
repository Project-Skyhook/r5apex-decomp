// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine: Physics subsystem smooth cosine fade helper.
#include "tier0/platform.h"
#include <emmintrin.h>

static __forceinline __m128 FastSinCos_w6c(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

static __forceinline float FastCosf_w6c(float x)
{
    return _mm_cvtss_f32(FastSinCos_w6c(x));
}

struct FadeRange_5af
{
    u8 pad00[0x1a04];
    float minVal; // +0x1a04
    float maxVal; // +0x1a08
};

// @decomp va=0x1405afe60 symbol=Phys_CosineFade_5afe60 status=cleaned name=sub_1405afe60 subsys=physics
extern "C" DECOMP_NOINLINE float Phys_CosineFade_5afe60(const FadeRange_5af* obj, float val)
{
    float minVal = (obj && obj->minVal >= 0.0f) ? obj->minVal : 0.2f;
    float maxVal = (obj && obj->maxVal >= 0.0f) ? obj->maxVal : 1.0f;
    float t;
    if (val <= minVal)
        t = 0.0f;
    else if (val >= maxVal)
        t = 1.0f;
    else
        t = (val - minVal) / (maxVal - minVal);
    return (1.0f - FastCosf_w6c(t * 3.1415927410125732f)) * 0.5f;
}
