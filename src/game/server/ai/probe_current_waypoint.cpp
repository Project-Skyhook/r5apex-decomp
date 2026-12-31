#include "mathlib/vector.h"
#include <intrin.h>

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace AILocalOrigin { struct Entity; }

namespace
{
struct Path
{
    byte pad[0x10];
    Vector* waypoint;
};
struct Navigator
{
    void* methods;
    AILocalOrigin::Entity* actor;
    byte pad[8];
    int type;
    byte tail[0x40 - 0x1c];
    Path* path;
};
struct Probe
{
    float distance;
    float limit;
    float incrementalDistance;
    float extra;
};
extern "C" Vector* AI_LocalOrigin_140E900E0(AILocalOrigin::Entity*, Vector*);
extern "C" byte ProbeNavigationWaypoint_140F15DF0(Navigator*, const Probe*, const Vector*, const Vector*, float, bool, bool, int*);

FORCEINLINE float NavigationSqrt(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));
}
}

// @decomp va=0x140f161c0 symbol=ProbeCurrentWaypoint_140F161C0 status=cleaned name=ProbeCurrentWaypoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ProbeCurrentWaypoint_140F161C0(Navigator* navigator, const Probe* probe)
{
    Vector* waypoint = navigator->path->waypoint;
    float distance;
    if (waypoint)
    {
        int type = navigator->type;
        Vector storage;
        const Vector& origin = *AI_LocalOrigin_140E900E0(navigator->actor, &storage);
        const float x = waypoint->x;
        const float y = waypoint->y;
        const float dx = x - origin.x;
        const float dy = y - origin.y;
        float horizontal = dx * dx;
        horizontal += dy * dy;
        if (type == 0)
            distance = NavigationSqrt(horizontal);
        else
        {
            float z = waypoint->z - origin.z;
            distance = NavigationSqrt(z * z + horizontal);
        }
    }
    else
        distance = 0.0f;

    float remaining = probe->distance - distance;
    int hitFlags = 0;
    if (remaining < 0.1)
        return false;
    return ProbeNavigationWaypoint_140F15DF0(navigator, probe, waypoint, waypoint, remaining, true, false, &hitFlags) != 0;
}
