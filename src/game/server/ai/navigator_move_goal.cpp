#include "tier0/platform.h"

namespace
{
struct MoveGoal;
struct Behavior
{
    struct Methods
    {
        void* reserved[2];
        bool (*OverrideMove)(Behavior*, MoveGoal*, float, int*);
    }* methods;
};
struct Actor
{
    byte reserved[0x5960];
    Behavior behavior;
};
struct NavigatorSecondary { void* methods; };

struct Navigator
{
    void* methods;
    Actor* actor;
    NavigatorSecondary secondary;
};
struct MoveGoal
{
    byte pad[0x28];
    float tolerance;
    byte tail[0x40 - 0x2c];
    unsigned flags;
    byte reserved[0x58 - 0x44];
    byte position[12];
};
extern "C" bool ValidateMoveGoal_140F13D20(Navigator*, const void*);
}

// @decomp va=0x140f13cb0 size=112 symbol=OverrideMoveGoal_140F13CB0 status=cleaned name=CAI_Navigator::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool OverrideMoveGoal_140F13CB0(NavigatorSecondary* secondary, MoveGoal* goal, float tolerance, int* result)
{
    auto* navigator = reinterpret_cast<Navigator*>(reinterpret_cast<uintptr_t>(secondary) - offsetof(Navigator, secondary));
    constexpr size_t actorDistance = offsetof(Navigator, secondary) - offsetof(Navigator, actor);
    auto* actor = *reinterpret_cast<Actor**>(reinterpret_cast<uintptr_t>(secondary) - actorDistance);
    Behavior* behavior = &actor->behavior;
    if (behavior->methods->OverrideMove(behavior, goal, tolerance, result))
        return true;
    if (ValidateMoveGoal_140F13D20(navigator, &goal->position))
    {
        *result = 0;
        goal->flags |= 2;
        goal->tolerance = tolerance;
        return true;
    }
    return false;
}
