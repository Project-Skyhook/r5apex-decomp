#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HudAutoText_* scalar deleting destructors (free CUtlVector buffer + base)
// ---------------------------------------------------------------------------

namespace HudAutoTextDtors
{

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void  v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* pMem) = 0; // +0x28
};

struct HudAutoTextBase
{
    u8    pad_00[0x28];
    void* m_pMemory;  // +0x28
    u64   m_nAlloc;   // +0x30
    s64   m_nGrow;    // +0x38
    u64   m_nCount;   // +0x40
};

} // namespace HudAutoTextDtors

using namespace HudAutoTextDtors;

extern "C"
{
    IMemAlloc* CreateGlobalMemAlloc_hat();
    void FreeObj_hat(void* ptr, size_t sz);

    void HudAutoText_TopCompetitorName_DtorBase(HudAutoTextBase* self);
    void HudAutoText_LocDistVec_DtorBase(HudAutoTextBase* self);
    void HudAutoText_LocDistEnt_DtorBase(HudAutoTextBase* self);
}

static IMemAlloc* g_pMemAlloc_hat;

template <void (*BaseDtor)(HudAutoTextBase*), size_t ObjSize>
static __forceinline HudAutoTextBase* HudAutoText_ScalarDtor(HudAutoTextBase* __restrict self, u32 flags)
{
    volatile u64* pCount = &self->m_nCount;
    *pCount = 0;
    if (self->m_nGrow >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAlloc* pAlloc = g_pMemAlloc_hat;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc_hat();
                g_pMemAlloc_hat = pAlloc;
                pMem = self->m_pMemory;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAlloc = 0;
    }
    BaseDtor(self);
    if (flags & 1)
        FreeObj_hat(self, ObjSize);
    return self;
}

// @decomp va=0x14096ff30 symbol=HudAutoText_TopCompetitorName_Dtor status=cleaned name=HudAutoText_TopCompetitorName::ScalarDeletingDtor subsys=hud_and_rui
extern "C" HudAutoTextBase* HudAutoText_TopCompetitorName_Dtor(HudAutoTextBase* __restrict self, u32 flags) { return HudAutoText_ScalarDtor<HudAutoText_TopCompetitorName_DtorBase, 0x48>(self, flags); }
// @decomp va=0x140973000 symbol=HudAutoText_LocDistVec_Dtor status=cleaned name=HudAutoText_LocalizedDistanceToVector::ScalarDeletingDtor subsys=hud_and_rui
extern "C" HudAutoTextBase* HudAutoText_LocDistVec_Dtor(HudAutoTextBase* __restrict self, u32 flags) { return HudAutoText_ScalarDtor<HudAutoText_LocDistVec_DtorBase, 0x58>(self, flags); }
// @decomp va=0x140973320 symbol=HudAutoText_LocDistEnt_Dtor status=cleaned name=HudAutoText_LocalizedDistanceToEntity::ScalarDeletingDtor subsys=hud_and_rui
extern "C" HudAutoTextBase* HudAutoText_LocDistEnt_Dtor(HudAutoTextBase* __restrict self, u32 flags) { return HudAutoText_ScalarDtor<HudAutoText_LocDistEnt_DtorBase, 0x50>(self, flags); }
