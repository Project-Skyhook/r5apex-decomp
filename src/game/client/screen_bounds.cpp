#include "tier0/platform.h"
#include <intrin.h>

struct ScreenBounds
{
    float left, top, right, bottom;
};

extern "C" const __m128 g_IntersectMask_14130C910;
extern "C" const __m128 g_ExpandMask_14130C8E0;

// @decomp va=0x1405c6420 symbol=IntersectBounds_1405C6420 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void IntersectBounds_1405C6420(ScreenBounds* out, const ScreenBounds* a, const __m128* b)
{
    const __m128 select = g_IntersectMask_14130C910;
    const __m128 bounds = _mm_loadu_ps(&a->left);
    const __m128 low = _mm_min_ps(bounds, *b);
    const __m128 high = _mm_max_ps(bounds, *b);
    _mm_storeu_ps(&out->left, _mm_or_ps(_mm_andnot_ps(select, low), _mm_and_ps(high, select)));
}

// @decomp va=0x1405c6450 symbol=ExpandBounds_1405C6450 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ExpandBounds_1405C6450(ScreenBounds* out, const __m128* b)
{
    const __m128 select = g_ExpandMask_14130C8E0;
    const __m128 bounds = _mm_loadu_ps(&out->left);
    const __m128 low = _mm_min_ps(bounds, *b);
    const __m128 high = _mm_max_ps(bounds, *b);
    _mm_storeu_ps(&out->left, _mm_or_ps(_mm_andnot_ps(select, low), _mm_and_ps(high, select)));
}
