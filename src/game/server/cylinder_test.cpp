// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>
// @decomp va=0x140c963b0 symbol=InCylinderCheck_140C963B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InCylinderCheck_140C963B0(const Vector& a, const Vector& b, float radius, float halfHeight)
{
    float dz = static_cast<float>(fabs(static_cast<double>(a.z - b.z)));
    if (halfHeight >= dz)
    {
        float dx = a.x - b.x;
        float dy = a.y - b.y;
        if (dx * dx + dy * dy <= radius * radius)
            return true;
    }
    return false;
}
