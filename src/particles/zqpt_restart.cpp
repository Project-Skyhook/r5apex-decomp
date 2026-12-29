// Particles: restarts a particle collection and runs its emitters.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ParticleCollection;
struct ParticleOperator
{
    struct Methods
    {
        void* slots[27];
        void (*Restart)(ParticleOperator*, ParticleCollection*, void*);
    }* methods;
};
struct ParticleDefinition
{
    byte reserved[0x248];
    ParticleOperator** operators;
    byte reserved250[0x10];
    int operatorCount;
    byte reserved264[4];
    ParticleOperator** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0xc4];
    size_t* operatorOffsets;
    byte reserved350[0x18];
    size_t* emitterOffsets;
};
struct ParticleCollection
{
    byte reserved[0x4c];
    int paddedCount;
    byte reserved50[0xc];
    int count;
    byte reserved60[0x38];
    ParticleDefinition* definition;
    byte reservedA0[0xb];
    bool startOnRestart;
    byte reservedAC[0xb4];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[8];
    u16 commandHandle;
    byte reserved1B2[0x53e];
    u32 flags;
    u32 reserved6F4, frame;
};
struct CommandQueue
{
    void* state;
    volatile s64 cursor;
    u32* data;
};
struct CommandLists
{
    byte reserved[0x90];
    CommandQueue* queues;
};
extern "C" CommandLists* g_ParticleCommands_14D4E6D50;
extern "C" void RunParticleEmitters_140B14510(ParticleCollection*);
extern "C" byte* ReserveWrappedCommand_140AA87E0(CommandQueue*, u32**, u32);

FORCEINLINE void QueueRestart(ParticleCollection* particles)
{
    u16 handle = particles->commandHandle;
    if (handle == 0xffff)
        return;

    auto* queue = &g_ParticleCommands_14D4E6D50->queues[handle];
    u32 cursor = u32(_InterlockedExchangeAdd64(&queue->cursor, 2));
    u32 index = cursor & 511;
    u32 next = (cursor + 2) & 511;
    u32* payload;
    if (next > 0 && next < index)
    {
        queue->data[index] = 0x10001;
        u32* wrapped;
        ReserveWrappedCommand_140AA87E0(queue, &wrapped, 0);
        payload = wrapped;
    }
    else
    {
        queue->data[index] = 0x10100;
        payload = static_cast<volatile CommandQueue*>(queue)->data + 1 + index;
    }
    payload[-1] |= 4;
}
}

// @decomp va=0x140b146c0 symbol=RestartParticleCollection_140B146C0 status=cleaned name=RestartParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE void RestartParticleCollection_140B146C0(ParticleCollection* particles, int mode, bool clearParticles)
{
    particles->frame = 0;
    if (clearParticles)
    {
        particles->count = 0;
        particles->paddedCount = 0;
    }
    if (particles->startOnRestart)
    {
        RunParticleEmitters_140B14510(particles);
        particles->startOnRestart = false;
    }
    if (mode == 1)
    {
        particles->flags &= ~2u;
        particles->startOnRestart = true;
    }

    if (!particles->definition)
        return;

    const s64 emitterCount = particles->definition->emitterCount;
    if (emitterCount > 0)
    {
        s64 index = 0;
        do
        {
            auto* definition = particles->definition;
            ParticleOperator* emitter = definition->emitters[index];
            emitter->methods->Restart(emitter, particles, definition->emitterOffsets[index] + particles->operatorData);
        } while (++index < emitterCount);
    }

    const s64 operatorCount = particles->definition->operatorCount;
    if (operatorCount > 0)
    {
        s64 index = 0;
        do
        {
            auto* definition = particles->definition;
            ParticleOperator* op = definition->operators[index];
            op->methods->Restart(op, particles, definition->operatorOffsets[index] + particles->operatorData);
        } while (++index < operatorCount);
    }

    for (ParticleCollection* child = particles->firstChild; child; child = child->nextSibling)
        RestartParticleCollection_140B146C0(child, mode, clearParticles);
    QueueRestart(particles);
}
