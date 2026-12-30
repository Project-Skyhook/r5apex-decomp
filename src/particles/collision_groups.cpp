#include "game/shared/collision_group_update.h"

using Collision = CollisionState<0x2F>;
extern "C" DirtyList g_Dirty_14234C4A0;

// @decomp va=0x140b74ff0 symbol=UpdateCollisionGroup_140B74FF0 status=cleaned name=sub_140b74ff0 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateCollisionGroup_140B74FF0(Collision* self, u16 mask)
{
    UpdateGroup(g_Dirty_14234C4A0, self, mask);
}
