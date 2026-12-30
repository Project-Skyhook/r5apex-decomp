// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct RestartOperator
{
    byte reserved[0x70];
    float minimumDuration, maximumDuration;
    int controlPoint, component;
    bool restartChildren, clearParticles;
    int childGroup;
};

struct ParticleDefinition
{
    byte reserved[0x178];
    int group;
};

struct ParticleCollection
{
    byte reserved[0x50];
    float time;
    byte reserved54[0x44];
    const ParticleDefinition* definition;
    byte reservedA0[0xa];
    bool stopped;
    byte reservedAB[0xa1];
    int controlPointCount;
    float (*points)[28];
    byte reserved158[0x10];
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[0x558];
    u32 randomCursor, randomSeed;
};

struct RestartState
{
    float start, duration;
};

extern "C" void RestartParticleCollection_140B146C0(ParticleCollection*, bool, bool);
extern "C" const float g_ParticleRandomValues_14131BD50[];
}

// @decomp va=0x140add500 symbol=RestartAfterDuration_140ADD500 status=cleaned name=C_OP_RestartAfterDuration::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void RestartAfterDuration_140ADD500(const RestartOperator* op, ParticleCollection* particles,
    float, RestartState* state)
{
    if (particles->stopped)
        return;

    int index = op->controlPoint;
    float duration = state->duration;
    if (index > -1)
    {
        int last = particles->controlPointCount - 1;
        int clamped = (index >= last ? last : index) < 0 ? 0 : (index < last ? index : last);
        const __m128i pointOffset = _mm_cvtsi64_si128(s64(clamped) * 28);
        const s64 indexOffset = _mm_cvtsi128_si64(pointOffset);
        duration *= reinterpret_cast<float*>(particles->points)[indexOffset + op->component];
    }
    if (!(particles->time > state->start + duration))
        return;

    if (op->restartChildren)
    {
        for (ParticleCollection* child = particles->firstChild; child; child = child->nextSibling)
        {
            if (child->definition && child->definition->group == op->childGroup)
                RestartParticleCollection_140B146C0(child, false, op->clearParticles);
        }
    }
    else
        RestartParticleCollection_140B146C0(particles, false, op->clearParticles);

    state->start = particles->time;
    const float low = op->minimumDuration;
    const float range = op->maximumDuration - low;
    u32 sample = particles->randomCursor++ + particles->randomSeed;
    state->duration = range * g_ParticleRandomValues_14131BD50[sample & 4095] + low;
}
