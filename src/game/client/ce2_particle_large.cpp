#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystem::vfunc_2, C_ParticleSystem::vfunc_9.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleEntry
{
    byte pad[32];
    void* effect;
};
struct ParticleSystem
{
    struct Functions
    {
        void* pad[116];
        void (*start)(ParticleSystem*, float);
    } *vtable;
    byte pad0[0x10];
    struct NetworkData
    {
        byte pad[0x830 - 0x18];
        ParticleEntry* entries;
        byte pad1[16];
        int count;
        byte pad2[0xA09 - 0x84C];
        bool active;
        bool wasActive;
        byte pad3[0xAB8 - 0xA0B];
        void* effect;
    } network;
};
struct ParticleSystems
{
    ParticleSystem** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(ParticleSystem* system)
    {
        int i = 0;
        if (i >= count)
            return -1;
        ParticleSystem** current = entries;
        for (; i < count; ++i, ++current)
            if (*current == system)
                return i;
        return -1;
    }
};
extern "C" ParticleSystems g_Systems_16434DC08;
extern "C" void ReleaseBase_1406179B0(byte*);
extern "C" void* Move_14119E100(void*, const void*, size_t);
extern "C" void BaseChanged_14061B960(byte*, int, float);
extern "C" void Stop_1406437E0(ParticleSystem*);
extern "C" void Update_140642CD0(ParticleSystem*);
}

// @decomp va=0x140642c10 symbol=ParticleSystem_Release status=cleaned name=C_ParticleSystem::vfunc_2 subsys=client_entities
extern "C" void ParticleSystem_Release(byte* networkable)
{
    auto self = reinterpret_cast<ParticleSystem*>(networkable - 0x18);
    auto& systems = g_Systems_16434DC08;
    int index = systems.Find(self);
    if (index != -1)
    {
        s64 remaining = systems.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&systems.entries[index], &systems.entries[index + 1], remaining * sizeof(ParticleSystem*));
        --systems.count;
    }
    ReleaseBase_1406179B0(networkable);
}

// @decomp va=0x140643290 symbol=ParticleSystem_OnDataChanged status=cleaned name=C_ParticleSystem::vfunc_9 subsys=client_entities
extern "C" void ParticleSystem_OnDataChanged(byte* networkable, int type, float time)
{
    BaseChanged_14061B960(networkable, type, time);
    auto& state = *reinterpret_cast<ParticleSystem::NetworkData*>(networkable);
    if (type == 1)
    {
        if (state.active)
        {
            auto entity = reinterpret_cast<ParticleSystem*>(networkable - 0x18);
            entity->vtable->start(entity, time);
        }
        return;
    }
    if (state.wasActive != state.active)
    {
        if (state.active)
        {
            auto entity = reinterpret_cast<ParticleSystem*>(networkable - 0x18);
            entity->vtable->start(entity, time);
        }
        else
            Stop_1406437E0(reinterpret_cast<ParticleSystem*>(networkable - 0x18));
    }
    if (state.active && state.effect)
    {
        for (int i = 0; i < state.count; ++i)
        {
            if (state.effect == state.entries[i].effect)
            {
                Update_140642CD0(reinterpret_cast<ParticleSystem*>(networkable - 0x18));
                break;
            }
        }
    }
}
