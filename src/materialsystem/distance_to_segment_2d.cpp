// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

// @decomp va=0x14042fab0 symbol=DistanceSquaredToSegment2D_14042FAB0 status=cleaned name=DistanceSquaredToSegment2D subsys=rendering
extern "C" DECOMP_NOINLINE float DistanceSquaredToSegment2D_14042FAB0(const Vector2D& point, const Vector2D& start, const Vector2D& end, float* fraction)
{
    union { float dx; u32 xBits; };
    dx = end.x - start.x;
    union { float dy; u32 yBits; };
    dy = end.y - start.y;
    const float lengthSquared = dy * dy + dx * dx;
    float t;
    if (lengthSquared < 1e-5f)
        t = 0.0f;
    else
        t = ((dy * point.y + dx * point.x) - (dy * start.y + dx * start.x)) / lengthSquared;
    t = t < 0.0f ? 0.0f : 1.0f < t ? 1.0f : t;
    if (fraction)
        *fraction = t;
    const float x = point.x - (start.x + dx * t);
    const float y = point.y - (start.y + dy * t);
    return y * y + x * x;
}
