#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include <intrin.h>
#include "mathlib/vector.h"
#include <xmmintrin.h>

// @decomp va=0x140a70490 symbol=NormalizeVectorComponents_140A70490 status=cleaned name=NormalizeVectorComponents subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 NormalizeVectorComponents_140A70490(f32* x, f32* y, f32* z)
{
    const f32 yValue = *static_cast<const volatile f32*>(y);
    _ReadBarrier();
    const f32 zValue = *z;
    const f32 xValue = *static_cast<const volatile f32*>(PointerOps::ThroughSimd(x));
    const Vector vector = {xValue, yValue, zValue};
    const f32 lengthSquared = vector.Dot(vector);
    if (lengthSquared > 0.0f)
    {
        const f32 length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared)));
        const f32 scale = 1.0f / length;
        *x = vector.x * scale;
        *y = vector.y * scale;
        *z = vector.z * scale;
        return length;
    }
    *x = *y = *z = 0.0f;
    return 0.0f;
}
