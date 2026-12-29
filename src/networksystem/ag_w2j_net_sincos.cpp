// Network SIMD sine/cosine polynomial approximation.
#include <intrin.h>
#include "tier0/platform.h"

// @decomp va=0x1403184d0 symbol=SinCos_1403184D0 status=cleaned name=SinCos_1403184D0 subsys=network
extern "C" DECOMP_NOINLINE void SinCos_1403184D0(float x, float* outSin, float* outCos)
{
    __m128 v = _mm_set1_ps(x);
    __m128 angle = _mm_add_ps(v, _mm_set_ss(1.5707963705062866f));
    __m128i q = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 qf = _mm_cvtepi32_ps(q);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), q);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), q);
    __m128 sel = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), qf));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), qf));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), qf));
    __m128 sq = _mm_mul_ps(angle, angle);

    __m128 c = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), sq);
    c = _mm_add_ps(c, _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, sq), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, sq), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, sq), _mm_set1_ps(1.0f));
    c = _mm_andnot_ps(sel, c);

    __m128 s = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), sq);
    s = _mm_add_ps(s, _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, sq), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(sq, angle)), angle);
    s = _mm_and_ps(s, sel);

    __m128 val = _mm_xor_ps(_mm_or_ps(c, s), _mm_castsi128_ps(sign));
    *outSin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(val), 0x55)));
    *outCos = _mm_cvtss_f32(val);
}
