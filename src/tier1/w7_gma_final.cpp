// Source Engine/Network: Destructors and container teardown helpers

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
static_assert(sizeof(CUtlVectorRaw) == 0x20, "CUtlVectorRaw");

struct HandleBackedObject
{
    void*         m_pVtable;  // +0x00
    u8            m_pad08[0x90];
    CUtlVectorRaw m_VecData;  // +0x98
    u8            m_padB8[0x08];
    u8            m_Lock[0x30]; // +0xC0
    void*         m_hEvent;   // +0xF0
    u8            m_bOwnsHandle; // +0xF8
};

struct PtrTableEntry
{
    u64   m_q00;  // +0x00
    void* m_pBuf; // +0x08
    u64   m_q10;  // +0x10
};
static_assert(sizeof(PtrTableEntry) == 0x18, "PtrTableEntry");

struct OuterVector
{
    CUtlVectorRaw* m_pMemory;          // +0x00
    s64            m_nAllocationCount; // +0x08
    s64            m_nGrowSize;        // +0x10
    s32            m_Size;             // +0x18
    u32            m_pad1C;            // +0x1C

    FORCEINLINE void PurgeMemory()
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

struct NetTableContainer
{
    PtrTableEntry* m_pEntries; // +0x00
    u32            m_nCount;   // +0x08
    u32            m_pad0C;    // +0x0C
    OuterVector    m_Outer;    // +0x10
};

extern "C" {

extern void* g_vtable_HandleBackedObject;
extern void HandleBackedObject_Shutdown(void* pObj);
extern void __declspec(dllimport) __stdcall CloseHandle(void* hObj);
extern void __declspec(dllimport) __stdcall DeleteCriticalSection(void* pLock);
extern void HandleBackedObject_BaseDtor(void* pObj);
extern void OuterVector_PurgeElements(void* pVec);

// Destroys a HandleBackedObject: restores vtable, shuts down, optionally closes
// the owned OS handle, deletes the critical section, and purges its data vector.
// @decomp va=0x140268390 symbol=HandleBackedObject_Dtor status=cleaned name=HandleBackedObject::~HandleBackedObject subsys=engine_core
void HandleBackedObject_Dtor(HandleBackedObject* self)
{
    self->m_pVtable = &g_vtable_HandleBackedObject;
    HandleBackedObject_Shutdown(self);
    if (self->m_hEvent && self->m_bOwnsHandle)
        CloseHandle(self->m_hEvent);
    DeleteCriticalSection(self->m_Lock);
    self->m_VecData.ClearAndPurge();
    HandleBackedObject_BaseDtor(self);
}

static FORCEINLINE void FreeMem(void* p)
{
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    alloc->Free(p);
}

// Frees all entry buffers and the entry array, then purges every inner vector
// and the backing array of m_Outer.
// @decomp va=0x14033e2a0 symbol=NetTableContainer_Destroy status=cleaned name=NetTableContainer::~NetTableContainer subsys=network
void NetTableContainer_Destroy(NetTableContainer* self)
{
    if (self->m_pEntries)
    {
        for (u32 i = 0; i < self->m_nCount; ++i)
        {
            void* p = self->m_pEntries[i].m_pBuf;
            if (p)
                FreeMem(p);
        }
        FreeMem(self->m_pEntries);
        self->m_pEntries = nullptr;
    }

    s64 nCount = self->m_Outer.m_Size;
    for (s64 i = 0; i < nCount; ++i)
    {
        CUtlVectorRaw* elem = &self->m_Outer.m_pMemory[i];
        elem->m_Size = 0;
        elem->m_Memory.Purge();
    }

    OuterVector_PurgeElements(&self->m_Outer);
    self->m_Outer.PurgeMemory();
    self->m_Outer.PurgeMemory();
}

} // extern "C"
