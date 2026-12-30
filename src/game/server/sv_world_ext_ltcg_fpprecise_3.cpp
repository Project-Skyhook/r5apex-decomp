// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_instance.h"

// --- Merged from sw1_clip_bounds_large.cpp ---
namespace src_u0 {
// Server clip to bounds.

namespace WorldBounds
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
extern "C" Vector g_invalid_141F06DE0;

static FORCEINLINE float Distance(const Vector& normal, const Vector& origin, const Vector& point)
{
    return (point.x - origin.x) * normal.x + (point.y - origin.y) * normal.y + (point.z - origin.z) * normal.z;
}

static FORCEINLINE void Intersect(Vector& destination, const Vector& source, float a, float b)
{
    float inverse = 1.0f / (a - b);
    Vector result;
    result.x = source.x + (destination.x - source.x) * a * inverse;
    result.y = source.y + (destination.y - source.y) * a * inverse;
    result.z = source.z + (destination.z - source.z) * a * inverse;
    destination = result;
}

static DECOMP_NOINLINE bool ClipPlane_140430300(
    const Vector& normal, const Vector& origin, Vector& start, Vector& end, float tolerance)
{
    float a = Distance(normal, origin, start) + tolerance;
    float b = Distance(normal, origin, end) + tolerance;
    if (a >= 0)
    {
        if (!(b >= 0))
            Intersect(end, start, a, b);
    }
    else if (b >= 0)
        Intersect(start, end, b, a);
    else
    {
        start = g_invalid_141F06DE0;
        end = g_invalid_141F06DE0;
        return false;
    }
    return true;
}
}
using namespace WorldBounds;

// @decomp va=0x140c425d0 symbol=ClipToBounds_140C425D0 status=cleaned name=ClipToBounds subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ClipToBounds_140C425D0(Vector& start, Vector& end, float low, float high)
{
    if ((start.x < low) | (start.y < low) | (start.z < low) |
        (end.x < low) | (end.y < low) | (end.z < low) |
        (start.x > high) | (start.y > high) | (start.z > high) |
        (end.x > high) | (end.y > high) | (end.z > high))
    {
        Vector mins{low, low, low}, maxs{high, high, high};
        ClipPlane_140430300({1, 0, 0}, mins, start, end, 0);
        ClipPlane_140430300({0, 1, 0}, mins, start, end, 0);
        ClipPlane_140430300({0, 0, 1}, mins, start, end, 0);
        ClipPlane_140430300({-1, 0, 0}, maxs, start, end, 0);
        ClipPlane_140430300({0, -1, 0}, maxs, start, end, 0);
        ClipPlane_140430300({0, 0, -1}, maxs, start, end, 0);
        if (g_invalid_141F06DE0.x == start.x && g_invalid_141F06DE0.y == start.y && g_invalid_141F06DE0.z == start.z)
            return false;
    }
    return true;
}
} // namespace src_u0

// --- Merged from sw1_reset_status_large.cpp ---
namespace src_u1 {
// Server status effect reset.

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

// @decomp va=0x140c36de0 symbol=StatusEffect_Reset_140C36DE0 status=cleaned name=StatusEffect_Reset subsys=server_and_world
extern "C" DECOMP_NOINLINE void StatusEffect_Reset_140C36DE0(Entity* entity)
{
    Effects list;
    if (!list.Get(entity))
        return;
    for (size_t i = 0; i < list.timedCount; ++i)
    {
        list.timed[i].end.Clear();
        list.timed[i].remaining.Clear();
    }
    for (size_t i = 0; i < list.endlessCount; ++i)
        list.endless[i].value.Clear();
}
} // namespace src_u1

// --- Merged from sw1_sprite_spawn_large.cpp ---
namespace src_u2 {
// Server CSprite sprite spawn.

namespace ServerSprites
{
struct Sprite;
struct Info;
struct Angles { float x, y, z; };
struct Methods
{
    void* pad[24];
    void (*Precache)(Sprite*);
};
struct InfoMethods
{
    void* pad;
    void* (*GetModel)(Info*, int);
    void* gap[9];
    int (*GetFrameCount)(Info*, void*);
};
struct Info { InfoMethods* methods; };
struct Globals
{
    u8 pad[0x10];
    float curtime;
    u8 clockGap[0x64];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
extern "C" Info* g_models_14D4EC360;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void SetMoveType_140CFA4A0(Sprite*, int, int);
extern "C" void SetModel_140B61AB0(Sprite*, const char*);
extern "C" void AddEffects_140B59DB0(Sprite*, int);
extern "C" void SetThinkTime_140B5CEC0(Sprite*, float, const char*);
extern "C" void TurnOn_140C32590(Sprite*);
extern "C" void SetLocalAngles_140D02300(Sprite*, const Angles*);
extern "C" void SetScale_140C32520(Sprite*, float);

struct Sprite
{
    Methods* methods;
    u8 pad[0x30];
    void (*think)(Sprite*);
    u8 thinkGap[0x18];
    short index;
    u8 gap[14];
    const char* modelName;
    u8 pad2[0x6e];
    short modelIndex;
    u8 color[3];
    u8 alpha;
    u8 pad3[0x154];
    const char* name;
    u8 gap2[0xe8];
    u8 collision[0x238];
    Angles angles;
    u8 pad4[0x48];
    int spawnFlags;
    u8 pad5[0x564];
    float frame;
    float fadeTime;
    u8 gap3[4];
    int brightness;
    float brightnessTime;
    float scale;
    float scaleTime;
    u8 gap4[4];
    float glowProxy;
    u8 gap5[8];
    float maxFrame;

    template<class T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
            field = value;
        }
    }
};

template<class T, class L, class H>
static inline T ClampValue(const T& value, const L& low, const H& high)
{
    if (value < low)
        return low;
    if (value > high)
        return high;
    return value;
}

static DECOMP_NOINLINE void SetBrightness_140C324A0(Sprite* sprite, int value, float duration)
{
    sprite->Set(sprite->brightness, value);
    sprite->Set(sprite->brightnessTime, duration);
}
}
using namespace ServerSprites;

// @decomp va=0x140c31a90 symbol=SpriteSpawn_140C31A90 status=cleaned name=CSprite::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpriteSpawn_140C31A90(Sprite* sprite)
{
    SetSolid_140B72690(sprite->collision, 0);
    SetMoveType_140CFA4A0(sprite, 0, 0);
    sprite->Set(sprite->frame, 0.0f);
    sprite->methods->Precache(sprite);
    SetModel_140B61AB0(sprite, sprite->modelName ? sprite->modelName : "");
    void* model = g_models_14D4EC360->methods->GetModel(g_models_14D4EC360, sprite->modelIndex);
    sprite->maxFrame = float(g_models_14D4EC360->methods->GetFrameCount(g_models_14D4EC360, model)) - 1.0f;
    AddEffects_140B59DB0(sprite, 0x50);
    if (sprite->glowProxy > 64.0f)
        sprite->Set(sprite->glowProxy, 64.0f);
    if (sprite->name && !(sprite->spawnFlags & 1))
    {
        AddEffects_140B59DB0(sprite, 0x20);
        SetThinkTime_140B5CEC0(sprite, -1.0f, nullptr);
    }
    else
        TurnOn_140C32590(sprite);
    if (sprite->angles.y != 0 && sprite->angles.z == 0)
    {
        Angles angles = sprite->angles;
        angles.z = angles.y;
        angles.y = 0;
        SetLocalAngles_140D02300(sprite, &angles);
    }
    float scale = sprite->scale;
    if (scale < 0 || scale > 64.0f)
        scale = ClampValue(sprite->scale, 0, 64.0f);
    SetBrightness_140C324A0(sprite, sprite->alpha, 0.0f);
    sprite->Set(sprite->scaleTime, 0.0f);
    SetScale_140C32520(sprite, scale);
}

static_assert(offsetof(Sprite, think) == 0x38, "Sprite think callback");
static_assert(offsetof(Sprite, fadeTime) == 0xb20, "Sprite fade time");
extern "C" void Sprite_AnimateUntilDead_140C322E0(Sprite*);

// @decomp va=0x140c30640 size=80 symbol=Sprite_StartFade_140C30640 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Sprite_StartFade_140C30640(Sprite* sprite)
{
    SetBrightness_140C324A0(sprite, 0, 0.25f);
    sprite->think = Sprite_AnimateUntilDead_140C322E0;
    sprite->fadeTime = g_globals_14D4EC368->curtime + 0.25f;
    SetThinkTime_140B5CEC0(sprite, g_globals_14D4EC368->curtime, nullptr);
}

// @decomp va=0x140c305f0 size=71 symbol=Sprite_FadeOverTime_140C305F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Sprite_FadeOverTime_140C305F0(Sprite* sprite, float duration)
{
    SetBrightness_140C324A0(sprite, 0, duration);
    sprite->think = Sprite_AnimateUntilDead_140C322E0;
    sprite->fadeTime = duration + g_globals_14D4EC368->curtime;
    SetThinkTime_140B5CEC0(sprite, g_globals_14D4EC368->curtime, nullptr);
}
} // namespace src_u2

// --- Merged from sw1_status_clear_large.cpp ---
namespace src_u3 {
// Server status effect stop all.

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

// @decomp va=0x140c34360 symbol=StatusEffect_StopAll_140C34360 status=cleaned name=StatusEffect_StopAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void StatusEffect_StopAll_140C34360(Entity* entity)
{
    Effects list;
    if (!list.Get(entity))
        return;
    for (size_t i = 0; i < list.endlessCount; ++i)
    {
        list.endless[i].value.Clear();
        OnStatusChanged_140C33110(entity);
    }
    for (size_t i = 0; i < list.timedCount; ++i)
    {
        list.timed[i].end.Clear();
        list.timed[i].remaining.Clear();
        OnStatusChanged_140C33110(entity);
    }
}
} // namespace src_u3

// --- Merged from sw1_status_dur_large.cpp ---
namespace src_u4 {
// Server status effect set new duration.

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


// @decomp va=0x140c33c90 symbol=StatusEffect_SetNewDuration_140C33C90 status=cleaned name=StatusEffect_SetNewDuration subsys=server_and_world
extern "C" DECOMP_NOINLINE bool StatusEffect_SetNewDuration_140C33C90(Entity* entity, u32 id, float duration)
{
    if (!entity)
    {
        ReportError_1408DDB70("%s passed = null ent", "StatusEffect_SetNewDuration");
        return false;
    }
    if (id == ~0u)
    {
        _ReadWriteBarrier();
        return false;
    }
    Effects list;
    if (!list.Get(entity))
        return false;
    float now = g_globals_14D4EC368->time;
    for (size_t i = 0; i < list.timedCount; ++i)
    {
        Timed& timed = list.timed[i];
        if ((!(now > timed.end.data) || timed.remaining.data > 0) && id == timed.id)
        {
            Timed& found = list.timed[int(i)];
            OnStatusChanged_140C33110(entity);
            if (found.remaining.data > 0)
                found.remaining.Set(duration);
            else
                found.end.Set(duration + g_globals_14D4EC368->time);
            return true;
        }
    }
    return false;
}
} // namespace src_u4

// --- Merged from sw1_status_is_paused_large.cpp ---
namespace src_u5 {
// Server script status effect is paused.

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
} // namespace src_u5

// --- Merged from sw1_status_severities_large.cpp ---
namespace src_u6 {
// Server status effect get severities.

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
    void* gap4[48];
    Entity* (*Next)(Entity*);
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

static FORCEINLINE float Ease(float x)
{
    __m128 phase = _mm_add_ps(_mm_set1_ps(x * 3.141592654f), _mm_set_ss(1.570796327f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197467f), phase));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(quadrant, _mm_set1_epi32(1)), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(quadrant, _mm_set1_epi32(2)), 30));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(1.57080078125f), q));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(-4.453584552e-6f), q));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(-8.705515198e-10f), q));
    __m128 z = _mm_mul_ps(phase, phase);
    __m128 c = _mm_set1_ps(2.468598905e-5f);
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(-0.001388881588f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(0.04166666046f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(1.0f));
    __m128 s = _mm_set1_ps(-0.0001958646171f);
    s = _mm_add_ps(_mm_mul_ps(s, z), _mm_set1_ps(0.008332686499f));
    s = _mm_add_ps(_mm_mul_ps(s, z), _mm_set1_ps(-0.1666666269f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(z, phase)), phase);
    __m128 wave = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, c), _mm_and_ps(mask, s)), sign);
    return (1.0f - _mm_cvtss_f32(wave)) * 0.5f;
}

static FORCEINLINE int EffectType(int id)
{
    return (id >> 25) & 127;
}
static FORCEINLINE float Severity(int id)
{
    return float((id >> 7) & 255) / 255.0f;
}

static DECOMP_NOINLINE float TimedSeverity_140C347F0(const Timed* timed)
{
    float now = g_globals_14D4EC368->time;
    bool paused = timed->remaining.data > 0;
    float remaining = paused ? timed->remaining.data : timed->end.data - now;
    if (now >= timed->end.data && !paused)
        return 0;
    float amount = Severity(timed->id);
    if (remaining > timed->easeOut)
        return amount;
    return Ease(remaining / timed->easeOut) * amount;
}
}
using namespace StatusEffect;

// @decomp va=0x140c34dc0 symbol=StatusEffect_GetSeverities_140C34DC0 status=cleaned name=StatusEffect_GetSeverities subsys=server_and_world
extern "C" DECOMP_NOINLINE void StatusEffect_GetSeverities_140C34DC0(Entity* entity, float* out)
{
    do
    {
        Effects list;
        if (!list.Get(entity))
            return;
        float now = g_globals_14D4EC368->time;
        for (size_t i = 0; i < list.timedCount; ++i)
        {
            Timed& timed = list.timed[i];
            if (!(now > timed.end.data) || timed.remaining.data > 0)
            {
                float value = TimedSeverity_140C347F0(&timed);
                int type = EffectType(timed.id);
                if (value > out[type])
                    out[type] = value;
            }
        }
        for (size_t i = 0; i < list.endlessCount; ++i)
        {
            int id = list.endless[i].value.data;
            if (id)
            {
                int type = EffectType(id);
                float value = Severity(id);
                if (value > out[type])
                    out[type] = value;
            }
        }
        entity = entity->methods->Next(entity);
    } while (entity);
}
} // namespace src_u6

// --- Merged from sw1_status_severity_large.cpp ---
namespace src_u7 {
// Server status effect get severity.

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
    void* gap4[48];
    Entity* (*Next)(Entity*);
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

static FORCEINLINE float Ease(float x)
{
    __m128 phase = _mm_add_ps(_mm_set1_ps(x * 3.141592654f), _mm_set_ss(1.570796327f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197467f), phase));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(quadrant, _mm_set1_epi32(1)), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(quadrant, _mm_set1_epi32(2)), 30));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(1.57080078125f), q));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(-4.453584552e-6f), q));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(-8.705515198e-10f), q));
    __m128 z = _mm_mul_ps(phase, phase);
    __m128 c = _mm_set1_ps(2.468598905e-5f);
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(-0.001388881588f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(0.04166666046f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(1.0f));
    __m128 s = _mm_set1_ps(-0.0001958646171f);
    s = _mm_add_ps(_mm_mul_ps(s, z), _mm_set1_ps(0.008332686499f));
    s = _mm_add_ps(_mm_mul_ps(s, z), _mm_set1_ps(-0.1666666269f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(z, phase)), phase);
    __m128 wave = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, c), _mm_and_ps(mask, s)), sign);
    return (1.0f - _mm_cvtss_f32(wave)) * 0.5f;
}

static FORCEINLINE int EffectType(int id)
{
    return (id >> 25) & 127;
}
static FORCEINLINE float Severity(int id)
{
    return float((id >> 7) & 255) / 255.0f;
}

static DECOMP_NOINLINE float TimedSeverity_140C347F0(const Timed* timed)
{
    float now = g_globals_14D4EC368->time;
    bool paused = timed->remaining.data > 0;
    float remaining = paused ? timed->remaining.data : timed->end.data - now;
    if (now >= timed->end.data && !paused)
        return 0;
    float amount = Severity(timed->id);
    if (remaining > timed->easeOut)
        return amount;
    return Ease(remaining / timed->easeOut) * amount;
}
}
using namespace StatusEffect;

// @decomp va=0x140c34970 symbol=StatusEffect_GetSeverity_140C34970 status=cleaned name=StatusEffect_GetSeverity subsys=server_and_world
extern "C" DECOMP_NOINLINE void StatusEffect_GetSeverity_140C34970(
    Entity* entity, int type, float* out, float* duration, bool skipPaused)
{
    do
    {
        Effects list;
        if (!list.Get(entity))
            return;
        float now = g_globals_14D4EC368->time;
        for (size_t i = 0; i < list.timedCount; ++i)
        {
            Timed& timed = list.timed[i];
            float left = timed.remaining.data;
            bool paused = left > 0;
            if (skipPaused && paused)
                continue;
            float end = timed.end.data;
            if (now > end && !paused)
                continue;
            if (type != EffectType(timed.id))
                continue;
            float value = TimedSeverity_140C347F0(&timed);
            if (value > *out)
                *out = value;
            float remaining = paused ? left : end - now;
            if (remaining > *duration)
                *duration = remaining;
        }
        for (size_t i = 0; i < list.endlessCount; ++i)
        {
            int id = list.endless[i].value.data;
            if (id && type == EffectType(id))
            {
                float value = Severity(id);
                if (value > *out)
                    *out = value;
                *duration = 3.402823466e+38f;
            }
        }
        entity = entity->methods->Next(entity);
    } while (entity);
}
} // namespace src_u7
