// @decomp-flags /d2SSAOptimizer-
#include "game/shared/collision_world_bounds.h"

extern "C" void TransformBounds_14028F080(const void* xform, __m128* outMins, __m128* outMaxs);
extern "C" bool IsRotated_1407F16F0(void* self);
extern "C" void UpdateAbsPosition_14061F810(void* entity);

namespace
{
struct CollisionEntity
{
    void** methods;
    u8 pad[0x870 - 8];
    u8 m_rgflCoordinateFrame[0x50];
};

using CollisionProperty = CollisionBounds::CollisionProperty<CollisionEntity>;
}

// @decomp va=0x1407f0060 symbol=C_CollisionProperty_WorldSpaceAABB status=cleaned name=C_CollisionProperty::WorldSpaceAABB subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_WorldSpaceAABB(CollisionProperty* self, __m128* bounds)
{
    CollisionBounds::LoadLocalBounds(self, bounds);
    bool isRotated = IsRotated_1407F16F0(self);
    CollisionEntity* ent = self->m_pOuter;
    if (isRotated)
    {
        UpdateAbsPosition_14061F810(ent);
        TransformBounds_14028F080(ent->m_rgflCoordinateFrame, &bounds[0], &bounds[1]);
    }
    else
    {
        using Origin = const Vector& (*)(CollisionEntity*);
        const Vector& pos = reinterpret_cast<Origin>(ent->methods[8])(ent);
        CollisionBounds::TranslateBounds(bounds, pos);
    }
}
