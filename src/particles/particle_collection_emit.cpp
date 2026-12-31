#include "tier0/pointer_bits.h"

namespace
{
struct ParticleCollection;
struct Emitter;
struct EmitterType
{
    struct Methods
    {
        void* slots[6];
        bool (*IgnoreStrength)(EmitterType*);
    }* methods;
};
struct Emitter
{
    struct Methods
    {
        void* slots[24];
        int (*Emit)(Emitter*, ParticleCollection*, float, void*);
    }* methods;
    byte reserved08[0x50];
    EmitterType* type;
};
struct ParticleDefinition
{
    byte reserved[0x268];
    Emitter** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0xe4];
    size_t* emitterOffsets;
};
struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    ParticleDefinition* definition;
    byte reservedA0[0xc0];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[0x548];
    u32 flags;
    s8 modeFlags;
};

static_assert(offsetof(ParticleDefinition, emitterOffsets) == 0x368, "Emitter offsets");
static_assert(offsetof(ParticleCollection, modeFlags) == 0x6f4, "Collection mode flags");

extern "C" void SaveControlPointPositions_140B15570(ParticleCollection*);
extern "C" void ParticleCollection_Init_ag(ParticleCollection*);
extern "C" bool GetEmitterStrength_140B14330(ParticleCollection*, Emitter*, float*, int);
extern "C" void InitNewParticles_140B15610(ParticleCollection*, int first, int count, int flags, bool);

static FORCEINLINE void EmitForDefinition(ParticleCollection* collection, const ParticleDefinition* definition, bool initial)
{
    const s64 count = definition->emitterCount;
    if (count > 0)
    {
        s64 index = 0;
        do
        {
            const int previousCount = collection->count;
            float computedStrength = 0.f;
            float strength;
            Emitter* emitter = collection->definition->emitters[index];
            EmitterType* type = emitter->type;
            if (type->methods->IgnoreStrength(type))
                strength = 1.f;
            else if (!GetEmitterStrength_140B14330(collection, emitter, &computedStrength, initial))
                continue;
            else
                strength = computedStrength;

            const ParticleDefinition* updated = collection->definition;
            byte* operatorData = collection->operatorData;
            emitter = PointerOps::ThroughCarry(updated->emitters[index]);
            auto* methods = emitter->methods;
            const int flags = methods->Emit(emitter, collection, strength, operatorData + updated->emitterOffsets[index]);
            if (previousCount != collection->count)
                InitNewParticles_140B15610(collection, previousCount, collection->count - previousCount, flags, initial);
        } while (++index < count);
    }
}
}

// @decomp va=0x140b15c40 symbol=EmitParticleCollection_140B15C40 status=cleaned name=EmitParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE void EmitParticleCollection_140B15C40(ParticleCollection* collection, bool initial)
{
    if (initial && collection->modeFlags >= 0)
        return;
    const ParticleDefinition* definition = collection->definition;
    EmitForDefinition(collection, definition, initial);
}

// @decomp va=0x140b14510 symbol=RunParticleEmitters_140B14510 status=cleaned name=RunParticleEmitters subsys=particles
extern "C" DECOMP_NOINLINE void RunParticleEmitters_140B14510(ParticleCollection* collection)
{
    if (collection->flags & 1u)
    {
        ParticleCollection_Init_ag(collection);
        collection->flags &= ~1u;
    }
    else
        SaveControlPointPositions_140B15570(collection);

    const ParticleDefinition* definition = collection->definition;
    if (!definition)
        return;

    EmitForDefinition(collection, definition, false);

    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
        RunParticleEmitters_140B14510(child);
}
