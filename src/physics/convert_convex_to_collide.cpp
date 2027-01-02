#include "tier0/platform.h"

namespace
{
struct PhysicsCollision;
struct Convex;
struct Collide;
struct ConvertConvexParams
{
    bool flags[6];
    float dragAreaEpsilon;
    void* surfaceData;
};
extern "C" Collide* ConvertConvexToCollideParams_14058C3F0(PhysicsCollision*, Convex**, int, const ConvertConvexParams&);
}

// @decomp va=0x14058c3b0 symbol=ConvertConvexToCollide_14058C3B0 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE Collide* ConvertConvexToCollide_14058C3B0(PhysicsCollision* self, Convex** convexes, int count)
{
    ConvertConvexParams params;
    params.flags[0] = false;
    params.flags[1] = false;
    params.flags[2] = false;
    params.flags[3] = false;
    params.flags[4] = false;
    params.flags[5] = false;

    params.dragAreaEpsilon = 0.25f;

    params.surfaceData = nullptr;
    return ConvertConvexToCollideParams_14058C3F0(self, convexes, count, params);
}
