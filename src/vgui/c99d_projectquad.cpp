// @decomp-ltcg
// @decomp-flags /fp:precise
#include <immintrin.h>
#include <intrin.h>
#include <float.h>
#include "tier0/platform.h"


namespace
{
extern "C" __m128 TwoOverPi_1415BD5A0, HalfPiHi_1415BD8E0, HalfPiMid_1415BDD50, HalfPiLo_1415BDD40;
extern "C" __m128i LowBit_1415BCD60, SecondBit_1415BCDB0;
extern "C" __m128 Cos8_1415BD1F0, Cos6_1415BDD70, Cos4_1415BD2D0, Cos2_1415BDE00, One_141312BB0;
extern "C" __m128 Sin7_1415BDD60, Sin5_1415BD280, Sin3_1415BDDD0;


static FORCEINLINE __m128 Sine(__m128 x)
{
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(TwoOverPi_1415BD5A0, x));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 even = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(LowBit_1415BCD60, quadrant), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, quadrant), 30));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiHi_1415BD8E0, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiMid_1415BDD50, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiLo_1415BDD40, q));
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 c = _mm_add_ps(_mm_mul_ps(Cos8_1415BD1F0, x2), Cos6_1415BDD70);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos4_1415BD2D0);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos2_1415BDE00);
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);
    __m128 s = _mm_add_ps(_mm_mul_ps(Sin7_1415BDD60, x2), Sin5_1415BD280);
    s = _mm_add_ps(_mm_mul_ps(s, x2), Sin3_1415BDDD0);
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, x)), x);
    return _mm_xor_ps(_mm_or_ps(_mm_and_ps(s, even), _mm_andnot_ps(even, c)), sign);
}
}

static DECOMP_NOINLINE __m128 ProjectSin_1403183F0(__m128 x)
{
    return Sine(x);
}

namespace
{
struct Projection
{
    float unitSize, inverseSize, width, height;
    float xScale, yScale, xRange, xGain, yRange, yGain, depth;
};
struct Vector { float x, y, z; };

static FORCEINLINE float Remap(float v, float a, float b, float c, float d)
{
    if (a == b)
        return v - b >= 0.0f ? d : c;
    return c + (d - c) * (v - a) / (b - a);
}
static FORCEINLINE float RemapEdge(float v, float a, float b, float c, float d)
{
    if (a == b)
        return v - b >= 0.0f ? d : c;
    return c + (d - c) * (v - a) / (b - a);
}
}

static DECOMP_NOINLINE void ProjectPoint_14053E8C0(Projection* __restrict view, const Vector& point, Vector& out)
{
    const float halfPi = 1.5707963267948966f;
    float width = view->width, height = view->height;
    float xRange = view->xRange, yRange = view->yRange;
    float x = Remap(point.x, 0, width, xRange, -xRange) + halfPi;
    float y = Remap(point.y, 0, height, yRange, -yRange) + halfPi;
    __m128 angles;
    angles.m128_f32[0] = y;
    angles.m128_f32[1] = y + halfPi;
    angles.m128_f32[2] = x;
    angles.m128_f32[3] = x + halfPi;

    __m128 trig = ProjectSin_1403183F0(angles);
    float ratio = (trig.m128_f32[2] * trig.m128_f32[0] + view->depth) / (view->depth + 1);
    float py = trig.m128_f32[1] * view->yGain / (ratio * view->yScale);
    out.y = (py + 1) * 0.5f * (height - 0.0f) + 0.0f;
    float px = trig.m128_f32[3] * trig.m128_f32[0] * view->xGain / (ratio * view->xScale);
    out.x = (px + 1) * 0.5f * (width - 0.0f) + 0.0f;
    out.z = point.z;
}
namespace {
struct Vertex {
    Vector point;
    u32 color;
    float u, v;
};

struct Point { float x, y; };
extern "C" float Floor_141201848(float);
FORCEINLINE void Write(Vertex* dst, Projection* view, float x, float y, float z, const u32* color, float u, float v, bool last = false)
{
    dst->point.x = x;
    dst->point.y = y;
    dst->point.z = z;
    ProjectPoint_14053E8C0(view, dst->point, dst->point);
    dst->color = *color;
    if (last)
        _ReadWriteBarrier();
    dst->u = u;
    dst->v = v;
}
}

// @decomp va=0x14053eb80 symbol=ProjectQuad_14053EB80 status=cleaned name=ProjectQuad subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Vertex* ProjectQuad_14053EB80(Vertex* dst, Projection* view,
    const Point& lo, const Point& hi, float z, const Point& uv0, const Point& uv1, const u32* color)
{
    float unit = view->unitSize, scale = view->inverseSize;
    int left = int(Floor_141201848(lo.x * scale));
    u32 width = int(Floor_141201848(hi.x * scale)) - left + 1;
    float top = lo.y;
    int bottom = int(Floor_141201848(hi.y * scale));
    float y = top;
    u32 height = bottom - int(Floor_141201848(y * scale)) + 1;
    for (u32 j = 0; j < height; ++j) {
        float y0 = y;
        float maxY = hi.y;
        float edge = (Floor_141201848(y * scale) + 1) * unit;
        y = maxY < edge ? maxY : edge;
        float minY = lo.y;
        float v0 = RemapEdge(y0, minY, maxY, uv0.y, uv1.y);
        float v1 = Remap(y, lo.y, maxY, uv0.y, uv1.y);
        float x = lo.x;
        for (u32 i = 0; i < width; ++i) {
            float x0 = x;
            float maxX = hi.x;
            float end = (Floor_141201848(x * scale) + 1) * unit;
            x = maxX < end ? maxX : end;
            float u0 = Remap(x0, lo.x, maxX, uv0.x, uv1.x);
            float u1 = Remap(x, lo.x, maxX, uv0.x, uv1.x);
            Write(dst++, view, x0, y0, z, color, u0, v0);
            Write(dst++, view, x, y0, z, color, u1, v0);
            Write(dst++, view, x, y, z, color, u1, v1);
            Write(dst++, view, x0, y, z, color, u0, v1, true);
        }
    }
    return dst;
}
