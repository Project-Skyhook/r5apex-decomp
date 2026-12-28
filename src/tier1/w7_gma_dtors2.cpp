// Source Engine/Network: Entitlements teardown, container destructors, and aligned buffer cleanup

#include "tier0/platform.h"

struct IMemAlloc_GD2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GD2* g_pMemAlloc;
extern "C" IMemAlloc_GD2* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GD2* GetMemAlloc_GD2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_GD2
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
                GetMemAlloc_GD2()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_GD2
{
    UtlMem_GD2 m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct Obj46fbf0_GD2
{
    void*        m_pVtable00; // +0x00
    u8           m_pad08[0x28];
    void*        m_p30;       // +0x30
    u8           m_pad38[0x08];
    void*        m_pVtable40; // +0x40
    u8           m_pad48[0x10];
    void*        m_p58;       // +0x58
    u8           m_pad60[0x20];
    UtlVec32_GD2 m_Vec80;     // +0x80
};

struct BikElem78_GD2
{
    UtlMem_GD2 m_Mem00;  // +0x00
    u64        m_q18;    // +0x18
    UtlMem_GD2 m_Mem20;  // +0x20
    u8         m_pad38[0x40];
};
static_assert(sizeof(BikElem78_GD2) == 0x78, "BikElem78_GD2");

struct CBik_GD2
{
    u8             m_pad00[0x68];
    BikElem78_GD2* m_pElems; // +0x68
    s64            m_nAlloc; // +0x70
    s64            m_nGrow;  // +0x78
    s32            m_Size;   // +0x80
};

struct CSOAContainer_GD2
{
    u8    m_pad00[0x18];
    void* m_p18;          // +0x18
    u8    m_pad20[0x488];
    void* m_p4A8;         // +0x4A8
    void* m_pArr4B0[32];  // +0x4B0
};

extern "C" {
extern void __declspec(dllimport) __stdcall AcquireLock_1412969a0(void* pLock);
extern u8           g_Lock_160697b30[0x28];
extern UtlVec32_GD2 g_EntVec_160697b00;
extern UtlVec32_GD2 g_EntVec_160697ae0;
extern UtlVec32_GD2 g_EntVec_160697ac0;
extern UtlVec32_GD2 g_EntVec_160697aa0;
extern UtlVec32_GD2 g_EntVec_160697a80;
extern UtlVec32_GD2 g_EntVec_160697a50;
extern UtlVec32_GD2 g_EntVec_160697a30;

extern void* g_vtable_14136be00;
extern void* g_vtable_14136bbb0;
extern void* g_vtable_14136bb38;

// @decomp va=0x14022f210 symbol=Entitlements_Destroy status=matched name=Entitlements_Destroy subsys=network
void Entitlements_Destroy()
{
    AcquireLock_1412969a0(g_Lock_160697b30);
    g_EntVec_160697b00.ClearAndPurge();
    g_EntVec_160697ae0.ClearAndPurge();
    g_EntVec_160697ac0.ClearAndPurge();
    g_EntVec_160697aa0.ClearAndPurge();
    g_EntVec_160697a80.ClearAndPurge();
    g_EntVec_160697a50.ClearAndPurge();
    g_EntVec_160697a30.ClearAndPurge();
}

// @decomp va=0x1402b2820 symbol=CBik_vfunc_68 status=matched name=CBik::vfunc_68 subsys=engine_core
void CBik_vfunc_68(CBik_GD2* self)
{
    for (s32 i = self->m_Size - 1; i >= 0; --i)
    {
        BikElem78_GD2& e = self->m_pElems[i];
        e.m_Mem20.Purge();
        e.m_q18 = 0;
        e.m_Mem00.Purge();
    }
    self->m_Size = 0;
    if (self->m_nGrow >= 0)
    {
        if (self->m_pElems)
        {
            GetMemAlloc_GD2()->Free(self->m_pElems);
            self->m_pElems = nullptr;
        }
        self->m_nAlloc = 0;
    }
}

static FORCEINLINE void AlignedFree_GD2(void*& ptr)
{
    if (ptr)
    {
        uintptr_t base = (uintptr_t)ptr & ~7ULL;
        void* pRaw = ((void**)base)[-1];
        GetMemAlloc_GD2()->Free(pRaw);
        ptr = nullptr;
    }
}

// @decomp va=0x14047f570 symbol=CSOAContainer_PurgeData status=matched name=CSOAContainer::PurgeData subsys=engine_core
void CSOAContainer_PurgeData(CSOAContainer_GD2* self)
{
    AlignedFree_GD2(self->m_p4A8);
    AlignedFree_GD2(self->m_p18);
    for (s32 i = 0; i < 32; ++i)
        AlignedFree_GD2(self->m_pArr4B0[i]);
}

} // extern "C"
