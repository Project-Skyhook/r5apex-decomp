// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Behavior
{
    struct Methods
    {
        void* slots[0xa8 / 8];
        void (*UpdateConditions)(Behavior*);
    }* methods;
};
struct Group;
struct TargetSlots
{
    int count;
    unsigned words[3];
};
struct Position
{
    float x, y, z;
};
struct Schedule
{
    int id;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        NPC* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5980 - 8];
    Schedule* schedule;
    byte scheduleState[0x5998 - 0x5988];
    float scheduleTime;
    byte behaviorState[0x5a08 - 0x599c];
    Behavior* behavior;
    byte conditionState[0x5a34 - 0x5a10];
    unsigned conditions;
    byte modeState[0x5a6c - 0x5a38];
    int mode;
    byte groupState[0x5dd0 - 0x5a70];
    Group* group;
    byte combatantState[0x6a88 - 0x5dd8];
    int combatMode;
};
struct FrameState
{
    byte base[0x10];
    float time;
};
}

extern "C" FrameState* g_combatantFrame_14D4EC368;
extern "C" void UpdateDefaultConditions_140E90C00(NPC*);
extern "C" const TargetSlots* GetGroupTargetFlags_140CA5FE0(Group*, NPC*);
extern "C" bool TrySetBehaviorEvent_140EDD150(NPC*, int, int);
extern "C" const Position* GetPosition_140B38600(NPC*);

static FORCEINLINE void TrySetGroupCondition(NPC* self)
{
    const int event = 1;
    if (TrySetBehaviorEvent_140EDD150(self, event, event + 2))
        self->conditions |= 1u << 28;
}

// @decomp va=0x140ef3130 symbol=UpdateCombatantConditions status=cleaned name=UpdateCombatantConditions subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateCombatantConditions(NPC* self)
{
    if (self->behavior)
        self->behavior->methods->UpdateConditions(self->behavior);
    else
        UpdateDefaultConditions_140E90C00(self);

    const unsigned conditions = self->conditions & ~(1u << 28);
    self->conditions = conditions;
    _ReadWriteBarrier();
    if (self->mode != 3)
        return;

    if ((static_cast<byte>(conditions >> 20) & 1) && self->combatMode == 3 && self->schedule && self->schedule->id == 20)
    {
        if (self->group)
        {
            NPC* enemy = self->methods->GetEnemy(self);
            Group* group = self->group;
            if (enemy)
            {
                for (int bit = 1; bit <= 3; ++bit)
                {
                    const TargetSlots* slots = GetGroupTargetFlags_140CA5FE0(group, enemy);
                    if (!(slots->words[static_cast<int64>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(bit))) >> 5] & (1u << (bit & 31))))
                        goto setGroupCondition;
                }
                if (!(g_combatantFrame_14D4EC368->time - self->scheduleTime > 2.0f))
                    goto checkSchedule;
            }
        }
setGroupCondition:
        TrySetGroupCondition(self);
    }
checkSchedule:
    if (self->schedule && self->schedule->id == 15)
        TrySetGroupCondition(self);

    if (self->combatMode == 2 && self->methods->GetEnemy(self) && !(static_cast<byte>(self->conditions >> 10) & 1))
    {
        const Position* enemy = GetPosition_140B38600(self->methods->GetEnemy(self));
        const Position* position = GetPosition_140B38600(self);
        const float x = position->x - enemy->x;
        const float y = position->y - enemy->y;
        const float z = position->z - enemy->z;
        if (129600.0f > y * y + x * x + z * z)
            self->combatMode = 0;
    }
}

