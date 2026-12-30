// Particle system control point color setter.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[65536];
};

struct NetGlobals
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" NetGlobals* g_pNetGlobals_14D4EC368;
extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" void ValidateColor_1407F9380(s32 color);
extern "C" void Warning_1408DDB70(const char* fmt, ...);

struct ParticleSysEnt
{
    u8 pad_00[0x58];
    s16 m_nDirtyIdx;        // +0x58
    u8 pad_5a[0x78 - 0x5a];
    const char* m_pClassName; // +0x78
    u8 pad_80[0xbac - 0x80];
    s32 m_nCPTypes[6];      // +0xbac
    u8 m_nCPColors[6];      // +0xbc4
};

static FORCEINLINE void MarkDirty(ParticleSysEnt* self)
{
    s16 idx = self->m_nDirtyIdx;
    if (idx != -1)
        _InterlockedOr16(&g_pNetGlobals_14D4EC368->m_pDirtyTbl->m_Flags[idx], 0x200);
}

static FORCEINLINE void SetCPColorInternal(ParticleSysEnt* self, s32 cp, s32 color)
{
    ValidateColor_1407F9380(color);
    MarkDirty(self);
    const s64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(cp));
    self->m_nCPColors[index - 1] = static_cast<u8>(color);
    MarkDirty(self);
    self->m_nCPTypes[cp] = 11;
}

}

// @decomp va=0x140b82a30 symbol=ParticleSystem_SetCPColor_140B82A30 status=cleaned name=ParticleSystem_SetCPColor subsys=particles
extern "C" DECOMP_NOINLINE void ParticleSystem_SetCPColor_140B82A30(ParticleSysEnt* self, s32 cp, s32 color)
{
    if (!self || V_stricmp_140466D30(self->m_pClassName ? self->m_pClassName : "", "info_particle_system") != 0)
    {
        Warning_1408DDB70("Entity is not a particle system.");
        return;
    }
    self = reinterpret_cast<ParticleSysEnt*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    if (cp == 0)
    {
        Warning_1408DDB70("Cannot set a color on control point 0.");
        return;
    }
    if (cp < 1 || cp >= 6)
    {
        Warning_1408DDB70("Cannot set control point %d (max %d)", cp, 6);
        return;
    }
    SetCPColorInternal(self, cp, color);
}
