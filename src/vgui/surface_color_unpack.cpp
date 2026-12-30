#include "tier0/platform.h"
#include <emmintrin.h>

extern "C" __m128 ColorToLinear_140270130(const __m128* normalized);

// @decomp va=0x140544700 symbol=Surface_UnpackColor_140544700 status=cleaned name=CMatSystemSurface::UnpackColor subsys=physics
extern "C" DECOMP_NOINLINE float* Surface_UnpackColor_140544700(void*, float* out, u32 rgba)
{
    union alignas(8) { u8 channels[4]; int value; } packed;
    packed.channels[0] = static_cast<u8>(rgba);
    packed.channels[1] = static_cast<u8>(rgba >> 8);
    packed.channels[2] = static_cast<u8>(rgba >> 16);
    packed.channels[3] = static_cast<u8>(rgba >> 24);

    const __m128i zero = _mm_setzero_si128();
    __m128i bytes = _mm_cvtsi32_si128(packed.value);
    __m128i words = _mm_unpacklo_epi8(bytes, zero);
    __m128i ints = _mm_unpacklo_epi16(words, zero);
    __m128 normalized = _mm_mul_ps(_mm_cvtepi32_ps(ints), _mm_set1_ps(1.0f / 255.0f));
    _mm_storeu_ps(out, ColorToLinear_140270130(&normalized));
    return out;
}
