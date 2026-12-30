#pragma once

#include "mathlib/vector.h"

struct matrix3x4_t
{
    float m_flMatVal[3][4];
};

struct VMatrix
{
    float m[4][4];
};

static_assert(sizeof(matrix3x4_t) == 48, "Unexpected sizeof(matrix3x4_t)");
static_assert(sizeof(VMatrix) == 64, "Unexpected sizeof(VMatrix)");
