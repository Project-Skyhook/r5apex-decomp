#include "particle_streams.h"

using namespace ParticleStreams;

// @decomp va=0x140af3740 symbol=ParticleStreams_Init status=cleaned name=ParticleStreams_Init subsys=particles
extern "C" DECOMP_NOINLINE void ParticleStreams_Init(State* self, Collection* source, bool sorted,
    float x, float y, void* first, void* second)
{
    ParticleStreams::Initialize(self, source, sorted, x, y, first, second);
}
