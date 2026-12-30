// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "mathlib/vector.h"

extern "C" float Sqrt_141203A58(float);

// @decomp va=0x1406b51c0 symbol=EaseOutCircVector status=cleaned name=EaseOutCircVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseOutCircVector(const Vector& start, const Vector& delta, float time, float duration)
{
    const float t = time / duration - 1.0f;
    const float factor = Sqrt_141203A58(1.0f - t * t);
    return { (delta.x * factor) + start.x, (delta.y * factor) + start.y, (delta.z * factor) + start.z };
}

// @decomp va=0x1406b5240 symbol=EaseInOutCircVector status=cleaned name=EaseInOutCircVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector EaseInOutCircVector(const Vector& start, const Vector& delta, float time, float duration)
{
    float t = time / (duration * 0.5f);
    Vector scaled = {delta.x, delta.y, delta.z};
    float factor;
    if (t < 1.0f)
    {
        factor = Sqrt_141203A58(1.0f - t * t) - 1.0f;
        scaled.x *= -0.5f;
        scaled.y *= -0.5f;
        scaled.z *= -0.5f;
    }
    else
    {
        t -= 2.0f;
        factor = Sqrt_141203A58(1.0f - t * t) + 1.0f;
        scaled.x *= 0.5f;
        scaled.y *= 0.5f;
        scaled.z *= 0.5f;
    }
    Vector result;
    result.z = scaled.z * factor + start.z;
    result.y = scaled.y * factor + start.y;
    result.x = scaled.x * factor + start.x;
    return result;
}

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
