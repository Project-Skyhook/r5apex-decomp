#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HudAutoText_* scalar deleting destructors (free CUtlVector buffer + base)
// ---------------------------------------------------------------------------

namespace W11HAT
{

struct IMemAllocHAT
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

} // namespace W11HAT

using namespace W11HAT;

extern "C"
{
    IMemAllocHAT* w11hat_CreateGlobalMemAlloc();
    void w11hat_FreeObj(void* ptr, size_t sz);

    void w11hat_DtorBase_0(HudAutoTextBase* self);
    void w11hat_DtorBase_1(HudAutoTextBase* self);
    void w11hat_DtorBase_2(HudAutoTextBase* self);
}

static IMemAllocHAT* g_pMemAlloc_w11hat;

template <void (*BaseDtor)(HudAutoTextBase*), size_t ObjSize>
static __forceinline HudAutoTextBase* w11hat_ScalarDtor(HudAutoTextBase* __restrict self, u32 flags)
{
    volatile u64* pCount = &self->m_nCount;
    *pCount = 0;
    if (self->m_nGrow >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAllocHAT* pAlloc = g_pMemAlloc_w11hat;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = w11hat_CreateGlobalMemAlloc();
                g_pMemAlloc_w11hat = pAlloc;
                pMem = self->m_pMemory;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAlloc = 0;
    }
    BaseDtor(self);
    if (flags & 1)
        w11hat_FreeObj(self, ObjSize);
    return self;
}

// @decomp va=0x14096ff30 symbol=HudAutoText_TopCompetitorName_Dtor status=matched name=HudAutoText_TopCompetitorName::vfunc_0 subsys=hud_and_rui
extern "C" HudAutoTextBase* HudAutoText_TopCompetitorName_Dtor(HudAutoTextBase* __restrict self, u32 flags) { return w11hat_ScalarDtor<w11hat_DtorBase_0, 0x48>(self, flags); }
// @decomp va=0x140973000 symbol=HudAutoText_LocDistVec_Dtor status=matched name=HudAutoText_LocalizedDistanceToVector::vfunc_0 subsys=hud_and_rui
extern "C" HudAutoTextBase* HudAutoText_LocDistVec_Dtor(HudAutoTextBase* __restrict self, u32 flags) { return w11hat_ScalarDtor<w11hat_DtorBase_1, 0x58>(self, flags); }
// @decomp va=0x140973320 symbol=HudAutoText_LocDistEnt_Dtor status=matched name=HudAutoText_LocalizedDistanceToEntity::vfunc_0 subsys=hud_and_rui
extern "C" HudAutoTextBase* HudAutoText_LocDistEnt_Dtor(HudAutoTextBase* __restrict self, u32 flags) { return w11hat_ScalarDtor<w11hat_DtorBase_2, 0x50>(self, flags); }
