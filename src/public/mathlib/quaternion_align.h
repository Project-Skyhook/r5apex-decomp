#pragma once
#include "mathlib/vector.h"

namespace QuaternionMath
{
static FORCEINLINE void Align(const float* p, const float* q, float* qt)
{
    float a = 0.0f;
    float b = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        a += (p[i] - q[i]) * (p[i] - q[i]);
        b += (p[i] + q[i]) * (p[i] + q[i]);
    }

    if (a > b)
    {
        for (int i = 0; i < 4; ++i)
            qt[i] = -q[i];
    }
    else if (qt != q)
    {
        for (int i = 0; i < 4; ++i)
            qt[i] = q[i];
    }
}

static FORCEINLINE void MultiplyAligned(const Quaternion& p, const Quaternion& qc, Quaternion& qt)
{
    qt.x = p.x * qc.w + p.y * qc.z - p.z * qc.y + p.w * qc.x;
    qt.y = p.y * qc.w - p.x * qc.z + p.z * qc.x + p.w * qc.y;
    qt.z = p.x * qc.y - p.y * qc.x + p.z * qc.w + p.w * qc.z;
    qt.w = p.w * qc.w - (p.x * qc.x + p.y * qc.y + p.z * qc.z);
}
}
