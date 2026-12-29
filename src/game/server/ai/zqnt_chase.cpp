// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Behavior
{
    byte base[0x4c];
    int state;
};

struct NPC
{
    struct Methods
    {
        void* base[0x230 / 8];
        bool (*IsPlayer)(NPC*);
        void* beforeTargetType[(0x2e8 - 0x238) / 8];
        bool (*IsCombatTarget)(NPC*);
        bool (*IsMovementRestricted)(NPC*);
        void* beforeEnemy[(0x3f8 - 0x2f8) / 8];
        NPC* (*GetEnemy)(NPC*);
        void* beforeChase[(0xdc0 - 0x400) / 8];
        bool (*ShouldRejectChase)(NPC*, NPC*);
        void* beforeVisibility[(0xe60 - 0xdc8) / 8];
        bool (*CheckTargetState)(NPC*, int);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a08 - 0x59a4];
    Behavior* behavior;
    byte behaviorState[0x5a38 - 0x5a10];
    unsigned conditions;
    byte navigationState[0x5b40 - 0x5a3c];
    int navigationIndex;
    byte chaseState[0x5bf8 - 0x5b44];
    unsigned flags;
};

struct NavigationEntry
{
    byte base[0x1974];
    float chaseMinimum;
    float chaseMaximum;
    byte tail[0x1e10 - 0x197c];
};
}

extern "C" NavigationEntry* g_navigationEntries_165E4B850;
extern "C" bool CheckScheduleState_140EDB540(NPC*);

// @decomp va=0x140edb780 symbol=SelectSchedule_ChaseEnemy_140EDB780 status=cleaned name=SelectSchedule_ChaseEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ChaseEnemy_140EDB780(NPC* self)
{
    if (self->behavior && self->behavior->state == 2)
        return 0;

    {
        const NavigationEntry* entry = &g_navigationEntries_165E4B850[self->navigationIndex];
        if (!(entry->chaseMinimum > 0.0f || entry->chaseMaximum > 0.0f))
            goto noChase;

        const unsigned flags = self->flags;
        bool restricted = (flags & 0x6000) && !(flags & 0x1800);
        if (self->schedule == 21)
            return restricted ? 49 : 0;

        NPC* enemy = reinterpret_cast<NPC*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self->methods->GetEnemy(self)))));
        if (!enemy)
            goto noChase;
        if (restricted && !enemy->methods->IsCombatTarget(enemy))
        {
            if (enemy->methods->IsPlayer(enemy))
            {
                if (!enemy->methods->CheckTargetState(enemy, 0))
                    return 0;
            }
            else
            {
                if ((self->flags & 0x1800) && !self->methods->IsMovementRestricted(self))
                    enemy->methods->IsMovementRestricted(enemy);
                return 0;
            }
        }

        if (CheckScheduleState_140EDB540(self) || (static_cast<byte>(self->conditions >> 3) & 1))
            goto noChase;

        const NPC::Methods* methods = self->methods;
        enemy = methods->GetEnemy(self);
        if (methods->ShouldRejectChase(self, enemy))
            goto noChase;

        if ((self->flags & 0x80) != 0)
            return 22;
        return 21;
    }

noChase:
    return 0;
}

