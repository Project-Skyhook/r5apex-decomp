// @decomp-flags /fp:precise
// Server AI climb node world position lookup helper.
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

namespace AIClimb
{
struct Vector
{
    float x, y, z;

    Vector operator+(const Vector& rhs) const { return {x + rhs.x, y + rhs.y, z + rhs.z}; }
    Vector operator-(const Vector& rhs) const { return {x - rhs.x, y - rhs.y, z - rhs.z}; }
    Vector operator*(float n) const { return {x * n, y * n, z * n}; }
    Vector cross(const Vector& v) const { return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x}; }
};
struct Hull
{
    byte pad[12];
    Vector minimum, maximum;
    byte tail[28];
};
extern Hull hulls_1427C2860[];
struct Node
{
    int id;
    Vector position;
    float offsets[5];
    float yaw;
    int type;
    int flags;
};
}
using namespace AIClimb;

// @decomp va=0x140f29860 symbol=AI_GetNodePosition_140F29860 status=cleaned name=AI_GetNodePosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_GetNodePosition_140F29860(Node* self, Vector* __restrict out, int hull)
{
    if (self->type == 2)
    {
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z + self->offsets[hull];
    }
    else if (self->type == 4)
    {
        auto& bounds = hulls_1427C2860[hull];
        float radius = float((bounds.maximum.x - bounds.minimum.x) * 0.5 + 8.0);
        __m128 angles = FastSinCos(self->yaw * 0.01745329238474369f);
        float c = _mm_cvtss_f32(angles);
        float s = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(angles), 0x55)));
        Vector forward{c, s, 0};
        Vector pos;
        if (self->flags & 4)
            pos = self->position + forward * radius;
        else if (self->flags & 8)
            pos = self->position - forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else if (self->flags & 16)
            pos = self->position + forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else
            pos = self->position - forward * radius;
        out->x = pos.x;
        out->y = pos.y;
        out->z = pos.z + self->offsets[hull];
    }
    else
        *out = self->position;
    return out;
}
