// Server AI: updates tracked range state across squad members.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Agent
{
    byte pad[0x5b40];
    int slot;
};
struct SquadMember
{
    byte pad[0x10d8];
    int squad;
    byte tail[0x1e10 - 0x10dc];
};
struct Squad
{
    byte pad[0x424];
    int primaryRange;
    int secondaryRange;
    byte tail[0x488 - 0x42c];
};
struct Navigation
{
    void* methods;
    Agent* owner;
    byte pad[0x114 - 0x10];
    int range;
};
extern "C" SquadMember* g_squadMembers_165E4B850;
extern "C" Squad g_squads_165DAD810[];
}

// @decomp va=0x140f2f960 symbol=UpdateSquadRange_140F2F960 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateSquadRange_140F2F960(Navigation* navigation, bool primary)
{
    int squad = g_squadMembers_165E4B850[navigation->owner->slot].squad;
    if (primary)
    {
        if (squad == -1)
            navigation->range = 0;
        else
            navigation->range = g_squads_165DAD810[squad].primaryRange;
    }
    else
    {
        if (squad == -1)
            navigation->range = 0;
        else
            navigation->range = g_squads_165DAD810[squad].secondaryRange;
    }
}
