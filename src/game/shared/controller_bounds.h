#pragma once
#include "mathlib/vector.h"

namespace ControllerBounds
{
struct Matrix
{
    float row[3][4];
};

static FORCEINLINE byte Contains(const Vector* point, const Matrix& matrix,
    float minX, float minY, float minZ, float maxX, float maxY, float maxZ)
{
    const auto& m = matrix.row;
    const float x = point->x - m[0][3];
    const float y = point->y - m[1][3];
    const float z = point->z - m[2][3];
    const float localX = y * m[1][0] + x * m[0][0] + z * m[2][0];
    const float localY = y * m[1][1] + x * m[0][1] + z * m[2][1];
    const float localZ = y * m[1][2] + x * m[0][2] + z * m[2][2];
    return localX >= minX && maxX >= localX && localY >= minY && maxY >= localY && localZ >= minZ && maxZ >= localZ;
}
}
