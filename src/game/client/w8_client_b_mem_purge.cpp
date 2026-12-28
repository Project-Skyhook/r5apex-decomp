#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlMemory/CUtlVector purge & destructor helpers
// ---------------------------------------------------------------------------

struct MP_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern MP_IMemAlloc* g_pMPMemAlloc;
extern "C" MP_IMemAlloc* MP_CreateGlobalMemAlloc(void);

static __forceinline void MP_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            MP_IMemAlloc* a = g_pMPMemAlloc;
            if (!a)
            {
                a = MP_CreateGlobalMemAlloc();
                p = *ppMem;
                g_pMPMemAlloc = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

extern void* g_pMPBaseVtbl883;
extern void* g_pMPBaseVtbl911;
extern "C" void MP_DestroyBase883(void* self);
extern "C" void MP_DestroyBase8B6(void* self);

struct MP_Obj911
{
    void* vtbl;
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    int m_Size;
    ~MP_Obj911()
    {
        vtbl = &g_pMPBaseVtbl911;
        m_Size = 0;
        MP_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
        MP_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
    }
};


// @decomp va=0x140883cf0 symbol=MP_DestroyObj883 status=cleaned name=MP_DestroyObj883 subsys=client_entities
extern "C" DECOMP_NOINLINE void MP_DestroyObj883(u8* self)
{
    *(int*)(self + 0x30) = 0;
    MP_PurgeMemory((void**)(self + 0x18), (s64*)(self + 0x20), *(s64*)(self + 0x28));
    MP_PurgeMemory((void**)(self + 0x18), (s64*)(self + 0x20), *(s64*)(self + 0x28));
    *(void**)self = &g_pMPBaseVtbl883;
    MP_DestroyBase883(self);
}

// @decomp va=0x1408b66d0 symbol=MP_DestroyObj8B6 status=cleaned name=MP_DestroyObj8B6 subsys=client_entities
extern "C" DECOMP_NOINLINE void MP_DestroyObj8B6(u8* self)
{
    *(u64*)(self + 0x170) = 0;
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_DestroyBase8B6(self);
}

// @decomp va=0x1408b8420 symbol=MP_DestroyObj8B8 status=cleaned name=MP_DestroyObj8B8 subsys=client_entities
extern "C" DECOMP_NOINLINE void MP_DestroyObj8B8(u8* self)
{
    *(int*)(self + 0xe8) = 0;
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_PurgeMemory((void**)(self + 0xd0), (s64*)(self + 0xd8), *(s64*)(self + 0xe0));
    MP_DestroyBase8B6(self);
}

struct MP_VecHeader
{
    void* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    int m_Size;             // +0x18
    int m_pad1c;
};

extern MP_VecHeader g_MPVecList;

