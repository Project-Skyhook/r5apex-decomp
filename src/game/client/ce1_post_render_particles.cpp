#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::PostRender.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleEffect
{
    byte reserved[0xb0];
    u32 flags;
};
struct ParticleEntry
{
    ParticleEffect* effect;
    u16 previous;
    u16 next;
    byte reserved[4];
};
struct ParticleManager
{
    byte reserved[0x70];
    ParticleEntry* entries;
    byte reserved78[0x10];
    u16 first;
};
extern "C" ParticleManager* ParticleMgr_Get();
}

// @decomp va=0x1405cce80 symbol=ClientModePostRender_1405CCE80 status=cleaned name=ClientModeShared::PostRender subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModePostRender_1405CCE80(void*)
{
    ParticleManager* manager = ParticleMgr_Get();
    for (u16 index = manager->first; index != 0xffff; index = manager->entries[index].next)
    {
        ParticleEffect* effect = manager->entries[index].effect;
        u32 flags = effect->flags;
        flags = (flags & 0x20) ? (flags | 0x40) : (flags & ~0x40);
        effect->flags = flags & ~0x800;
    }
}
