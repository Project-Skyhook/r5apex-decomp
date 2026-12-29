#include <intrin.h>
#include "tier0/platform.h"
#include <new>

namespace
{

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalculateCapacity(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

template <typename T>
struct VectorMemory
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalculateCapacity(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetAllocator()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetAllocator()->Alloc(nBytes);
        }
    }


    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            T*& data = m_pMemory;
            if (data)
            {
                auto allocator=g_Allocator_14D40B538; T* ptr=m_pMemory;
                if (!allocator) { allocator=CreateGlobalMemAlloc_140462930(); ptr=m_pMemory; g_Allocator_14D40B538=allocator; }
                allocator->Free(ptr);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

using Compare = bool (*)(const void*, const void*);
extern "C" bool CompareCacheEntries_1401B3420(const void*, const void*);

struct Tree
{
    Compare volatile less;
    VectorMemory<byte> storage;
    u16 root;
    u16 count;
    s16 freeList;
    u16 last;
    void* items;

    FORCEINLINE Tree() : less(nullptr), storage{}, root(0xffff), count(0), freeList(0xffff), last(0xffff), items(nullptr)
    {
        if (!less)
            less = CompareCacheEntries_1401B3420;
    }
};

struct CacheSlot
{
    Tree active;
    Tree inactive;
};

struct CacheSlots
{
    VectorMemory<CacheSlot> memory;
    int count;
};

extern "C" CacheSlots g_CacheSlots_15FA44C00;
extern "C" void ClearTreeItems_1401EED10(Tree*);
extern "C" void ClearTreeNodes_1401EF120(Tree*);

FORCEINLINE void PurgeTree(Tree& tree)
{
    ClearTreeNodes_1401EF120(&tree);
    tree.freeList = u16(-1);
    tree.storage.Purge();
}
FORCEINLINE void ReleaseTree(Tree& tree)
{
    ClearTreeItems_1401EED10(&tree);
    PurgeTree(tree);
    tree.last = 0xffff;
    PurgeTree(tree);
    tree.last = 0xffff;
    tree.storage.Purge();
}
}

// @decomp va=0x1401ee830 symbol=ClearCacheSlots_1401EE830 status=cleaned name=sub_1401ee830 subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearCacheSlots_1401EE830()
{
    for (s64 i = g_CacheSlots_15FA44C00.count - 1; i >= 0; --i)
    {
        auto& slot = g_CacheSlots_15FA44C00.memory.m_pMemory[i];
        ReleaseTree(slot.inactive);
        ReleaseTree(slot.active);
    }
    g_CacheSlots_15FA44C00.count = 0;
}

