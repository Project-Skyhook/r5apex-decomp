// Server AI jump behavior check helper.
#include "tier0/platform.h"

namespace NavigationQueries
{
struct Vector;
struct Entity;
}
extern "C" bool AI_CheckJumpLimits_140EC3870(NavigationQueries::Entity*, const NavigationQueries::Vector&,
    const NavigationQueries::Vector&, const NavigationQueries::Vector&, float, float, float);

namespace JumpBehavior
{
using NavigationQueries::Vector;
struct Behavior;
using Test = bool (*)(Behavior*, const Vector&, const Vector&, const Vector&, float, float, float);
struct Behavior { Test* methods; };
struct NPC { byte base[0x5a10]; Behavior** behaviors; byte pad[16]; int count; };
}
using namespace JumpBehavior;

// @decomp va=0x140ede660 symbol=AI_CheckJumpBehaviors_140EDE660 status=cleaned name=AI_CheckJumpBehaviors subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckJumpBehaviors_140EDE660(NPC* self, const Vector& start, const Vector& apex,
    const Vector& end, float rise, float drop, float distance)
{
    bool allowed = AI_CheckJumpLimits_140EC3870(reinterpret_cast<NavigationQueries::Entity*>(self),
        start, apex, end, rise, drop, distance);
    for (int i = 0; i < self->count; ++i)
    {
        auto behavior = self->behaviors[i];
        bool result = behavior->methods[22](behavior, start, apex, end, rise, drop, distance);
        if (result != allowed)
            return result;
    }
    return allowed;
}
