#include <intrin.h>
#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
struct Point { float x, y; };
struct Polygon
{
    unsigned count, capacity;
    Point vertices[16];
};
struct Quad { float x[4], y[4]; };
struct Layout
{
    unsigned reserved;
    u16 count, split;
    byte pad[8];
    unsigned masks;
    unsigned unused;
    unsigned quads;
};
struct Item { byte data[96]; };
struct Group
{
    byte pad[16];
    Layout* layout;
    Item* items;
};
using Project = void (*)();
extern "C" void ProjectFirst_1402FE870();
extern "C" void ProjectSecond_1402FEBE0();
extern "C" __declspec(noalias) void PolygonCoverage_1402FF0B0(const Polygon*, u16*, u16*);
extern "C" Polygon* ClipPolygon_1402FF270(const Polygon*, const Quad*, Polygon*);
extern "C" int DrawPolygon_1402FEF50(Item*, void*, Polygon*, void*, Project);

static FORCEINLINE Polygon* Unpack(const Quad* quad, Polygon* poly)
{
    __m128 x = _mm_loadu_ps(quad->x);
    __m128 lo = _mm_unpacklo_ps(x, *reinterpret_cast<const __m128*>(quad->y));
    __m128 hi = _mm_unpackhi_ps(x, *reinterpret_cast<const __m128*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<size_t>(quad->y)))));
    __m128 swap = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(hi), 0x4e));
    unsigned same = _mm_movemask_ps(_mm_cmpeq_ps(swap, hi));
    _mm_storeu_ps(&poly->vertices[0].x, lo);
    poly->count = 4 - ((same + 1) >> 4);
    _mm_storeu_ps(&poly->vertices[2].x, hi);
    return poly;
}
}

// @decomp va=0x1402ff7a0 symbol=DrawGroup_1402FF7A0 status=cleaned name=DrawGroup subsys=network
extern "C" DECOMP_NOINLINE int DrawGroup_1402FF7A0(Group* group, void* context, const Polygon* clip, void* target)
{
    Layout* layout = group->layout;
    int result = 2;
    Polygon poly;
    poly.capacity = 12;
    u16 covered = 0xffff;
    u16 edges = 0xffff;
    auto* masks = reinterpret_cast<u16*>(reinterpret_cast<byte*>(layout) + layout->masks);
    auto* quads = reinterpret_cast<Quad*>(reinterpret_cast<byte*>(layout) + layout->quads);
    const unsigned initial = layout->count;
    if (initial >= 8)
        PolygonCoverage_1402FF0B0(clip, &covered, &edges);
    const auto coverage = covered, boundary = edges;
    Project project = reinterpret_cast<Project>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<size_t>(ProjectFirst_1402FE870))));
    unsigned i = 0;
    if (i < initial)
        do
        {
            if (i == layout->split)
                project = ProjectSecond_1402FEBE0;
            if (!(masks[i] & coverage))
                continue;
            Polygon* clipped = (masks[i] & boundary)
                ? ClipPolygon_1402FF270(clip, &quads[i], &poly)
                : Unpack(&quads[i], &poly);
            if (clipped)
            {
                result = 1;
                if (!DrawPolygon_1402FEF50(&group->items[i], context, clipped, target, project))
                    return 0;
            }
        } while (++i < layout->count);
    return result;
}
