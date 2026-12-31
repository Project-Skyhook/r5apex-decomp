#include "game/shared/collision_transform.h"

using namespace CollisionTransform;

// @decomp va=0x140b37fc0 symbol=CColProp_LocalToWorld status=cleaned name=CCollisionProperty::CollisionToWorldSpace subsys=particles
extern "C" DECOMP_NOINLINE Vector* CColProp_LocalToWorld(const CollisionProperty* prop, const Vector* localPt, Vector* outWorld)
{
    if (!CheckEntKindGL1(prop))
    {
        Entity* ent = prop->entity;
        u32 flags = ent->flags;
        if (static_cast<u8>(flags >> 11) & 1)
            UpdateAbsPosition_140D00790(ent);
        outWorld->x = ent->origin.x + localPt->x;
        outWorld->y = ent->origin.y + localPt->y;
        outWorld->z = ent->origin.z + localPt->z;
    }
    else
    {
        matrix3x4_t tmp;
        const matrix3x4_t* transform = GetEntityXform_140B72D70(prop, &tmp);
        const auto& m = transform->m_flMatVal;
        outWorld->x = (m[0][1] * localPt->y + localPt->x * m[0][0]) + m[0][2] * localPt->z + m[0][3];
        outWorld->y = (m[1][1] * localPt->y + m[1][0] * localPt->x) + m[1][2] * localPt->z + m[1][3];
        outWorld->z = (m[2][1] * localPt->y + m[2][0] * localPt->x) + m[2][2] * localPt->z + m[2][3];
    }
    return outWorld;
}
