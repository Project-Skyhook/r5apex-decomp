// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>

// --- Merged from an2_navigation_alert.cpp ---
namespace src_u0 {
// Server AI set navigation alert time.

namespace
{
struct TargetTime
{
    byte base[0x5c];
    float time;
};
struct NPC
{
    byte base[0x5f4c];
    float alertUntil;
    float suppressUntil;
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Globals* g_AI_AlertGlobals;
extern "C" const TargetTime* GetTargetTime_140EA3DD0(NPC*);

// @decomp va=0x140ec0930 symbol=SetNavigationAlertTime status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNavigationAlertTime(NPC* self, int state)
{
    self->suppressUntil = g_AI_AlertGlobals->time + 2.0f;
    const TargetTime* target = GetTargetTime_140EA3DD0(self);
    const Globals* globals = g_AI_AlertGlobals;
    if (target && target->time != FLT_MAX && globals->time - target->time > 2.0f)
        return;
    if (state >= 2)
        self->alertUntil = globals->time + 4.0f;
}
} // namespace src_u0

// --- Merged from an2_navigation_limit.cpp ---
namespace src_u1 {
// Server AI check configured navigation limit.

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[0xd90 / 8];
        bool (*CheckNavigationLimit)(NPC*, const void*, const void*, const void*, float, float, float);
    }* methods;
    byte base[0x15f4 - 8];
    int navigationIndex;
};
struct NavigationLimits
{
    byte base[0x2c];
    float low;
    float threshold;
    float high;
    byte tail[8];
};
}
extern const NavigationLimits g_navigationLimits[];

// @decomp va=0x140ec3930 symbol=CheckConfiguredNavigationLimit status=cleaned name=CheckConfiguredNavigationLimit subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckConfiguredNavigationLimit(NPC* self, const void* first, const void* second, const void* third)
{
    const int navigationIndex = self->navigationIndex;
    const float threshold = g_navigationLimits[navigationIndex].threshold;
    if (threshold > 0.0f)
    {
        const float high = g_navigationLimits[navigationIndex].high;
        const float low = g_navigationLimits[navigationIndex].low;
        if (self->methods->CheckNavigationLimit(self, first, second, third, low, high, threshold))
            return true;
    }
    return false;
}
} // namespace src_u1

// --- Merged from an2_near_assault_goal.cpp ---
namespace src_u2 {
// Server AI is near assault goal.

namespace
{
struct Position
{
    float x, y, z;
};
struct NPC
{
    byte base[0x230];
    unsigned positionFlags;
    byte state[0x450 - 0x234];
    Position position;
    byte navigationState[0x5b40 - 0x45c];
    int navigationIndex;
};
struct AssaultBehavior
{
    byte base[8];
    NPC* owner;
    byte goalState[0xb2 - 0x10];
    bool ignoreProximity;
};
struct NavigationEntry
{
    byte base[0x15ac];
    float proximity;
    byte tail[0x1e10 - 0x15b0];
};
}

extern NavigationEntry* g_navigationEntries;
extern "C" void RefreshNPCPosition_140D00790(NPC*);
extern "C" const Position* GetAssaultGoalPosition_140EE0210(AssaultBehavior*);

// @decomp va=0x140ee1040 symbol=IsNearAssaultGoal status=cleaned name=IsNearAssaultGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsNearAssaultGoal(AssaultBehavior* self)
{
    NPC* owner = self->owner;
    const float proximity = g_navigationEntries[owner->navigationIndex].proximity;
    if (!self->ignoreProximity)
    {
        if (static_cast<byte>(owner->positionFlags >> 11) & 1)
            RefreshNPCPosition_140D00790(owner);
        const Position* goal = GetAssaultGoalPosition_140EE0210(self);
        const float limitSquared = proximity * proximity;
        const float x = goal->x - owner->position.x;
        const float y = goal->y - owner->position.y;
        float distanceSquared = x * x;
        distanceSquared += y * y;
        if (limitSquared > distanceSquared)
            return true;
    }
    return false;
}
} // namespace src_u2

// --- Merged from an2_path_conditions.cpp ---
namespace src_u3 {
// Server AI can advance navigation path, process navigation task, and select schedule within timed range.

namespace
{
struct Schedule
{
    int id;
};
struct Path
{
    byte base[0xa8];
    int link;
    byte pad[0xc8 - 0xac];
    bool blocked;
    byte state[0xf8 - 0xc9];
    int length;
};
struct Task
{
    int id;
    float parameter;
};
struct Navigator
{
    byte base[0x18];
    unsigned mode;
    byte pad[0x40 - 0x1c];
    Path* path;
    byte taskState[0x7c - 0x48];
    int deferredTask;
    byte state[0x158 - 0x80];
    unsigned flags;
};
struct NPC
{
    struct Methods
    {
        void* slots[278];
        bool (*ResumeNavigation)(NPC*);
        void* more[123];
        void (*StartTask)(NPC*, const Task&);
    }* methods;
    byte base[0x5980 - 8];
    Schedule* schedule;
    byte navState[0x5b2c - 0x5988];
    bool rangeScheduleEnabled;
    byte settingState[0x5b40 - 0x5b2d];
    int settings;
    byte rangeState[0x5ba0 - 0x5b44];
    float distance;
    byte pad[0x5c28 - 0x5ba4];
    Navigator* navigator;
    byte taskState[0x5e02 - 0x5c30];
    bool pathBlocked;
    byte misc[0x63fc - 0x5e03];
    bool allowSchedule40;
};
struct Settings
{
    byte pad[0xbe4];
    float minDistance, maxDistance;
    byte reserved[0x1e10 - 0xbec];
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Settings* g_AI_PathSettings;
extern "C" Globals* g_AI_PathGlobals;
extern "C" float GetLastRangeTime_140EA47B0(NPC*);
extern "C" void UpdateNavigation_140EC6810(NPC*);
extern "C" byte RunNavigation_140EC7030(NPC*);

// @decomp va=0x140ec65b0 symbol=CanAdvanceNavigationPath status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanAdvanceNavigationPath(NPC* self)
{
    Navigator* navigator = self->navigator;
    Path* path = navigator->path;
    const unsigned mode = navigator->mode;
    if (!path->blocked && path->length && mode != 5 && mode != 6 && mode != 7 &&
        !(navigator->flags & 0x100) && !self->pathBlocked && path->link == -1)
    {
        if (self->allowSchedule40 || !self->schedule || self->schedule->id != 40)
            return true;
    }
    return false;
}

// @decomp va=0x140ec6520 symbol=ProcessNavigationTask status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ProcessNavigationTask(NPC* self)
{
    const int deferredTask = self->navigator->deferredTask;
    if (deferredTask == 1)
    {
        if (self->methods->ResumeNavigation(self))
            self->navigator->deferredTask = 0;
        return true;
    }
    if (deferredTask == 2)
    {
        const Task task = {104, 0.0f};
        self->methods->StartTask(self, task);
        return true;
    }
    UpdateNavigation_140EC6810(self);
    return RunNavigation_140EC7030(self) != 0;
}

// @decomp va=0x140eda1a0 symbol=SelectScheduleWithinTimedRange status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectScheduleWithinTimedRange(NPC* self)
{
    if (!self->rangeScheduleEnabled)
        return 0;
    const Settings& settings = g_AI_PathSettings[self->settings];
    const float distance = self->distance;
    if (distance > settings.maxDistance)
        return 0;
    if (settings.minDistance > distance)
    {
        const Globals* globals = g_AI_PathGlobals;
        const float last = GetLastRangeTime_140EA47B0(self);
        if (0.5f > globals->time - last)
            return 0;
    }
    return 55;
}
} // namespace src_u3

// --- Merged from an2_target_schedules.cpp ---
namespace src_u4 {
// Server AI select enemy approach schedule and select enemy memory schedule.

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
} // namespace src_u4
