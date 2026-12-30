#include "tier0/platform.h"

namespace
{
struct ParticleCollection
{
    byte pad[0x5C];
    int activeParticles;
};

struct ParticleRenderDesc
{
    u64 vertexFormat;
    int vertexStride;
    int primitiveType;
};
}

// @decomp va=0x140af5df0 symbol=RenderSpriteTrail_GetRenderInfo status=cleaned name=C_OP_RenderSpritesTrail::GetRenderInfo subsys=particles
extern "C" DECOMP_NOINLINE int RenderSpriteTrail_GetRenderInfo(
    void*, ParticleCollection* particles, int first, int* vertexCount, ParticleRenderDesc* desc)
{
    const int count = particles->activeParticles - first;
    *vertexCount = count * 4;
    desc->vertexFormat = 0x4000002000011ull;
    desc->vertexStride = 40;
    desc->primitiveType = 7;
    return count;
}
