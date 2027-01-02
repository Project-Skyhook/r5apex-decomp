// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[4][4]; };
}

// @decomp va=0x140f4f6f0 symbol=ProjectPoint2D_140F4F6F0 status=cleaned name=sub_140f4f6f0 subsys=particles
extern "C" DECOMP_NOINLINE bool ProjectPoint2D_140F4F6F0(const Vector* in, Vector* out, const Matrix* mat)
{
    const float y = in->y;
    const float x = in->x;
    const float z = in->z;
    const float projectedX = (x * mat->m[0][0] + y * mat->m[0][1]) + z * mat->m[0][2] + mat->m[0][3];
    out->x = projectedX;
    const float projectedY = (x * mat->m[1][0] + y * mat->m[1][1]) + z * mat->m[1][2] + mat->m[1][3];
    out->y = projectedY;
    const float w = (x * mat->m[3][0] + y * mat->m[3][1]) + z * mat->m[3][2] + mat->m[3][3];
    out->z = 0.0f;
    if (w < 0.001f)
        return true;
    const float invW = 1.0f / w;
    out->x *= invW;
    out->y *= invW;
    return false;
}
