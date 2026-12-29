// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <intrin.h>
#include <emmintrin.h>

namespace
{

struct Combatant;

struct Behavior
{
    struct Methods
    {
        void* slots[0x100 / 8];
        int (*TranslateSchedule)(Behavior*, int);
    }* methods;
};
struct GroupTimer
{
    unsigned id;
    float expires;
};
struct Group
{
    byte base[0x50];
    int members;
    byte memberState[0xc4 - 0x54];
    unsigned target;
    float targetTime;
    byte timerState[0x100 - 0xcc];
    GroupTimer timers[2];
};
struct Schedule
{
    int id;
};
struct Combatant
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Combatant* (*GetEnemy)(Combatant*);
        void* beforeChase[(0xdc0 - 0x400) / 8];
        bool (*ShouldRejectChase)(Combatant*, Combatant*);
    }* methods;
    byte base[0x499 - 8];
    bool blocked;
    byte scheduleState[0x5980 - 0x49a];
    Schedule* schedule;
    byte behaviorState[0x5a08 - 0x5988];
    Behavior* behavior;
    byte conditionState[0x5a38 - 0x5a10];
    unsigned conditions;
    byte groupState[0x5dd0 - 0x5a3c];
    Group* group;
    byte modeState[0x5de4 - 0x5dd8];
    int mode;
};
struct EntityInfo
{
    Combatant* entity;
    unsigned serial;
    byte pad[0x24];
};
struct TargetSlots
{
    int count;
    unsigned words[3];
};
struct FrameState
{
    byte base[0x10];
    float time;
};
}
extern "C" EntityInfo g_Entities_14241F1A8[];
extern "C" FrameState* g_Globals_14D4EC368;
extern "C" int TranslateNPCSchedule(Combatant*, int);
extern "C" const TargetSlots* GetGroupTargetFlags_140CA5FE0(Group*, Combatant*);

// @decomp va=0x140ef4220 symbol=TranslateCombatantSchedule status=cleaned name=TranslateCombatantSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int TranslateCombatantSchedule(Combatant* self, int request)
{
    if (request != 73)
    {
        Behavior* behavior = self->behavior;
        if (behavior)
            return behavior->methods->TranslateSchedule(behavior, request);
        return TranslateNPCSchedule(self, request);
    }

    if (self->methods->GetEnemy(self) && !self->methods->GetEnemy(self)->blocked)
    {
        Group* group = self->group;
        if (!group || group->members > 1)
        {
            if (self->mode == 1)
                goto deferSchedule;
            if (group)
            {
                const float time = g_Globals_14D4EC368->time;
                if (time - group->targetTime < 0.5f)
                    goto deferSchedule;
                union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
                handle = group->target;
                if (handle != ~0u)
                {
                    const EntityInfo& entry = g_Entities_14241F1A8[size_t(keyIndex)];
                    if (entry.serial == serial && entry.entity)
                    {
                        Combatant* target = entry.entity;
                        int64 i = 0;
                        const GroupTimer* timer = group->timers;
                        for (; i < 2; ++i, ++timer)
                        {
                            if (timer->expires > time && timer->id - 1 <= 2)
                                goto deferSchedule;
                        }

                        for (int bit = 1; bit <= 3; ++bit)
                        {
                            const TargetSlots* flags = GetGroupTargetFlags_140CA5FE0(group, target);
                            if (flags->words[static_cast<int64>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(bit))) >> 5] & (1u << (bit & 31)))
                                goto deferSchedule;
                        }
                    }
                }
            }
        }
        if (self->mode != 1)
            return 73;
        if (self->schedule && self->schedule->id == 73 && !(static_cast<byte>(self->conditions >> 3) & 1))
        {
            const Combatant::Methods* methods = self->methods;
            Combatant* target = methods->GetEnemy(self);
            if (!methods->ShouldRejectChase(self, target))
                goto chaseSchedule;
        }
    }
    goto requestedSchedule;
    int selected;
chaseSchedule:
    selected = 20;
    goto finished;
deferSchedule:
    selected = 15;
    goto finished;
requestedSchedule:
    selected = 73;
    goto finished;
finished:
    return selected;
}

