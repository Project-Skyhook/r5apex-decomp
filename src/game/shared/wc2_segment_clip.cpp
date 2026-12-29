// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: ClipSegmentEndpoint implementation.
#include <cfloat>
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cmath>

// @decomp va=0x140a919f0 symbol=ClipSegmentEndpoint_140A919F0 status=cleaned name=ClipSegmentEndpoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClipSegmentEndpoint_140A919F0(
    Vector* first, const Vector* second, float firstDistance, float secondDistance)
{
    if (firstDistance >= 0.0f)
        return true;
    if (firstDistance < 0.0f && secondDistance < 0.0f)
        return false;
    const float difference = secondDistance - firstDistance;
    if (static_cast<float>(std::fabs(static_cast<double>(difference))) <= FLT_EPSILON)
        return false;
    const float fraction = -(firstDistance / difference);
    first->x += (second->x - first->x) * fraction;
    first->y += (second->y - first->y) * fraction;
    first->z += (second->z - first->z) * fraction;
    return true;
}

