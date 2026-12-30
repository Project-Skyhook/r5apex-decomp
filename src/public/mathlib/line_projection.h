#pragma once
#include "mathlib/vector.h"

namespace MathLib
{
template<class Direction>
static FORCEINLINE float LineParameter(const Vector* pPt, const Vector* pA, const Vector* pB, Direction* pDir)
{
    f32 dx = pB->x - pA->x;
    pDir->x = dx;
    f32 dy = pB->y - pA->y;
    pDir->y = dy;
    f32 dz = pB->z - pA->z;
    pDir->z = dz;
    f32 flLenSq = dy * dy + dx * dx + dz * dz;
    if (flLenSq < 1e-5f)
        return 0.0f;
    f32 flDotP = dy * pPt->y + dx * pPt->x + dz * pPt->z;
    f32 flDotA = dy * pA->y + dx * pA->x + dz * pA->z;
    return (flDotP - flDotA) / flLenSq;
}
}
