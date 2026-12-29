// Server AI: computes an NPC transform relative to its ground entity.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    __forceinline void Assign(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x45c - 0x234];
    Vector angles;
    byte pad3[0x5a50 - 0x468];
    unsigned movingGround;
    Vector localPosition, localAngles;
};
struct Platform
{
    byte pad[0x1470];
    float transform[3][4];
};
struct Entry
{
    Platform* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" void CalculateAbsPosition_140D00790(NPC*);
extern "C" void UpdateTransform_140C1BFC0(Platform*);
extern "C" Vector* WorldToLocal_140C1C150(Vector*, Platform*, const Vector*);
extern "C" void TransformAngles_14042B350(Vector*, const Vector*, const float (*)[4]);

__forceinline Platform* Ground(unsigned handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[u16(handle)];
        return entry.serial == (handle >> 16) ? entry.entity : nullptr;
    }
    return nullptr;
}
}

// @decomp va=0x140e8ffc0 symbol=GroundRelativeTransform_140E8FFC0 status=cleaned name=GroundRelativeTransform subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GroundRelativeTransform_140E8FFC0(NPC* npc, const Vector& pos, const Vector& angles,
    Vector& localPos, Vector& localAngles)
{
    Platform* ground = Ground(npc->movingGround);
    if (ground)
    {
        struct { Vector rot; float pad; Vector temp; } local;
        localPos.Assign(*WorldToLocal_140C1C150(&local.temp, ground, &pos));
        local.rot.Assign(angles);
        UpdateTransform_140C1BFC0(ground);
        TransformAngles_14042B350(&local.temp, &local.rot, ground->transform);
        localAngles.Assign(local.temp);
    }
    else
    {
        localPos.Assign(pos);
        localAngles.Assign(angles);
    }
}
