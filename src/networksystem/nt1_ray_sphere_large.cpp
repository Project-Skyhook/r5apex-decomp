// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: IntersectRaySphere implementation.
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x, y, z;
};
}

// @decomp va=0x140318d10 symbol=IntersectRaySphere_140318D10 status=cleaned name=IntersectRaySphere subsys=network
extern "C" DECOMP_NOINLINE bool IntersectRaySphere_140318D10(
    const Vec3* start, const Vec3* delta, const Vec3* center, float radius, float tolerance)
{
    radius += tolerance;
    float t = (center->x - start->x) * delta->x + (center->y - start->y) * delta->y +
              (center->z - start->z) * delta->z;
    if (t <= 0.0f)
        t = 0.0f;
    else
    {
        float lengthSq = delta->x * delta->x + delta->y * delta->y + delta->z * delta->z;
        t = t > lengthSq ? 1.0f : t / lengthSq;
    }
    float x = start->x + delta->x * t - center->x;
    float y = start->y + delta->y * t - center->y;
    float z = start->z + delta->z * t - center->z;
    return x * x + y * y + z * z <= radius * radius;
}
