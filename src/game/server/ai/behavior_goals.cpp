// Server patrol and follow AI behavior goal helpers.
#include "tier0/platform.h"

namespace BehaviorGoals
{
struct Point { float x, y, z; };
struct Object { void** methods; };
struct Entity { byte state[0x554]; Point origin; };
struct Owner { byte state[0x5e88]; Entity* target; };
struct Behavior
{
    void** methods;
    Owner* owner;
    byte state[40];
    bool active;
    Object* controller;
};
struct Follow : Behavior
{
    byte pad[8];
    unsigned handle;
    int reserved;
    Point point;
    byte state2[0x38];
    bool stopped;
    byte pad2;
    bool waiting;
    byte pad3[45];
    float deadline;
    bool timed;
    byte pad4[71];
    void* link;
    byte pad5[20];
    float distance;
};
}
using namespace BehaviorGoals;

// @decomp va=0x140edec40 symbol=Patrol_ClearActive status=cleaned name=CAI_PatrolBehavior::Patrol_ClearActive subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int Patrol_ClearActive(Behavior* self)
{
    self->active = false;
    return 0;
}

// @decomp va=0x140ee8150 symbol=Follow_CheckGoal status=cleaned name=CAI_FollowBehavior::Follow_CheckGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Follow_CheckGoal(Follow* self, const Point* position)
{
    auto entity = self->owner->target;
    auto point = entity ? &entity->origin : &self->point;
    float radius = self->distance + 0.1f;
    float x = point->x - position->x;
    float y = point->y - position->y;
    float z = point->z - position->z;
    if (x*x + y*y + z*z > radius*radius)
        return false;
    auto ctl = self->controller;
    return reinterpret_cast<bool (*)(Object*, const Point*)>(ctl->methods[1])(ctl, position);
}
