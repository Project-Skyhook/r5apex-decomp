// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: RadialIntensityLeft, RadialIntensityCenter, and RadialIntensityRight implementations.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" float Sqrt_141203A58(float);

template<int CenterX>
static FORCEINLINE float RadialIntensity(const float* point, float time)
{
    const float x = point[0] - CenterX;
    const float y = point[1] - 8.0f;
    const float distance = Sqrt_141203A58(y * y + x * x);
    const float intensity = time * 14.0f - distance;
    return _mm_cvtss_f32(_mm_min_ss(
        _mm_max_ss(_mm_set_ss(intensity), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// @decomp va=0x1402b9cb0 symbol=RadialIntensityLeft_1402B9CB0 status=cleaned name=RadialIntensityLeft subsys=network
extern "C" DECOMP_NOINLINE float RadialIntensityLeft_1402B9CB0(const float* point, float time)
{
    return RadialIntensity<3>(point, time);
}

// @decomp va=0x1402b9d20 symbol=RadialIntensityCenter_1402B9D20 status=cleaned name=RadialIntensityCenter subsys=network
extern "C" DECOMP_NOINLINE float RadialIntensityCenter_1402B9D20(const float* point, float time)
{
    return RadialIntensity<11>(point, time);
}

// @decomp va=0x1402b9d90 symbol=RadialIntensityRight_1402B9D90 status=cleaned name=RadialIntensityRight subsys=network
extern "C" DECOMP_NOINLINE float RadialIntensityRight_1402B9D90(const float* point, float time)
{
    return RadialIntensity<19>(point, time);
}
