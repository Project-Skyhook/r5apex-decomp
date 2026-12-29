// Particles: advances a timed index entry.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" const float g_One_1415BB7F4;
}

// @decomp va=0x140b51ef0 symbol=AdvanceTimedIndex_140B51EF0 status=cleaned name=AdvanceTimedIndex subsys=particles
extern "C" DECOMP_NOINLINE int AdvanceTimedIndex_140B51EF0(float rate, int current, int end, float now, float* lastUpdate)
{
    const int direction = current < end ? 1 : -1;
    const float elapsed = (now - *lastUpdate) * rate;
    if (g_One_1415BB7F4 > elapsed)
        return -1;
    const int steps = int(elapsed);
    int next = current + steps * direction;
    if (next < 0)
        next = 0;
    const int directionalNext = next * direction;
    *lastUpdate = now - (elapsed - float(steps)) / rate;
    if (directionalNext >= end * direction)
        next = end;
    const int result = next * direction;
    return result * direction;
}


