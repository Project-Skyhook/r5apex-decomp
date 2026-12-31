#include "tier0/platform.h"
#include <xmmintrin.h>

// @decomp va=0x1402b6460 symbol=Color_PackGammaRGB status=cleaned name=Color_PackGammaRGB subsys=engine_core
extern "C" DECOMP_NOINLINE u32 Color_PackGammaRGB(const float* rgb)
{
    u32 color = 0;
    for (int shift = 0; shift < 24; shift += 8)
    {
        const auto channel = _mm_load_ss(rgb);
        ++rgb;
        const auto c = _mm_min_ss(_mm_max_ss(channel, _mm_setzero_ps()), _mm_set_ss(1.0f));
        const auto square = _mm_mul_ss(c, c);
        color |= u32(byte(static_cast<int>(_mm_cvtss_f32(square) * 255.0f + 0.5f))) << shift;
    }
    return color;
}
