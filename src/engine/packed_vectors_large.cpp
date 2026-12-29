// Source Engine: Decodes a packed vector entry scaled into a float triple.
#include "tier0/platform.h"

#include <emmintrin.h>

namespace
{
struct PackedVectors
{
    short values[16];
    float extra[4];
};

struct VectorTable
{
    char pad[0x110];
    PackedVectors* records;
};

extern "C" VectorTable* g_VectorTable_141740D58;
}

// @decomp va=0x140256b70 symbol=DecodePackedVectors_140256B70 status=cleaned name=DecodePackedVectors subsys=engine_core
extern "C" DECOMP_NOINLINE void DecodePackedVectors_140256B70(unsigned index, float scale, float* __restrict out)
{
    float one = 1.0f;
    const PackedVectors& rec = g_VectorTable_141740D58->records[index];
    __m128 factor = _mm_set1_ps(1.0f / 8192.0f);
    __m128 multiplier;
    multiplier.m128_f32[0] = scale;
    multiplier.m128_f32[1] = scale;
    multiplier.m128_f32[2] = scale;
    multiplier.m128_f32[3] = one;
    __m128i a = _mm_loadu_si128(reinterpret_cast<const __m128i*>(rec.values));
    __m128i b = _mm_loadu_si128(reinterpret_cast<const __m128i*>(rec.values + 8));
    __m128 v0 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(a, a), 16)), factor);
    __m128 v1 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(a, a), 16)), factor);
    __m128 v2 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(b, b), 16)), factor);
    __m128 v3 = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(b, b), 16)), factor);
    _mm_storeu_ps(out, v0);
    _mm_storeu_ps(out + 4, v1);
    _mm_storeu_ps(out + 8, v2);
    _mm_storeu_ps(out + 12, _mm_mul_ps(v3, multiplier));
    _mm_storeu_ps(out + 16, _mm_loadu_ps(rec.extra));
}
