// Source Engine particles: GetParticleCollectionCount implementation.
#include "tier0/platform.h"

namespace
{
struct ParticleDefinition
{
    byte reserved[0x1d9];
    bool useSharedCount;
};

struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    const ParticleDefinition* definition;
    byte reservedA0[0x110];
    u16 sharedCountHandle;
};

struct SharedCount
{
    int count;
    u32 generation;
};

struct ParticleManager
{
    byte reserved[0x88];
    const SharedCount* counts;
};

extern "C" const ParticleManager* g_ParticleManager_14D4E6D50;
}

// @decomp va=0x140b19920 symbol=GetParticleCollectionCount_140B19920 status=cleaned name=GetParticleCollectionCount subsys=particles
extern "C" DECOMP_NOINLINE int GetParticleCollectionCount_140B19920(const ParticleCollection* collection)
{
    if (collection->definition && collection->definition->useSharedCount)
    {
        const u16 handle = collection->sharedCountHandle;
        return handle != 0xffff ? g_ParticleManager_14D4E6D50->counts[handle].count : 0;
    }
    return collection->count;
}
