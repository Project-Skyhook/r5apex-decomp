// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cmath>
#include <intrin.h>
#include <emmintrin.h>

namespace NavigationTurn
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

struct Activity { int key; int first; int value; byte tail[4]; };
struct ActivityGroup { Activity* activities; byte pad[0x10]; int count; byte tail[4]; };
struct ActivityGroups { ActivityGroup* groups; byte pad[0x10]; int count; byte spare[6]; bool useMask; unsigned mask; };
struct ActivityMap { void* header; byte gap[8]; ActivityGroups activityGroups; };
struct StudioHdr { byte pad[8]; void* header; byte gap[0x848]; ActivityMap* mapping; };
struct Actor;
struct Navigator { byte pad[8]; Actor* actor; byte gap[0x6c]; int pending; };
struct Actor
{
    byte pad[0xde];
    short modelIndex;
    byte gap[0x150];
    unsigned flags;
    byte anglesGap[0x22c];
    float yaw;
    byte studioGap[0xb74];
    StudioHdr* model;
    byte stateGap[0x59b7 - 0xfe0];
    bool routeFlag;
    byte profileGap[0x188];
    int profile;
    byte navGap[0xe4];
    Navigator* navigation;
};
struct Planner { byte pad[8]; Actor* actor; };
struct Profile
{
    byte pad[0x1b10];
    float routeRange;
    byte gap[0x1c];
    float minTurn;
    byte tail[0x2dc];
};
struct Cache
{
    virtual void Reserved() = 0;
    virtual void* Find(int) = 0;
};
extern "C" Profile* g_Profiles_165E4B850;
extern "C" Cache* g_Models_14D4EC360;
extern "C" __m128i g_ActivityKey_1415BC9B0;
extern "C" float g_RouteScale_1415BB960;
extern "C" void UpdatePosition_140D00790(Actor*);
extern "C" float Math_AngleDiff(float, float);
extern "C" void UpdateModel_140B4F170(Actor*);
extern "C" ActivityMap* GetMapping_14033EC70(StudioHdr*);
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
extern "C" __declspec(dllexport) unsigned KeepTurnActivityLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

extern "C" float GetNavigationRouteLength_140F0FAE0(Navigator*, int*);
extern "C" bool PlayActivity_140E96FF0(Actor*, int, int, int, void*);

static __forceinline int LookupActivity(ActivityMap* mapping)
{
    if (mapping->header)
    {
        __m128i key;
        _mm_storeu_si128(&key, g_ActivityKey_1415BC9B0);
        ActivityGroups& table = mapping->activityGroups;
        const unsigned handle = Find_14033F6A0(&table, reinterpret_cast<Activity*>(&key));
        int bucket = handle >> 16;
        if (bucket < table.count)
        {
            u64 storage = ByteOffset(reinterpret_cast<u64>(table.groups));
            u64 offset = ByteOffset(sizeof(ActivityGroup) * bucket);
            const ActivityGroup& list = *reinterpret_cast<const ActivityGroup*>(storage + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
            if (u16(handle) < list.count)
            {
                const ActivityGroup& current = *reinterpret_cast<const ActivityGroup*>(storage + ByteOffset(offset));
                const Activity& info = current.activities[u16(Index(handle))];
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(info.value));
            }
        }
    }
    return 0;
}

// @decomp va=0x140f0b980 symbol=QueueNavigationTurn_140F0B980 status=cleaned name=QueueNavigationTurn subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool QueueNavigationTurn_140F0B980(Planner* self, float yaw, int state)
{
    Actor* actor = self->actor;
    const Profile& profile = g_Profiles_165E4B850[actor->profile];
    Navigator* navigation = actor->navigation;
    if (navigation->pending)
        return false;
    if (state != 29 && state != 22)
        return false;
    if (static_cast<byte>(actor->flags >> 11) & 1)
        UpdatePosition_140D00790(actor);
    const float angle = Math_AngleDiff(yaw, actor->yaw);
    if (profile.minTurn > static_cast<float>(std::fabs(static_cast<double>(angle))))
        return false;

    if (!actor->model && g_Models_14D4EC360->Find(actor->modelIndex))
        UpdateModel_140B4F170(actor);
    StudioHdr* model = actor->model;
    if (!model || !model->header)
        return false;
    ActivityMap* mapping = model->mapping;
    if (!mapping)
        model->mapping = mapping = GetMapping_14033EC70(model);
    const int activity = LookupActivity(mapping);
    _ReadWriteBarrier();
    if (activity <= 0)
        return false;
    const float length = GetNavigationRouteLength_140F0FAE0(navigation, nullptr);
    const float range = profile.routeRange;
    _ReadWriteBarrier();
    if (_mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(range), _mm_load_ss(&g_RouteScale_1415BB960))) > length)
        return false;
    if (!PlayActivity_140E96FF0(actor, 0x16a, 6, 5, nullptr))
        return false;
    navigation->actor->routeFlag = false;
    navigation->pending = 1;
    return true;
}
}
