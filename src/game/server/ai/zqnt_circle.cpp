// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>

namespace
{
struct Position
{
    float x, y, z;
};
struct Enemy
{
    byte base[0x338];
    Position boundsMin;
    Position boundsMax;
};
struct Behavior
{
    byte base[0x49];
    bool active;
    byte state[0xa4 - 0x4a];
    float radius;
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
        Enemy* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5980 - 8];
    Schedule* currentSchedule;
    byte sequenceState[0x59a0 - 0x5988];
    int schedule;
    byte scheduleState[4];
    uint64 currentTask;
    byte navigationState[0x5b40 - 0x59b0];
    int navigationIndex;
    byte distanceState[0x5ba0 - 0x5b44];
    float distance;
    byte flagState[0x5bf8 - 0x5ba4];
    unsigned flags;
    byte strafeState[0x5e42 - 0x5bfc];
    bool clockwise;
    byte pad;
    int count;
    byte animationState[0x6580 - 0x5e48];
    bool animationBlocked;
};
struct NavigationEntry
{
    byte base[0x1980];
    float strafeRadius;
    byte tail[0x1e10 - 0x1984];
};
struct Random
{
    struct Methods
    {
        void* slots[3];
        int (*RandomInt)(Random*, int, int);
    }* methods;
};
}
extern "C" NavigationEntry* g_navigationEntries_165E4B850;
extern "C" Random random_14241D000;
extern "C" void GetStrafeBehavior_140D10580(NPC*, Behavior**);
extern "C" bool TrySetBehaviorEvent_140EDD150(NPC*, int, int);

static FORCEINLINE bool IsCircleStrafeTask(uint64 task)
{
    switch (task)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x140edb110 symbol=SelectSchedule_CircleStrafe_140EDB110 status=cleaned name=SelectSchedule_CircleStrafe subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_CircleStrafe_140EDB110(NPC* self)
{
    int result;
    const float radius = g_navigationEntries_165E4B850[self->navigationIndex].strafeRadius;
    if (radius == 0.0f)
        return 0;

    Enemy* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;

    const unsigned flags = self->flags;
    const bool restricted = (flags & 0x6000) && !(flags & 0x1800);
    if (self->schedule == 87 && IsCircleStrafeTask(self->currentTask))
    {
        self->count = 0;
        return restricted ? 49 : 0;
    }
    if (self->animationBlocked)
        goto noStrafe;
    if (!self->currentSchedule || self->currentSchedule->id != 87)
        self->count = 0;

    {
        Behavior* behavior;
        GetStrafeBehavior_140D10580(self, &behavior);
        if (behavior && behavior->active && radius > behavior->radius)
            goto noStrafe;

        const float x = enemy->boundsMax.x - enemy->boundsMin.x;
        const float y = enemy->boundsMax.y - enemy->boundsMin.y;
        const float enemyRadius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y * y + x * x + 0.0f))) * 0.5f;
        if (!((enemyRadius + radius) * 1.25f > self->distance))
            goto noStrafe;

        if (--self->count < 0)
        {
            const int minimum = 3;
            self->count = random_14241D000.methods->RandomInt(&random_14241D000, minimum, minimum + 3);
            const int chance = 0;
            self->clockwise = random_14241D000.methods->RandomInt(&random_14241D000, chance, chance + 1) != 0;
            if (!restricted)
                goto noStrafe;
            const int event = 1;
            const bool handled = TrySetBehaviorEvent_140EDD150(self, event, event);
            if (handled)
            {
                result = 23;
                goto done;
            }
        }
    }
    result = 87;
    goto done;
noStrafe:
    return 0;
done:
    return result;
}
