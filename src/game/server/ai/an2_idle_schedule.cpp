// Server AI select schedule idle.
#include "tier0/platform.h"

namespace
{
struct Path
{
    byte base[0xf8];
    int length;
};
struct Navigator
{
    byte base[0x40];
    Path* path;
};
struct NPC
{
    byte base[0x5988];
    int defaultSchedule;
    byte navState[0x5c28 - 0x598c];
    Navigator* navigator;
};
}
extern "C" int SelectSchedule_ReactToSound_140EDBD10(NPC*);
extern "C" bool ShouldPostponeIdle_140EC36E0(NPC*);

// @decomp va=0x140edbeb0 symbol=SelectSchedule_Idle_140EDBEB0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_Idle_140EDBEB0(NPC* self)
{
    const int reaction = SelectSchedule_ReactToSound_140EDBD10(self);
    if (reaction)
        return reaction;
    if (self->navigator->path->length)
        return 2;
    const int schedule = self->defaultSchedule;
    if (schedule)
        return schedule;
    return ShouldPostponeIdle_140EC36E0(self) ? 3 : 1;
}
