// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: RadialIntensity implementation.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" float Sqrt_141203A58(float);

// @decomp va=0x1402b3a10 symbol=RadialIntensity_1402B3A10 status=cleaned name=RadialIntensity subsys=engine_core
extern "C" DECOMP_NOINLINE float RadialIntensity_1402B3A10(const float* point, float time)
{
    const float x = point[0] - 10.f;
    const float y = point[1] - 1.f;
    const float distance = Sqrt_141203A58(y * y + x * x);
    const float intensity = time * 16.f - distance;
    return _mm_cvtss_f32(_mm_min_ss(
        _mm_max_ss(_mm_set_ss(intensity), _mm_setzero_ps()), _mm_set_ss(1.f)));
}
