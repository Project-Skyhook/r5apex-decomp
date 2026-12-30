#pragma once
#include "mathlib/vmatrix.h"

static FORCEINLINE void QuaternionMatrix(const Vector4D* q, matrix3x4_t* matrix)
{
    f32 x = q->x;
    f32 y = q->y;
    f32 z = q->z;
    f32 w = q->w;

    matrix->m_flMatVal[0][0] = 1.0f - (y * y) * 2.0f - (z * z) * 2.0f;
    matrix->m_flMatVal[1][0] = (x * y) * 2.0f + (w * z) * 2.0f;
    matrix->m_flMatVal[2][0] = (x * z) * 2.0f - (w * y) * 2.0f;
    matrix->m_flMatVal[0][1] = (x * y) * 2.0f - (w * z) * 2.0f;
    matrix->m_flMatVal[1][1] = 1.0f - (x * x) * 2.0f - (z * z) * 2.0f;
    matrix->m_flMatVal[2][1] = (y * z) * 2.0f + (w * x) * 2.0f;
    matrix->m_flMatVal[0][2] = (x * z) * 2.0f + (w * y) * 2.0f;
    matrix->m_flMatVal[1][2] = (y * z) * 2.0f - (w * x) * 2.0f;
    matrix->m_flMatVal[2][2] = 1.0f - (x * x) * 2.0f - (y * y) * 2.0f;
    matrix->m_flMatVal[0][3] = 0.0f;
    matrix->m_flMatVal[1][3] = 0.0f;
    matrix->m_flMatVal[2][3] = 0.0f;
}
