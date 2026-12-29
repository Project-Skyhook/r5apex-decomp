// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqpt_spawn.cpp ---
namespace src_m0 {
// Spawns an info_particle_system entity attached to an owner at the requested origin and angles.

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
    byte gapEffects[0xae8 - 0x5c4];
    u64 mask;
    byte gapAF0[0xb24 - 0xaf0];
    int mode, effectIndex;
    byte gapB2C[0xbcc - 0xb2c];
    int attachment;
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
extern "C" Factory* Factory_140E36520();
extern "C" short g_index_141725748;
extern "C" void SetOrigin_140D02110(Entity*, const Vector*);
extern "C" void SetAngles_140D02300(Entity*, const Vector*);
extern "C" void SetMask_140B62290(Entity*, u64);
extern "C" void Spawn_140E39180(Entity*);
extern "C" void ActivateNetworkSlot_140D743F0(Entity*);
extern "C" u8 CClientMgr_CheckAndSend(void*, int, int, int);
}

// @decomp va=0x140b826f0 symbol=SpawnEffect_140B826F0 status=cleaned name=SpawnEffect subsys=particles
extern "C" DECOMP_NOINLINE Entity* SpawnEffect_140B826F0(Entity* owner, int index, int attachment, int parentSlot,
    const Vector& origin, const Vector& angles)
{
    if (!CClientMgr_CheckAndSend(owner, index, attachment, parentSlot))
        return nullptr;
    Unknown* created = Factory_140E36520()->Create("info_particle_system");
    g_index_141725748 = -1;
    Entity* entity;
    if (!created)
        entity = nullptr;
    else
    {
        entity = created->entity;
        Created_140D37B30(nullptr, entity);
    }
    // The particle factory is expected to supply a valid entity here.
    Assign(entity, entity->effectIndex, index);
    Assign(entity, entity->mode, 2);
    entity->methods->SetParent(entity, owner, parentSlot);
    Assign(entity, entity->attachment, attachment);
    SetOrigin_140D02110(entity, &origin);
    Vector rotation = {angles.x, angles.y, angles.z};
    SetAngles_140D02300(entity, &rotation);
    SetMask_140B62290(entity, 0);
    SetMask_140B62290(entity, entity->mask | owner->mask);
    Spawn_140E39180(entity);
    ActivateNetworkSlot_140D743F0(entity);
    return entity;
}
} // namespace src_m0

// --- Merged from zqsparticles_grapple.cpp ---
namespace src_m1 {
namespace
{
struct Player;
struct Vector { float x, y, z; };
struct Trace
{
    byte pad[0x10];
    Vector position;
    byte pad1c[0x14];
    float fraction;
    byte pad34[0x14c];
};
struct Effects
{
    struct Methods
    {
        void* reserved[8];
        int (*Find)(Effects*, bool, const char*, int, void*);
    }* methods;
};
extern "C" Effects* g_Effects_14D4EC398;
extern "C" unsigned g_FirstSource_1423880F8, g_FirstTarget_142387888;
extern "C" unsigned g_SecondSource_142387FC0, g_SecondTarget_1423872C0;
extern "C" unsigned g_ThirdSource_142387F38, g_ThirdTarget_142386A88;
extern "C" unsigned g_FinalSource_142388248, g_FinalTarget_142387648;
extern "C" void TraceGrapple_140F97C50(void*, Player*, Trace*);
extern "C" int TraceHeight_140C427D0(Vector*, float, float, Trace*);
namespace Original
{
extern "C" bool DispatchTraceImpact_140E38F20(Trace*, int, int, Player*, void*);
}
extern "C" void CopySetting_140F98610(Player*, Player*, void*, void*);
extern "C" void ApplySetting_140F98530(Player*, Player*, void*, void*);

// Preserve the original calling convention, including its unused second parameter.
struct Unused {};
static DECOMP_NOINLINE bool DispatchTraceImpact_140E38F20(Trace* trace, Unused, int effect, Player* source, void* context)
{
    return Original::DispatchTraceImpact_140E38F20(trace, 0, effect, source, context);
}

static FORCEINLINE void* Setting(byte* state, unsigned offset)
{
    return *reinterpret_cast<void**>(state + offset);
}
}

extern "C" __declspec(dllexport) bool GrappleDispatchImpact(Trace* trace, int effect, Player* source, void* context)
{
    return DispatchTraceImpact_140E38F20(trace, {}, effect, source, context);
}

// @decomp va=0x140bf7a50 symbol=RefreshGrapple_140BF7A50 status=cleaned name=RefreshGrapple subsys=particles
extern "C" DECOMP_NOINLINE void RefreshGrapple_140BF7A50(Player* self)
{
    auto* player = reinterpret_cast<byte*>(self);
    if (player[0x6783])
        return;
    if (player[0x67b8] && player[0x6780])
    {
        Trace trace;
        Trace heightTrace;
        TraceGrapple_140F97C50(player + 0x6738, self, &trace);
        int effect;
        Trace* impact;
        if (player[0xad8])
        {
            const float z = trace.position.z;
            TraceHeight_140C427D0(&trace.position, z, z + 100.0f, &heightTrace);
            if (heightTrace.fraction == 1.0f)
                goto settings;
            effect = g_Effects_14D4EC398->methods->Find(g_Effects_14D4EC398, true, "grapple_extract", -1, nullptr);
            impact = &heightTrace;
        }
        else
        {
            effect = g_Effects_14D4EC398->methods->Find(g_Effects_14D4EC398, true, "grapple_extract", -1, nullptr);
            impact = &trace;
        }
        DispatchTraceImpact_140E38F20(impact, {}, effect, self, reinterpret_cast<void*>(0x400));
    }
settings:
    byte* state = *reinterpret_cast<byte**>(player + 0x5f08);
    CopySetting_140F98610(self, self, Setting(state, g_FirstSource_1423880F8), Setting(state, g_FirstTarget_142387888));
    CopySetting_140F98610(self, self, Setting(state, g_SecondSource_142387FC0), Setting(state, g_SecondTarget_1423872C0));
    CopySetting_140F98610(self, self, Setting(state, g_ThirdSource_142387F38), Setting(state, g_ThirdTarget_142386A88));
    ApplySetting_140F98530(self, self, Setting(state, g_FinalSource_142388248), Setting(state, g_FinalTarget_142387648));
}
} // namespace src_m1
