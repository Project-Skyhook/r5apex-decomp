// Server status effect stop.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace StatusEffect
{
struct Entity;
struct Methods
{
    void* pad[19];
    void (*SetOwner)(Entity*, Entity*);
    void* gap[50];
    bool (*IsNPC)(Entity*);
    void* gap2[22];
    bool (*IsPlayer)(Entity*);
    void* gap3;
    bool (*HasInlineEffects)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 pad[0x50];
    short index;
    u8 gap[0x1e];
    const char* className;
    u8 gap2[0x4f8];
    u32 classId;
    Entity* prev;
    Entity* next;
    u8 gap3[0x550];
    Entity* plugin;
};
struct Globals
{
    u8 pad[0x28];
    float time;
    u8 gap[0x4c];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
struct Created { void* methods; Entity* entity; };
struct Dictionary
{
    virtual void Unknown() = 0;
    virtual Created* Create(const char*) = 0;
};
extern "C" Dictionary* GetFactoryDictionary_140E36520();
extern "C" short g_forcedIndex_141725748;
extern "C" Entity* g_world_14D4ECEF8;
extern "C" int g_count_14D4EB698;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void InitPlugin_140D649B0(Entity*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void OnStatusChanged_140C33110(Entity*);
template<class T, int Offset, class Owner>
struct NetVar
{
    T data;
    FORCEINLINE void Clear()
    {
        if (data != 0)
        {
            auto* owner = reinterpret_cast<Owner*>(reinterpret_cast<u8*>(this) - Offset);
            owner->Changed(&data);
            data = 0;
        }
    }
};

struct Effect
{
    virtual void Changed(u32*) = 0;
    NetVar<u32, 8, Effect> value;
};

struct Timed
{
    virtual void Changed(float*) = 0;
    u32 id;
    NetVar<float, 12, Timed> end;
    float easeOut;
    NetVar<float, 20, Timed> remaining;
};
struct Entry
{
    const char* name;
    Entity* head;
};
struct Bucket
{
    Entry* entries;
    u8 pad[16];
    int size;
};
struct Listener
{
    virtual void OnCreate(Entity*) = 0;
};
extern "C" Bucket* g_buckets_165C55790;
extern "C" Listener** g_listeners_14279F208;
extern "C" int g_listenerCount_14279F220;
extern "C" bool FindEntry_140D87200(void*, Entry*, int*, int*);
extern "C" void GrowBucket_14033FAE0(Bucket*, int);

static DECOMP_NOINLINE void RegisterEntity_140D37B30(void*, Entity* entity)
{
    if (!entity)
        return;
    const char* name = entity->className;
    Entry entry = { name && *name ? name : nullptr, nullptr };
    int bucket, index = 0;
    if (!FindEntry_140D87200(nullptr, &entry, &bucket, &index))
    {
        Bucket& list = g_buckets_165C55790[bucket];
        index = list.size;
        GrowBucket_14033FAE0(&list, 1);
        list.entries[index] = entry;
    }
    u32 id = (u32(bucket) << 16) | u32(index);
    Entry& found = g_buckets_165C55790[id >> 16].entries[u16(id)];
    entity->classId = id;
    if (found.head)
        found.head->prev = entity;
    entity->next = found.head;
    found.head = entity;
    for (int i = g_listenerCount_14279F220 - 1; i >= 0; --i)
        g_listeners_14279F208[i]->OnCreate(entity);
}

static FORCEINLINE bool GetPlugin(Entity* entity, Entity*& plugin)
{
    plugin = entity->plugin;
    if (plugin)
        return true;
    if (entity == g_world_14D4ECEF8)
        return false;
    Created* created = GetFactoryDictionary_140E36520()->Create("status_effect_plugin");
    g_forcedIndex_141725748 = -1;
    if (!created)
        return false;
    plugin = created->entity;
    RegisterEntity_140D37B30(nullptr, plugin);
    if (!plugin)
        return false;
    entity->plugin = plugin;
    _InterlockedAnd16(&g_globals_14D4EC368->flags->bits[plugin->index], -33);
    InitPlugin_140D649B0(plugin);
    plugin->methods->SetOwner(plugin, entity);
    return true;
}

struct Effects
{
    Timed* timed;
    Effect* endless;
    size_t timedCount, endlessCount;

    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x7310);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x7400);
            timedCount = 10;
            endlessCount = 10;
        }
        else if (entity->methods->IsNPC(entity))
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x64b8);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x6500);
            timedCount = 3;
            endlessCount = 6;
        }
        else if (entity->methods->HasInlineEffects(entity))
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0xb70);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0xc60);
            timedCount = 10;
            endlessCount = 10;
        }
        else
        {
            timedCount = 1;
            endlessCount = 1;
            Entity* plugin;
            if (!GetPlugin(entity, plugin))
                return false;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(plugin) + 0xb10);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(plugin) + 0xb28);
        }
        return true;
    }
};
}
using namespace StatusEffect;

// @decomp va=0x140c33ec0 symbol=StatusEffect_Stop_140C33EC0 status=cleaned name=StatusEffect_Stop subsys=server_and_world
extern "C" DECOMP_NOINLINE bool StatusEffect_Stop_140C33EC0(Entity* entity, u32 id)
{
    Effects list;
    if (!list.Get(entity))
        return false;
    if (id & 1)
    {
        for (size_t i = 0; i < list.endlessCount; ++i)
        {
            if (id == list.endless[i].value.data)
            {
                list.endless[int(i)].value.Clear();
                OnStatusChanged_140C33110(entity);
                return true;
            }
        }
        return false;
    }
    else
    {
        float now = g_globals_14D4EC368->time;
        for (size_t i = 0; i < list.timedCount; ++i)
        {
            Timed& timed = list.timed[i];
            if ((!(now > timed.end.data) || timed.remaining.data > 0) && id == timed.id)
            {
                list.timed[int(i)].end.Clear();
                list.timed[int(i)].remaining.Clear();
                OnStatusChanged_140C33110(entity);
                return true;
            }
        }
    }
    return false;
}
