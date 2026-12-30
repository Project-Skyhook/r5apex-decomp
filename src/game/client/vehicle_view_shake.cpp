#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};

struct Globals
{
    byte reserved[8];
    u8 flags;
};

extern "C" RandomStream* g_RandomStream_14D415020;
extern "C" Globals* g_Globals_14171F448;

static DECOMP_FORCEINLINE __m128 GetSineAndCosine(float angle)
{
    __m128 x = _mm_add_ps(_mm_set1_ps(angle), _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), x));
    const __m128 reduced = _mm_cvtepi32_ps(quadrant);
    const __m128 sineMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_set1_epi32(1), quadrant), _mm_setzero_si128()));
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(_mm_set1_epi32(2), quadrant), 30));

    x = _mm_sub_ps(x, _mm_mul_ps(_mm_set1_ps(1.57080078125f), reduced));
    x = _mm_sub_ps(x, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), reduced));
    x = _mm_sub_ps(x, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), reduced));
    const __m128 x2 = _mm_mul_ps(x, x);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-05f), x2);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, x2), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, x2), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, x2), _mm_set1_ps(1.0f));

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), x2);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, x2), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(x2, x)), x);

    return _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(sineMask, cosine), _mm_and_ps(sineMask, sine)), sign);
}
}

// @decomp va=0x1406e1080 symbol=ApplyVehicleViewShake status=cleaned name=ApplyVehicleViewShake subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyVehicleViewShake(void*, Vector* origin, Vector* angles)
{
    float random[3];
    for (ptrdiff_t i = 0; i < 3; ++i)
        random[i] = g_RandomStream_14D415020->methods->RandomFloat(g_RandomStream_14D415020, -2.0f, 2.0f);

    const bool alternate = (g_Globals_14171F448->flags & 1) != 0;
    const float cosine = _mm_cvtss_f32(GetSineAndCosine(3.1415927410125732f));
    float scale = 0.5f * (1.0f - cosine);
    if (!alternate)
        scale = -scale;

    const Vector angular{0.2f * scale, 0.05f * scale, 0.2f * scale};
    const Vector position{random[0] * scale, random[1] * scale, random[2] * scale};
    PointerOps::ThroughCarry(angles)->x += angular.x;
    angles->y += angular.y;
    angles = PointerOps::ThroughCarry(angles);
    angles->z += angular.z;
    origin->x += position.x;
    origin->y += position.y;
    origin->z += position.z;
}
