// Server-side fixed-block memory pool slab allocation helper.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void ReportOutOfMemory(const char* msg);
extern "C" const char g_szPoolOomMsg[];

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlobHeader
{
    PoolBlobHeader* m_pPrev;
    s64 m_NumBlocks;
};

struct CMemoryPool24
{
    PoolBlobHeader* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

extern "C" CMemoryPool24 g_MemPool24;

// Allocates a new slab of 24-byte blocks (rounded up to a multiple of m_BlocksPerBlob)
// and appends it to the tail of g_MemPool24's intrusive blob chain.
// @decomp va=0x140d87c20 symbol=MemPool24_AddBlob status=cleaned name=CMemoryPool24::AddBlob subsys=server_and_world
extern "C" DECOMP_NOINLINE void MemPool24_AddBlob(s64 numBlocks)
{
    s64 b = g_MemPool24.m_BlocksPerBlob;
    if (!b)
        b = g_MemPool24.m_NumAllocated ? g_MemPool24.m_NumAllocated : 2;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    g_MemPool24.m_NumAllocated += b;
    PoolBlobHeader* pBlob = (PoolBlobHeader*)GetMemAlloc()->Alloc(sizeof(PoolBlobHeader) + (size_t)b * 24);
    if (!pBlob)
        ReportOutOfMemory(g_szPoolOomMsg);
    PoolBlobHeader* head = g_MemPool24.m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        g_MemPool24.m_pHead = pBlob;
        return;
    }
    PoolBlobHeader* cur = head;
    PoolBlobHeader* next = cur->m_pPrev;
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
