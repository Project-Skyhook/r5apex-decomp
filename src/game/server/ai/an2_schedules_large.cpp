// Server AI select schedule, select fail schedule, and request schedule.
#include "tier0/platform.h"

namespace
{
struct Task
{
    int id;
    float data;
};
struct Schedule
{
    int id;
    unsigned interrupts[4];
    int count;
    Task tasks[20];
};
static_assert(sizeof(Schedule) == 0xb8, "Schedule size");

struct Selection
{
    void* selector;
    int schedule;
};

struct NPC
{
    struct Methods
    {
        void* slots[399];
        int (*SelectFail)(NPC*, int, int, void*);
        int (*Translate)(NPC*, int);
    }* methods;
    byte pad0[0x5978];
    Schedule* current;
    int requested;
    int reserved;
    int task;
    byte pad1[12];
    int failure;
    int pad2;
    void* failureData;
    byte pad3[0x5a6c - 0x59b0];
    int state;
    byte pad4[0x6430 - 0x5a70];
    int selectorIndex;
    byte pad5[0x6458 - 0x6434];
    void* selector;
};

extern "C" Schedule g_Schedules_165C4EF30[];
extern "C" void** g_Selectors_165C54E00;
extern "C" void* g_ScheduleMap_165DB0270;
extern "C" int FindSchedule_140C95E10(void*, const char*);
extern "C" int SelectByState_140EDC5B0(NPC*);
extern "C" void SelectByRule_140EDCD10(NPC*, Selection*, void*);
}

// @decomp va=0x140ec7b10 symbol=SelectSchedule_140EC7B10 status=cleaned name=SelectSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Schedule* SelectSchedule_140EC7B10(NPC* npc)
{
    npc->selector = nullptr;
    int id;
    if (npc->state >= 4 && npc->state <= 7)
        id = SelectByState_140EDC5B0(npc);
    else if (npc->selectorIndex == -1)
        id = 77;
    else
    {
        Selection selection;
        SelectByRule_140EDCD10(npc, &selection, g_Selectors_165C54E00[npc->selectorIndex]);
        npc->selector = selection.selector;
        id = selection.schedule;
    }
    return &g_Schedules_165C4EF30[npc->methods->Translate(npc, id)];
}

// @decomp va=0x140ec7ba0 symbol=SelectFailSchedule_140EC7BA0 status=cleaned name=SelectFailSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Schedule* SelectFailSchedule_140EC7BA0(NPC* npc)
{
    Task* task = nullptr;
    if (npc->current && npc->task >= 0 && npc->task < npc->current->count)
        task = &npc->current->tasks[npc->task];
    int id = npc->methods->SelectFail(npc, npc->failure, task ? task->id : 0, npc->failureData);
    if (!id)
        return nullptr;
    return &g_Schedules_165C4EF30[npc->methods->Translate(npc, id)];
}

// @decomp va=0x140ec11d0 symbol=RequestSchedule_140EC11D0 status=cleaned name=RequestSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RequestSchedule_140EC11D0(NPC* npc, const char* name)
{
    if (!name || !*name)
    {
        npc->requested = 0;
        return;
    }
    int id = FindSchedule_140C95E10(g_ScheduleMap_165DB0270, name);
    if (id != -1)
    {
        Schedule* schedule = &g_Schedules_165C4EF30[id];
        if (schedule)
            npc->requested = schedule->id;
    }
}
