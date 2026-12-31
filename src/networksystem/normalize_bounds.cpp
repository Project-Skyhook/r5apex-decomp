#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>

struct SimdBoundsState
{
    u8 pad00[0x18];
    u8* pBase; // +0x18
};

struct SimdBoxRow
{
    __m128 ext;
    __m128 pos;
};

// @decomp va=0x1402f6540 symbol=Simd_NormalizeBounds status=cleaned name=Simd_NormalizeBounds subsys=network
extern "C" DECOMP_NOINLINE __m128 Simd_NormalizeBounds(SimdBoundsState* self, s32 start, s32 end, s32 normStart)
{
    SimdBoxRow* rows = reinterpret_cast<SimdBoxRow*>(self->pBase + 0x4b40);
    __m128 vMin = _mm_set1_ps(FLT_MAX);
    __m128 vMax = _mm_set1_ps(-FLT_MAX);
    s64 s = start;
    s64 e = end;
    if (s != e)
    {
        __m128 vZero = _mm_setzero_ps();
        for (s64 i = s; i != e; ++i)
        {
            __m128 lo = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(rows[i].ext), 0x44));
            __m128 hi = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(rows[i].ext), 0xee));
            __m128 mn = _mm_add_ps(_mm_min_ps(lo, vZero), rows[i].pos);
            __m128 mx = _mm_add_ps(_mm_max_ps(lo, vZero), rows[i].pos);
            mn = _mm_add_ps(mn, _mm_min_ps(hi, vZero));
            mx = _mm_add_ps(mx, _mm_max_ps(hi, vZero));
            vMin = _mm_min_ps(vMin, mn);
            vMax = _mm_max_ps(vMax, mx);
        }
    }
    const s64 begin = normStart;
    if (begin == e)
        goto finish;
    {
        auto* row = rows + begin;
        for (s64 i = begin; i != e; ++i, ++row)
        {
            row->pos = _mm_sub_ps(row->pos, vMin);
        }
    }
finish:
    __m128 span = _mm_sub_ps(vMax, vMin);
    return _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(span), 0xd8));
}
