// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sw1_status_stop_large.cpp ---
namespace src_u0 {
// Server status effect stop.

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
    byte gap4[0x44];
    u32 sequence;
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
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void Entity_MarkNetworkDirty_140C33110(Entity*);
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
    virtual void Changed(void*) = 0;
    NetVar<u32, 8, Timed> id;
    NetVar<float, 12, Timed> end;
    NetVar<float, 16, Timed> easeOut;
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

    template<bool TimedOnly>
    FORCEINLINE void Bind(Entity* entity, size_t offset, size_t endlessOffset, size_t count, size_t numEndless)
    {
        if (TimedOnly)
        {
            timedCount = count;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + offset);
        }
        else
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + offset);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + endlessOffset);
            timedCount = count;
            endlessCount = numEndless;
        }
    }

    template<bool TimedOnly = false>
    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
            Bind<TimedOnly>(entity, 0x7310, 0x7400, 10, 10);
        else if (entity->methods->IsNPC(entity))
            Bind<TimedOnly>(entity, 0x64b8, 0x6500, 3, 6);
        else if (entity->methods->HasInlineEffects(entity))
            Bind<TimedOnly>(entity, 0xb70, 0xc60, 10, 10);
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

static DECOMP_NOINLINE bool FindSlot_140C331B0(
    void*, int type, Timed* effects, size_t count, size_t* out)
{
    float now = g_globals_14D4EC368->time;
    for (size_t i = 0; i < count; ++i)
    {
        if (now > effects[i].end.data && !(effects[i].remaining.data > 0))
        {
            *out = i;
            return true;
        }
    }

    constexpr float infinite = 3.402823466e+38f;
    float otherEnd = infinite, sameEnd = infinite;
    size_t other = size_t(-1), same = size_t(-1);
    for (size_t i = 0; i < count; ++i)
    {
        int effectType = (int(effects[i].id.data) >> 25) & 127;
        float end = effects[i].remaining.data > 0 ? infinite : effects[i].end.data;
        if (effectType == type)
        {
            if (end <= sameEnd)
            {
                sameEnd = end;
                same = i;
            }
        }
        else if (end <= otherEnd)
        {
            otherEnd = end;
            other = i;
        }
    }
    *out = same != size_t(-1) ? same : other;
    return true;
}

extern "C" u32 Server_AdvanceEffectSequence();
static FORCEINLINE u32 AllocateID()
{
    Entity* world = g_world_14D4ECEF8;
    u32 current = world->sequence;
    u32 next = (current + 1) & 1023;
    if (current != next)
    {
        if (world->index != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[world->index], 0x200);
        world->sequence = next;
    }
    return current;
}
}
using namespace StatusEffect;

// @decomp va=0x140c33450 size=720 symbol=StatusEffect_AddTimed_140C33450 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int StatusEffect_AddTimed_140C33450(
    Entity* entity, int type, float severity, float duration, float easeOut)
{
    Effects list;
    if (!list.Get<true>(entity))
        DevWarning_8ddb70("Could not get or set up status effects for entity '%s' (this can only be done on the server)",
                              entity->className ? entity->className : "");
    size_t index;
    if (!FindSlot_140C331B0(entity, type, list.timed, list.timedCount, &index))
        return -1;
    Entity_MarkNetworkDirty_140C33110(entity);
    Timed& slot = list.timed[index];
    u32 sequence = AllocateID();
    __m128 amount = _mm_set_ss(severity);
    amount = _mm_max_ss(amount, _mm_setzero_ps());
    amount = _mm_min_ss(amount, _mm_set_ss(1.0f));
    u32 level = int(_mm_cvtss_f32(amount) * 255.0f);
    slot.id.Set(((((u32(type) << 10) | sequence) << 8) | level) << 7);
    if (slot.id.data == ~0u)
        slot.id.Set(((((u32(type) << 10) | Server_AdvanceEffectSequence()) << 8) | level) << 7);
    slot.end.Set(duration + g_globals_14D4EC368->time);
    slot.easeOut.Set(easeOut);
    return slot.id.data;
}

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
                Entity_MarkNetworkDirty_140C33110(entity);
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
            if ((!(now > timed.end.data) || timed.remaining.data > 0) && id == timed.id.data)
            {
                list.timed[int(i)].end.Clear();
                list.timed[int(i)].remaining.Clear();
                Entity_MarkNetworkDirty_140C33110(entity);
                return true;
            }
        }
    }
    return false;
}
} // namespace src_u0

// --- Merged from sw2_create_dissolve_large.cpp ---
namespace src_u1 {
// Server CEntityDissolve helper: create dissolve.

namespace
{
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* prefix[0xf8 / 8];
    void (*SetParent)(Entity*, Entity*, int);
    void* gap[(0x2e8 - 0x100) / 8];
    bool (*IsPlayer)(Entity*);
    void* tail[(0x6f8 - 0x2f0) / 8];
    void (*Changed)(Entity*, void*);
};
struct Entity
{
    Methods* methods;
    unsigned handle;
    byte pad[0x58 - 0xc];
    short index;
    byte reserved[0x68 - 0x5a];
    const char* model;
    void* extra;
    const char* className;
    byte gap[0x230 - 0x80];
    unsigned eflags, flags;
    byte gap2[0x48c - 0x238];
    int health;
    byte pad2[9];
    byte dead;
    byte pad3[0x554 - 0x49a];
    Vector local;
    byte pad4[0x578 - 0x560];
    unsigned key;
    Entity* prev;
    Entity* next;
    byte pad5[0x5c0 - 0x590];
    unsigned effect;
    byte pad6[0xb10 - 0x5c4];
    float start;
    byte pad7[0xb38 - 0xb14];
    bool kill;
    int type;
    Vector origin;
    int magnitude;
    byte pad8[0xd00 - 0xb50];
    float dissolveTime;
};
struct Entry { const char* name; Entity* first; };
struct Bucket { Entry* items; s64 capacity, grow; int count; };
struct Listener { virtual void Created(Entity*) = 0; };
extern "C" Listener** g_Listeners_14279F208;
extern "C" int g_NumListeners_14279F220;
extern "C" Bucket* g_Classes_165C55790;
extern "C" bool Lookup_140D87200(void*, Entry*, int*, int*);
extern "C" void Grow_14033FAE0(Bucket*, int);

static DECOMP_NOINLINE void Created_140D37B30(void*, Entity* entity)
{
    if (!entity)
        return;
    Entry entry = {entity->className && *entity->className ? entity->className : nullptr, nullptr};
    int bucket, slot = 0;
    if (!Lookup_140D87200(nullptr, &entry, &bucket, &slot))
    {
        Bucket& list = g_Classes_165C55790[bucket];
        slot = list.count;
        Grow_14033FAE0(&list, 1);
        list.items[slot] = entry;
    }
    entity->key = unsigned(bucket) << 16 | slot;
    Entry& link = g_Classes_165C55790[entity->key >> 16].items[u16(entity->key)];
    if (link.first)
        link.first->prev = entity;
    entity->next = link.first;
    link.first = entity;
    for (int i = g_NumListeners_14279F220 - 1; i >= 0; --i)
        g_Listeners_14279F208[i]->Created(entity);
}

struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, T value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
struct Unknown { void* methods; Entity* entity; };
struct Factory
{
    virtual void Reserved() = 0;
    virtual Unknown* Create(const char*) = 0;
};
struct Damage { u64 fields[16]; };
extern "C" void InitDamage_140C37940(Damage*, Entity*, Entity*, float, unsigned);
extern "C" void ApplyDamage_140CE7940(Entity*, Damage*);
extern "C" Factory* Factory_140E36520();
extern "C" short g_index_141725748;
extern "C" void Spawn_140D35C90(Entity*);
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" Vector g_zero_167215060;
extern "C" Vector g_angles_167215070;
extern "C" void Invalidate_140B5DFD0(Entity*, int);
extern "C" void SetOrigin_140D02180(Entity*, const Vector*);
extern "C" void SetAngles_140D02300(Entity*, const Vector*);
extern "C" void Start_140D36160(Entity*);
}

// @decomp va=0x140d36400 symbol=CreateDissolve_140D36400 status=cleaned name=CEntityDissolve::Create subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* CreateDissolve_140D36400(Entity* self, const char*, float time, int type, bool kill)
{
    if (kill && self->methods->IsPlayer(self) && !self->dead)
    {
        Damage damage;
        InitDamage_140C37940(&damage, self, self, float(self->health), 0x200400);
        ApplyDamage_140CE7940(self, &damage);
    }
    Unknown* created = Factory_140E36520()->Create("env_entity_dissolver");
    g_index_141725748 = -1;
    Entity* effect;
    if (!created)
        effect = nullptr;
    else
    {
        effect = created->entity;
        Created_140D37B30(nullptr, effect);
    }
    Assign(effect, effect->type, type);
    Assign(effect, effect->kill, kill);
    Spawn_140D35C90(effect);
    const char* model = Intern_14047BDA0(g_StringPool_1657893A8, "sprites/blueglow1.vmt");
    effect->model = model && *model ? model : nullptr;
    effect->methods->SetParent(effect, self, -1);
    const Vector& zero = g_zero_167215060;
    if (zero.x != effect->local.x || zero.y != effect->local.y || zero.z != effect->local.z)
    {
        Invalidate_140B5DFD0(effect, 1);
        SetOrigin_140D02180(effect, &zero);
    }
    SetAngles_140D02300(effect, &g_angles_167215070);
    Assign(effect, effect->start, time);
    Start_140D36160(effect);
    return effect;
}
} // namespace src_u1

// --- Merged from sw2_laser_keys_large.cpp ---
namespace src_u2 {
// Server CEnvLaser helper: laser key value.


namespace
{
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x68 - 0x5a];
    const char* model;
    byte reserved[0xb18 - 0x70];
    byte friendly[3];
    byte pad2[0xb84 - 0xb1b];
    float width;
    byte pad3[12];
    float noise;
    float unused;
    float scroll;
};
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);

struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, const T& value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" int ToInt_1411ADD80(const char*);

static DECOMP_NOINLINE void StringToInt4_14047D7F0(int* values, int, const char* input)
{
    char text[128];
    CopyText_1411BD6D0(text, input, sizeof(text));
    text[127] = 0;
    char* cursor = text;
    char* start = text;
    ptrdiff_t i;
    for (i = 0; i < 4; ++i)
    {
        values[i] = ToInt_1411ADD80(start);
        while (*cursor && *cursor != ' ')
            ++cursor;
        if (!*cursor)
            break;
        start = ++cursor;
    }
    for (++i; i < 4; ++i)
        values[i] = 0;
}
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}


extern "C" double ToDouble_1411B2F0C(const char*);
extern "C" bool BaseKeyValue_140B5B2E0(Entity*, const char*, const char*);
}


// @decomp va=0x140d43870 symbol=LaserKeyValue_140D43870 status=cleaned name=CEnvLaser::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LaserKeyValue_140D43870(Entity* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "width"))
    {
        float width = float(ToDouble_1411B2F0C(value));
        Assign(self, self->width, width > 102.3f ? 102.3f : width);
    }
    else if (!Compare_140466D30(key, "NoiseAmplitude"))
        Assign(self, self->noise, float(ToInt_1411ADD80(value)));
    else if (!Compare_140466D30(key, "TextureScroll"))
        Assign(self, self->scroll, float(ToInt_1411ADD80(value)));
    else if (!Compare_140466D30(key, "texture"))
    {
        const char* name = value && *value ? Intern_14047BDA0(g_StringPool_1657893A8, value) : nullptr;
        self->model = name && *name ? name : nullptr;
    }
    else if (!Compare_140466D30(key, "rendercolorFriendly"))
    {
        int rgba[4];
        StringToInt4_14047D7F0(rgba, 4, value);
        Assign(self, self->friendly[0], reinterpret_cast<const byte&>(rgba[0]));
        Assign(self, self->friendly[1], reinterpret_cast<const byte&>(rgba[1]));
        Assign(self, self->friendly[2], reinterpret_cast<const byte&>(rgba[2]));
        return true;
    }
    else
        return BaseKeyValue_140B5B2E0(self, key, value);
    return true;
}
} // namespace src_u2
