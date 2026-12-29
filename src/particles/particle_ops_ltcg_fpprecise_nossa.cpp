// @decomp-ltcg
// @decomp-flags /fp:precise /d2SSAOptimizer-
// Source Engine particles: networked entity flag mutator.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4lEdictNoSSA
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;
    u8 pad0c[0x4c];
    s16 m_edict; // +0x58
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    u8* m_pEdicts; // +0x78
};

extern "C" extern CGlobalVarsBase* g_pGlobals_14d4ec368;

static __forceinline void MarkEdictChanged(CBaseEntity* ent)
{
    s16 idx = ent->m_edict;
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(g_pGlobals_14d4ec368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}

static __forceinline void SetNetU32(CBaseEntity* ent, u32* p, u32 val)
{
    if (*p != val)
    {
        MarkEdictChanged(ent);
        *p = val;
    }
}
} // namespace AgW4lEdictNoSSA

using namespace AgW4lEdictNoSSA;

// @decomp va=0x140b44830 symbol=ParticleEnt_SetFlagDBCBit8_140B44830 status=cleaned name=sub_140b44830 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleEnt_SetFlagDBCBit8_140B44830(CBaseEntity* self, bool on)
{
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0xdbc);
    if (on)
        SetNetU32(self, p, *p | (1u << 8));
    else
        SetNetU32(self, p, *p & ~(1u << 8));
}
