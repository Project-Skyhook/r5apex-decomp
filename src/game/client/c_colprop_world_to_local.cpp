#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Vector { float x, y, z; };
struct matrix3x4_t { float m_flMatVal[3][4]; };
struct Entity
{
    struct Vtbl
    {
        void* pad[0x40 / 8];
        const Vector* (*GetAbsOrigin)(Entity*);
    }* vtbl;
};
struct CollisionProperty
{
    u8 pad0[8];
    Entity* entity;
};
extern "C" bool CheckEntKindGL1_1407F16F0(const CollisionProperty*);
extern "C" const matrix3x4_t* GetEntityXform_1407EF950(const CollisionProperty*, matrix3x4_t*);
}

// @decomp va=0x1407b9cf0 symbol=CColProp_WorldToLocal_1407B9CF0 status=cleaned name=CCollisionProperty::WorldToCollisionSpace subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* CColProp_WorldToLocal_1407B9CF0(const CollisionProperty* self, const Vector* in, Vector* out)
{
    if (!CheckEntKindGL1_1407F16F0(self))
    {
        Entity* ent = self->entity;
        const Vector* origin = ent->vtbl->GetAbsOrigin(ent);
        out->x = in->x - origin->x;
        out->y = in->y - origin->y;
        out->z = in->z - origin->z;
    }
    else
    {
        matrix3x4_t mat;
        const auto* inRef = PointerOps::ThroughSimd(in);
        const matrix3x4_t* p = GetEntityXform_1407EF950(self, &mat);
        const float dx = in->x - p->m_flMatVal[0][3];
        const float dy = inRef->y - p->m_flMatVal[1][3];
        const float dz = in->z - p->m_flMatVal[2][3];
        out->x = dx * p->m_flMatVal[0][0] + dy * PointerOps::ThroughSimd(p)->m_flMatVal[1][0] + dz * p->m_flMatVal[2][0];
        out->y = dx * PointerOps::ThroughSimd(p)->m_flMatVal[0][1] + dy * p->m_flMatVal[1][1] + dz * p->m_flMatVal[2][1];
        out->z = dx * PointerOps::ThroughCarry(p)->m_flMatVal[0][2] + dy * p->m_flMatVal[1][2] + dz * p->m_flMatVal[2][2];
    }
    return out;
}
