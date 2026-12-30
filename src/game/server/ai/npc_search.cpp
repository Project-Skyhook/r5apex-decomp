#include "tier0/platform.h"

namespace NPCSearch
{
struct Path
{
    byte params[0xb18];
    int refs;
};

struct Task { int id; float data; };
struct Schedule
{
    byte base[0x14];
    int count;
    Task tasks[1];
};

struct NPC
{
    byte base[0x5980];
    Schedule* schedule;
    byte scheduleState[8];
    int taskIndex;
    byte state[0x5a94 - 0x5994];
    short pathId;
};

extern "C" Path** g_SearchPaths_165C561A8;

// @decomp va=0x140ec3770 symbol=SetSearchPath_140EC3770 status=cleaned name=SetSearchPath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetSearchPath_140EC3770(NPC* self, int pathId)
{
    if (pathId == self->pathId)
        return;
    if (self->pathId != -1)
    {
        --g_SearchPaths_165C561A8[self->pathId]->refs;
        self->pathId = -1;
    }
    self->pathId = static_cast<short>(pathId);
    ++g_SearchPaths_165C561A8[pathId]->refs;
}

// @decomp va=0x140ec37d0 symbol=CheckCurrentTask_140EC37D0 status=cleaned name=CheckCurrentTask subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckCurrentTask_140EC37D0(const NPC* self)
{
    const auto* schedule = self->schedule;
    if (!schedule || self->taskIndex < 0 || self->taskIndex >= schedule->count)
        return false;
    const Task* task = &schedule->tasks[self->taskIndex];
    if (!task)
        return false;
    switch (task->id)
    {
    case 98:
    case 106:
    case 107:
    case 109:
    case 142:
        return true;
    default:
        return false;
    }
}
} // namespace NPCSearch
