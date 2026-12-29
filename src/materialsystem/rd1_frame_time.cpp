// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine materialsystem: GetScaledFrameTime implementation.
#include "tier0/platform.h"
#include <emmintrin.h>

// @decomp va=0x1403c3dd0 symbol=GetScaledFrameTime_1403C3DD0 status=cleaned name=GetScaledFrameTime subsys=rendering
extern "C" DECOMP_NOINLINE double GetScaledFrameTime_1403C3DD0(const double* samples,
    const double* previous, unsigned index, unsigned previousIndex, float duration, float scale, float offset)
{
    double current = samples[index];
    const double baseline = previous && previous != samples ? previous[index] : samples[previousIndex];
    if (!previous)
        current += baseline;
    const double ratio = (current - baseline) / duration;
    double fraction = 0.0;
    if (ratio >= fraction)
        fraction = _mm_cvtsd_f64(_mm_min_sd(_mm_set_sd(1.0), _mm_set_sd(ratio)));
    return offset + scale * fraction;
}

