#include "tier0/platform.h"
#include <intrin.h>

struct HudMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static HudMemAlloc* g_pMemAlloc;
extern "C" HudMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE HudMemAlloc* GetHudMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct HudUtlMemory
{
    void** m_pMemory;        // +0x00
    s64 m_nCap;              // +0x08
    s64 m_nGrow;             // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMemory)
            {
                GetHudMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nCap = 0;
        }
    }
};

struct HudUtlVector
{
    HudUtlMemory m_Memory;     // +0x00
    s32 m_Size;              // +0x18
    s32 _pad1c;              // +0x1c
};

// Calls scalar deleting destructor (vtable +0x128) on every non-null element and frees the backing array.
// @decomp va=0x140950270 symbol=UtlVec_PurgeAndDelete_140950270 status=cleaned name=CUtlVector::PurgeAndDeleteElements subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UtlVec_PurgeAndDelete_140950270(HudUtlVector* pVec)
{
    for (s32 i = 0; i < pVec->m_Size; ++i)
    {
        void* pElem = pVec->m_Memory.m_pMemory[i];
        if (pElem)
        {
            typedef void(__fastcall* ScalarDelFn)(void*, s32);
            void** vtbl = *reinterpret_cast<void***>(pElem);
            reinterpret_cast<ScalarDelFn>(vtbl[0x128 / 8])(pElem, 1);
        }
    }
    pVec->m_Size = 0;
    pVec->m_Memory.Purge();
}
