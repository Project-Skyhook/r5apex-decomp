// Server AI select enemy approach schedule and select enemy memory schedule.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte base[0x224c];
    float range;
    byte pad[0x2750 - 0x2250];
    unsigned state;
};
struct EntityInfo
{
    Entity* entity;
    unsigned serial;
    byte pad[0x24];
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
        TargetMemory& (*GetTargetMemory)(NPC*);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a34 - 0x59a4];
    unsigned initialConditions;
    byte rangeState[0x5b48 - 0x5a38];
    void* enemyMemory;
    byte rangeFlags[0x5ba0 - 0x5b50];
    float distance;
    byte pad[0x5bf8 - 0x5ba4];
    unsigned flags;
};
}

extern "C" EntityInfo g_AI_EntityList[];

static FORCEINLINE Entity* ResolveEntity(unsigned handle)
{
    if (handle == 0xffffffffu)
        return nullptr;

    const unsigned index = static_cast<unsigned short>(handle);
    const unsigned serial = handle >> 16;
    EntityInfo* entry = &g_AI_EntityList[index];
    if (entry->serial != serial)
        return nullptr;
    return entry->entity;
}

extern "C" float GetEnemyRange_140ED5F90(NPC*);
extern "C" float GetAlternateRange_140CB6380(NPC*);
extern "C" bool HasEnemyMemory_140CA1580(void*, Entity*);
extern "C" bool CheckScheduleState_140EDB540(NPC*);
extern "C" bool CheckAlternateSchedule_140EC36E0(NPC*);

// @decomp va=0x140ed97e0 symbol=SelectEnemyApproachSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectEnemyApproachSchedule(NPC* self)
{
    if (self->methods->GetEnemy(self))
    {
        Entity* target = ResolveEntity(self->methods->GetTargetMemory(self).handle);
        if (!target || target->state - 1 <= 4)
            return 0;

        if (self->schedule == 35)
        {
            target = ResolveEntity(self->methods->GetTargetMemory(self).handle);
            const float range = target ? target->range : GetEnemyRange_140ED5F90(self);
            if (range > self->distance)
                return 27;
        }
        else if (GetAlternateRange_140CB6380(self) > self->distance)
        {
            return 35;
        }
    }
    return 0;
}

// @decomp va=0x140ed94f0 symbol=SelectEnemyMemorySchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectEnemyMemorySchedule(NPC* self)
{
    const unsigned conditions = self->initialConditions;
    if (!(static_cast<byte>(conditions >> 6) & 1))
    {
        if ((static_cast<byte>(conditions >> 13) & 1) && !(static_cast<byte>(conditions >> 7) & 1))
            return 12;

        if (ResolveEntity(self->methods->GetTargetMemory(self).handle))
        {
            void* memory = self->enemyMemory;
            if (!HasEnemyMemory_140CA1580(memory, self->methods->GetEnemy(self)))
                return 40;
        }

        if (self->flags & 0x6000)
        {
            if (!CheckScheduleState_140EDB540(self))
                return 21;
        }
        else if (self->schedule != 29)
        {
            return 29;
        }
        if (CheckAlternateSchedule_140EC36E0(self))
            return 73;
    }
    return 0;
}
