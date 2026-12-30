#include "mathlib/vector.h"

// @decomp va=0x1406b5360 symbol=EaseInCubicVector status=cleaned name=EaseInCubicVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseInCubicVector(const Vector& start, const Vector& delta, float time, float duration)
{
    const float t = time / duration;
    const float factor = t * t * t;
    return { delta.x * factor + start.x, delta.y * factor + start.y, delta.z * factor + start.z };
}

// @decomp va=0x1406b53b0 symbol=EaseOutCubicVector status=cleaned name=EaseOutCubicVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseOutCubicVector(const Vector& start, const Vector& delta, float time, float duration)
{
    const float t = time / duration - 1.0f;
    const float factor = t * t * t + 1.0f;
    return { delta.x * factor + start.x, delta.y * factor + start.y, delta.z * factor + start.z };
}

// @decomp va=0x1406b54b0 symbol=EaseInBackVector status=cleaned name=EaseInBackVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseInBackVector(const Vector& start, const Vector& delta, float time, float duration)
{
    const float overshoot = 1.70158f;
    const float t = time / duration;
    const float factor = t * t * ((overshoot + 1.0f) * t - overshoot);
    return { delta.x * factor + start.x, delta.y * factor + start.y, delta.z * factor + start.z };
}

// @decomp va=0x1406b5510 symbol=EaseOutBackVector status=cleaned name=EaseOutBackVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseOutBackVector(const Vector& start, const Vector& delta, float time, float duration)
{
    const float overshoot = 1.70158f;
    const float t = time / duration - 1.0f;
    const float factor = t * t * ((overshoot + 1.0f) * t + overshoot) + 1.0f;
    return { delta.x * factor + start.x, delta.y * factor + start.y, delta.z * factor + start.z };
}
