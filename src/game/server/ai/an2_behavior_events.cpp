// Server AI can follow without enemy, select path deadline schedule, and update behavior interrupts.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
struct Behavior
{
    struct Methods
    {
        void* slots[20];
        void (*Update)(Behavior*);
    }* methods;
};
struct Navigator
{
    byte base[0x18];
    unsigned mode;
};
struct NavQuery
{
    byte base[0x30];
    void* query;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5a08 - 8];
    Behavior* behavior;
    byte pad[0x5a40 - 0x5a10];
    unsigned interrupts;
    byte navState[0x5c28 - 0x5a44];
    Navigator* navigator;
    byte queryState[8];
    NavQuery* navigationQuery;
    byte timeState[0x5d38 - 0x5c40];
    float interruptUntil;
    byte misc[0x5fdc - 0x5d3c];
    float deadline;
};
struct FollowBehavior
{
    void* methods;
    NPC* owner;
    byte base[0x70 - 0x10];
    float followDistance;
};
struct Globals
{
    byte pad[16];
    float time;
};
struct ConVar
{
    byte base[0x6c];
    int enabled;
};
}
extern "C" Globals* g_AI_ScheduleGlobals;
extern "C" ConVar* g_AI_FollowEnabled;

// @decomp va=0x140ee3cd0 symbol=CanFollowWithoutEnemy status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanFollowWithoutEnemy(FollowBehavior* self)
{
    if (g_AI_FollowEnabled->enabled && !self->owner->methods->GetEnemy(self->owner) && self->followDistance != 0)
        return true;
    return false;
}

// @decomp va=0x140eda7a0 symbol=SelectPathDeadlineSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectPathDeadlineSchedule(NPC* self)
{
    if (self->navigationQuery->query && ((1u << self->navigator->mode) & 0xe1))
        return self->deadline > g_AI_ScheduleGlobals->time ? 0 : 111;
    return 0;
}

// @decomp va=0x140ef3560 symbol=UpdateBehaviorInterrupts status=cleaned name=UpdateBehaviorInterrupts subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateBehaviorInterrupts(NPC* self)
{
    if (self->behavior)
        self->behavior->methods->Update(self->behavior);
    if (self->interruptUntil > g_AI_ScheduleGlobals->time)
    {
        self->interrupts &= ~0x100000u;
        _ReadWriteBarrier();
        self->interrupts &= ~0x200000u;
    }
}
