// Server AI can advance navigation path, process navigation task, and select schedule within timed range.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Schedule
{
    int id;
};
struct Path
{
    byte base[0xa8];
    int link;
    byte pad[0xc8 - 0xac];
    bool blocked;
    byte state[0xf8 - 0xc9];
    int length;
};
struct Task
{
    int id;
    float parameter;
};
struct Navigator
{
    byte base[0x18];
    unsigned mode;
    byte pad[0x40 - 0x1c];
    Path* path;
    byte taskState[0x7c - 0x48];
    int deferredTask;
    byte state[0x158 - 0x80];
    unsigned flags;
};
struct NPC
{
    struct Methods
    {
        void* slots[278];
        bool (*ResumeNavigation)(NPC*);
        void* more[123];
        void (*StartTask)(NPC*, const Task&);
    }* methods;
    byte base[0x5980 - 8];
    Schedule* schedule;
    byte navState[0x5b2c - 0x5988];
    bool rangeScheduleEnabled;
    byte settingState[0x5b40 - 0x5b2d];
    int settings;
    byte rangeState[0x5ba0 - 0x5b44];
    float distance;
    byte pad[0x5c28 - 0x5ba4];
    Navigator* navigator;
    byte taskState[0x5e02 - 0x5c30];
    bool pathBlocked;
    byte misc[0x63fc - 0x5e03];
    bool allowSchedule40;
};
struct Settings
{
    byte pad[0xbe4];
    float minDistance, maxDistance;
    byte reserved[0x1e10 - 0xbec];
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Settings* g_AI_PathSettings;
extern "C" Globals* g_AI_PathGlobals;
extern "C" float GetLastRangeTime_140EA47B0(NPC*);
extern "C" void UpdateNavigation_140EC6810(NPC*);
extern "C" byte RunNavigation_140EC7030(NPC*);

// @decomp va=0x140ec65b0 symbol=CanAdvanceNavigationPath status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanAdvanceNavigationPath(NPC* self)
{
    Navigator* navigator = self->navigator;
    Path* path = navigator->path;
    const unsigned mode = navigator->mode;
    if (!path->blocked && path->length && mode != 5 && mode != 6 && mode != 7 &&
        !(navigator->flags & 0x100) && !self->pathBlocked && path->link == -1)
    {
        if (self->allowSchedule40 || !self->schedule || self->schedule->id != 40)
            return true;
    }
    return false;
}

// @decomp va=0x140ec6520 symbol=ProcessNavigationTask status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ProcessNavigationTask(NPC* self)
{
    const int deferredTask = self->navigator->deferredTask;
    if (deferredTask == 1)
    {
        if (self->methods->ResumeNavigation(self))
            self->navigator->deferredTask = 0;
        return true;
    }
    if (deferredTask == 2)
    {
        const Task task = {104, 0.0f};
        self->methods->StartTask(self, task);
        return true;
    }
    UpdateNavigation_140EC6810(self);
    return RunNavigation_140EC7030(self) != 0;
}

// @decomp va=0x140eda1a0 symbol=SelectScheduleWithinTimedRange status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectScheduleWithinTimedRange(NPC* self)
{
    if (!self->rangeScheduleEnabled)
        return 0;
    const Settings& settings = g_AI_PathSettings[self->settings];
    const float distance = self->distance;
    if (distance > settings.maxDistance)
        return 0;
    if (settings.minDistance > distance)
    {
        const Globals* globals = g_AI_PathGlobals;
        const float last = GetLastRangeTime_140EA47B0(self);
        if (0.5f > globals->time - last)
            return 0;
    }
    return 55;
}
