// Server-side memory pool growth and CUtlLinkedList allocation helpers.

#include "tier0/platform.h"

struct IMemAlloc_SLL
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_SLL* g_pMemAlloc;
extern "C" IMemAlloc_SLL* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);
extern "C" const char g_OomMsg_d87c20[];

static FORCEINLINE IMemAlloc_SLL* GetMemAlloc_SLL()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_SLL
{
    PoolBlob_SLL* m_pPrev;
    s64 m_NumBlocks;
};

struct GlobalPool_d87c20
{
    PoolBlob_SLL* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

extern "C" GlobalPool_d87c20 g_Pool_d87c20;

// @decomp va=0x140d87c20 symbol=MemPool24_AddBlob_d87c20 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void MemPool24_AddBlob_d87c20(s64 numBlocks)
{
    s64 b = g_Pool_d87c20.m_BlocksPerBlob;
    if (!b)
        b = g_Pool_d87c20.m_NumAllocated ? g_Pool_d87c20.m_NumAllocated : 2;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    g_Pool_d87c20.m_NumAllocated += b;
    PoolBlob_SLL* pBlob = (PoolBlob_SLL*)GetMemAlloc_SLL()->Alloc(sizeof(PoolBlob_SLL) + (size_t)b * 24);
    if (!pBlob)
        OutOfMem_140464c60(g_OomMsg_d87c20);
    PoolBlob_SLL* head = g_Pool_d87c20.m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        g_Pool_d87c20.m_pHead = pBlob;
        return;
    }
    PoolBlob_SLL* cur = head;
    PoolBlob_SLL* next = cur->m_pPrev;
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

template <size_t ElemSize, typename IdxT>
struct UtlMemLL_SLL
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + 1;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if ((s64)(IdxT)nNew < nAllocationRequested)
        {
            if ((IdxT)nNew == 0 && nAllocationRequested <= (s64)(IdxT)-1)
            {
                nNew--;
            }
            else
            {
                if ((s64)(IdxT)nAllocationRequested != nAllocationRequested)
                    return;
                while ((s64)(IdxT)nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc_SLL()->Realloc(m_pMemory, (size_t)m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = (size_t)m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc_SLL()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, typename IdxT>
struct UtlLL_SLL
{
    u8 pad00[0x08];
    UtlMemLL_SLL<ElemSize, IdxT> m_Memory; // +0x08
    IdxT m_Head;                            // +0x20
    IdxT m_Tail;                            // +0x22 (u16)
    IdxT m_FirstFree;                       // +0x24 (u16)
    IdxT m_TotalElements;                   // +0x26 (u16)
    u8* m_pElements;                        // +0x28

    static FORCEINLINE IdxT InvalidIndex() { return (IdxT)-1; }

    FORCEINLINE IdxT NextElem(IdxT i) const
    {
        IdxT cap = (IdxT)m_Memory.m_nAllocationCount;
        if (i < cap)
        {
            IdxT next = (IdxT)(i + 1);
            return (next < cap) ? next : InvalidIndex();
        }
        return ((IdxT)0 < cap) ? (IdxT)0 : InvalidIndex();
    }

    FORCEINLINE IdxT AllocRaw()
    {
        if (m_FirstFree == InvalidIndex())
        {
            IdxT next = NextElem(m_TotalElements);
            if (next >= (IdxT)m_Memory.m_nAllocationCount)
                m_Memory.Grow();
            IdxT elem = NextElem(m_TotalElements);
            m_pElements = m_Memory.m_pMemory;
            m_TotalElements = elem;
            return elem;
        }
        IdxT elem = m_FirstFree;
        m_FirstFree = *reinterpret_cast<IdxT*>(m_Memory.m_pMemory + (size_t)elem * ElemSize + sizeof(IdxT));
        m_pElements = m_Memory.m_pMemory;
        return elem;
    }
};

extern "C" UtlLL_SLL<0x18, u16> g_LL_c913a0;

struct UtlLL32_c91150
{
    UtlMemLL_SLL<0x20, u32> m_Memory; // +0x00
    u32 m_Head;                       // +0x18
    u32 m_Tail;                       // +0x1c
    u32 m_FirstFree;                  // +0x20
    u32 m_TotalElements;              // +0x24
    u8* m_pElements;                  // +0x28

    FORCEINLINE u32 NextElem(u32 i) const
    {
        u32 cap = (u32)m_Memory.m_nAllocationCount;
        if (i < cap)
        {
            u32 next = i + 1;
            return (next < cap) ? next : 0xffffffffu;
        }
        return cap ? 0u : 0xffffffffu;
    }
};

extern "C" UtlLL32_c91150 g_LL_c91150;
