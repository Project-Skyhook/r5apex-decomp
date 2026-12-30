// @decomp-flags /fp:precise
// Source Engine: Particle random yaw flip initializer (C_INIT_RandomYawFlip).
#include "tier0/platform.h"
extern "C" float Fmodf_141201D94(float, float);

extern "C" float g_ParticleRandTable_14131BD50[];

namespace
{
struct RandomYawFlipInit
{
    uint8_t pad_0000[0x78];
    float m_flPercent;        // 0x78
};

struct ParticleSystemRng
{
    uint8_t pad_0000[0x288];
    float* m_pRotation;       // 0x288
    uint8_t pad_0290[0xc0];
    size_t m_rotStride;       // 0x350
    uint8_t pad_0358[0x3a8];
    u32 m_nRandOffset;    // 0x700
    u32 m_nRandSeed;      // 0x704
};
} // namespace

// @decomp va=0x140abb970 symbol=C_INIT_RandomYawFlip_InitParticles_140ABB970 status=cleaned name=C_INIT_RandomYawFlip_InitParticles subsys=particles
extern "C" DECOMP_NOINLINE void C_INIT_RandomYawFlip_InitParticles_140ABB970(
    const RandomYawFlipInit* self,
    ParticleSystemRng* pParticles,
    int32_t startParticle,
    uint32_t numParticles)
{
    if (numParticles == 0)
        return;

    int32_t p = startParticle;
    do
    {
        --numParticles;
        u32 offset = pParticles->m_nRandOffset;
        pParticles->m_nRandOffset = offset + 1;
        uint32_t idx = static_cast<uint32_t>(pParticles->m_nRandSeed + offset) & 0xfffu;
        float r = 0.0f + g_ParticleRandTable_14131BD50[idx];
        if (r < self->m_flPercent)
        {
            float* pRot = pParticles->m_pRotation + (static_cast<int64_t>(p / 4) * pParticles->m_rotStride) + (p & 3);
            float shifted = static_cast<float>(static_cast<double>(*pRot) + 3.14159265358979323846);
            *pRot = Fmodf_141201D94(shifted, 6.2831854820251465f);
        }
        ++p;
    } while (numParticles != 0);
}
