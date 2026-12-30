// @decomp-flags /favor:ATOM
#include <intrin.h>
#include "mathlib/vector.h"
#include <string.h>

namespace
{
struct ParticleEffect
{
    byte reserved[0x44];
    Vector origin;
    byte padding[0x154 - 0x50];
    bool hasBounds;
    Vector mins;
    Vector maxs;
};
extern "C" Vector g_ZeroVector_167215060;
}

// @decomp va=0x140735770 symbol=GetParticleBounds_140735770 status=cleaned name=GetParticleBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void GetParticleBounds_140735770(ParticleEffect* effect, Vector* mins, Vector* maxs)
{
    if (!effect->hasBounds)
    {
        mins->x = g_ZeroVector_167215060.x;
        mins->y = g_ZeroVector_167215060.y;
        mins->z = g_ZeroVector_167215060.z;
        memcpy(&maxs->x, &mins->x, sizeof(float));
        memcpy(&maxs->y, &mins->y, sizeof(float));
        maxs->z = mins->z;
        return;
    }
    mins->x = effect->mins.x - effect->origin.x;
    mins->y = effect->mins.y - effect->origin.y;
    mins->z = effect->mins.z - effect->origin.z;
    effect = reinterpret_cast<ParticleEffect*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(effect))));
    maxs->x = effect->maxs.x - effect->origin.x;
    _mm_store_ss(&maxs->y, _mm_set_ss(effect->maxs.y - effect->origin.y));
    maxs->z = effect->maxs.z - effect->origin.z;
}
