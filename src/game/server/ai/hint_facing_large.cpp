// Server CAI_Hint initialization and facing helper.
// @decomp-flags /fp:precise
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

namespace AIDirections
{
struct Vector { float x, y, z; };
struct Hint
{
    void** methods;
    byte pad[0x228];
    u32 flags;
    byte pad2[0x328 - 0x234];
    byte bounds[0x460 - 0x328];
    float yaw;
    byte pad3[0xb70 - 0x464];
    float arc, cosine;
    Vector direction;
    float facing, scale;
    byte pad4[4];
    int side;
};
extern void Update_140D00790(Hint*);
extern float Mod_141201D94(float, float);
extern void SetBounds_140B72690(void*, int);
extern void Finish_140EFC070(Hint*);
}
using namespace AIDirections;

// @decomp va=0x140efcf90 symbol=AI_InitHint_140EFCF90 status=cleaned name=CAI_Hint::InitHint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitHint_140EFCF90(Hint* self)
{
    using GetVectors = void (*)(Hint*, Vector*, Vector*, Vector*);
    reinterpret_cast<GetVectors>(self->methods[156])(self, &self->direction, nullptr, nullptr);
    if (byte(self->flags >> 11) & 1)
        Update_140D00790(self);
    self->facing = self->yaw;
    if (self->side == 1)
    {
        self->facing += 90;
        self->scale = 1;
    }
    else if (self->side == 2)
    {
        self->facing -= 90;
        self->scale = 1;
    }
    float angle = Mod_141201D94(self->facing, 360.0f);
    if (angle < 0)
        angle += 360.0f;
    self->facing = angle;
    self->cosine = _mm_cvtss_f32(FastSinCos(self->arc * 0.5f * 0.01745329238474369f));
    SetBounds_140B72690(self->bounds, 0);
    Finish_140EFC070(self);
}
