#include "mathlib/vmatrix.h"
#include <intrin.h>

namespace
{
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte pad234[0x400 - 0x234];
    matrix3x4_t transform;
    byte pad430[0x20];
    Vector origin;
};

struct CollisionProperty
{
    byte pad[8];
    Entity* entity;
    byte pad10[0x18];
    u32 flags;
    u8 kind;
};

extern "C" bool CheckEntKindGL1(const CollisionProperty*);
extern "C" void UpdateAbsPosition_140D00790(Entity*);

static FORCEINLINE Entity* GetEntity(const CollisionProperty* self)
{
    Entity* entity = self->entity;
    bool dirty = ((entity->flags >> 11) & 1) != 0;
    if (dirty)
        UpdateAbsPosition_140D00790(entity);
    return entity;
}
}

// @decomp va=0x140b72d70 symbol=GetEntityXform_140B72D70 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE const matrix3x4_t* GetEntityXform_140B72D70(const CollisionProperty* self, matrix3x4_t* out)
{
    if (CheckEntKindGL1(self))
        return &GetEntity(self)->transform;
    if (self->kind == 10 && (self->flags & 0xc) == 0xc)
        return &GetEntity(self)->transform;

    u64* q = reinterpret_cast<u64*>(out);
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
    out->m_flMatVal[0][0] = 1.0f;
    out->m_flMatVal[1][1] = 1.0f;
    out->m_flMatVal[2][2] = 1.0f;
    const Vector& origin = GetEntity(self)->origin;
    out->m_flMatVal[0][3] = origin.x;
    out->m_flMatVal[1][3] = origin.y;
    out->m_flMatVal[2][3] = origin.z;
    return out;
}
