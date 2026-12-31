#include "mathlib/vector.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace
{
static FORCEINLINE float Length(const Vector& v)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.Dot(v))));
}
}

// @decomp va=0x140318f80 symbol=IntersectSphereCone_140318F80 status=cleaned name=IntersectSphereCone subsys=network
extern "C" DECOMP_NOINLINE bool IntersectSphereCone_140318F80(
    const Vector* center, float radius, const Vector* apex, const Vector* axisInput, float sine, float cosine)
{
    const Vector* axis = PointerOps::ThroughCarry(axisInput);
    float offset = radius / sine;
    Vector d = {
        center->x - (apex->x - axis->x * offset),
        center->y - (apex->y - axis->y * offset),
        center->z - (apex->z - axis->z * offset)
    };
    const float distanceToTip = Length(d);
    const float axialProjection = d.Dot(*axis);
    if (axialProjection >= distanceToTip * cosine)
    {
        Vector delta = center->Sub(*apex);
        float distance = Length(delta);
        if (-delta.Dot(*axis) >= distance * sine)
            return distance <= radius;
        return true;
    }
    return false;
}
