// Rendering memory pool block allocator.

#include "tier0/platform.h"
#include <intrin.h>

struct IMemAlloc_Render64
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_Render64* g_pMemAlloc;
extern "C" IMemAlloc_Render64* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);


static FORCEINLINE IMemAlloc_Render64* GetMemAlloc_Render64()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_Render64
{
    PoolBlob_Render64* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool64_Render64
{
    PoolBlob_Render64* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

extern "C" MemPool64_Render64 g_RenderPool_1635A70B0;

// Allocates a new 64-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x1403de210 symbol=MemPool64_AddBlob_3de210 status=cleaned name=MemPool64_AddBlob subsys=rendering
extern "C" DECOMP_NOINLINE void MemPool64_AddBlob_3de210(s64 numBlocks)
{
    s64 b = g_RenderPool_1635A70B0.m_BlocksPerBlob;
    if (!b)
        b = g_RenderPool_1635A70B0.m_NumAllocated ? g_RenderPool_1635A70B0.m_NumAllocated : 1;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    g_RenderPool_1635A70B0.m_NumAllocated += b;
    PoolBlob_Render64* pBlob = (PoolBlob_Render64*)GetMemAlloc_Render64()->Alloc(sizeof(PoolBlob_Render64) + (size_t)b * 64);
    if (!pBlob)
        OutOfMem_140464c60("CUtlFixedMemory overflow!\n");
    PoolBlob_Render64* head = g_RenderPool_1635A70B0.m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        g_RenderPool_1635A70B0.m_pHead = pBlob;
        return;
    }
    PoolBlob_Render64* cur = head;
    if (cur->m_pPrev)
    {
        _ReadBarrier();
        PoolBlob_Render64* next = cur->m_pPrev;
        do
        {
            cur = next;
            next = next->m_pPrev;
        } while (next);
    }
    cur->m_pPrev = pBlob;
}
