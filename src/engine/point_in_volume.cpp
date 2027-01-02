#include "tier0/platform.h"
#include <float.h>
#include <cassert>
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct PlaneGroup { float x[4], y[4], z[4]; __m128 distance; };
// The builder at 0x1402EC0C0 allocates a 16-byte header followed by
// count * copies groups. The point test reads only the first copy.
// Valid volumes have 1..96 groups and set end bit count-1 (0x1402EC190).
struct Volume
{
    u16 count;
    u16 copies;
    u32 ends[3];
    PlaneGroup groups[];
};
static_assert(offsetof(PlaneGroup, distance) == 48 && offsetof(Volume, groups) == 16, "SIMD offsets");
static_assert(sizeof(Volume) == 16 && sizeof(PlaneGroup) == 64, "Packed volume");
}

// @decomp va=0x1402ebe40 symbol=Light_Contains_1402EBE40 status=cleaned name=Light_Contains subsys=engine_core
extern "C" DECOMP_NOINLINE bool Light_Contains_1402EBE40(const Volume* volume, const Vector* pt)
{
    assert(volume->count > 0 && volume->count <= 96);
    assert(volume->ends[(volume->count - 1) >> 5] & (1u << ((volume->count - 1) & 31)));
    const __m128 x = _mm_set1_ps(pt->x);
    const __m128 y = _mm_set1_ps(pt->y);
    const __m128 z = _mm_set1_ps(pt->z);
    const __m128 initial = _mm_set1_ps(-FLT_MAX);
    __m128 maximum = initial;
    u32 ends = volume->ends[0];
    u32 i = 0;
    for (;;)
    {
        const auto& group = volume->groups[i];
        const __m128& distance = volume->groups[i++].distance;
        __m128 vy = *reinterpret_cast<const __unaligned __m128*>(group.y);
        __m128 vx = *reinterpret_cast<const __unaligned __m128*>(group.x);
        __m128 vz = *reinterpret_cast<const __unaligned __m128*>(group.z);

        __m128 py = _mm_mul_ps(vy, y);
        __m128 px = _mm_mul_ps(vx, x);
        __m128 pz = _mm_mul_ps(vz, z);
        __m128 dot = _mm_add_ps(_mm_add_ps(py, px), pz);
        maximum = _mm_max_ps(maximum, _mm_add_ps(dot, distance));
        if (ends & 1)
        {
            if (_mm_movemask_ps(maximum) == 15)
                return true;
            if (i == volume->count)
                return false;
            maximum = initial;
        }
        ends >>= 1;
        if (!(i & 31))
            ends = volume->ends[i >> 5];
    }
}
