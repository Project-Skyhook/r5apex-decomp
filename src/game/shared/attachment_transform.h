#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace AttachmentTransform
{
extern "C" const __m128 g_TranslationMask_14130D920;
struct Matrix
{
    float m[3][4];
    FORCEINLINE __m128 Row(int i) const
    {
        return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(m[i])));
    }

    static FORCEINLINE __m128 Transform(__m128 a, __m128 x, __m128 y, __m128 z, __m128 mask)
    {
        __m128 translation = _mm_and_ps(a, mask);
        __m128 p = _mm_mul_ps(_mm_shuffle_ps(a, a, 0), x);
        __m128 q = _mm_mul_ps(_mm_shuffle_ps(a, a, 0x55), y);
        __m128 r = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(_mm_add_ps(r, q), p), translation);
    }

    FORCEINLINE void Concat(const Matrix &a, const Matrix &b)
    {
        __m128 mask = g_TranslationMask_14130D920;
        __m128 a0 = a.Row(0), a1 = a.Row(1), a2 = a.Row(2);
        __m128 b0 = b.Row(0), b1 = b.Row(1), b2 = b.Row(2);
        _mm_storeu_ps(m[0], Transform(a0, b0, b1, b2, mask));
        _mm_storeu_ps(m[1], Transform(a1, b0, b1, b2, mask));
        _mm_storeu_ps(m[2], Transform(a2, b0, b1, b2, mask));
    }
};

extern "C" void Inverse_14042B730(const Matrix&, Matrix&);
}
