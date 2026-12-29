// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine particles: CullParticleSphere implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE float Dot(const Vector& other) const
    {
        return y * other.y + x * other.x + z * other.z;
    }
};

struct Frustum
{
    Vector origin;
    Vector forward;
    Vector sides[4];
};

struct ParticleView
{
    byte reserved[0x120];
    float sphereRadius;
    byte reserved124[0x70];
    float farDistance;
};

struct ParticleFrusta
{
    byte reserved[0x304];
    u32 count;
};

struct ParticleGlobals
{
    byte reserved[0x6c];
    u32 enabled;
};

extern "C" bool g_DisableParticleFrustum_142348AA0;
extern "C" ParticleGlobals* g_ParticleGlobals_142348208;
}

// @decomp va=0x140b1ae20 symbol=CullParticleSphere_140B1AE20 status=cleaned name=CullParticleSphere subsys=particles
extern "C" DECOMP_NOINLINE bool CullParticleSphere_140B1AE20(const ParticleFrusta* frusta,
    const ParticleView* config, const Vector* center)
{
    if (g_DisableParticleFrustum_142348AA0)
        return false;
    float radius;
    if (!g_ParticleGlobals_142348208->enabled || !center || !config || (radius = config->sphereRadius) == 0.0f)
        return false;

    const u32 count = frusta->count;
    const float farDistance = config->farDistance;
    for (u32 i = 0; i != count; ++i)
    {
        const auto* viewAddress = frusta->reserved + 0x2bc + size_t(i) * sizeof(Frustum);
        const Frustum& view = *reinterpret_cast<const Frustum*>(viewAddress);
        const Vector delta{center->x - view.origin.x, center->y - view.origin.y, center->z - view.origin.z};
        const float forward = delta.Dot(view.forward);
        if (forward + radius < 0.0f || forward - radius > farDistance)
            continue;
        bool outside = false;
        for (u32 side = 0; side != 4; ++side)
        {
            if (delta.Dot(view.sides[side]) + radius < 0.0f)
            {
                outside = true;
                break;
            }
        }
        if (!outside)
            return false;
    }
    return true;
}
