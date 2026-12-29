// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: PointInCone implementation.
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x, y, z;
};
}

// @decomp va=0x1403190e0 symbol=PointInCone_1403190E0 status=cleaned name=PointInCone subsys=network
extern "C" DECOMP_NOINLINE bool PointInCone_1403190E0(
    const Vec3* point, const Vec3* origin, const Vec3* axis, float cosine, float height)
{
    float x = point->x - origin->x;
    float y = point->y - origin->y;
    float z = point->z - origin->z;
    float dot = x * axis->x + y * axis->y + z * axis->z;
    if (dot > height || dot <= 0.0f)
        return false;
    return dot * dot > (x * x + y * y + z * z) * (cosine * cosine);
}
