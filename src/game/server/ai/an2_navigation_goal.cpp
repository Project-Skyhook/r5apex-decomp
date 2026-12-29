// Server AI select navigation goal schedule.
#include "tier0/platform.h"

namespace
{
struct Navigator
{
    byte pad[0x18];
    unsigned mode;
};
struct NavigationQuery
{
    byte pad[0x30];
    void* query;
};
struct NPC
{
    byte base[0x5a34];
    volatile unsigned conditions;
    byte navState[0x5c28 - 0x5a38];
    Navigator* navigator;
    byte pad[8];
    NavigationQuery* navigationQuery;
    byte goalState[0x5d70 - 0x5c40];
    void* goal;
    byte timedState[0x5db8 - 0x5d78];
    volatile float deadline;
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Globals* g_AI_NavigationGlobals;

// @decomp va=0x140edb090 symbol=SelectNavigationGoalSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNavigationGoalSchedule(NPC* self)
{
    if (static_cast<byte>(self->conditions >> 27) & 1)
    {
        self->deadline = g_AI_NavigationGlobals->time + 10.0f;
        const unsigned conditions = self->conditions;
        if (!(static_cast<byte>(conditions >> 25) & 1) &&
            (static_cast<byte>(conditions >> 6) & 1) &&
            self->goal && self->navigationQuery->query && ((1u << self->navigator->mode) & 0xe1))
        {
            return 66;
        }
    }
    return 0;
}
