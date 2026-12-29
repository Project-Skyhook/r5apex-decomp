// Source Engine Core: Composite object destructor with vector purge and lock teardown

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

struct EngineSubObject
{
    void*         m_pVtable00;  // +0x00
    void*         m_pVtable08;  // +0x08
    u8            m_pad10[0x10];
    u8            m_Sub20[0x66];// +0x20
    u16           m_wFlags86;   // +0x86
    u8            m_Lock88[0x58]; // +0x88
    CUtlVectorRaw m_VecE0;      // +0xE0
};

extern "C" {
extern void EngineSubObject_ReleaseInterface(void* p);
extern void __declspec(dllimport) __stdcall DeleteCriticalSection_Lock(void* pLock);
extern void EngineSubObject_DestroySub20(void* p);
extern void* g_vtable_SubBase08;
extern void* g_vtable_SubBase08Alt;
extern void* g_vtable_SubBase00;

// Purges the trailing vector, optionally releases the secondary interface if flag 0x2 is set,
// destroys the embedded lock and sub-object, and restores base vtables.
// @decomp va=0x1401f5f60 symbol=EngineSubObject_Dtor status=cleaned name=EngineSubObject::~EngineSubObject subsys=engine_core
void EngineSubObject_Dtor(EngineSubObject* self)
{
    self->m_VecE0.ClearAndPurge();
    self->m_pVtable08 = &g_vtable_SubBase08;
    if (self->m_wFlags86 & 2)
    {
        EngineSubObject_ReleaseInterface(&self->m_pVtable08);
        self->m_wFlags86 |= 1;
    }
    DeleteCriticalSection_Lock(self->m_Lock88);
    self->m_pVtable08 = &g_vtable_SubBase08Alt;
    EngineSubObject_DestroySub20(self->m_Sub20);
    self->m_pVtable00 = &g_vtable_SubBase00;
}

} // extern "C"
