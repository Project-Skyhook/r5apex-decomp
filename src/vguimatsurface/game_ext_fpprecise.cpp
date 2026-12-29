// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vguimatsurface: RemapCoordinate implementation.
#include "tier0/platform.h"

// @decomp va=0x14053b8b0 symbol=RemapCoordinate_14053B8B0 status=cleaned name=RemapCoordinate subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float RemapCoordinate_14053B8B0(float value, float fromLow, float fromHigh, float toLow, float toHigh)
{
    float fraction;
    if (fromLow == fromHigh)
        fraction = 0.5f;
    else
        fraction = (value - fromLow) / (fromHigh - fromLow);
    return (toHigh - toLow) * fraction + toLow;
}
