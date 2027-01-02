// @decomp-flags /fp:precise
#include <intrin.h>
#include "mathlib/vector.h"

// Explicit MSVC x64 structure-return ABI. The caller supplies separate
// return storage in RCX. The three scalar arguments use XMM1 through XMM3.
// @decomp va=0x140c5bed0 size=192 symbol=RemapVectorClamped_140C5BED0 status=cleaned subsys=server_and_world
extern "C" Vector* RemapVectorClamped_140C5BED0(Vector* __restrict out, float value, float low, float high, const Vector& a, const Vector& b)
{
    if (low == high)
    {
        const Vector selected = value >= high ? b : a;
        *out = selected;
        return out;
    }
    float t = (value - low) / (high - low);
    const __m128 ratio = _mm_load_ss(&t);
    const __m128 clipped = _mm_max_ss(ratio, _mm_setzero_ps());
    const __m128 upper = _mm_set_ss(1.f);
    const __m128 bound = _mm_move_ss(upper, _mm_set_ss(clipped.m128_f32[0]));
    const __m128 final = _mm_min_ss(bound, upper);
    const float f = final.m128_f32[0];
    const float x = a.x, y = a.y, z = a.z;
    Vector result;
    result.x = x + (b.x - x) * f;
    result.y = y + (b.y - y) * f;
    result.z = z + (b.z - z) * f;
    *out = result;
    return out;
}
