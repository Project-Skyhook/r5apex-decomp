// Source Engine particles: SetParticlePaused implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ParticleDefinition
{
    byte reserved[0x1a0];
    float startDelay;
};
struct ParticleCollection
{
    byte reserved[0x70];
    float nextStart, lastStart;
    byte reserved78[0x20];
    const ParticleDefinition* definition;
    byte reservedA0[8];
    bool paused;
    byte reservedA9;
    bool stopped;
    byte reservedAB;
    bool restartOnUnpause;
    byte reservedAD[0xbb];
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
};
struct ParticleClock
{
    byte reserved[0x250];
    float time;
};
extern "C" const ParticleClock* g_ParticleClock_14D4E6D68;
extern "C" void StopParticleEmission_140B18DF0(ParticleCollection*, bool, bool, bool, bool);

FORCEINLINE void ResetStartTime(ParticleCollection* collection, const ParticleClock* clock)
{
    const float now = clock->time;
    const float start = now + collection->definition->startDelay;
    collection->lastStart = now;
    collection->nextStart = start;
}
}

// @decomp va=0x140b19220 symbol=SetParticlePaused_140B19220 status=cleaned name=SetParticlePaused subsys=particles
extern "C" DECOMP_NOINLINE void SetParticlePaused_140B19220(ParticleCollection* collection, bool paused)
{
    if (paused && collection->paused)
        return;

    if (collection->stopped)
    {
        if (paused)
            return;
    }
    else if (paused)
    {
        StopParticleEmission_140B18DF0(collection, false, false, false, true);
        collection->restartOnUnpause = false;
        collection->paused = paused;
        return;
    }

    if (collection->paused)
        collection->restartOnUnpause = true;

    const ParticleDefinition* definition = collection->definition;
    _ReadBarrier();
    const ParticleClock* clock = g_ParticleClock_14D4E6D68;
    const float now = clock->time;
    const float start = now + definition->startDelay;
    collection->nextStart = start;
    collection->lastStart = now;
    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
        ResetStartTime(child, clock);
    collection->paused = paused;
}
