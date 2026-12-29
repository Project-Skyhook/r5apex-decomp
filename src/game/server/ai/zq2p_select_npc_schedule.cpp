// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cmath>
#include <intrin.h>
#include <emmintrin.h>

namespace SelectSchedule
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
struct Cache
{
    virtual void Reserved() = 0;
    virtual void* Find(int) = 0;
};
extern "C" Cache* g_Models_14D4EC360;
extern "C" __m128i g_ActivityKey_1415BC840;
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
extern "C" __declspec(dllexport) unsigned KeepScheduleActivityLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

static __forceinline int LookupActivity(ActivityMap* mapping, u64 empty)
{
    if (mapping->header)
    {
        __m128i key;
        _mm_storeu_si128(&key, g_ActivityKey_1415BC840);
        ActivityGroups& table = mapping->activityGroups;
        const unsigned handle = Find_14033F6A0(&table, reinterpret_cast<Activity*>(&key));
        int bucket = handle >> 16;
        if (bucket < table.count)
        {
            u64 storage = reinterpret_cast<u64>(table.groups);
            u64 offset = ByteOffset(sizeof(ActivityGroup) * bucket);
            const ActivityGroup& list = *reinterpret_cast<const ActivityGroup*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(storage)) + offset);
            if (u16(handle) < list.count)
            {
                const ActivityGroup& current = *reinterpret_cast<const ActivityGroup*>(ByteOffset(storage) + offset);
                const Activity& info = current.activities[u16(Index(handle))];
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(info.value));
            }
        }
    }
    return int(empty);
}


template<class T>
static FORCEINLINE T& Field(void* p, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(p) + offset);
}

struct Entry { Actor* actor; unsigned serial; byte pad[36]; };
struct Contact { byte pad[0x2c]; float lastTime; };
struct Node { byte pad[16]; Contact* contact; };
struct Tree { void* compare; Node* nodes; };
struct State { unsigned type; float until; };
struct Group
{
    byte pad[0xc4];
    unsigned target;
    float time;
    byte gap[0x100 - 0xcc];
    State states[2];
};
struct Flags { unsigned reserved; long bits[8]; };
struct Globals { byte pad[0x10]; float time; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" byte AI_FindContact_140F35900(Tree*, Actor**);
extern "C" int SelectSchedule_140EDBD10(Actor*);
extern "C" Flags* GetFlags_140CA5FE0(Group*, Actor*);
extern "C" bool CAI_CanUseBehaviorMove_AT(Actor*);

// @decomp va=0x140edbf10 symbol=SelectNpcSchedule_140EDBF10 status=cleaned name=SelectNpcSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNpcSchedule_140EDBF10(Actor* self)
{
    u64 empty = ByteOffset(0);
    if (byte(Field<unsigned>(self, 0x5a38) >> 2) & 1)
    {
        if (!Field<StudioHdr*>(self, 0xfd8))
        {
            int id = Field<short>(self, 0xde);
            if (g_Models_14D4EC360->Find(id))
                UpdateModel_140B4F170(self);
        }
        StudioHdr* model = Field<StudioHdr*>(self, 0xfd8);
        if (model && model->header)
        {
            ActivityMap* mapping = model->mapping;
            if (!mapping)
                model->mapping = mapping = GetMapping_14033EC70(model);
            int count = LookupActivity(mapping, empty);
            _ReadWriteBarrier();
            if (count > 0)
                return 25;
        }
    }
    void* contacts = Field<void*>(self, 0x5cd0);
    auto& tree = Field<Tree>(contacts, 0x18);
    Actor* key = reinterpret_cast<Actor*>(empty);
    byte index = AI_FindContact_140F35900(&tree, &key);
    if (index == 255)
    {
        key = reinterpret_cast<Actor*>(empty);
        index = AI_FindContact_140F35900(&tree, &key);
    }
    Contact* contact = index == 255 ? nullptr : Field<Tree>(contacts, 0x18).nodes[index].contact;
    float last = contact ? contact->lastTime : -3.402823466e38f;
    if (3.f > g_Globals_14D4EC368->time - last)
        return 4;
    if ((Field<unsigned>(self, 0x5a34) & 0x18000) && (Field<byte>(self, 0x5bfc) & 4))
        return 30;
    int schedule = SelectSchedule_140EDBD10(self);
    if (schedule)
        return schedule;
    if (byte(Field<unsigned>(self, 0x5a38) >> 30) & 1)
        return 96;
    if ((byte(Field<unsigned>(self, 0x5a3c) >> 2) & 1) && (Field<byte>(self, 0x5bfc) & 2))
    {
        void* state = Field<void*>(self, 0x5a08);
        if (!state || Field<int>(state, 0x4c) != 2)
            return 11;
    }
    if ((byte(Field<unsigned>(self, 0x5a34) >> 9) & 1) && !Field<void*>(self, 0x6448))
    {
        auto* group = Field<Group*>(self, 0x5dd0);
        if (!group)
            return 7;
        float now = g_Globals_14D4EC368->time;
        if (0.5f > now - group->time)
            return 6;
        union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
        handle = group->target;
        if (handle == ~0u)
            return 7;
        const auto& slot = g_Entities_14241F1A8[size_t(keyIndex)];
        if (slot.serial != serial || !slot.actor)
            return 7;
        Actor* actor = slot.actor;
        State* scan = group->states;
        for (s64 i = empty; i < 2; ++i, ++scan)
            if (scan->until > now && scan->type - 1 <= 2)
                return 6;
        for (int i = 1; i <= 3; ++i)
            if (GetFlags_140CA5FE0(group, actor)->bits[s64(i) >> 5] & (1u << (i & 31)))
                return 6;
        return 7;
    }
    if (CAI_CanUseBehaviorMove_AT(self))
        return 73;
    int fallback = Field<int>(self, 0x5988);
    return fallback ? fallback : 8;
}
}
