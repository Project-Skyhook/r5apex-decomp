#include "mathlib/vmatrix.h"

namespace
{
struct HitboxBounds
{
    int bone;
    int group;
    Vector mins;
    Vector maxs;
    byte reserved[0x2c - 0x20];
};
}

// @decomp va=0x140b41fc0 symbol=TransformHitboxCenter_140B41FC0 status=cleaned name=TransformHitboxCenter subsys=particles
extern "C" DECOMP_NOINLINE void TransformHitboxCenter_140B41FC0(const HitboxBounds* bounds, const matrix3x4_t* matrix,
                                                             float scale, Vector* out)
{
    const float s = scale * 0.5f;
    const float minX = bounds->mins.x;
    const float x = (minX + static_cast<const volatile float&>(bounds->maxs.x)) * s;
    const float y = (bounds->mins.y + bounds->maxs.y) * s;
    const float z = (bounds->mins.z + bounds->maxs.z) * s;
    const auto& m = matrix->m_flMatVal;
    out->x = x * m[0][0] + y * m[0][1] + z * m[0][2] + m[0][3];
    out->y = x * m[1][0] + y * m[1][1] + z * m[1][2] + m[1][3];
    out->z = x * m[2][0] + y * m[2][1] + z * m[2][2] + m[2][3];
}
