// Server AI select schedule for condition10, select target schedule, select schedule after pair, and related helpers.
#include "tier0/platform.h"

namespace
{
struct Schedule
{
    int id;
};
struct ScheduleState
{
    byte base[0x5978];
    Schedule* ideal;
    Schedule* current;
    byte state[0x5a34 - 0x5988];
    unsigned conditions[3];
    byte pad[0x5cd8 - 0x5a40];
    unsigned flags;
    byte reserved[0x65f0 - 0x5cdc];
    void* target;
};
}

extern "C" const char* g_AI_ScheduleNames[];

static FORCEINLINE const char* ScheduleName(int id)
{
    if (id == -1)
        return "<<null>>";
    return g_AI_ScheduleNames[id];
}

// @decomp va=0x140ed9240 symbol=SelectScheduleForCondition10 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectScheduleForCondition10(ScheduleState* self)
{
    if (static_cast<byte>(self->conditions[0] >> 10) & 1)
    {
        self->flags |= 2;
        return 15;
    }
    return 0;
}

// @decomp va=0x140ed9680 symbol=SelectTargetSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectTargetSchedule(ScheduleState* self)
{
    if ((static_cast<byte>(self->conditions[1] >> 21) & 1) && self->target)
        return 33;
    return 0;
}

// @decomp va=0x140eda910 symbol=SelectScheduleAfterPair status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectScheduleAfterPair(ScheduleState* self)
{
    if (self->current && static_cast<unsigned>(self->current->id) - 47 <= 1)
        return 45;
    return 0;
}

// @decomp va=0x140ef8e70 symbol=GetIdealScheduleName status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* GetIdealScheduleName(ScheduleState* self)
{
    if (self->ideal)
        return ScheduleName(self->ideal->id);
    return "SCHED_NONE";
}

// @decomp va=0x140ef8eb0 symbol=GetCurrentScheduleName status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* GetCurrentScheduleName(ScheduleState* self)
{
    if (self->current)
        return ScheduleName(self->current->id);
    return "SCHED_NONE";
}
