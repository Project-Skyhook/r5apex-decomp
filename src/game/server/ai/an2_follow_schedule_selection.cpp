// Server AI CAI_FollowBehavior helpers: select schedule break enemy LOS if outside engage dist, select follow failure schedule, and select schedule take cover from unreachable enemy.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetEnemy)(NPC*);
        void* more[312];
        bool (*CheckEnemy)(NPC*, void*);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a34 - 0x59a4];
    unsigned conditions;
    byte pad[0x5ba0 - 0x5a38];
    float range;
};
struct FollowBehavior
{
    byte base[0x38];
    bool active;
    byte targetState[0x50 - 0x39];
    unsigned target;
    byte pad[0x9c - 0x54];
    bool pending;
};
struct EntityInfo
{
    void* entity;
    unsigned serial;
    byte pad[0x24];
};
}
extern "C" float GetEngagementLimit_140ED5FF0(NPC*);
extern "C" void MarkTargetUnreachable_140EE2A90(FollowBehavior*, bool);
extern "C" EntityInfo g_AI_FollowScheduleSlots[];

static FORCEINLINE bool HasFollowTarget(unsigned handle)
{
    if (handle == 0xffffffffu)
        return false;
    const unsigned index = static_cast<unsigned short>(handle);
    const unsigned serial = handle >> 16;
    const EntityInfo* entry = &g_AI_FollowScheduleSlots[index];
    return entry->serial == serial && entry->entity;
}

// @decomp va=0x140ed96a0 symbol=SelectSchedule_BreakEnemyLosIfOutsideEngageDist_140ED96A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_BreakEnemyLosIfOutsideEngageDist_140ED96A0(NPC* self)
{
    if (!self->methods->GetEnemy(self))
        return 0;
    if (GetEngagementLimit_140ED5FF0(self) > self->range)
        return 0;
    return !(static_cast<byte>(self->conditions >> 13) & 1) ? 14 : 29;
}

// @decomp va=0x140ee3980 symbol=SelectFollowFailureSchedule status=cleaned name=CAI_FollowBehavior::vfunc_30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectFollowFailureSchedule(FollowBehavior* self, int schedule, int task)
{
    if (schedule == 40 && task == 12)
        return schedule + 84;
    if (static_cast<unsigned>(task) - 142 <= 1 && HasFollowTarget(self->target) && !self->pending)
        MarkTargetUnreachable_140EE2A90(self, true);
    self->active = false;
    return 0;
}


// @decomp va=0x140ed9610 symbol=SelectSchedule_TakeCoverFromUnreachableEnemy_140ED9610 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_TakeCoverFromUnreachableEnemy_140ED9610(NPC* self)
{
    void* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;
    if (!self->methods->CheckEnemy(self, enemy))
        return 0;
    return self->schedule != 29 ? 29 : 0;
}
