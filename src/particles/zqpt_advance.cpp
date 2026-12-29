// Particles: advances particle collection simulation time.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ParticleCollection;
struct Emitter
{
    struct Methods
    {
        void* slots[40];
        void (*Advance)(Emitter*, float, ParticleCollection*, void*);
    }* methods;
};

struct ChildDefinition
{
    byte reserved[0x18];
    float delay;
    int flags;
};
struct ParticleDefinition
{
    byte reserved[0x268];
    Emitter** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0x44];
    ChildDefinition* children;
    byte reserved2D0[0x98];
    size_t* emitterOffsets;
};
struct ParticleCollection
{
    byte reserved[0x30];
    __m128 simdTime;
    byte reserved40[0x10];
    float time;
    byte reserved54[0x28];
    float firstSimulationTime;
    byte reserved80[0x18];
    ParticleDefinition* definition;
    byte reservedA0[0xc0];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[0x548];
    u32 flags;
};

extern "C" void SaveControlPointPositions_140B15570(ParticleCollection*);
extern "C" void StartParticleSimulation_140B15A30(ParticleCollection*);
}

// @decomp va=0x140b158f0 symbol=AdvanceParticleTime_140B158F0 status=cleaned name=AdvanceParticleTime subsys=particles
extern "C" DECOMP_NOINLINE void AdvanceParticleTime_140B158F0(ParticleCollection* collection, float time)
{
    const float previous = collection->time;
    if (-32000000.f > previous || collection->firstSimulationTime > previous || !(time > previous))
        return;

    SaveControlPointPositions_140B15570(collection);
    const u32 flags = collection->flags;
    collection->simdTime = _mm_set1_ps(time);
    collection->time = time;
    if (flags & 1)
        StartParticleSimulation_140B15A30(collection);
    collection->flags &= ~1u;

    const s64 count = collection->definition->emitterCount;
    if (count > 0)
    {
        s64 index = 0;
        do
        {
            const ParticleDefinition* definition = collection->definition;
            Emitter* emitter = definition->emitters[index];
            emitter->methods->Advance(emitter, time, collection, collection->operatorData + definition->emitterOffsets[index]);
        } while (++index < count);
    }

    size_t index = 0;
    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
    {
        AdvanceParticleTime_140B158F0(child, time - collection->definition->children[index].delay);
        ++index;
    }
}
