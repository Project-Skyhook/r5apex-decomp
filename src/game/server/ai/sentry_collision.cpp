// @decomp-flags /fp:precise
#include "game/shared/entity_collision_filter.h"

using namespace EntityCollision;

// @decomp va=0x14103cb50 size=253 symbol=Sentry_ShouldCollide_14103CB50 status=cleaned name=CNPC_SentryTurret::ShouldCollide subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Sentry_ShouldCollide_14103CB50(CollideEnt* self, CollideEnt* other, s32 group, u32 contentsMask)
{
    return ShouldCollide<true>(self, other, group, contentsMask);
}
