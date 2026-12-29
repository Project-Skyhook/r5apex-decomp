// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: AdjustRange implementation.
#include "tier0/platform.h"
#include <math.h>

// @decomp va=0x1401b8880 symbol=AdjustRange_1401B8880 status=cleaned name=AdjustRange subsys=engine_core
extern "C" DECOMP_NOINLINE void AdjustRange_1401B8880(float* low, float* high, float steps)
{
    float zero = -(*low / (*high - *low));
    float grid = floorf(zero * steps + 0.5f) / steps;
    float quantized = floorf(grid * 255.0f + 0.5f) / 255.0f;
    if (quantized > zero)
        *low = *high * quantized / (quantized - 1.0f);
    else
        *high = (quantized - 1.0f) * *low / quantized;
}
