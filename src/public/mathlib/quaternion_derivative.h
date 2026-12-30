#pragma once
#include "tier0/platform.h"

// Angular velocity times a scalar-first orientation quaternion.
static FORCEINLINE void QuaternionDerivative(const float* w, const float* q, float* __restrict dq)
{
    dq[0] = 0.5f * (-(w[0] * q[1]) - w[1] * q[2] - w[2] * q[3]);
    dq[1] = 0.5f * ( w[0] * q[0] + w[1] * q[3] - w[2] * q[2]);
    dq[2] = 0.5f * (w[1] * q[0] - w[0] * q[3] + w[2] * q[1]);
    dq[3] = 0.5f * ( w[0] * q[2] - w[1] * q[1] + w[2] * q[0]);
}
