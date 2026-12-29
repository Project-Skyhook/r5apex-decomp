// Source Engine particles: IsParticleCollectionFinished implementation.
#include "tier0/platform.h"

namespace
{
struct ParticleCollection;
struct Emitter
{
    struct Methods
    {
        void* slots[38];
        bool (*IsActive)(Emitter*, const ParticleCollection*, const void*);
    }* methods;
};
struct ChildInfo
{
    byte reserved[0x1c];
    bool optional;
    byte reserved1D[3];
};
struct ParticleDefinition
{
    byte reserved[0x268];
    Emitter** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0x44];
    const ChildInfo* children;
    byte reserved2D0[0x98];
    const size_t* emitterOffsets;
};
struct ParticleTimeState
{
    byte reserved[0xe];
    bool busy;
};
struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    const ParticleDefinition* definition;
    byte reservedA0[8];
    bool paused;
    byte reservedA9[5];
    bool waitForOptionalChildren;
    byte reservedAF[9];
    const ParticleTimeState* timeState;
    byte reservedC0[0x79];
    bool finished;
    byte reserved13A[0x26];
    const byte* operatorData;
    const ParticleCollection* nextSibling;
    byte reserved170[0x30];
    const ParticleCollection* firstChild;
    byte reserved1A8[0x548];
    u32 flags;
};
}

// @decomp va=0x140b18ca0 symbol=IsParticleCollectionFinished_140B18CA0 status=cleaned name=IsParticleCollectionFinished subsys=particles
extern "C" DECOMP_NOINLINE bool IsParticleCollectionFinished_140B18CA0(const ParticleCollection* collection)
{
    if (collection->finished)
        return true;
    if (collection->timeState && collection->timeState->busy)
        return false;
    if (!collection->definition)
        return true;
    if ((collection->flags & 1u) || collection->count || collection->paused)
        return false;

    const s64 count = collection->definition->emitterCount;
    if (count > 0)
    {
        s64 index = 0;
        do
        {
            const auto* definition = collection->definition;
            const byte* operatorData = collection->operatorData;
            Emitter* emitter = definition->emitters[index];
            if (emitter->methods->IsActive(emitter, collection, operatorData + definition->emitterOffsets[index]))
                return false;
        } while (++index < count);
    }

    s64 childIndex = 0;
    for (const ParticleCollection* child = collection->firstChild; child; child = child->nextSibling, ++childIndex)
    {
        if (!IsParticleCollectionFinished_140B18CA0(child) && !collection->definition->children[childIndex].optional)
            return false;

        if (collection->definition->children[childIndex].optional &&
            !IsParticleCollectionFinished_140B18CA0(child) && collection->waitForOptionalChildren)
            return false;
    }
    return true;
}
