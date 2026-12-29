// Physics memory pool block allocator.

#include "tier0/platform.h"

struct IMemAlloc_Phys24
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_Phys24* g_pMemAlloc;
extern "C" IMemAlloc_Phys24* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);


static FORCEINLINE IMemAlloc_Phys24* GetMemAlloc_Phys24()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_Phys24
{
    PoolBlob_Phys24* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool24_Phys24
{
    PoolBlob_Phys24* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// Allocates a new 24-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x14059fe60 symbol=MemPool24_AddBlob_59fe60 status=cleaned name=MemPool24::AddBlob subsys=physics
extern "C" DECOMP_NOINLINE void MemPool24_AddBlob_59fe60(MemPool24_Phys24* self, s64 numBlocks)
{
    s64 b = self->m_BlocksPerBlob;
    if (!b)
        b = self->m_NumAllocated ? self->m_NumAllocated : 2;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    self->m_NumAllocated += b;
    PoolBlob_Phys24* pBlob = (PoolBlob_Phys24*)GetMemAlloc_Phys24()->Alloc(sizeof(PoolBlob_Phys24) + (size_t)b * 24);
    if (!pBlob)
        OutOfMem_140464c60("CUtlFixedMemory overflow!\n");
    PoolBlob_Phys24* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlob_Phys24* cur = head;
    PoolBlob_Phys24* next = cur->m_pPrev;
    if (next)
    {
        do
        {
            cur = next;
            next = next->m_pPrev;
        } while (next);
    }
    cur->m_pPrev = pBlob;
}
