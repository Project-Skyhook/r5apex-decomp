// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vphysics: LerpAngles implementation.
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct QAngle
{
    float pitch, yaw, roll;
};

static FORCEINLINE float NormalizeAngle(float angle)
{
    angle = fmodf(angle, 360.0f);
    if (angle > 180.0f)
        angle -= 360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    return angle;
}

static FORCEINLINE float LerpAngle(float t, float a, float b)
{
    return NormalizeAngle(a + t * NormalizeAngle(b - a));
}
}

// @decomp va=0x1405a8430 symbol=LerpAngles_1405A8430 status=cleaned name=LerpAngles subsys=physics
extern "C" DECOMP_NOINLINE QAngle LerpAngles_1405A8430(float t, const QAngle& a, const QAngle& b)
{
    QAngle result;
    result.pitch = LerpAngle(t, a.pitch, b.pitch);
    result.yaw = LerpAngle(t, a.yaw, b.yaw);
    result.roll = LerpAngle(t, a.roll, b.roll);
    return result;
}
