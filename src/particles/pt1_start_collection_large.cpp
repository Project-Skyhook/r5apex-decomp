// Source Engine particles: StartParticleCollection implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ParticleCollection;
struct ParticleOperator
{
    struct Methods
    {
        void* reserved[26];
        void (*Start)(ParticleOperator*, ParticleCollection*, byte*, bool);
    }* methods;
};

struct ChildDefinition
{
    byte reserved[0x1c];
    bool delayed;
    byte reserved1D[3];
};

struct ParticleDefinition
{
    byte reserved[0x1a0];
    float startDelay;
    byte reserved1A4[0xc4];
    ParticleOperator** operators;
    byte reserved270[0x10];
    int operatorCount;
    byte reserved284[0x44];
    ChildDefinition* children;
    byte reserved2D0[0x98];
    s64* offsets;
};

struct ParticleCollection
{
    byte reserved[0x70];
    float nextStart, lastStart;
    byte reserved78[0x20];
    ParticleDefinition* definition;
    byte reservedA0[0xa];
    bool stopped;
    byte reservedAB[0xb5];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[8];
    u16 commandIndex;
};

struct CommandQueue
{
    u64 reserved;
    volatile s64 cursor;
    u32* commands;
};

struct CommandSystem
{
    byte reserved[0x90];
    CommandQueue* queues;
};
struct ParticleClock
{
    byte reserved[0x250];
    float time;
};

extern "C" CommandSystem* g_ParticleCommands_14D4E6D50;
extern "C" const ParticleClock* g_ParticleClock_14D4E6D68;
extern "C" byte* ReserveWrappedCommand_140AA87E0(CommandQueue*, u32**, u32);
}

// @decomp va=0x140b19080 symbol=StartParticleCollection_140B19080 status=cleaned name=StartParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE void StartParticleCollection_140B19080(ParticleCollection* collection, bool immediately)
{
    if (!collection->definition)
        return;

    collection->stopped = false;
    for (int i = 0; i < collection->definition->operatorCount; ++i)
    {
        auto* definition = collection->definition;
        auto* op = definition->operators[i];
        op->methods->Start(op, collection, collection->operatorData + definition->offsets[i], immediately);
    }

    size_t i = 0;
    for (auto* child = collection->firstChild; child; child = child->nextSibling, ++i)
    {
        if (!collection->definition->children[i].delayed)
            StartParticleCollection_140B19080(child, immediately);
    }

    const u16 commandIndex = collection->commandIndex;
    if (commandIndex != 0xffff)
    {
        auto* queue = &g_ParticleCommands_14D4E6D50->queues[commandIndex];
        const u32 oldCursor = static_cast<u32>(_InterlockedExchangeAdd64(&queue->cursor, 2));
        const u32 begin = oldCursor & 0x1ff;
        const u32 end = (oldCursor + 2) & 0x1ff;
        u32* payload;
        if (end > 0 && end < begin)
        {
            queue->commands[begin] = 0x10001;
            u32* wrapped;
            ReserveWrappedCommand_140AA87E0(queue, &wrapped, 0);
            payload = wrapped;
        }
        else
        {
            queue->commands[begin] = 0x10100;
            payload = static_cast<volatile CommandQueue*>(queue)->commands + begin + 1;
        }
        payload[-1] |= 7;
    }

    const float now = g_ParticleClock_14D4E6D68->time;
    const float start = now + collection->definition->startDelay;
    collection->lastStart = now;
    collection->nextStart = start;
}
