// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
extern "C" float Mod_141201D94(float, float);
extern "C" float CopySign_1411B2860(float, float);

FORCEINLINE float WrapAngleDelta(float angle)
{
    angle = Mod_141201D94(angle, 360.0f);
    if (angle > 180.0f)
        angle += -360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    return angle;
}
}

// @decomp va=0x140677100 symbol=InterpolateAngleWithDirection_140677100 status=cleaned name=InterpolateAngleWithDirection subsys=client_entities
extern "C" DECOMP_NOINLINE float InterpolateAngleWithDirection_140677100(float fraction, float from, float to, float reference)
{
    float delta = WrapAngleDelta(to - from);
    const float direction = WrapAngleDelta(reference - from);
    if (direction != 0.0f && CopySign_1411B2860(1.0f, delta) != CopySign_1411B2860(1.0f, direction))
    {
        if (delta > 0.0f)
            delta -= 360.0f;
        else if (delta < 0.0f)
            delta += 360.0f;
    }
    return delta * fraction + from;
}
