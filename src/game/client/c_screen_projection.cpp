// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"

static FORCEINLINE float ProjectRow(const float* row, const Vector& point)
{
    float x = row[0] * point.x;
    float y = row[1] * point.y;
    float z = row[2] * point.z;
    return y + x + z + row[3];
}

// @decomp va=0x140770ca0 symbol=ProjectScreenPoint_140770CA0 status=cleaned name=ProjectScreenPoint subsys=client_entities
extern "C" DECOMP_NOINLINE int ProjectScreenPoint_140770CA0(const VMatrix& matrix, const Vector& point, Vector& out)
{
    out.x = ProjectRow(matrix.m[0], point);
    out.y = ProjectRow(matrix.m[1], point);
    float w = ProjectRow(matrix.m[3], point);
    out.z = 0.0f;
    float scale = w < 0.001f ? 100000.0f : 1.0f / w;
    out.y *= scale;
    out.x *= scale;
    return w < 0.001f;
}
