// @decomp-flags /fp:precise
// @decomp-flags /d2SSAOptimizerCFG- /Os
#include "tier0/platform.h"

// @decomp va=0x140b4cfb0 symbol=Anim_WrapOrClampCycle status=cleaned name=Anim_WrapOrClampCycle subsys=particles
extern "C" DECOMP_NOINLINE float Anim_WrapOrClampCycle(float cycle, bool wrap)
{
    if (wrap)
    {
        // Wrapping expects a finite cycle with a whole part in signed 32-bit range.
        const double value = cycle;
        const s32 integer = static_cast<s32>(value);
        const double fractional = value - static_cast<double>(integer);
        float frac = static_cast<float>(fractional);
        if (frac < 0.0f)
            frac += 1.0f;
        return frac;
    }
    if (cycle < 0.0f)
        return 0.0f;
    return (cycle > 0.999f) ? 0.999f : cycle;
}
