// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from an2_follow_parameters.cpp ---
namespace src_u0 {
// Server AI CAI_FollowBehavior helper: get follow parameters.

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
} // namespace src_u0

// --- Merged from an2_goal_selection.cpp ---
namespace src_u1 {
// Server AI select enemy goal schedule and set follow goal entity.

namespace
{
struct Entity;
struct Vector
{
    float x, y, z;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* more[298];
        const Vector& (*GetGoal)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions[2];
    byte followState[0x5e88 - 0x5a3c];
    Entity* goal;
};
struct FollowBehavior
{
    void* methods;
    NPC* owner;
    byte base[0xe4 - 16];
    unsigned cachedGoal;
};
}
extern "C" bool CheckEnemyGoal_140CB5D20(NPC*, const Vector&);
extern "C" bool RegisterFollowGoal_140EFD750(Entity*, NPC*);
extern "C" void UnregisterFollowGoal_140EFD7E0(Entity*, float);
extern "C" void ClearFollowGoal_140E80FA0(unsigned*);

// @decomp va=0x140ed91e0 symbol=SelectEnemyGoalSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectEnemyGoalSchedule(NPC* self)
{
    if (((static_cast<byte>(self->conditions[0] >> 10) & 1) ||
         (static_cast<byte>(self->conditions[1] >> 15) & 1)) &&
        self->methods->GetEnemy(self) &&
        CheckEnemyGoal_140CB5D20(self, self->methods->GetGoal(self)))
        return 13;
    return 0;
}

// @decomp va=0x140ee41c0 symbol=SetFollowGoalEntity status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetFollowGoalEntity(FollowBehavior* self, Entity* goal)
{
    if (goal)
    {
        NPC* npc = self->owner;
        Entity* oldGoal = npc->goal;
        if (oldGoal != goal)
        {
            if (oldGoal)
            {
                UnregisterFollowGoal_140EFD7E0(oldGoal, 0.0f);
                npc = self->owner;
            }

            const bool accepted = RegisterFollowGoal_140EFD750(goal, npc);
            if (!accepted)
            {
                self->owner->goal = nullptr;
                return ClearFollowGoal_140E80FA0(&self->cachedGoal);
            }
            self->owner->goal = goal;
        }
    }
}
} // namespace src_u1
