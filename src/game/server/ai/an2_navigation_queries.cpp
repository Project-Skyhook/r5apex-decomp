// Server AI select and set schedule, select timed navigation schedule, and init navigation bounds.
#include "tier0/platform.h"

namespace
{
struct Schedule
{
    byte pad[0xb8];
};
struct Navigator
{
    byte pad[0x158];
    byte flags;
};
struct NPC
{
    struct Methods
    {
        void* slots[400];
        int (*SelectSchedule)(NPC*);
    }* methods;
    byte base[0x59d4 - 8];
    float deadline;
    byte state[0x5a3c - 0x59d8];
    unsigned conditionWord;
    byte pad[0x5c28 - 0x5a40];
    Navigator* navigator;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
struct Vector
{
    float x, y, z;
};
struct NavigationBounds
{
    unsigned entity;
    unsigned flags;
    Vector minimum;
};
}

extern "C" Globals* g_AI_Globals;
extern "C" Schedule g_AI_Schedules[];
extern "C" const Vector g_InvalidNavigationPoint;
extern "C" void SetSchedule_140EC7720(NPC*, Schedule*);

// @decomp va=0x140ec76e0 symbol=SelectAndSetSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SelectAndSetSchedule(NPC* self)
{
    Schedule* schedule = &g_AI_Schedules[self->methods->SelectSchedule(self)];
    if (schedule)
    {
        SetSchedule_140EC7720(self, schedule);
        return true;
    }
    return false;
}

// @decomp va=0x140edc560 symbol=SelectTimedNavigationSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectTimedNavigationSchedule(NPC* self)
{
    if (!(self->navigator->flags & 1) && (static_cast<byte>(self->conditionWord >> 7) & 1))
    {
        self->deadline = g_AI_Globals->time + 25.0f;
        return 102;
    }
    return 0;
}

// @decomp va=0x140ec12e0 symbol=InitNavigationBounds status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NavigationBounds* InitNavigationBounds(NavigationBounds* self)
{
    self->entity = 0;
    self->flags = 0;
    self->minimum.x = g_InvalidNavigationPoint.x;
    self->minimum.y = g_InvalidNavigationPoint.y;
    self->minimum.z = g_InvalidNavigationPoint.z;
    return self;
}
