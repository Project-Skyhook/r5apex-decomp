// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_buffer_purge.h"

extern BufferCleanup::Buffer g_buffer_165C56460;

// @decomp va=0x140bca5b0 symbol=Particle_PurgeBuffer_165C56460 status=cleaned name=Particle::PurgeBuffer_165C56460 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_165C56460()
{
    BufferCleanup::Purge(g_buffer_165C56460);
}

extern BufferCleanup::Buffer g_buffer_142371A98;

// @decomp va=0x140bcade0 symbol=Particle_PurgeBuffer_142371A98 status=cleaned name=Particle::PurgeBuffer_142371A98 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_142371A98()
{
    BufferCleanup::Purge(g_buffer_142371A98);
}

extern BufferCleanup::Buffer g_buffer_142364E80;

// @decomp va=0x140bcae40 symbol=Particle_PurgeBuffer_142364E80 status=cleaned name=Particle::PurgeBuffer_142364E80 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_142364E80()
{
    BufferCleanup::Purge(g_buffer_142364E80);
}

extern BufferCleanup::Buffer g_buffer_165DB1580;

// @decomp va=0x140f40620 symbol=Particle_PurgeBuffer_165DB1580 status=cleaned name=Particle::PurgeBuffer_165DB1580 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PurgeBuffer_165DB1580()
{
    BufferCleanup::Purge(g_buffer_165DB1580);
}
