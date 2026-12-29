#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DetachEntityEffects.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleCollection
{
    byte reserved[0x7a0];
    byte flags;
    byte reserved7A1[15];
    int attachment;
};

struct EffectEntry
{
    byte reserved[0x20];
    ParticleCollection* particles;
};

struct EffectList
{
    EffectEntry* entries;
    byte reserved[0x10];
    int count;
};

struct ClientEntity
{
    byte reserved[0x818];
    EffectList effects;
};

extern "C" void RemoveEffect_14090D200(EffectList*, int);
extern "C" void StopParticleEmission_140B18DF0(ParticleCollection*, bool, bool, bool, bool);
}

// @decomp va=0x14061e690 symbol=DetachEntityEffects_14061E690 status=cleaned name=DetachEntityEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void DetachEntityEffects_14061E690(ClientEntity* entity)
{
    for (int i = entity->effects.count - 1; i >= 0; --i)
    {
        ParticleCollection* particles = entity->effects.entries[i].particles;
        RemoveEffect_14090D200(&entity->effects, i);
        particles->attachment = -1;
        StopParticleEmission_140B18DF0(particles, false, true, false, false);
        particles->flags |= 0x20;
    }
}





