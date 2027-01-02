// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct SmoothState
{
    byte pad0000[0x5ab0];
    s32 elapsed;
    byte pad5ab4[0x65f0 - 0x5ab4];
    s32 mode;
    byte pad65f4[0x67c5 - 0x65f4];
    bool shortDuration;
};

static FORCEINLINE float UnitFraction(float elapsed, float duration)
{
    float t = elapsed / duration;
    if (t < 0.0f)
        t = 0.0f;
    else if (t > 1.0f)
        t = 1.0f;
    return t;
}

static FORCEINLINE float SmoothStep(float t)
{
    return (3.0f - (t + t)) * (t * t);
}
}

// @decomp va=0x140bf4900 symbol=EvalSmoothMode_140BF4900 status=cleaned name=sub_140bf4900 subsys=particles
extern "C" DECOMP_NOINLINE float EvalSmoothMode_140BF4900(const SmoothState* self)
{
    switch (self->mode)
    {
    case 0:
        return 0.0f;
    case 1:
    {
        const float elapsed = static_cast<float>(self->elapsed);
        const float t = self->shortDuration ? UnitFraction(elapsed, 200.0f) : UnitFraction(elapsed, 400.0f);
        return 1.0f - SmoothStep(t);
    }
    case 2:
        return 1.0f;
    case 3:
        return SmoothStep(UnitFraction(static_cast<float>(self->elapsed), 200.0f));
    default:
        break;
    }
    return 0.0f;
}
