// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: LineClosestApproach implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
}

// @decomp va=0x140f70530 symbol=LineClosestApproach_140F70530 status=cleaned name=LineClosestApproach subsys=particles
extern "C" DECOMP_NOINLINE void LineClosestApproach_140F70530(const Vector& pa, const Vector& ua,
    const Vector& pb, const Vector& ub, float* alpha, float* beta)
{
    Vector p = { pb.x - pa.x, pb.y - pa.y, pb.z - pa.z };
    float dot = Dot(ua, ub);
    float q1 = Dot(ua, p);
    float q2 = -Dot(ub, p);
    float d = 1.0f - dot * dot;
    if (d <= 0.0001f)
    {
        *alpha = 0;
        *beta = 0;
    }
    else
    {
        d = 1.0f / d;
        *alpha = (q1 + dot * q2) * d;
        *beta = (dot * q1 + q2) * d;
    }
}
