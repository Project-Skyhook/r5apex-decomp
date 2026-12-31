#pragma once
#include "mathlib/quaternion_align.h"

static DECOMP_NOINLINE void Align_14042D7F0(const Quaternion* p, const Quaternion* q, Quaternion* result)
{
    QuaternionMath::Align(&p->x, &q->x, &result->x);
}

namespace QuaternionMath
{
static FORCEINLINE void MultiplyDistinct(const Quaternion& p, const Quaternion& q, Quaternion& qt)
{
    Quaternion qc;
    Align_14042D7F0(&p, &q, &qc);
    QuaternionMath::MultiplyAligned(p, qc, qt);
}
}
