#include "tier0/platform.h"

namespace
{
struct ParticleCollection
{
    byte reserved[0x7a0];
    byte flags;
    byte reserved7A1[15];
    int attachment;
};
struct EffectEntry
{
    byte reserved[0x20];
    ParticleCollection* particles;
};
struct EffectList
{
    EffectEntry* entries;
    byte reserved[0x10];
    int count;
};
struct ClientEntity
{
    byte reserved[0x830];
    EffectList effects;
};
struct EntitySlot
{
    ClientEntity* entity;
    unsigned serial;
    byte reserved[20];
};
struct Group
{
    void* pad00;
    void* name;
    void* pad10;
};
struct ModelFx
{
    byte pad00[8];
    unsigned groupCount;
    void* keys;
    Group* groups;
    byte pad20[0x10];
    unsigned entityHandle;
};
struct Allocator
{
    struct Methods
    {
        void* pad00[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" bool g_EnableModelFx_14D41277E;
extern "C" void RemoveEffect_14090D200(EffectList*, int);
extern "C" void StopParticleEmission_140B18DF0(ParticleCollection*, bool, bool, bool, bool);
extern "C" void DisableGroup_1406EE060(ClientEntity*, int);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}
}

// @decomp va=0x1406ed880 symbol=DestroyModelEffectGroups_1406ED880 status=cleaned name=DestroyModelEffectGroups subsys=client_entities
extern "C" void DestroyModelEffectGroups_1406ED880(ModelFx* modelFx)
{
    const unsigned handle = modelFx->entityHandle;

    ClientEntity* entity;
    if (handle == 0xffffffff)
        goto missing;
    {
        const auto* slot = &g_EntitySlots_141F33F58[static_cast<u16>(handle)];
        if (slot->serial != (handle >> 16))
            goto missing;
        entity = slot->entity;
        goto resolved;
    }
missing:
    entity = nullptr;
resolved:

    if (g_EnableModelFx_14D41277E && entity) {
        for (unsigned index = 0; index < modelFx->groupCount; ++index)
            DisableGroup_1406EE060(entity, index);
        int index = entity->effects.count - 1;
        if (index >= 0) {
            auto& effects = entity->effects;
            do {
                auto* particles = effects.entries[index].particles;
                RemoveEffect_14090D200(&effects, index);
                particles->attachment = -1;
                StopParticleEmission_140B18DF0(particles, false, true, false, false);
                particles->flags |= 0x20;
            } while (--index >= 0);
        }
    }

    for (unsigned index = 0; index < modelFx->groupCount; ++index) {
        void* name = modelFx->groups[index].name;
        auto* allocator = GetAllocator();
        allocator->methods->Free(allocator, name);
    }
    if (void* groups = modelFx->groups) {
        auto* allocator = GetAllocator();
        allocator->methods->Free(allocator, groups);
    }
    if (void* keys = modelFx->keys) {
        auto* allocator = GetAllocator();
        allocator->methods->Free(allocator, keys);
    }
}
