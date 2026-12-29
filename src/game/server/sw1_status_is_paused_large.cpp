// Server script status effect is paused.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;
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
    FORCEINLINE void Set(T value)
    {
        if (data != value)
        {
            auto* owner = reinterpret_cast<Owner*>(reinterpret_cast<u8*>(this) - Offset);
            owner->Changed(&data);
            data = value;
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
    size_t timedCount;

    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
        {
            timedCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x7310);
        }
        else if (entity->methods->IsNPC(entity))
        {
            timedCount = 3;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x64b8);
        }
        else if (entity->methods->HasInlineEffects(entity))
        {
            timedCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0xb70);
        }
        else
        {
            timedCount = 1;
            Entity* plugin;
            if (!GetPlugin(entity, plugin))
                return false;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(plugin) + 0xb10);
        }
        return true;
    }
};
}
using namespace StatusEffect;



extern "C" Entity* CastEntity_141056980(VM*, const Value*, SQTypeTag*);
extern "C" SQTypeTag g_entityTag_1423A29D0;
extern "C" void PushBool_141061CD0(VM*, int);

static FORCEINLINE bool IsPaused(Entity* entity, int id)
{
    if (!entity)
    {
        ReportError_1408DDB70("%s passed = null ent", "StatusEffect_IsPaused");
        return false;
    }
    if (id == -1)
    {
        _ReadWriteBarrier();
        return false;
    }
    Effects list;
    if (!list.Get(entity) || (id & 1))
        return false;
    float now = g_globals_14D4EC368->time;
    for (size_t i = 0; i < list.timedCount; ++i)
    {
        Timed& timed = list.timed[i];
        if ((!(now > timed.end.data) || timed.remaining.data > 0) && id == timed.id)
            return list.timed[int(i)].remaining.data > 0;
    }
    return false;
}

// @decomp va=0x140c86db0 symbol=Script_StatusEffect_IsPaused_140C86DB0 status=cleaned name=Script_StatusEffect_IsPaused subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_StatusEffect_IsPaused_140C86DB0(VM* vm)
{
    const Value& index = vm->args[2];
    int id = index.type == 0x05000002 ? index.integer : int(index.number);
    Value arg = vm->args[1];
    Entity* entity = CastEntity_141056980(vm, &arg, &g_entityTag_1423A29D0);
    PushBool_141061CD0(vm, IsPaused(entity, id));
    return Finish(vm, 1);
}
