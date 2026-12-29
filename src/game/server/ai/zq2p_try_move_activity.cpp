// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

namespace SelectMoveTurn
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Activity { int key; int first; int value; int tail; };
struct ActivityGroup { Activity* activities; byte pad[0x10]; int count; byte tail[4]; };
struct ActivityGroups { ActivityGroup* groups; byte pad[0x10]; int count; byte spare[6]; bool useMask; unsigned mask; };
struct ActivityMap { void* header; byte gap[8]; ActivityGroups activityGroups; };
struct StudioHeader
{
    void* vtable;
    void* studio;
    byte base[0x858 - 0x10];
    ActivityMap* mapping;
};
struct Vector { float x, y, z; };
struct Schedule
{
    int id;
};
struct Path
{
    byte base[0x5c];
    int activity;
    byte stateGap[0xa8 - 0x60];
    int link;
    byte pad[0xc8 - 0xac];
    bool blocked;
    byte state[0xf8 - 0xc9];
    int length;
};
struct Navigator
{
    byte base[8];
    struct NPC* actor;
    byte gap[8];
    unsigned mode;
    byte reset;
    byte pad[0x40 - 0x1d];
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
        void* slots[0x3f8 / 8];
        NPC* (*Enemy)(NPC*);
        void* extra[(0xd50 - 0x400) / 8];
        Vector* (*Goal)(NPC*);
    }* methods;
    byte base[0xde - 8];
    short modelIndex;
    byte padE0[0x230 - 0xe0];
    unsigned flags;
    byte pad234[0x460 - 0x234];
    float yaw;
    byte pad464[0xfd8 - 0x464];
    StudioHeader* header;
    byte padFE0[0x5980 - 0xfe0];
    Schedule* schedule;
    byte navState[0x59b7 - 0x5988];
    byte moving;
    byte settingState[0x5b40 - 0x59b8];
    int settings;
    byte rangeState[0x5b90 - 0x5b44];
    unsigned state;
    byte padState[0x5c28 - 0x5b94];
    Navigator* navigator;
    byte taskState[0x18];
    struct Motor* motor;
    byte tail[0x5e02 - 0x5c50];
    byte pathBlocked;
    byte misc[0x63fc - 0x5e03];
    bool allowSchedule40;
};
struct ModelInfo
{
    struct Methods
    {
        void* slot;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D4EC360;

extern "C" void LockStudioHeader_140B4F170(NPC*);
extern "C" ActivityMap* GetActivityMapping_14033EC70(StudioHeader*);
// LTCG lookup stub models the registers used by the activity table search.
static DECOMP_NOINLINE unsigned Find_14033F6A0(ActivityGroups* table, Activity* query)
{
    const int activity = query->key;
    const unsigned value = static_cast<unsigned>(query->key);
    const unsigned bucket = table->useMask ? value & table->mask : value % table->count;
    const ActivityGroup& list = table->groups[bucket];
    int n = list.count;
    int pos = 0;
    const Activity* p = list.activities;
    for (; pos < n; ++pos)
        if (p[pos].key == activity)
            break;
    return pos == n ? ~0u : (bucket << 16) | pos;
}
extern "C" __declspec(dllexport) unsigned KeepMoveTurnLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

static FORCEINLINE int GetActivitySequenceCount(StudioHeader* header, int activity, u64& empty)
{
    ActivityMap* mapping = header->mapping;
    if (!mapping)
        header->mapping = mapping = GetActivityMapping_14033EC70(header);
    empty = ByteOffset(0);
    if (mapping->header)
    {
        Activity key = {activity, int(empty), int(empty), int(empty)};
        ActivityGroups& table = mapping->activityGroups;
        const unsigned handle = Find_14033F6A0(&table, &key);
        int bucket = handle >> 16;
        if (bucket < table.count)
        {
            u64 storage = ByteOffset(reinterpret_cast<u64>(table.groups));
            u64 offset = ByteOffset(sizeof(ActivityGroup) * bucket);
            const ActivityGroup& list = *reinterpret_cast<const ActivityGroup*>(storage + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
            if (u16(handle) < list.count)
            {
                const ActivityGroup& current = *reinterpret_cast<const ActivityGroup*>(storage + ByteOffset(offset));
                const Activity& info = current.activities[u16(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)))];
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(info.value));
            }
        }
    }
    return int(empty);
}

static DECOMP_NOINLINE bool CanAdvanceNavigationPath_140EC65B0(NPC* self)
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

extern "C" __declspec(dllexport) bool KeepMovementCheck(NPC* actor)
{
    return CanAdvanceNavigationPath_140EC65B0(actor);
}
struct Motor
{
    struct Methods
    {
        void* slots[12];
        void (*Stop)(Motor*);
    }* methods;
};
extern "C" void UpdatePosition_140D00790(NPC*);
extern "C" const Vector* Entity_AbsOrigin(NPC*);
extern "C" __m128 Atan2Turns_1402FE780(const float*);
extern "C" float Math_AngleDiff(float, float);
extern "C" void ClearPath_140F19760(Navigator*);
extern "C" void AI_ResetNavigation_140F11410(Navigator*);
extern "C" void AI_SetIdealActivity_140E96F40(NPC*, int);
extern "C" const float g_TurnStep_1415BC5F8;
extern "C" byte* g_Settings_165E4B850;
static DECOMP_NOINLINE int CAI_GetTurnMoveActivity_AT_140EC5810(NPC* self)
{
    int act = self->navigator->path->activity;
    if (act != 10)
    {
        if (act == 11 || unsigned(act - 272) <= 1u)
            return 341;
        return self->allowSchedule40 ? 367 : 332;
    }
    return g_Settings_165E4B850[s64(self->settings) * 0x1e10 + 0x1a4c] ? 350 : 341;
}
extern "C" __declspec(dllexport) int KeepMoveActivity(NPC* actor)
{
    return CAI_GetTurnMoveActivity_AT_140EC5810(actor);
}

// @decomp va=0x140ec6d40 symbol=TryMoveActivity_140EC6D40 status=cleaned name=TryMoveActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool TryMoveActivity_140EC6D40(NPC* self)
{
    if (!CanAdvanceNavigationPath_140EC65B0(self))
        return false;
    unsigned state = self->state;
    int activity;
    if (state - 2 <= 2)
    {
        activity = -1;
        switch (_mm_cvtsi128_si32(_mm_cvtsi32_si128(state)))
        {
        case 2: activity = 357; break;
        case 3: activity = 356; break;
        case 4: activity = 355; break;
        }
        if (self->allowSchedule40)
            activity += 3;
    }
    else
    {
        if (byte(self->flags >> 11) & 1)
            UpdatePosition_140D00790(self);
        float yaw = self->yaw;
        float goal = yaw;
        if (self->methods->Enemy(self))
        {
            const Vector* origin = Entity_AbsOrigin(self);
            Vector* end = self->methods->Goal(self);
            float y = end->y - origin->y;
            float x = end->x - origin->x;
            if (y == 0.f && x == 0.f)
                goal = 0.f;
            else
            {
                __m128 xy = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
                goal = _mm_cvtss_f32(Atan2Turns_1402FE780(xy.m128_f32)) * 6.283185482f * 57.29577637f;
                if (goal < 0.f)
                    goal += 360.f;
            }
        }
        float delta = Math_AngleDiff(goal, yaw);
        activity = CAI_GetTurnMoveActivity_AT_140EC5810(self);
        float sign = delta >= 0.f ? 1.f : -1.f;
        activity -= int((sign * 45.f * 0.5f + delta) / g_TurnStep_1415BC5F8);
    }
    if (!self->header && g_ModelInfo_14D4EC360->methods->GetModel(g_ModelInfo_14D4EC360, self->modelIndex))
        LockStudioHeader_140B4F170(self);
    StudioHeader* model = self->header;
    if (!model || !model->studio)
        return false;
    u64 empty;
    if (GetActivitySequenceCount(model, activity, empty) <= 0)
        return false;
    self->motor->methods->Stop(self->motor);
    Navigator* nav = self->navigator;
    ClearPath_140F19760(nav);
    AI_ResetNavigation_140F11410(nav);
    nav->reset = 1;
    if (nav->actor->pathBlocked == 2)
        nav->actor->pathBlocked = 0;
    nav = self->navigator;
    nav->actor->moving = 0;
    nav->deferredTask = 2;
    AI_SetIdealActivity_140E96F40(self, activity);
    return true;
}
}
