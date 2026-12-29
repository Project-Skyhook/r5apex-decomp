#include <intrin.h>
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: CosineEase.
// ---------------------------------------------------------------------------

// @decomp va=0x1408cc620 symbol=CosineEase status=cleaned name=CosineEase subsys=client_entities
extern "C" DECOMP_NOINLINE float CosineEase(float fraction)
{
    __m128 scaled = _mm_set1_ps(fraction * 3.1415927410125732f);
    __m128 angle = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0), _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 quadrantFloat = _mm_cvtepi32_ps(quadrant);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), quadrant);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), quadrant);
    __m128 selectSine = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), quadrantFloat));
    __m128 square = _mm_mul_ps(angle, angle);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), square);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(1.0f));
    cosine = _mm_andnot_ps(selectSine, cosine);

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), square);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, square), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(square, angle)), angle);
    sine = _mm_and_ps(sine, selectSine);

    __m128 value = _mm_xor_ps(_mm_or_ps(cosine, sine), _mm_castsi128_ps(sign));
    return (1.0f - _mm_cvtss_f32(value)) * 0.5f;
}
