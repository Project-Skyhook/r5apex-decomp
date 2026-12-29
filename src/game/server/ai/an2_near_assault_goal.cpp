// Server AI is near assault goal.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Position
{
    float x, y, z;
};
struct NPC
{
    byte base[0x230];
    unsigned positionFlags;
    byte state[0x450 - 0x234];
    Position position;
    byte navigationState[0x5b40 - 0x45c];
    int navigationIndex;
};
struct AssaultBehavior
{
    byte base[8];
    NPC* owner;
    byte goalState[0xb2 - 0x10];
    bool ignoreProximity;
};
struct NavigationEntry
{
    byte base[0x15ac];
    float proximity;
    byte tail[0x1e10 - 0x15b0];
};
}

extern NavigationEntry* g_navigationEntries;
extern "C" void RefreshNPCPosition_140D00790(NPC*);
extern "C" const Position* GetAssaultGoalPosition_140EE0210(AssaultBehavior*);

// @decomp va=0x140ee1040 symbol=IsNearAssaultGoal status=cleaned name=IsNearAssaultGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsNearAssaultGoal(AssaultBehavior* self)
{
    NPC* owner = self->owner;
    const float proximity = g_navigationEntries[owner->navigationIndex].proximity;
    if (!self->ignoreProximity)
    {
        if (static_cast<byte>(owner->positionFlags >> 11) & 1)
            RefreshNPCPosition_140D00790(owner);
        const Position* goal = GetAssaultGoalPosition_140EE0210(self);
        const float limitSquared = proximity * proximity;
        const float x = goal->x - owner->position.x;
        const float y = goal->y - owner->position.y;
        float distanceSquared = x * x;
        distanceSquared += y * y;
        if (limitSquared > distanceSquared)
            return true;
    }
    return false;
}




