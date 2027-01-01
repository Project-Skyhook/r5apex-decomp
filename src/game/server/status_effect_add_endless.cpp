// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/index_bits.h"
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
    u8 pad[0x78];
    short* flags;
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
extern "C" u32 NextEffectID_140C33400();
struct Effect
{
    struct Table { void (*Changed)(Effect*, u32*); }* table;
    u32 value;

    FORCEINLINE u32 Assign(int type, u32 level)
    {
        u32 id = (u32(type) << 10) | NextEffectID_140C33400();
        id = (((id << 8) | level) << 7) | 1;
        if (value != id)
        {
            table->Changed(this, &value);
            value = id;
        }
        return value;
    }
};
static_assert(sizeof(Effect) == 16, "Replicated effect stride");
static_assert(sizeof(Entity) == 0xae8, "Base entity layout");

template<size_t Offset, size_t Count>
struct WithEffects : Entity
{
    u8 reserved[Offset - sizeof(Entity)];
    Effect effects[Count];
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

// The class dictionary groups entities by name and notifies creation listeners.
static DECOMP_NOINLINE void RegisterEntity_140D37B30(void*, Entity* entity)
{
    if (!entity)
        return;
    const char* name = entity->className;
    Entry entry = { name && *name ? name : nullptr, nullptr };
    int bucket = 0, index = 0;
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
    _InterlockedAnd16(g_globals_14D4EC368->flags + 32 + plugin->index, -33);
    InitPlugin_140D649B0(plugin);
    plugin->methods->SetOwner(plugin, entity);
    return true;
}
}
using namespace StatusEffect;

// @decomp va=0x140c33a10 symbol=StatusEffect_AddEndless_140C33A10 status=cleaned name=StatusEffect_AddEndless subsys=server_and_world
extern "C" DECOMP_NOINLINE int StatusEffect_AddEndless_140C33A10(
    Entity* entity, int type, float severity)
{
    if (!entity)
    {
        ReportError_1408DDB70("%s passed null ent", "StatusEffect_AddEndless");
        return -1;
    }
    if (type < 0 || type >= g_count_14D4EB698)
    {
        ReportError_1408DDB70("Effect type #%d is not a valid index. Only values from script enum '%s' are valid.\n",
                              type, "eStatusEffect");
        return -1;
    }
    Effect* effects;
    size_t count;
    if (entity->methods->IsPlayer(entity))
    {
        count = 10;
        effects = static_cast<WithEffects<0x7400, 10>*>(entity)->effects;
    }
    else if (entity->methods->IsNPC(entity))
    {
        count = 6;
        effects = static_cast<WithEffects<0x6500, 6>*>(entity)->effects;
    }
    else if (entity->methods->HasInlineEffects(entity))
    {
        count = 10;
        effects = static_cast<WithEffects<0xc60, 10>*>(entity)->effects;
    }
    else
    {
        count = 1;
        Entity* plugin;
        if (!GetPlugin(entity, plugin))
        {
            ReportError_1408DDB70("Could not get or set up status effects for entity '%s' (this can only be done on the server)",
                              entity->className ? entity->className : "");
            return -1;
        }
        effects = static_cast<WithEffects<0xb28, 1>*>(plugin)->effects;
    }
    for (size_t i = 0; i < count; ++i)
    {
        if (effects[i].value)
            continue;
        OnStatusChanged_140C33110(entity);
        __m128 amount = _mm_set_ss(severity);
        amount = _mm_max_ss(amount, _mm_setzero_ps());
        amount = _mm_min_ss(amount, _mm_set_ss(1.0f));
        u32 level = int(_mm_cvtss_f32(amount) * 255.0f);
        const auto invalid = IndexOps::ThroughSimd(~0u);
        u32 result = effects[i].Assign(type, level);
        if (result == invalid)
            result = effects[i].Assign(type, IndexOps::ThroughCarry(level));
        return result;
    }
    return IndexOps::ThroughSimd(~0u);
}
