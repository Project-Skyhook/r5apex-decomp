// Server AI get barrel position.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin, angles;
    byte pad3[0x63fd - 0x468];
    bool crouching;
};
extern "C" void CalculateAbsPosition_140D00790(NPC*);
extern "C" void GetBarrelOffset_140EBC790(NPC*, bool, Vector*);
extern "C" void AngleMatrix_14042CFC0(Vector*, Matrix*);

__forceinline void Update(NPC* npc)
{
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalculateAbsPosition_140D00790(npc);
}

__forceinline float TransformRow(const Vector& v, const float* row)
{
    return v.x*row[0] + v.y*row[1] + v.z*row[2] + row[3];
}
}

// @decomp va=0x140ebc630 symbol=GetBarrelPosition_140EBC630 status=cleaned name=GetBarrelPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetBarrelPosition_140EBC630(NPC* npc, Vector* __restrict result)
{
    Vector offset;
    GetBarrelOffset_140EBC790(npc, npc->crouching, &offset);
    Update(npc);
    Matrix matrix;
    AngleMatrix_14042CFC0(&npc->angles, &matrix);
    float x = TransformRow(offset, matrix.m[0]);
    float y = TransformRow(offset, matrix.m[1]);
    float z = TransformRow(offset, matrix.m[2]);
    Update(npc);
    result->x = x + npc->origin.x;
    result->y = y + npc->origin.y;
    result->z = z + npc->origin.z;
    return result;
}
