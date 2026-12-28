// Source Engine/Network: Destructors and container teardown helpers

#include "tier0/platform.h"

struct IMemAlloc_GF
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GF* g_pMemAlloc;
extern "C" IMemAlloc_GF* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GF* GetMemAlloc_GF()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_GF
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
                GetMemAlloc_GF()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_GF
{
    UtlMem_GF m_Memory; // +0x00
    s32       m_Size;   // +0x18
    u32       m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec32_GF) == 0x20, "UtlVec32_GF");

struct Obj268390_GF
{
    void*       m_pVtable;  // +0x00
    u8          m_pad08[0x90];
    UtlVec32_GF m_Vec98;    // +0x98
    u8          m_padB8[0x08];
    u8          m_LockC0[0x30]; // +0xC0
    void*       m_pF0;      // +0xF0
    u8          m_bF8;      // +0xF8
};

struct Entry18_GF
{
    u64   m_q00; // +0x00
    void* m_p08; // +0x08
    u64   m_q10; // +0x10
};
static_assert(sizeof(Entry18_GF) == 0x18, "Entry18_GF");

struct OuterVec_GF
{
    UtlVec32_GF* m_pMemory;          // +0x00
    s64          m_nAllocationCount; // +0x08
    s64          m_nGrowSize;        // +0x10
    s32          m_Size;             // +0x18
    u32          m_pad1C;            // +0x1C

    FORCEINLINE void PurgeMemory()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_GF()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct Obj33e2a0_GF
{
    Entry18_GF* m_pEntries00; // +0x00
    u32         m_nCount08;   // +0x08
    u32         m_pad0C;      // +0x0C
    OuterVec_GF m_Outer10;    // +0x10
};

extern "C" {

extern void* g_vtable_14132b758;
extern void Sub_140268650(void* pObj);
extern void __declspec(dllimport) __stdcall CloseHandle_141296928(void* hObj);
extern void __declspec(dllimport) __stdcall DeleteCriticalSection_1412969a0(void* pLock);
extern void Sub_140463630(void* pObj);
extern void OuterVec_Purge_1401d1990(void* pVec);

// @decomp va=0x140268390 symbol=Obj268390_Destroy status=matched name=Obj268390_Destroy subsys=engine_core
void Obj268390_Destroy(Obj268390_GF* self)
{
    self->m_pVtable = &g_vtable_14132b758;
    Sub_140268650(self);
    if (self->m_pF0 && self->m_bF8)
        CloseHandle_141296928(self->m_pF0);
    DeleteCriticalSection_1412969a0(self->m_LockC0);
    self->m_Vec98.ClearAndPurge();
    Sub_140463630(self);
}

static FORCEINLINE void FreeMem_GF(void* p)
{
    IMemAlloc_GF* alloc = g_pMemAlloc;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    alloc->Free(p);
}

// @decomp va=0x14033e2a0 symbol=Obj33e2a0_Destroy status=matched name=Obj33e2a0_Destroy subsys=network
void Obj33e2a0_Destroy(Obj33e2a0_GF* self)
{
    if (self->m_pEntries00)
    {
        for (u32 i = 0; i < self->m_nCount08; ++i)
        {
            void* p = self->m_pEntries00[i].m_p08;
            if (p)
                FreeMem_GF(p);
        }
        FreeMem_GF(self->m_pEntries00);
        self->m_pEntries00 = nullptr;
    }

    s64 nCount = self->m_Outer10.m_Size;
    for (s64 i = 0; i < nCount; ++i)
    {
        UtlVec32_GF* elem = &self->m_Outer10.m_pMemory[i];
        elem->m_Size = 0;
        elem->m_Memory.Purge();
    }

    OuterVec_Purge_1401d1990(&self->m_Outer10);
    self->m_Outer10.PurgeMemory();
    self->m_Outer10.PurgeMemory();
}

} // extern "C"
