// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[0x470 / 8];
        int (*GetRangeMode)(Entity*);
    }* methods;
};
struct Position
{
    float x, y, z;
};
struct ScheduleTarget;
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Entity* (*GetEnemy)(NPC*);
        void* beforeState[(0xcd8 - 0x400) / 8];
        unsigned (*CheckTargetState)(NPC*, ScheduleTarget*);
        void* beforePosition[(0xd50 - 0xce0) / 8];
        const Position* (*GetChasePosition)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions;
    byte conditionState[0x5b40 - 0x5a38];
    int navigationIndex;
    byte rangeState[0x5b9c - 0x5b44];
    float distanceOffset;
    float distance;
    byte flagsState[0x5bfc - 0x5ba4];
    unsigned flags;
};
struct NavigationEntry
{
    byte base[0x1974];
    float primaryRange;
    float alternativeRange;
    float verticalRange;
    byte tail[0x1e10 - 0x1980];
};
}

extern NavigationEntry* g_navigationEntries;
extern "C" bool CanUseNavigationWithoutTarget(const NPC*);
extern "C" ScheduleTarget* GetScheduleTarget_140EA46A0(NPC*);
extern "C" bool HasMatchingScheduleTarget_140EDB3F0(NPC*, ScheduleTarget*, unsigned);
extern "C" const Position* GetPosition_140B38600(NPC*);

// @decomp va=0x140edb540 symbol=CheckScheduleState_140EDB540 status=matched name=sub_140EDB540 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckScheduleState_140EDB540(NPC* self)
{
    if ((self->flags & 0xc00) || !CanUseNavigationWithoutTarget(self))
        return false;

    const NavigationEntry* limits = &g_navigationEntries[self->navigationIndex];
    Entity* enemy = self->methods->GetEnemy(self);
    if (enemy)
    {
        ScheduleTarget* target = GetScheduleTarget_140EA46A0(self);
        const unsigned state = self->methods->CheckTargetState(self, target);
        if (!state || !HasMatchingScheduleTarget_140EDB3F0(self, target, state))
            return true;

        float range = enemy->methods->GetRangeMode(enemy) == 1 ? limits->alternativeRange : limits->primaryRange;
        if (range > 0.0f && (static_cast<byte>(self->conditions >> 13) & 1))
        {
            range += self->distanceOffset;
            if (range > self->distance)
                return true;

            if (limits->verticalRange > 0.0f)
            {
                const Position chase = *self->methods->GetChasePosition(self);
                const Position* position = GetPosition_140B38600(self);
                const float x = chase.x - position->x;
                const float y = chase.y - position->y;
                const float z = chase.z - position->z;
                if (range * range > y * y + x * x && z > 0.0f && limits->verticalRange > z)
                    return true;
            }
        }
    }
    return false;
}


