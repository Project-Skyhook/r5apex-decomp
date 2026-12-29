// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sw1_status_timed_large.cpp ---
namespace src_u0 {
// Server status effect add timed.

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
extern "C" int AddTimed_140C33450(Entity*, int, float, float, float);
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

static FORCEINLINE bool EnsurePlugin(Entity* entity)
{
    if (entity->methods->IsPlayer(entity) || entity->methods->IsNPC(entity) ||
        entity->methods->HasInlineEffects(entity) || entity->plugin)
        return true;
    if (entity == g_world_14D4ECEF8)
        return false;
    Created* created = GetFactoryDictionary_140E36520()->Create("status_effect_plugin");
    g_forcedIndex_141725748 = -1;
    if (!created)
        return false;
    Entity* plugin = created->entity;
    RegisterEntity_140D37B30(nullptr, plugin);
    if (!plugin)
        return false;
    entity->plugin = plugin;
    _InterlockedAnd16(&g_globals_14D4EC368->flags->bits[plugin->index], -33);
    InitPlugin_140D649B0(plugin);
    plugin->methods->SetOwner(plugin, entity);
    return true;
}
}
using namespace StatusEffect;

// @decomp va=0x140c33720 symbol=StatusEffect_AddTimed_140C33720 status=cleaned name=StatusEffect_AddTimed subsys=server_and_world
extern "C" DECOMP_NOINLINE int StatusEffect_AddTimed_140C33720(
    Entity* entity, int type, float severity, float duration, float easeOut)
{
    if (!entity)
    {
        ReportError_1408DDB70("%s passed null ent", "StatusEffect_AddTimed");
        return -1;
    }
    if (type < 0 || type >= g_count_14D4EB698)
    {
        ReportError_1408DDB70("Effect type #%d is not a valid index. Only values from script enum '%s' are valid.\n",
                              type, "eStatusEffect");
        return -1;
    }
    if (!EnsurePlugin(entity))
    {
        ReportError_1408DDB70("Could not get or set up status effects for entity '%s' (this can only be done on the server)",
                              entity->className ? entity->className : "");
        return -1;
    }
    return AddTimed_140C33450(entity, type, severity, duration, easeOut);
}
} // namespace src_u0

// --- Merged from sw3_create_simple_physics_large.cpp ---
namespace src_u1 {
// Server create simple physics.
namespace SimplePhysics
{
struct Vector { float x, y, z; };
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct ModelInfo
{
    struct Methods
    {
        void* pad;
        void* (*GetModel)(ModelInfo*, int);
        void* gap[10];
        int (*GetModelType)(ModelInfo*, void*);
    };
    Methods* methods;
};
extern ModelInfo* g_ModelInfo_14D4EC360;
struct Entity;
struct Object
{
    struct Methods
    {
        void* pad;
        bool (*IsStatic)(Object*);
        void* gap[10];
        void (*EnableMotion)(Object*, bool);
        void (*SetGameData)(Object*, Entity*);
        void* unused;
        void (*SetName)(Object*, const char*);
        void* gap2[7];
        void (*Wake)(Object*);
    };
    Methods* methods;
};
struct Entity
{
    struct Methods
    {
        void* pad[0xb8/8];
        void (*Spawn)(Entity*);
        void* gap[3];
        void (*KeyValue)(Entity*, const char*, const char*);
        void* gap2[(0x578 - 0xe0)/8];
        void (*SetObject)(Entity*, Object*);
        void (*InitObject)(Entity*, Object*);
    };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x68 - 0x5a];
    const char* model;
    char gap3[0xde - 0x70];
    short modelIndex;
    char gap4[0x230 - 0xe0];
    unsigned flags;
    char gap5[0x3a4 - 0x234];
    int collisionGroup;
    char gap6[0x3b8 - 0x3a8];
    Object* object;
    char gap7[0x450 - 0x3c0];
    Vector origin, angles;
    const char* Model() { return model ? model : ""; }
};
inline bool IsDirty(Entity* entity)
{
    unsigned bits = entity->flags >> 11;
    _ReadWriteBarrier();
    return bits & 1;
}
struct Networkable { void* methods; Entity* entity; };
struct Factory
{
    struct Methods { void* pad; Networkable* (*Create)(Factory*, const char*); };
    Methods* methods;
};
extern Factory* Factories_140E36520();
extern short g_Index_141725748;
extern void Created_140D37B30(int, Entity*);
extern void CalcAbsolute_140D00790(Entity*);
extern void SetOrigin_140D01340(Entity*, const Vector&);
extern void SetAngles_140D018F0(Entity*, const Vector&);
extern void Attach_140B5D5E0(Entity*, Object*);
extern void InitNormal_140B5D850(Entity*, int, int, bool, void*, bool);
}
using namespace SimplePhysics;

// @decomp va=0x140d8d760 symbol=CreateSimplePhysics status=cleaned name=CreateSimplePhysics subsys=server_and_world
extern "C" Entity* CreateSimplePhysics(Entity* self, bool asleep, bool debris)
{
    int index = self->modelIndex;
    void* model = g_ModelInfo_14D4EC360->methods->GetModel(g_ModelInfo_14D4EC360, index);
    Networkable* net;
    if (model && g_ModelInfo_14D4EC360->methods->GetModelType(g_ModelInfo_14D4EC360, model) == 1)
    {
        Factory* factory = Factories_140E36520();
        net = factory->methods->Create(factory, "simple_physics_brush");
    }
    else
    {
        Factory* factory = Factories_140E36520();
        net = factory->methods->Create(factory, "simple_physics_prop");
    }
    g_Index_141725748 = -1;
    Entity* ent;
    if (!net)
        ent = nullptr;
    else
    {
        ent = net->entity;
        Created_140D37B30(-1, ent);
    }
    ent->methods->KeyValue(ent, "model", self->Model());
    if (IsDirty(self))
        CalcAbsolute_140D00790(self);
    SetOrigin_140D01340(ent, self->origin);
    if (IsDirty(self))
        CalcAbsolute_140D00790(self);
    SetAngles_140D018F0(ent, self->angles);
    ent->methods->Spawn(ent);
    Object* obj = self->object;
    if (obj && !obj->methods->IsStatic(obj))
    {
        self->methods->SetObject(self, nullptr);
        Attach_140B5D5E0(ent, obj);
        obj->methods->SetGameData(obj, ent);
        obj->methods->SetName(obj, ent->Model());
        ent->methods->InitObject(ent, obj);
        obj->methods->EnableMotion(obj, true);
        if (!asleep)
            obj->methods->Wake(obj);
    }
    else
    {
        InitNormal_140B5D850(ent, 6, 0, asleep, nullptr, false);
        if (debris && ent->collisionGroup != 1)
        {
            if (ent->index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[ent->index], 0x200);
            ent->collisionGroup = 1;
        }
    }
    return ent;
}
} // namespace src_u1
