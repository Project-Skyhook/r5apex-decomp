#include "game/shared/collision_group_update.h"

using Collision = CollisionState<0x36>;
extern "C" DirtyList g_Dirty_1422EA3E0;

// @decomp va=0x1407f15d0 symbol=UpdateCollisionGroup_1407F15D0 status=cleaned name=sub_1407f15d0 subsys=animation
extern "C" DECOMP_NOINLINE void UpdateCollisionGroup_1407F15D0(Collision* self, u16 mask)
{
    UpdateGroup(g_Dirty_1422EA3E0, self, mask);
}
