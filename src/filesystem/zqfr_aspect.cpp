// Material system: selects the closest supported display aspect ratio for a resolution.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)
extern "C" const float g_AspectRatios_141306FD0[];

// @decomp va=0x1403684f0 symbol=FindClosestAspectRatio status=cleaned name=FindClosestAspectRatio subsys=files_and_rpak
extern "C" DECOMP_NOINLINE unsigned FindClosestAspectRatio(int width, int height)
{
    float ratio = float(width) / float(height);
    float best = 3.402823466e+38f;
    unsigned index = 5;
    for (unsigned i = 0; i < 5; ++i)
    {
        float difference = float(fabs(g_AspectRatios_141306FD0[i] - ratio));
        if (difference < best)
        {
            best = difference;
            index = i;
        }
    }
    return index;
}
