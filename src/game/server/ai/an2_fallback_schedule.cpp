// Server AI get active or fallback schedule.
#include "tier0/platform.h"

namespace
{
struct ScheduleState
{
    byte base[0x64];
    int schedule;
};
struct Navigator
{
    byte base[0x40];
    ScheduleState* state;
};
struct NPC
{
    byte base[0x5a6c];
    int mode;
    byte modeState[0x5ad0 - 0x5a70];
    byte scheduleData[0x5b18 - 0x5ad0];
    int scheduleFlags;
    byte scheduleState[0x5b40 - 0x5b1c];
    int navigationIndex;
    byte navigationState[0x5c28 - 0x5b44];
    Navigator* navigator;
};
struct NavigationEntry
{
    byte base[0x1a4c];
    bool alternate;
    byte tail[0x1e10 - 0x1a4d];
};
}

extern NavigationEntry* g_navigationEntries;
extern "C" int ResolveFallbackSchedule_140B4C6F0(const NPC*, int, const byte*, int);

// @decomp va=0x140ed6560 symbol=GetActiveOrFallbackSchedule status=cleaned name=GetActiveOrFallbackSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetActiveOrFallbackSchedule(const NPC* self)
{
    const int schedule = self->navigator->state->schedule;
    if (schedule == -1)
    {
        const int fallback = self->mode == 1 && g_navigationEntries[self->navigationIndex].alternate ? 10 : 11;
        return ResolveFallbackSchedule_140B4C6F0(self, fallback, self->scheduleData, self->scheduleFlags);
    }
    return schedule;
}
