// @decomp-flags /fp:precise
#include "decomp_types.h"
#include <emmintrin.h>

namespace
{
struct ColorVector
{
    float red;
    float green;
    float blue;
};

__forceinline float LinearColorComponent(float value)
{
    if (value <= 0.04045f)
        return value * 0.07739938050508499f;

    const float adjusted = (value + 0.055f) * 0.9478673338890076f;
    const __m128i bits = _mm_castps_si128(_mm_set_ss(adjusted));
    const __m128i slopeBias = _mm_set_epi32(0x4c2a6698, 0x33333333, 0x4c2a6698, 0x33333333);
    const __m128i approximations = _mm_sub_epi32(slopeBias, _mm_mul_epu32(slopeBias, bits));
    float root = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(approximations, 0x55)));
    // Refine the inverse fifth root before raising the adjusted value to 12/5.
    for (int iteration = 0; iteration < 3; ++iteration)
    {
        const float square = root * root;
        root += (1.0f - (square * square) * (root * adjusted)) * (root * 0.2f);
    }
    const float power = root * adjusted;
    return power * power * power;
}
}

// @decomp va=0x1407158c0 symbol=SrgbVectorToLinear_1407158C0 status=cleaned name=SrgbVectorToLinear subsys=client_entities
extern "C" DECOMP_NOINLINE ColorVector* SrgbVectorToLinear_1407158C0(ColorVector* output, const ColorVector* input)
{
    output->red = LinearColorComponent(input->red);
    output->green = LinearColorComponent(input->green);
    output->blue = LinearColorComponent(input->blue);
    return output;
}
