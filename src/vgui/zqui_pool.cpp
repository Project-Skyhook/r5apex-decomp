// VGUI fixed memory allocation.

#include "tier0/platform.h"

struct IMemAlloc_VGui
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_VGui* g_pMemAlloc;
extern "C" IMemAlloc_VGui* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);

static FORCEINLINE IMemAlloc_VGui* GetMemAlloc_VGui()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_VGui
{
    PoolBlob_VGui* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool48_VGui
{
    PoolBlob_VGui* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// Allocates a new 48-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x140481920 symbol=MemPool48_AddBlob_481920 status=cleaned name=MemPool48::AddBlob subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MemPool48_AddBlob_481920(MemPool48_VGui* self, s64 numBlocks)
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
    PoolBlob_VGui* pBlob = (PoolBlob_VGui*)GetMemAlloc_VGui()->Alloc(sizeof(PoolBlob_VGui) + (size_t)b * 48);
    if (!pBlob)
        OutOfMem_140464c60("CUtlFixedMemory overflow!\n");
    PoolBlob_VGui* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlob_VGui* cur = head;
    PoolBlob_VGui* next = cur->m_pPrev;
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
