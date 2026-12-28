// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x1402f3310 symbol=RemapFloat_1402F3310 status=cleaned name=sub_1402f3310 subsys=network
extern "C" DECOMP_NOINLINE float RemapFloat_1402F3310(float value, float fromMin, float fromMax, float toMin, float toMax)
{
    if (fromMin == fromMax)
        return value - fromMax >= 0.0f ? toMax : toMin;
    return (value - fromMin) * (toMax - toMin) / (fromMax - fromMin) + toMin;
}
