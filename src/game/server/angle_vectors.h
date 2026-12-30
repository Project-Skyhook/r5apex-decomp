#pragma once

#include "mathlib/vector.h"
#include "mathlib/fast_sincos.h"

extern "C"
{
static DECOMP_NOINLINE void AngleVectors_14042C150(const Vector& angles, Vector& forward)
{
    const float rad = 0.01745329238474369f;
    __m128 yaw = MathLib::FastSinCos(angles.y * rad);
    __m128 pitch = MathLib::FastSinCos(angles.x * rad);
    float sx = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitch), 0x55)));
    float sy = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(yaw), 0x55)));
    forward.x = _mm_cvtss_f32(pitch) * _mm_cvtss_f32(yaw);
    forward.y = _mm_cvtss_f32(pitch) * sy;
    forward.z = -sx;
}
}
