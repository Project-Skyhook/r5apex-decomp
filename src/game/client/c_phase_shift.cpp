// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Globals { u8 reserved[0x28]; float realTime; };
extern "C" Globals* g_Time_14171F448;
}

// @decomp va=0x1407d1fc0 symbol=GetPhaseShiftElapsed_1407D1FC0 status=cleaned name=GetPhaseShiftElapsed subsys=animation
extern "C" DECOMP_NOINLINE float GetPhaseShiftElapsed_1407D1FC0(const u8* self)
{
    if (self[0x730])
        return 0.0f;
    float start = *reinterpret_cast<const float*>(self + 0x1790);
    float end = *reinterpret_cast<const float*>(self + 0x1794);
    float now = g_Time_14171F448->realTime;
    if (now >= start && end >= now)
    {
        if (start > now)
            return 0.0f;
        return now - start;
    }
    return 0.0f;
}
