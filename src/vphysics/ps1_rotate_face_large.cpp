// Source Engine vphysics: RotateFace implementation.
#include "tier0/platform.h"

namespace
{
struct Vector3
{
    float x, y, z;
};
}

// @decomp va=0x1405a3f80 symbol=RotateFace_1405A3F80 status=cleaned name=RotateFace subsys=physics
extern "C" DECOMP_NOINLINE void RotateFace_1405A3F80(Vector3* dst, const Vector3* src, int face)
{
    switch (face)
    {
    case 0:
        dst->x = src->z;
        dst->z = -src->x;
        break;
    case 1:
        dst->x = -src->z;
        dst->z = src->x;
        break;
    case 2:
        dst->x = -src->x;
        dst->y = src->z;
        dst->z = src->y;
        break;
    case 3:
        dst->x = src->x;
        dst->y = -src->z;
        dst->z = src->y;
        break;
    case 4:
        break;
    case 5:
        dst->x = -src->x;
        dst->z = -src->z;
        break;
    default:
        __assume(0);
    }
}
