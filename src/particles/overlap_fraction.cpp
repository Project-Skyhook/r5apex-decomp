// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x140f4e600 symbol=ComputeOverlapFraction_140F4E600 status=cleaned name=sub_140f4e600 subsys=particles
extern "C" DECOMP_NOINLINE float ComputeOverlapFraction_140F4E600(
    float riseStart, float riseEnd, float fallStart, float fallEnd, float sample)
{
    if (riseStart > sample)
        return 0.0f;
    if (fallEnd > 0.0f && sample > fallEnd)
        return 0.0f;

    riseEnd = riseEnd > riseStart ? riseEnd : riseStart;
    fallStart = fallStart > riseEnd ? fallStart : riseEnd;
    fallEnd = fallEnd > fallStart ? fallEnd : fallStart;

    float best = 1.0f;
    if (riseEnd > sample && riseEnd > riseStart)
    {
        float fraction = (sample - riseStart) / (riseEnd - riseStart) + 0.0f;
        best = fraction > best ? best : fraction;
    }
    if (sample > fallStart && fallEnd > fallStart)
    {
        float fraction = (sample - fallEnd) / (fallStart - fallEnd) + 0.0f;
        best = fraction > best ? best : fraction;
    }
    return best;
}
