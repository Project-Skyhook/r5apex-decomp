// Source Engine particles: HasParticleCollectionFlag implementation.
#include "tier0/platform.h"

namespace
{
struct ParticleCollection
{
    byte reserved[0x40];
    u32 flags;
    byte reserved44[0x18];
    int activeCount;
    byte reserved60[0x108];
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
};
struct ParticleSetting
{
    byte reserved[0x6c];
    int enabled;
};
extern "C" const ParticleSetting* g_ParticleSetting_142348348;
}

// @decomp va=0x140b141c0 symbol=HasParticleCollectionFlag_140B141C0 status=cleaned name=HasParticleCollectionFlag subsys=particles
extern "C" DECOMP_NOINLINE bool HasParticleCollectionFlag_140B141C0(const ParticleCollection* collection, int offset, bool mode)
{
    if (collection->activeCount && reinterpret_cast<const byte*>(collection)[offset])
    {
        int selected = g_ParticleSetting_142348348->enabled && (collection->flags & 0x1000000) ? 1 : 0;
        if (selected == int(mode))
            return true;
    }

    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
    {
        if (HasParticleCollectionFlag_140B141C0(child, offset, mode))
            return true;
    }
    return false;
}
