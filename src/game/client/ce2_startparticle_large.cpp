#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystem::vfunc_2 (ParticleSystem_Start).
// ---------------------------------------------------------------------------

namespace
{
struct ParticleState
{
    byte pad[0xF8];
    int parent;
    byte pad1[0x9E0 - 0xFC];
    int index;
    byte pad2[4];
    bool restart;
    bool active;
    byte pad3[0x9F8 - 0x9EA];
    int parentMode;
    byte pad4[0xA80 - 0x9FC];
    const char* name;
};
struct ParticleOwner
{
    struct Functions
    {
        void* pad[116];
        void (*start)(ParticleOwner*, float);
    } *vtable;
    int handle;
};
struct EntitySlot
{
    void* entity;
    unsigned serial;
    byte pad[20];
};
struct EffectTable
{
    struct Functions
    {
        void* pad[4];
        int (*count)(EffectTable*);
        void* pad1[5];
        const char* (*name)(EffectTable*, int);
    } *vtable;
};
struct ParticleSetting
{
    byte pad[0x6C];
    int enabled;
};

extern "C" EntitySlot g_Entities_141F33F58[];
extern "C" EffectTable* g_EffectTable_14D414768;
extern "C" bool g_DeferEffects_16432AAC4;
extern "C" ParticleSetting* g_DeferSetting_1422E44C8;
extern "C" int g_NumPending_141F20910;
extern "C" int g_Pending_141F20914[16];
extern "C" void StartEffect_140643460(ParticleOwner*);

FORCEINLINE bool IsValid(unsigned handle)
{
    auto& slot = g_Entities_141F33F58[(u16)handle];
    return slot.serial == (handle >> 16) && slot.entity;
}
}

// @decomp va=0x140643680 symbol=ParticleSystem_Start status=cleaned name=C_ParticleSystem::vfunc_2 subsys=client_entities
extern "C" void ParticleSystem_Start(ParticleState* state)
{
    if (!state->active)
        return;
    int handle = -1;
    if (state->parentMode && (state->parent == handle || !IsValid(state->parent)))
        return;

    if (state->restart)
    {
        auto owner = reinterpret_cast<ParticleOwner*>(reinterpret_cast<byte*>(state) - 0x20);
        owner->vtable->start(owner, -1.0f);
    }
    int index = state->index;
    const char* name = index < g_EffectTable_14D414768->vtable->count(g_EffectTable_14D414768)
        ? g_EffectTable_14D414768->vtable->name(g_EffectTable_14D414768, index) : "";
    state->name = !*name ? "error" : name;
    if (!state->name || !state->name[0])
        return;

    if (g_DeferEffects_16432AAC4 && g_DeferSetting_1422E44C8->enabled && g_NumPending_141F20910 < 16)
    {
        int& slot = g_Pending_141F20914[g_NumPending_141F20910++];
        auto owner = reinterpret_cast<ParticleOwner*>(reinterpret_cast<byte*>(state) - 0x20);
        if (owner)
            handle = owner->handle;
        slot = handle;
    }
    else
        StartEffect_140643460(reinterpret_cast<ParticleOwner*>(reinterpret_cast<byte*>(state) - 0x20));
}
