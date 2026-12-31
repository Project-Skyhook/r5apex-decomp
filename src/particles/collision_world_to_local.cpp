#include "game/shared/collision_transform.h"
#include "tier0/pointer_bits.h"

using namespace CollisionTransform;

// @decomp va=0x140b380f0 symbol=CColProp_WorldToLocal_140B380F0 status=cleaned name=CCollisionProperty::WorldToCollisionSpace subsys=particles
extern "C" DECOMP_NOINLINE Vector* CColProp_WorldToLocal_140B380F0(const CollisionProperty* self, const Vector* in, Vector* out)
{
    if (!CheckEntKindGL1(self))
    {
        Entity* ent = self->entity;
        u32 flags = ent->flags;
        if (static_cast<u8>(flags >> 11) & 1)
            UpdateAbsPosition_140D00790(ent);
        out->x = in->x - ent->origin.x;
        out->y = in->y - ent->origin.y;
        out->z = in->z - ent->origin.z;
    }
    else
    {
        matrix3x4_t mat;
        const auto* inRef = PointerOps::ThroughSimd(in);
        const matrix3x4_t* p = GetEntityXform_140B72D70(self, &mat);
        const float dx = in->x - p->m_flMatVal[0][3];
        const float dy = inRef->y - p->m_flMatVal[1][3];
        const float dz = in->z - p->m_flMatVal[2][3];
        out->x = dx * p->m_flMatVal[0][0] + dy * PointerOps::ThroughSimd(p)->m_flMatVal[1][0] + dz * p->m_flMatVal[2][0];
        out->y = dx * PointerOps::ThroughSimd(p)->m_flMatVal[0][1] + dy * p->m_flMatVal[1][1] + dz * p->m_flMatVal[2][1];
        out->z = dx * PointerOps::ThroughCarry(p)->m_flMatVal[0][2] + dy * p->m_flMatVal[1][2] + dz * p->m_flMatVal[2][2];
    }
    return out;
}
