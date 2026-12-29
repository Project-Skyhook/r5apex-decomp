// Server AI navigation distance-to-origin comparison helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

struct NavSortEntry
{
    u8 reserved[0x554];
    Vector position;
};

extern float g_SortOrigin_165DB1680[3];

// @decomp va=0x140ee8dc0 symbol=CompareDistanceToOrigin_140EE8DC0 status=cleaned name=CompareDistanceToOrigin subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CompareDistanceToOrigin_140EE8DC0(const NavSortEntry* const* a, const NavSortEntry* const* b)
{
    const float ax = g_SortOrigin_165DB1680[0] - (*a)->position.x;
    const float ay = g_SortOrigin_165DB1680[1] - (*a)->position.y;
    const float az = g_SortOrigin_165DB1680[2] - (*a)->position.z;
    const float bx = g_SortOrigin_165DB1680[0] - (*b)->position.x;
    const float by = g_SortOrigin_165DB1680[1] - (*b)->position.y;
    const float bz = g_SortOrigin_165DB1680[2] - (*b)->position.z;
    const float aDistSquared = ax * ax + ay * ay + az * az;
    const float bDistSquared = bx * bx + by * by + bz * bz;
    return aDistSquared > bDistSquared;
}
