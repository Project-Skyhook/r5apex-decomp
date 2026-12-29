// Particle memory pool block allocator.

#include "tier0/platform.h"

struct IMemAlloc_PP
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_PP* g_pMemAlloc;
extern "C" IMemAlloc_PP* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);
extern "C" const char g_OomMsg_f41e50[];

static FORCEINLINE IMemAlloc_PP* GetMemAlloc_PP()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_PP
{
    PoolBlob_PP* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool64_PP
{
    PoolBlob_PP* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// Allocates a new 64-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x140f41e50 symbol=MemPool64_AddBlob_f41e50 status=cleaned name=MemPool64::AddBlob subsys=particles
extern "C" DECOMP_NOINLINE void MemPool64_AddBlob_f41e50(MemPool64_PP* self, s64 numBlocks)
{
    s64 b = self->m_BlocksPerBlob;
    if (!b)
        b = self->m_NumAllocated ? self->m_NumAllocated : 1;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    self->m_NumAllocated += b;
    PoolBlob_PP* pBlob = (PoolBlob_PP*)GetMemAlloc_PP()->Alloc(sizeof(PoolBlob_PP) + (size_t)b * 64);
    if (!pBlob)
        OutOfMem_140464c60(g_OomMsg_f41e50);
    PoolBlob_PP* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlob_PP* cur = head;
    PoolBlob_PP* next = cur->m_pPrev;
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
