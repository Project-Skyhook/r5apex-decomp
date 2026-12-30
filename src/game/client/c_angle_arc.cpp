// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

static FORCEINLINE float NormalizeAngle(float degrees)
{
    degrees = fmodf(degrees, 360.0f);
    if (degrees > 180.0f)
        degrees -= 360.0f;
    else if (degrees < -180.0f)
        degrees += 360.0f;
    return degrees;
}

// @decomp va=0x1406714b0 symbol=ClampAngleToArc_1406714B0 status=cleaned name=ClampAngleToArc subsys=client_entities
extern "C" DECOMP_NOINLINE float ClampAngleToArc_1406714B0(float angle, float low, float high, bool* clamped)
{
    float span = fmodf(high - low, 360.0f);
    if (span < 0.0f)
        span += 360.0f;
    float half = span * 0.5f;
    float delta = NormalizeAngle(angle - (low + half));
    float correction;
    if (delta > half)
        correction = half - delta;
    else if (delta < -half)
        correction = -half - delta;
    else
        correction = 0.0f;
    *clamped = *clamped || correction != 0.0f;
    return NormalizeAngle(angle + correction);
}
