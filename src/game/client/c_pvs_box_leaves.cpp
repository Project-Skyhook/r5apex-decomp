#include <intrin.h>
#include "tier0/pointer_bits.h"

#include <xmmintrin.h>

namespace
{
struct Node { u32 plane; u32 child; };
struct Query { float mins[4]; float maxs[4]; u32* results; u32 count; };
extern "C" Node* g_PvsNodes_1693B4BA0;
extern "C" float* g_PvsPlanes_1693B4C28;
}

// @decomp va=0x140917930 size=253 symbol=CollectBoxLeaves_140917930 status=cleaned name=CollectBoxLeaves subsys=client_entities
extern "C" DECOMP_NOINLINE void CollectBoxLeaves_140917930(u32 index, Query* query)
{
    while (g_PvsNodes_1693B4BA0[index].plane != ~0u)
    {
        __m128 lower = _mm_loadu_ps(query->mins);
        query = PointerOps::ThroughSimd(query);
        __m128 upper = _mm_loadu_ps(query->maxs);
        _WriteBarrier();
        const __m128 plane = _mm_load_ps(g_PvsPlanes_1693B4C28 + size_t(g_PvsNodes_1693B4BA0[index].plane) * 4);
        lower = _mm_mul_ps(lower, plane);
        upper = _mm_mul_ps(upper, plane);
        __m128 hi = _mm_max_ps(lower, upper);
        __m128 lo = _mm_min_ps(lower, upper);
        __m128 sums = _mm_add_ps(_mm_unpackhi_ps(lo, hi), _mm_unpacklo_ps(lo, hi));
        __m128 zero = _mm_setzero_ps();
        __m128 distances = _mm_add_ps(_mm_movehl_ps(zero, sums), sums);
        int sides = _mm_movemask_ps(_mm_cmpneq_ps(_mm_setzero_ps(), distances)) & (_mm_movemask_ps(distances) ^ ~1) & 3;
        if (sides == 3)
            CollectBoxLeaves_140917930(g_PvsNodes_1693B4BA0[index].child, query);
        index = g_PvsNodes_1693B4BA0[index].child + (sides & 1);
    }
    u32 leaf = g_PvsNodes_1693B4BA0[index].child;
    for (u32 i = 0; i < query->count; ++i)
        if (query->results[i] == leaf)
            return;
    query->results[query->count++] = leaf;
}
