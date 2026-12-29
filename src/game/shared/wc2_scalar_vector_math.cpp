// Source Engine game/shared: ClampFloat and LengthXZ helpers.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <xmmintrin.h>

// @decomp va=0x140a6ed70 symbol=ClampFloat_140A6ED70 status=cleaned name=ClampFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ClampFloat_140A6ED70(f32 value, f32 lower, f32 upper)
{
    const f32 atLeastLower = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(lower), _mm_set_ss(value)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(atLeastLower), _mm_set_ss(upper)));
}

// @decomp va=0x140a6ee00 symbol=LengthXZ_140A6EE00 status=cleaned name=LengthXZ subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 LengthXZ_140A6EE00(const Vector* vector)
{
    const f32 squareLength = vector->x * vector->x + vector->z * vector->z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squareLength)));
}
