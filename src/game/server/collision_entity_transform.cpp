#include "game/shared/collision_transform.h"
#include <string.h>

using namespace CollisionTransform;

namespace
{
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

    memset(out, 0, sizeof(*out));
    out->m_flMatVal[0][0] = 1.0f;
    out->m_flMatVal[1][1] = 1.0f;
    out->m_flMatVal[2][2] = 1.0f;
    const Vector& origin = GetEntity(self)->origin;
    out->m_flMatVal[0][3] = origin.x;
    out->m_flMatVal[1][3] = origin.y;
    out->m_flMatVal[2][3] = origin.z;
    return out;
}
