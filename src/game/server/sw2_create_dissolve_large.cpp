// Server CEntityDissolve helper: create dissolve.
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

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
