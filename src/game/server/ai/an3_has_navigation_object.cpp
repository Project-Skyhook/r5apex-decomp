// Server AI has navigation object.
#include "tier0/platform.h"

namespace
{
struct Actor
{
    byte pad[0x5bf8];
    unsigned capabilities;
    byte tail[0x63f3 - 0x5bfc];
    bool enabled;
};
struct Navigation
{
    void* methods;
    Actor* actor;
};
extern "C" void* FindNavigationObject_140B54880(Actor*);

}

// @decomp va=0x140f0b530 symbol=HasNavigationObject_140F0B530 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasNavigationObject_140F0B530(Navigation* navigation)
{
    Actor* actor = navigation->actor;
    if (!(actor->capabilities & 0x1800))
        return false;
    if (!actor->enabled)
        return false;
    return FindNavigationObject_140B54880(actor) != nullptr;
}
