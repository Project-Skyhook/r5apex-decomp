// Source Engine: Decodes quantized SSE quad vertices from packed leaves and dispatches polygon visitor.

#include "tier0/platform.h"

#include <intrin.h>
#include <string.h>

namespace
{
struct Visitor
{
    byte reserved[16];
    unsigned available;
};

struct PackedLeaf
{
    u16 flags;
    u16 page;
    unsigned indices[1];
};

extern "C" __m128 g_MaskW_1672151E0;
extern "C" const __m128 g_UnitW_141312C70;
extern "C" void VisitPolygon_1401FDE50(Visitor*, __m128*, int);

FORCEINLINE __m128 Decode(const short* vertices, unsigned index, __m128 origin, __m128 scale, __m128 mask)
{
    __m128i data = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(vertices + size_t(index) * 3));
    __m128 coord = _mm_cvtepi32_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), data));
    __m128 point = _mm_add_ps(_mm_mul_ps(coord, scale), origin);
    return _mm_or_ps(_mm_andnot_ps(mask, point), g_UnitW_141312C70);
}
}

// @decomp va=0x1402278e0 symbol=VisitPackedQuads_1402278E0 status=cleaned name=VisitPackedQuads_1402278E0 subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitPackedQuads_1402278E0(Visitor* visitor, const __m128& transform,
    const short* vertices, const PackedLeaf* leaf)
{
    u16 count = (leaf->flags >> 12) + 1;
    unsigned first = leaf->page << 10;
    __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(transform), 255));
    for (u16 i = 0; i < count; ++i)
    {
        unsigned indices = leaf->indices[i];
        first += indices & 0x3ff;
        unsigned second = first + 1 + ((indices >> 10) & 511);
        unsigned third = first + 1 + ((indices >> 19) & 511);
        __m128 origin = _mm_loadu_ps(reinterpret_cast<const float*>(&transform));
        __m128 mask = g_MaskW_1672151E0;
        __m128 points[4];
        points[0] = Decode(vertices, first, origin, scale, mask);
        points[1] = Decode(vertices, second, origin, scale, mask);
        points[2] = Decode(vertices, third, origin, scale, mask);
        memcpy(&points[3], &points[2], sizeof(__m128));
        points[2] = _mm_add_ps(points[2], _mm_sub_ps(points[1], points[0]));
        if (visitor->available >= 8)
            VisitPolygon_1401FDE50(visitor, points, 4);
    }
}
