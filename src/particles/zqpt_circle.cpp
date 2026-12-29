// @decomp-flags /fp:precise
// Draws a 16-segment debug overlay circle in client world space.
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
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[4];
        void (*Triangle)(DebugOverlay*, const Vector&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

// @decomp va=0x140b78690 symbol=Circle_140B78690 status=cleaned name=NDebugOverlay_Client::Circle subsys=particles
extern "C" DECOMP_NOINLINE void Circle_140B78690(const Vector& origin, const Vector& axisX, const Vector& axisY,
    float radius, int r, int g, int b, int alpha, bool noDepthTest, float duration)
{
    Vector first = {origin.x + axisX.x * radius, origin.y + axisX.y * radius, origin.z + axisX.z * radius};
    Vector previous;
    Vector next = first;
    for (unsigned i = 1; i <= 16; ++i)
    {
        previous.x = next.x;
        previous.y = next.y;
        previous.z = next.z;
        __m128 sc = FastSinCos(float(i) * 0.3926990817f);
        float cosine = _mm_cvtss_f32(sc);
        float sine = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
        float pxx = cosine * axisX.x;
        float pxy = cosine * axisX.y;
        float pxz = cosine * axisX.z;
        float pyx = sine * axisY.x;
        float pyy = sine * axisY.y;
        float pyz = sine * axisY.z;
        float x = origin.x + pxx * radius + pyx * radius;
        float y = origin.y + pxy * radius + pyy * radius;
        float z = origin.z + pxz * radius + pyz * radius;
        next = {x, y, z};
        Line(previous, next, r, g, b, noDepthTest, duration);
        if (alpha && i > 1)
            g_Overlay_14D4ECC50->methods->Triangle(g_Overlay_14D4ECC50, first, previous, next, r, g, b, alpha, noDepthTest, duration);
    }
}
