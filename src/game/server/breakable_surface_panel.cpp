// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
    u8 pad14[0x64];
    u8* pEdicts;   // +0x78
};
struct CBreakableSurface
{
    u8 pad00[0x58];
    s16 m_edict;          // +0x58
    u8 pad5A[0xbb6];
    s32 m_nNumWide;          // +0xc10
    u8 padC14[0x3c];
    float m_flPanels[16][16]; // +0xc50
    u8 pad1050[0x68];
    u8 m_RawPanelBitVec[256];     // +0x10b8
};
extern "C" CGlobalVars* gpGlobals_14D4EC368;
static FORCEINLINE void NetworkStateChanged_Edict(CBreakableSurface* ent)
{
    if (ent->m_edict != -1)
    {
        s64 idx = ent->m_edict;
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
    }
}
}

// @decomp va=0x140d50bd0 size=156 symbol=BreakableSurface_SetPanel_140D50BD0 status=cleaned name=CBreakableSurface::SetPanel subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakableSurface_SetPanel_140D50BD0(CBreakableSurface* self, s32 x, s32 y, float val)
{
    self->m_flPanels[x][y] = val;
    s32 idx = self->m_nNumWide * y + x;
    const bool active = !(val < 0.0f);
    const volatile bool activeSnapshot = active;
    if (active != self->m_RawPanelBitVec[idx])
    {
        _ReadBarrier();
        if (self->m_RawPanelBitVec[idx] != active)
        {
            NetworkStateChanged_Edict(self);
            self->m_RawPanelBitVec[idx] = active;
        }
        NetworkStateChanged_Edict(self);
    }
}
