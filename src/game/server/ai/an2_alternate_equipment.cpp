// Server AI select alternate equipment schedule.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity;
struct EntityInfo
{
    Entity* entity;
    unsigned serial;
    byte pad[0x24];
};
struct Profile
{
    byte pad[0x264];
    int state;
};
struct Entity
{
    struct Methods
    {
        void* slots[142];
        int (*GetRangeMode)(Entity*);
    }* methods;
    byte base[0x15a8 - 8];
    Profile* profile;
    byte rangeState[0x2280 - 0x15b0];
    float minRange, maxRange, alternateMinRange, alternateMaxRange;
    byte state[0x2750 - 0x2290];
    unsigned status;
};
struct TargetMemory
{
    byte pad[0x44];
    unsigned handle;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* more[203];
        TargetMemory* (*GetTargetMemory)(NPC*);
    }* methods;
    byte base[0x1688 - 8];
    byte equipment[8];
    byte state[0x5ba0 - 0x1690];
    float distance;
};
}
extern "C" EntityInfo g_AI_RangeSlots[];
extern "C" bool UseSecondaryEquipment_140BF2720();
extern "C" Entity* GetEquipment_140B52DB0(void*, int);

static FORCEINLINE Entity* ResolveEnemyRangeTarget(unsigned handle)
{
    if (handle != 0xffffffffu)
    {
        const unsigned index = static_cast<unsigned short>(handle);
        const unsigned serial = handle >> 16;
        const EntityInfo* entry = &g_AI_RangeSlots[index];
        if (entry->serial == serial)
            return entry->entity;
    }
    return nullptr;
}

static FORCEINLINE bool IsInRange(Entity* item, bool alternate, float distance)
{
    float minRange = item->minRange;
    float maxRange = item->maxRange;
    if (alternate)
    {
        minRange = item->alternateMinRange;
        maxRange = item->alternateMaxRange;
    }
    return distance > minRange && maxRange > distance;
}

// @decomp va=0x140ed9390 symbol=SelectAlternateEquipmentSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectAlternateEquipmentSchedule(NPC* self)
{
    Entity* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;

    Entity* target = ResolveEnemyRangeTarget(self->methods->GetTargetMemory(self)->handle);
    if (target)
    {
        const bool alternate = enemy->methods->GetRangeMode(enemy) == 1;
        if (!IsInRange(target, alternate, self->distance) && target->status - 1 > 4 && target->profile->state != 2)
        {
            Entity* item = GetEquipment_140B52DB0(self->equipment, UseSecondaryEquipment_140BF2720() ? 4 : 2);
            if (item && IsInRange(item, alternate, self->distance))
                return 67;
        }
    }
    return 0;
}
