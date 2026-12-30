// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

struct ParticleEmitter
{
    DECOMP_NOINLINE Vector GetColor(u8* arg);
};

extern "C" Vector g_Color_16A2B20E8;

// @decomp va=0x140736e00 status=cleaned name=ParticleEmitter::GetColor subsys=client_entities symbol=?GetColor@ParticleEmitter@@QEAA?AUVector@@PEAE@Z
DECOMP_NOINLINE Vector ParticleEmitter::GetColor(u8* arg)
{
    f32 r = static_cast<f32>(arg[0x40]) / 255.0f;
    g_Color_16A2B20E8.x = r;
    f32 g = static_cast<f32>(arg[0x41]) / 255.0f;
    g_Color_16A2B20E8.y = g;
    f32 b = static_cast<f32>(arg[0x42]) / 255.0f;
    _mm_store_ss(&g_Color_16A2B20E8.z, _mm_set_ss(b));
    return g_Color_16A2B20E8;
}
