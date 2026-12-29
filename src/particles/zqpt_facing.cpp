// Particles: checks whether one entity lies within another entity facing range.
// @decomp-remove-flags /GT /fp:fast
// @decomp-flags /fp:precise /GA
#include "tier0/platform.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 half = _mm_set_ss(kHalfPi);

    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, half);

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


namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x9a0 / 8];
        bool (*CheckFacing)(Entity*, Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    float x, y;
    byte pad458[0x15f8 - 0x458];
    float cosine;
    byte pad15fc[0x5aa4 - 0x15fc];
    int state;
    byte pad5aa8[0x66a8 - 0x5aa8];
    float minimum;
};
extern "C" void CalcAbsPosition_140D00790(Entity*);
}

// @decomp va=0x140f512a0 symbol=CheckFacingRange_140F512A0 status=cleaned name=CheckFacingRange subsys=particles
extern "C" DECOMP_NOINLINE bool CheckFacingRange_140F512A0(Entity* self, Entity* other)
{
    static float opposite = _mm_cvtss_f32(FastSinCos(3.14159265f));
    if (float(fabs(double(self->cosine - opposite))) > 0.01 && !self->methods->CheckFacing(self, other))
        return false;
    if (self->minimum > 0.f)
    {
        if (byte(other->flags >> 11) & 1)
            CalcAbsPosition_140D00790(other);
        if (byte(self->flags >> 11) & 1)
            CalcAbsPosition_140D00790(self);
        float x = self->x - other->x;
        x *= x;
        float y = self->y - other->y;
        float m = self->minimum * self->minimum;
        if (x + y*y < m)
            return false;
    }
    return self->state <= 1;
}
