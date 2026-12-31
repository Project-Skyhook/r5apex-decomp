// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

#include "mathlib/vector.h"

static FORCEINLINE float CalcDistance(const Vector* mins, const Vector* maxs, const Vector* p)
{
    const float lox = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(p->x), _mm_set_ss(mins->x)));
    const float hix = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(lox), _mm_set_ss(maxs->x)));
    const float dx = hix - p->x;
    const float x = dx * dx;
    const float loy = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(p->y), _mm_set_ss(mins->y)));
    const float hiy = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(loy), _mm_set_ss(maxs->y)));
    const float dy = hiy - p->y;
    const float y = dy * dy;
    const float loz = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(p->z), _mm_set_ss(mins->z)));
    const float hiz = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(loz), _mm_set_ss(maxs->z)));
    const float dz = hiz - p->z;
    const float z = dz * dz;
    return y + x + z;
}

// @decomp va=0x1405a8110 symbol=CalcDistToBoxSq_1405A8110 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE float CalcDistToBoxSq_1405A8110(const Vector* mins, const Vector* maxs, const Vector* p)
{
    return CalcDistance(mins, maxs, p);
}

// @decomp va=0x1405a82f0 symbol=IClientRenderable_GetSortDistance_1405A82F0 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE float IClientRenderable_GetSortDistance_1405A82F0(void*, const Vector* mins, const Vector* maxs, const Vector* p)
{
    return CalcDistance(mins, maxs, p);
}
