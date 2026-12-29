// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: ProjectedSegmentFraction implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector operator-(const Vector& other) const
    {
        return {x - other.x, y - other.y, z - other.z};
    }

    FORCEINLINE float Dot(const Vector& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};
}

// @decomp va=0x1409dfc40 symbol=ProjectedSegmentFraction_1409DFC40 status=cleaned name=ProjectedSegmentFraction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ProjectedSegmentFraction_1409DFC40(
    float rangeBegin, float rangeEnd, const Vector* origin, const Vector* direction,
    float projectionLength, float firstSample, float lastSample, const Vector* firstPoint, const Vector* lastPoint)
{
    float range = rangeEnd - rangeBegin;
    float first = (*firstPoint - *origin).Dot(*direction) / projectionLength * range + rangeBegin;
    float last = (*lastPoint - *origin).Dot(*direction) / projectionLength * range + rangeBegin;
    float difference = (lastSample - firstSample) - (last - first);
    if (difference == 0.0f)
        return 0.5f;

    __m128 value = _mm_set_ss((first - firstSample) / difference);
    value = _mm_max_ss(value, _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ss(value, _mm_set_ss(1.0f)));
}

