// Client particles: queries pixel visibility for a particle system.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientParticleVisibility
{
struct Vector { float x, y, z; };
struct Visibility
{
    Vector position;
    float size, aspect, fade;
    bool valid, screenSpace, depth, enabled;
};
extern "C" float PixelVisibility_14064A2B0(void*, const Visibility*, void*);

// @decomp va=0x14083fd90 symbol=QueryPixelVisibility_14083FD90 status=cleaned name=C_ParticleSystemQuery::QueryPixelVisibility subsys=client_entities
extern "C" DECOMP_NOINLINE float QueryPixelVisibility_14083FD90(void*, void* handle, void* query, const Vector& position,
                                                              float size, bool screenSpace, bool depth)
{
    if (screenSpace)
        size /= 200.f;
    Visibility params;
    params.position.x = position.x;
    params.position.y = position.y;
    params.position.z = position.z;
    params.size = size;
    params.aspect = 1.f;
    params.fade = 0.0625f;
    params.valid = true;
    params.screenSpace = screenSpace;
    params.depth = depth;
    params.enabled = true;
    float visibility = PixelVisibility_14064A2B0(handle, &params, query);
    return visibility < 0.f ? 0.f : visibility;
}
}

