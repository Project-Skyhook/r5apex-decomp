// @decomp-flags /fp:precise
#include "game/shared/entity_collision_filter.h"

using namespace EntityCollision;

// @decomp va=0x140b3d6e0 size=241 symbol=Entity_ShouldCollide_140B3D6E0 status=cleaned name=shared_vfunc_b3d6e0 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_ShouldCollide_140B3D6E0(CollideEnt* self, CollideEnt* other, s32 group, u32 contentsMask)
{
    return ShouldCollide<false>(self, other, group, contentsMask);
}
