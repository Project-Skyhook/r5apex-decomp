// Source Engine particles: BuildParticleContextOffsets implementation.
#include "tier0/platform.h"

namespace
{
struct ParticleOperator
{
    struct Methods
    {
        void* reserved[2];
        s64 (*GetFixedContextBytes)(ParticleOperator*);
        s64 (*GetParticleContextBytes)(ParticleOperator*);
    }* methods;
};

template <typename T>
struct ParticleVector
{
    T* data;
    s64 capacity, growSize;
    int count;
};

struct ParticleDefinition
{
    byte reserved[0xc8];
    s64 contextSize;
    byte reservedD0[0x10];
    int maxParticles;
    byte reservedE4[0x124];
    ParticleVector<ParticleOperator*> operators[6];
    byte reserved2C8[0x40];
    ParticleVector<s64> offsets[6];
};

extern "C" void UtlVecAddMult_1401ee690(ParticleVector<s64>*, int);
}

// @decomp va=0x140b12090 symbol=BuildParticleContextOffsets_140B12090 status=cleaned name=BuildParticleContextOffsets subsys=particles
extern "C" DECOMP_NOINLINE void BuildParticleContextOffsets_140B12090(ParticleDefinition* definition)
{
    ParticleVector<ParticleOperator*>* operators[] = {
        &definition->operators[0], &definition->operators[1], &definition->operators[2],
        &definition->operators[3], &definition->operators[4], &definition->operators[5],
    };
    ParticleVector<s64>* offsets[] = {
        &definition->offsets[0], &definition->offsets[1], &definition->offsets[2],
        &definition->offsets[3], &definition->offsets[4], &definition->offsets[5],
    };

    int maxParticles = definition->maxParticles;
    maxParticles = maxParticles > 5000 ? 5000 : maxParticles;
    int paddedCount = ((maxParticles + 3) / 4) * 4 + 4;
    definition->contextSize = 0;

    for (int kind = 0; kind < 6; ++kind)
    {
        auto* ops = operators[kind];
        s64 index = 0;
        const s64 count = ops->count;
        if (count > 0)
        {
            auto* contextOffsets = offsets[kind];
            for (; index < count; ++index)
            {
                const int slot = contextOffsets->count;
                UtlVecAddMult_1401ee690(contextOffsets, 1);
                contextOffsets->data[slot] = definition->contextSize;
                ParticleOperator* op = ops->data[index];
                const s64 fixedBytes = op->methods->GetFixedContextBytes(op);
                definition->contextSize = (definition->contextSize + fixedBytes + 15) & ~15ll;
                op = ops->data[index];
                s64 particleBytes = op->methods->GetParticleContextBytes(op);
                particleBytes *= paddedCount;
                definition->contextSize = (definition->contextSize + particleBytes + 15) & ~15ll;
            }
        }
    }
}
