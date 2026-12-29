// Server: advances a scalar value toward a target by a bounded step.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
extern "C" float Approach_1404E1CC0(float, float, float);

// @decomp va=0x140c26ea0 symbol=Approach_140C26EA0 status=cleaned name=Approach subsys=server_and_world
extern "C" DECOMP_NOINLINE float Approach_140C26EA0(u8* self, float curTime)
{
    float endTime = *(float*)(self + 0x1528);
    float startTime = *(float*)(self + 0x1524);
    if (endTime >= startTime && curTime >= endTime)
        return 0.0f;
    float a = *(float*)(self + 0x1538);
    float b = *(float*)(self + 0x153c);
    if (a == b)
        return a;
    float elapsed = curTime - startTime;
    if (elapsed <= 0.0f)
        return a;
    float rate = *(float*)(self + 0x1540);
    if (rate == 0.0f)
        return a;
    float dist = (float)fabs((double)(b - a));
    if (elapsed >= dist / rate)
        return b;
    return Approach_1404E1CC0(b, a, rate * elapsed);
}
