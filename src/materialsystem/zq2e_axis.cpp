// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

namespace RenderMathCephes
{

struct Vec3 { float x, y, z; };
struct Matrix3x4 { float m[3][4]; };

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

static __forceinline void SinCosFast(float x, float* pSin, float* pCos)
{
    __m128 sc = FastSinCos(x);
    *pCos = _mm_cvtss_f32(sc);
    *pSin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

// @decomp va=0x14042c990 symbol=AxisAngleToMatrix3x4_14042C990 status=cleaned name=AxisAngleToMatrix3x4 subsys=rendering
extern "C" void AxisAngleToMatrix3x4_14042C990(const Vec3* axis, float angleDeg, Matrix3x4* out)
{
    float s, c;
    SinCosFast(angleDeg * 0.01745329238474369f, &s, &c);
    float yy = axis->y * axis->y;
    float zz = axis->z * axis->z;
    float xx = axis->x * axis->x;
    float t = 1.0f - c;

    out->m[0][0] = xx + (1.0f - xx) * c;
    const float axisX1 = reinterpret_cast<const Vec3*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(axis))))->x;
    out->m[1][0] = (axisX1 * axis->y) * t + s * axis->z;
    const float axisX2 = static_cast<const volatile Vec3*>(axis)->x;
    out->m[2][0] = (axisX2 * axis->z) * t - s * axis->y;

    const float axisX3 = static_cast<const volatile Vec3*>(axis)->x;
    out->m[0][1] = (axisX3 * axis->y) * t - s * axis->z;
    out->m[1][1] = yy + (1.0f - yy) * c;
    out->m[2][1] = (axis->y * axis->z) * t + s * axis->x;

    const float axisX4 = static_cast<const volatile Vec3*>(axis)->x;
    out->m[0][2] = (axisX4 * axis->z) * t + s * axis->y;
    out->m[1][2] = (axis->y * axis->z) * t - s * static_cast<const volatile Vec3*>(axis)->x;
    out->m[2][2] = zz + (1.0f - zz) * c;

    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
}

}

