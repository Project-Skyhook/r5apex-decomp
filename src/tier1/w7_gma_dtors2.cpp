// Source Engine/Network: Entitlements teardown, BIK vector cleanup, and aligned SOA buffer purge

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct CUtlMemoryRaw
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CUtlVectorRaw
{
    CUtlMemoryRaw m_Memory; // +0x00
    s32           m_Size;   // +0x18
    u32           m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct BikEntry
{
    CUtlMemoryRaw m_Mem00;  // +0x00
    u64           m_q18;    // +0x18
    CUtlMemoryRaw m_Mem20;  // +0x20
    u8            m_pad38[0x40];
};
static_assert(sizeof(BikEntry) == 0x78, "BikEntry");

struct CBik
{
    u8        m_pad00[0x68];
    BikEntry* m_pElems; // +0x68
    s64       m_nAlloc; // +0x70
    s64       m_nGrow;  // +0x78
    s32       m_Size;   // +0x80
};

struct CSOAContainer
{
    u8    m_pad00[0x18];
    void* m_pData18;         // +0x18
    u8    m_pad20[0x488];
    void* m_pData4A8;        // +0x4A8
    void* m_pStreams[32];    // +0x4B0
};

extern "C" {
extern void __declspec(dllimport) __stdcall DeleteCriticalSection_Ent(void* pLock);
extern u8            g_EntitlementsLock[0x28];
extern CUtlVectorRaw g_EntVec1;
extern CUtlVectorRaw g_EntVec2;
extern CUtlVectorRaw g_EntVec3;
extern CUtlVectorRaw g_EntVec4;
extern CUtlVectorRaw g_EntVec5;
extern CUtlVectorRaw g_EntVec6;
extern CUtlVectorRaw g_EntVec7;

// Destroys the entitlements lock and purges all 7 entitlement tracking vectors.
// @decomp va=0x14022f210 symbol=Entitlements_Destroy status=cleaned name=Entitlements_Destroy subsys=network
void Entitlements_Destroy()
{
    DeleteCriticalSection_Ent(g_EntitlementsLock);
    g_EntVec1.ClearAndPurge();
    g_EntVec2.ClearAndPurge();
    g_EntVec3.ClearAndPurge();
    g_EntVec4.ClearAndPurge();
    g_EntVec5.ClearAndPurge();
    g_EntVec6.ClearAndPurge();
    g_EntVec7.ClearAndPurge();
}

// Purges each BikEntry's embedded buffers in reverse order, then frees the backing array.
// @decomp va=0x1402b2820 symbol=CBik_PurgeEntries status=cleaned name=CBik::PurgeEntries subsys=engine_core
void CBik_PurgeEntries(CBik* self)
{
    for (s32 i = self->m_Size - 1; i >= 0; --i)
    {
        BikEntry& e = self->m_pElems[i];
        e.m_Mem20.Purge();
        e.m_q18 = 0;
        e.m_Mem00.Purge();
    }
    self->m_Size = 0;
    if (self->m_nGrow >= 0)
    {
        if (self->m_pElems)
        {
            GetMemAlloc()->Free(self->m_pElems);
            self->m_pElems = nullptr;
        }
        self->m_nAlloc = 0;
    }
}

static FORCEINLINE void AlignedFree(void*& ptr)
{
    if (ptr)
    {
        uintptr_t base = (uintptr_t)ptr & ~7ULL;
        void* pRaw = ((void**)base)[-1];
        GetMemAlloc()->Free(pRaw);
        ptr = nullptr;
    }
}

// Frees the aligned header/metadata buffers and all 32 stream buffers in a CSOAContainer.
// @decomp va=0x14047f570 symbol=CSOAContainer_PurgeData status=cleaned name=CSOAContainer::PurgeData subsys=engine_core
void CSOAContainer_PurgeData(CSOAContainer* self)
{
    AlignedFree(self->m_pData4A8);
    AlignedFree(self->m_pData18);
    for (s32 i = 0; i < 32; ++i)
        AlignedFree(self->m_pStreams[i]);
}

} // extern "C"
