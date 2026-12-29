// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

namespace WeaponActivity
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
struct Entity;
struct Model;
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*Lookup)(ModelInfo*, int);
    }* methods;
};
struct AnimState
{
    byte pad[0x1c0];
    Entity* entity;
};
struct GlobalState
{
    byte pad[0x10];
    float time;
};
struct NetworkState
{
    virtual void Notify(void*) = 0;
};

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" GlobalState* g_Globals_14D4EC368;
extern "C" void LoadModel_140B4F170(Entity*);
extern "C" ActivityMap* BuildCache_14033EC70(Model*);
extern "C" __m128i g_ActivityKey_1415BC9C0;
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
extern "C" __declspec(dllexport) unsigned KeepWeaponActivityLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

static __forceinline int LookupActivity(ActivityMap* mapping)
{
    if (mapping->header)
    {
        __m128i key;
        _mm_storeu_si128(&key, g_ActivityKey_1415BC9C0);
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

extern "C" void StateChanged_140B5DFD0(Entity*, int);
extern "C" void QueueAnimating_140CCCCA0(Entity*);
extern "C" byte AnimState_CheckActivityRange(AnimState*, int, int, float);

template<typename T, class Owner>
static FORCEINLINE T& At(Owner* owner, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(owner) + offset);
}

// @decomp va=0x140f7bfc0 symbol=StartWeaponActivity_140F7BFC0 status=cleaned name=StartWeaponActivity subsys=particles
extern "C" DECOMP_NOINLINE bool StartWeaponActivity_140F7BFC0(AnimState* self, int* result)
{
    Entity* entity = self->entity;
    if (!At<Model*>(entity, 0xfd8))
    {
        if (g_ModelInfo_14D4EC360->methods->Lookup(g_ModelInfo_14D4EC360, At<short>(entity, 0xde)))
            LoadModel_140B4F170(entity);
    }
    auto* model = At<Model*>(entity, 0xfd8);
    if (!model || !At<void*>(model, 8))
        return false;
    auto* cache = At<ActivityMap*>(model, 0x858);
    if (!cache)
        At<ActivityMap*>(model, 0x858) = cache = BuildCache_14033EC70(model);
    constexpr int activity = 0x31f;
    const int count = LookupActivity(cache);
    _ReadWriteBarrier();
    if (count <= 0)
        return false;

    entity = self->entity;
    if (At<byte>(entity, 0x6ecc) && At<int>(entity, 0x5cf0) != At<int>(entity, 0x6ec8))
    {
        const auto* globals = g_Globals_14D4EC368;
        auto& time = *reinterpret_cast<float*>(ByteOffset(reinterpret_cast<u64>(&At<float>(entity, 0x5cf4))));
        if (time != globals->time)
        {
            reinterpret_cast<NetworkState*>(reinterpret_cast<byte*>(entity) + 0x5a90)->Notify(&time);
            time = globals->time;
            entity = self->entity;
        }
        auto& blend = At<float>(entity, 0xfe4);
        if (blend != 0.f)
        {
            blend = 0.f;
            StateChanged_140B5DFD0(entity, 8);
            QueueAnimating_140CCCCA0(entity);
        }
    }
    else
    {
        if (AnimState_CheckActivityRange(self, activity, activity, At<float>(entity, 0x5cf4)))
            return false;
        *result = activity;
        return true;
    }
    *result = activity;
    return true;
}
}
