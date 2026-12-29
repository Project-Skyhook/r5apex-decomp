// Server AI can use navigation transition.
#include "tier0/platform.h"

namespace
{
struct Schedule
{
    int identifier;
};
struct NPC
{
    byte base[0x5980];
    Schedule* schedule;
    byte state[0x5bfc - 0x5988];
    unsigned flags;
    byte transitionState[0x5f30 - 0x5c00];
    void* transition;
};
}

// @decomp va=0x140ec09c0 symbol=CanUseNavigationTransition status=cleaned name=CanUseNavigationTransition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanUseNavigationTransition(const NPC* self)
{
    if (!(self->flags & 0x2000000))
        return false;
    if (!self->transition)
        return false;
    if (self->schedule && self->schedule->identifier == 103)
        return false;
    return true;
}
