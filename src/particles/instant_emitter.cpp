#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ParticleSys { byte reserved[0x700]; u32 randomCursor, randomSeed; };
}
extern "C" const float g_ParticleRandomValues_14131BD50[4096];
static FORCEINLINE float RandFloat(ParticleSys* sys)
{
    u32 c = sys->randomCursor;
    sys->randomCursor = c + 1;
    return g_ParticleRandomValues_14131BD50[(sys->randomSeed + c) & 0xfffu];
}

// @decomp va=0x140ac8bb0 symbol=C_OP_InstantaneousEmitter_vfunc_5 status=cleaned name=C_OP_InstantaneousEmitter::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_InstantaneousEmitter_vfunc_5(u8* self, ParticleSys* sys, u8* out)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<u8*>(address);

    s32 num;
    if (self[0xa0])
    {
        num = 2;
    }
    else
    {
        s32 minimum = *reinterpret_cast<s32*>(self + 0x78);
        num = *reinterpret_cast<s32*>(self + 0x7c);
        if (minimum >= 0)
            num = minimum + static_cast<s32>(static_cast<float>(num - minimum + 1) * RandFloat(sys));
    }
    *reinterpret_cast<s32*>(out + 4) = num;
    *reinterpret_cast<s32*>(out) = num;
    out[8] = 0;
    *reinterpret_cast<u32*>(out + 12) = 0;
    out[0x14] = 1;
    float tMax = *reinterpret_cast<float*>(self + 0x74);
    float tMin = *reinterpret_cast<float*>(self + 0x70);
    if (tMax > 0.0f)
        *reinterpret_cast<float*>(out + 0x10) = (tMax - tMin) * RandFloat(sys) + tMin;
    else
        *reinterpret_cast<float*>(out + 0x10) = tMin;
}
