// Server AI schedule, failure schedule, and enemy schedule selection helpers.
namespace AISchedules
{
struct Task { int id; float data; };
struct Schedule
{
    int id;
    char pad[16];
    int count;
    Task tasks[20];
};
struct Behavior { void** methods; char pad[0x30]; bool handled; };
struct NPC
{
    void** methods;
    char pad[0x5980 - 8];
    Schedule* schedule;
    char pad2[8];
    int task;
    char pad3[12];
    int failed;
    char pad4[4];
    void* reason;
    char pad5[0x5a08 - 0x59b0];
    Behavior* behavior;
    char pad6[0x20];
    bool consulted;
    char pad7[3];
    unsigned flags;
    char pad8[0x5a6c - 0x5a38];
    int state;
    char pad9[0x5bfc - 0x5a70];
    unsigned conditions;
    char pad10[0x6430 - 0x5c00];
    int selector;
    char pad11[0x6458 - 0x6434];
    void* context;
};
struct Selection { void* context; int id; };
using Translate = int (*)(NPC*, int);
using SelectFailure = int (*)(NPC*, int, int, void*);
using GetEnemy = NPC* (*)(NPC*);
using Check = bool (*)(NPC*);
extern Schedule schedules_165C4EF30[];
extern void** selectors_165C54E00;
extern int Select_140EDC5B0(NPC*);
extern void Choose_140EDCD10(NPC*, Selection*, void*);
extern int Fail_140EDC780(NPC*, int, int, void*);
extern bool Check_140EA3C50(NPC*);
extern void Reset_140EC8D90(NPC*, float);

static __forceinline Schedule* Lookup(NPC* self, int id)
{
    int index = reinterpret_cast<Translate>(self->methods[400])(self, id);
    return &schedules_165C4EF30[index];
}

static __forceinline void Finish(NPC* self)
{
    if (!self->consulted && self->behavior)
        self->behavior = nullptr;
}
}
using namespace AISchedules;

// @decomp va=0x140ede090 symbol=AI_SelectSchedule_140EDE090 status=cleaned name=AI_SelectSchedule subsys=ai_and_nav
extern "C" __declspec(noinline) Schedule* AI_SelectSchedule_140EDE090(NPC* self)
{
    self->consulted = false;
    self->context = nullptr;
    int id;
    if (self->state >= 4 && self->state <= 7)
        id = Select_140EDC5B0(self);
    else if (self->selector == -1)
        id = 77;
    else
    {
        Selection result;
        Choose_140EDCD10(self, &result, selectors_165C54E00[self->selector]);
        self->context = result.context;
        id = result.id;
    }
    Schedule* schedule = Lookup(self, id);
    Finish(self);
    return schedule;
}

// @decomp va=0x140ede140 symbol=AI_SelectFailSchedule_140EDE140 status=cleaned name=AI_SelectFailSchedule subsys=ai_and_nav
extern "C" __declspec(noinline) Schedule* AI_SelectFailSchedule_140EDE140(NPC* self)
{
    self->consulted = false;
    Schedule* current = self->schedule;
    Task* task = current && self->task >= 0 && self->task < current->count ? &current->tasks[self->task] : nullptr;
    int id = reinterpret_cast<SelectFailure>(self->methods[399])(self, self->failed, task ? task->id : 0, self->reason);
    Schedule* schedule = !id ? nullptr : Lookup(self, id);
    Finish(self);
    return schedule;
}

// @decomp va=0x140ed92e0 symbol=AI_SelectEnemySchedule_140ED92E0 status=cleaned name=AI_SelectEnemySchedule subsys=ai_and_nav
extern "C" __declspec(noinline) int AI_SelectEnemySchedule_140ED92E0(NPC* self)
{
    if (!(self->conditions & 4))
        return 0;
    NPC* enemy = reinterpret_cast<GetEnemy>(self->methods[127])(self);
    if (!enemy || !reinterpret_cast<Check>(enemy->methods[94])(enemy))
        return 0;
    if (self->schedule && self->schedule->id == 32 && !(static_cast<unsigned char>(self->flags >> 13) & 1))
        return 15;
    if (!Check_140EA3C50(self))
        return 0;
    if (reinterpret_cast<Check>(self->methods[412])(self))
        return 52;
    Reset_140EC8D90(self, 0.0f);
    return 32;
}

// @decomp va=0x140ef4180 symbol=AI_CombatantFailSchedule_140EF4180 status=cleaned name=AI_CombatantFailSchedule subsys=ai_and_nav
extern "C" __declspec(noinline) int AI_CombatantFailSchedule_140EF4180(NPC* self, int failed, int task, void* reason)
{
    if (failed == 20)
        return reinterpret_cast<GetEnemy>(self->methods[127])(self) ? 40 : 77;
    self->consulted = true;
    Behavior* behavior = self->behavior;
    if (behavior)
    {
        using TryFail = int (*)(Behavior*, int, int, void*);
        behavior->handled = true;
        int result = reinterpret_cast<TryFail>(behavior->methods[30])(behavior, failed, task, reason);
        if (behavior->handled && result)
            return result;
    }
    return Fail_140EDC780(self, failed, task, reason);
}
