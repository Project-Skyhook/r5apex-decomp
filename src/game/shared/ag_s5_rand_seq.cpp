// @decomp-flags /fp:fast
// Source Engine: Particle random sequence initializer (Fisher-Yates shuffle).
#include "tier0/platform.h"

extern "C" float g_ParticleRandTable_14131BD50[];

namespace
{
struct RandomSeqInit
{
    uint8_t pad_0000[0x78];
    int32_t m_nSequenceMin;   // 0x78
    int32_t m_nSequenceMax;   // 0x7c
    uint8_t m_bShuffle;       // 0x80
    uint8_t m_bLinear;        // 0x81
};

struct ParticleSystemRng
{
    uint8_t pad_0000[0x700];
    int32_t m_nRandOffset;    // 0x700
    int32_t m_nRandSeed;      // 0x704
};
} // namespace

// @decomp va=0x140ab6e60 symbol=C_INIT_RandomSequence_InitSequence_140AB6E60 status=cleaned name=C_INIT_RandomSequence_InitSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomSequence_InitSequence_140AB6E60(
    const RandomSeqInit* self,
    ParticleSystemRng* pParticles,
    int32_t* pTable)
{
    if (!self->m_bShuffle && !self->m_bLinear)
        return;

    pTable[0] = self->m_nSequenceMin;
    for (int32_t i = self->m_nSequenceMin; i <= self->m_nSequenceMax; ++i)
    {
        pTable[i + 1] = i;
    }

    if (self->m_bShuffle)
    {
        for (int32_t i = self->m_nSequenceMax; i > self->m_nSequenceMin; --i)
        {
            int32_t minSeq = self->m_nSequenceMin;
            int32_t offset = pParticles->m_nRandOffset;
            uint32_t idx = static_cast<uint32_t>(pParticles->m_nRandSeed + offset) & 0xfffu;
            pParticles->m_nRandOffset = offset + 1;
            int32_t swapIdx = minSeq + static_cast<int32_t>(static_cast<float>(i - minSeq + 1) * g_ParticleRandTable_14131BD50[idx]);
            int32_t tmp = pTable[i + 1];
            pTable[i + 1] = pTable[swapIdx + 1];
            pTable[swapIdx + 1] = tmp;
        }
    }
}
