// Server AI select combat goal schedule.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    struct Methods
    {
        void* slots[168];
        const Vector* (*GetOrigin)(Entity*, Vector*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* originSlots[40];
        const Vector* (*GetOrigin)(NPC*, Vector*);
        void* goalSlots[257];
        const Vector& (*GetGoal)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions[2];
    byte pad[0x5cd8 - 0x5a3c];
    unsigned flags;
    byte scheduleState[0x5df0 - 0x5cdc];
    int scheduleHandle;
    byte taskState[0x6a88 - 0x5df4];
    int taskMode;
};
}
extern "C" bool CheckEnemyGoal_140CB5D20(NPC*, const Vector&);
extern "C" bool OccupySquadSlotRange(NPC*, int, int);
extern "C" int SelectPrimaryCombatSchedule_140EF38E0(NPC*);

// @decomp va=0x140ef3e40 symbol=SelectCombatGoalSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectCombatGoalSchedule(NPC* self)
{
    if ((static_cast<byte>(self->conditions[0] >> 10) & 1) ||
        (static_cast<byte>(self->conditions[1] >> 15) & 1))
    {
        if (self->methods->GetEnemy(self) &&
            CheckEnemyGoal_140CB5D20(self, self->methods->GetGoal(self)))
            return 13;
        if (self->taskMode == 3)
            return SelectPrimaryCombatSchedule_140EF38E0(self);
        if (OccupySquadSlotRange(self, 1, 3))
            return SelectPrimaryCombatSchedule_140EF38E0(self);
        if (self->scheduleHandle == -1 || (static_cast<byte>(self->conditions[1] >> 10) & 1))
        {
            Entity* enemy = self->methods->GetEnemy(self);
            Vector origin[2];
            const Vector* first = self->methods->GetOrigin(self, &origin[0]);
            const Vector* second = enemy->methods->GetOrigin(enemy, &origin[1]);
            const float x = second->x - first->x;
            const float y = second->y - first->y;
            const float z = second->z - first->z;
            if (y * y + x * x + z * z > 9000000.0f)
                return 40;

            if (static_cast<byte>(self->conditions[0] >> 10) & 1)
            {
                self->flags |= 2;
                return 15;
            }
        }
    }
    return 0;
}
