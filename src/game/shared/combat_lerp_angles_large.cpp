// @decomp-flags /fp:precise
// Source Engine: Normalizes and linearly interpolates Euler angle triples.
#include "tier0/platform.h"
#include <math.h>

namespace
{
static FORCEINLINE float Normalize(float value)
{
    value = fmodf(value, 360.0f);
    if (value > 180.0f)
        value -= 360.0f;
    else if (value < -180.0f)
        value += 360.0f;
    return value;
}

static FORCEINLINE float Interpolate(float from, float to, float fraction)
{
    return Normalize(from + Normalize(to - from) * fraction);
}
}

// @decomp va=0x1409c6a40 symbol=Combat_LerpAngles_1409C6A40 status=cleaned name=Combat_LerpAngles subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Combat_LerpAngles_1409C6A40(
    const float* from, const float* to, float fraction, float* angles)
{
    angles[0] = Interpolate(from[0], to[0], fraction);
    angles[1] = Interpolate(from[1], to[1], fraction);
    angles[2] = Interpolate(from[2], to[2], fraction);
}
