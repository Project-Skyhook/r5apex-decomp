// Server AI CAI_FollowBehavior helper: get follow parameters.
#include "tier0/platform.h"

namespace
{
struct Position
{
    float x, y, z;
};
struct Goal
{
    byte base[0x554];
    Position position;
};
struct NPC
{
    byte base[0x5e88];
    Goal* goal;
};
struct FollowBehavior
{
    byte base[8];
    NPC* owner;
    byte state[0x58 - 0x10];
    Position position;
    byte movementState[0x134 - 0x64];
    float range;
};
struct FollowParameters
{
    byte base[0x18];
    Position position;
    float range;
};
}

// @decomp va=0x140ee80f0 symbol=GetFollowParameters status=cleaned name=CAI_FollowBehavior::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GetFollowParameters(const FollowBehavior* self, FollowParameters* parameters)
{
    const Goal* goal = self->owner->goal;
    parameters->position.x = (goal ? goal->position : self->position).x;
    parameters->position.y = (goal ? goal->position : self->position).y;
    parameters->position.z = (goal ? goal->position : self->position).z;
    parameters->range = self->range;
}
