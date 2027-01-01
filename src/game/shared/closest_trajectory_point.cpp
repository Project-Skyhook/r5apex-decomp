#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace SampleClosest
{
struct Point
{
    float x, y, z;
};
extern "C" Point g_Zero_167215060;

// The two scalar outputs use separate storage from each other and the point data.
// @decomp va=0x1409ea570 size=2384 symbol=SampleClosestTrajectoryPoint_1409EA570 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SampleClosestTrajectoryPoint_1409EA570(
    const Point* target, const Point* origin, const Point* velocity,
    float verticalAcceleration, float duration, float* __restrict bestDistanceSquared,
    float* __restrict bestTime, Point* outPoint)
{
    Point* bestPoint = PointerOps::ThroughCarry(outPoint);
    const float defaultX = g_Zero_167215060.x;
    const float interval = duration * 0.03125f;
    *bestDistanceSquared = FLT_MAX;
    bestPoint->x = defaultX;
    bestPoint->y = g_Zero_167215060.y;
    bestPoint->z = g_Zero_167215060.z;
    *bestTime = 0.0f;
    const float halfAcceleration = verticalAcceleration * 0.5f;

    // Sample the start of each interval through 30/32 of the duration.
    // Strict comparison keeps the earliest time if several samples tie.
    for (int i = 1; i < 32; ++i)
    {
        const float time = static_cast<float>(i - 1) * interval;
        const Point scaled = {velocity->x * time, velocity->y * time, velocity->z * time};
        Point sample = {scaled.x + origin->x, scaled.y + origin->y, scaled.z + origin->z};
        sample.z += (time * halfAcceleration) * time;
        const Point delta = {target->x - sample.x, target->y - sample.y, target->z - sample.z};
        const float distanceSquared = (delta.y * delta.y + delta.x * delta.x) + delta.z * delta.z;
        if (*bestDistanceSquared > distanceSquared)
        {
            *bestDistanceSquared = distanceSquared;
            *bestTime = time;
            bestPoint->x = sample.x;
            bestPoint->y = sample.y;
            bestPoint->z = sample.z;
        }
    }
}

} // namespace SampleClosest
