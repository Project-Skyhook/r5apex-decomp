// @decomp-flags /fp:precise
// Server entity oscillation motion update helper.
#include "tier0/platform.h"
#include <emmintrin.h>

static __forceinline __m128 FastSinCos(float x)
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

static __forceinline float FastCosf(float x)
{
    return _mm_cvtss_f32(FastSinCos(x));
}

static __forceinline float FastSinf(float x)
{
    __m128 sc = FastSinCos(x);
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

extern "C" float* g_Time_14D4EC368;

// @decomp va=0x140c20a50 symbol=ApplyOscillation_140C20A50 status=cleaned name=ApplyOscillation subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyOscillation_140C20A50(byte* entity, float scale)
{
    float* rate = reinterpret_cast<float*>(entity + 0x1410);
    float* offset = reinterpret_cast<float*>(entity + 0x141c);
    float* globals = g_Time_14D4EC368;
    if (rate[0] != 0.0f)
        offset[0] += FastSinf(rate[0] * globals[4] + rate[0]) * scale;
    if (rate[1] != 0.0f)
        offset[1] += FastCosf(rate[1] * globals[4] + rate[1]) * scale;
    if (rate[2] != 0.0f)
        offset[2] -= FastCosf(rate[2] * globals[4] + rate[2]) * scale;
}
