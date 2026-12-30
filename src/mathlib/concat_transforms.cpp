#include "mathlib/vmatrix.h"
#include <intrin.h>

namespace
{
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

extern "C" __declspec(align(16)) const float g_TranslationMask_14130D920[4];

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

}

// @decomp va=0x14042c060 symbol=ConcatTransforms_14042C060 status=cleaned name=ConcatTransforms subsys=rendering
extern "C" DECOMP_NOINLINE void ConcatTransforms_14042C060(const matrix3x4_t* left, const matrix3x4_t* right, matrix3x4_t* result)
{
    __m128 mask = _mm_load_ps(g_TranslationMask_14130D920);
    __m128 i = LoadRow(left->m_flMatVal[0]);
    __m128 j = LoadRow(left->m_flMatVal[1]);
    __m128 k = LoadRow(left->m_flMatVal[2]);
    __m128 a = LoadRow(right->m_flMatVal[0]);
    __m128 b = LoadRow(right->m_flMatVal[1]);
    __m128 c = LoadRow(right->m_flMatVal[2]);
    _mm_storeu_ps(result->m_flMatVal[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(result->m_flMatVal[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(result->m_flMatVal[2], MultiplyRow(k, a, b, c, mask));
}
