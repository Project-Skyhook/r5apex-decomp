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
struct Range { u32 start, count; };
struct Batch {
    Projection* view;
    u64 reserved;
    u32 pending, size, written, polygons, triangles;
    Range stack[64];
    byte counts[0x2d0 - 0x224];
    Vertex* data;
    Vertex* output;
    u32 capacity, outputCapacity;
};
extern "C" void Flush_14053FEC0(Batch*);
extern "C" void ClipPolygon_140540030(Batch*,float,float,float,const Vertex*,u32,Range*);
extern "C" float Floor_141201848(float);
extern "C" void* memcpy(void*, const void*, size_t);
FORCEINLINE float Min(float x, float y) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(x), _mm_set_ss(y))); }
FORCEINLINE float Max(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(y))); }
}

// @decomp va=0x140540320 symbol=SplitPolygon_140540320 status=cleaned name=SplitPolygon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SplitPolygon_140540320(Batch* b)
{
    float scale = b->view->inverseSize;
    u32 count = b->size;
    for (u32 i = 0; i != count; ++i) {
        b->data[i].point.x *= scale;
        b->data[i].point.y *= scale;
    }
    b->pending = 1;
    b->stack[0].start = 0;
    b->stack[0].count = count;
    while (b->pending) {
        u32 index = b->pending - 1;
        u32 n = b->stack[index].count;
        // Each individual polygon must fit in an empty output buffer.
        if (n > b->outputCapacity)
            continue;
        if (n + b->written > b->outputCapacity)
            Flush_14053FEC0(b);
        Vertex* dst = b->output + b->written;
        memcpy(dst, b->data + b->stack[index].start, n * sizeof(Vertex));
        --b->pending;
        b->size -= n;
        u32 pending = b->pending;
        if (!n)
            continue;
        Vector low = {FLT_MAX,FLT_MAX,FLT_MAX};
        Vector high = {-FLT_MAX,-FLT_MAX,-FLT_MAX};
        for (u32 i = 0; i != n; ++i) {
            const Vector& v = dst[i].point;
            low.x = Min(low.x, v.x);
            low.y = Min(low.y, v.y);
            low.z = Min(low.z, v.z);
            high.x = Max(high.x, v.x);
            high.y = Max(high.y, v.y);
            high.z = Max(high.z, v.z);
        }
        int x0 = int(Floor_141201848(low.x + .01f));
        int y0 = int(Floor_141201848(low.y + .01f));
        int x1 = int(Floor_141201848(high.x - .01f));
        int y1 = int(Floor_141201848(high.y - .01f));
        if (x1 <= x0 && y1 <= y0) {
            float factor = b->view->unitSize;
            for (u32 i = 0; i != n; ++i) {
                Vector& v = dst[i].point;
                v.x *= factor;
                v.y *= factor;
                ProjectPoint_14053E8C0(b->view, v, v);
            }
            b->written += n;
            b->counts[b->polygons++] = byte(n);
            b->triangles += n - 2;
            continue;
        }
        float nx, ny, plane;
        if (x1 - x0 > y1 - y0) {
            nx = 1; ny = 0;
            plane = float((x0 + 1 + x1) / 2);
        } else {
            nx = 0; ny = 1;
            plane = float(y0 + 1 + y1) * .5f;
        }
        // Clip both sides and push each piece back onto the pending stack.
        for (int i = 0; i != 2; ++i) {
            if (pending == 64)
                break;
            ClipPolygon_140540030(b, nx, ny, plane, dst, n, &b->stack[pending]);
            pending = ++b->pending;
            nx = -nx; ny = -ny; plane = -plane;
        }
    }
}
