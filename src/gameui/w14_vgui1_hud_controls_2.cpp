#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// C_Titan_Cockpit activation and CCopyableUtlVector deleting destructor
// ---------------------------------------------------------------------------

namespace HudControlHelpers
{

struct TitanCockpit
{
    u8  pad_000[0x440];
    u8  m_bActive;     // +0x440
    u8  pad_441[0x300];
    u8  m_bFlag741;    // +0x741
    u16 m_nEntIndex;   // +0x742
    u8  pad_744[0xc2c];
    u8  m_bReset1370;  // +0x1370
};

struct EntityFlagsEntry
{
    u32 pad0;
    u32 flags;
    u64 pad8;
};
static_assert(sizeof(EntityFlagsEntry) == 0x10, "EntityFlagsEntry must be 0x10");

struct CopyableUtlVector
{
    void* vtbl;
    u8    m_vec[0x18]; // +0x08
    int   m_nCount;    // +0x20
};

} // namespace HudControlHelpers

using namespace HudControlHelpers;

extern "C"
{
    extern EntityFlagsEntry g_EntFlags_hc[];
    extern void* g_pCopyableVecVtbl_hc;

    void TitanCockpit_SetFlag_hc(TitanCockpit* self, u16 idx, bool val);
    void UtlVector_Purge_hc(void* vec);
    void FreeObj_hc(void* p, size_t sz);
}

// Marks cockpit active, clears reset flag, updates entity flag bit 0x2000000.
// @decomp va=0x14096b8b0 symbol=TitanCockpit_Activate status=cleaned name=C_Titan_Cockpit::Activate subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void TitanCockpit_Activate(TitanCockpit* self)
{
    self->m_bReset1370 = 0;
    self->m_bActive = 1;
    if (self->m_bFlag741)
        TitanCockpit_SetFlag_hc(self, self->m_nEntIndex, true);
    g_EntFlags_hc[self->m_nEntIndex].flags |= 0x2000000;
}

// Scalar deleting destructor for CCopyableUtlVector (resets count, purges backing storage).
// @decomp va=0x1409b07a0 symbol=CopyableUtlVector_ScalarDtor status=cleaned name=CCopyableUtlVector::ScalarDeletingDtor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CopyableUtlVector* CopyableUtlVector_ScalarDtor(CopyableUtlVector* self, u32 flags)
{
    self->vtbl = &g_pCopyableVecVtbl_hc;
    volatile int* pCnt = &self->m_nCount;
    *pCnt = 0;
    UtlVector_Purge_hc(self->m_vec);
    UtlVector_Purge_hc(self->m_vec);
    if (flags & 1)
        FreeObj_hc(self, 0x28);
    return self;
}
