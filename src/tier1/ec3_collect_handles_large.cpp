// Source Engine tier1: CollectHandles_List0 and CollectHandles_List1 implementations.
#include "tier0/platform.h"
#include <string.h>

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageEC3
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VecAllocEC3()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VecAllocEC3()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorEC3
{
    UtlStorageEC3<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

namespace
{
struct Entry
{
    u16 id, serial;
    byte data[12];
    u16 next[2];
    byte padding[4];
};
struct Head { u16 index[5]; };
struct Registry
{
    byte pad00[24];
    Entry* entries;
    byte pad20[16];
    Head* heads;
    byte pad38[64];
    u16 active[2];
};

template<int Direction>
FORCEINLINE void Collect(Registry* registry, UtlVectorEC3<8>* result)
{
    int index = registry->heads[registry->active[Direction]].index[1 - Direction];
    while (index != 0xffff)
    {
        u64 handle = (u64(registry->entries[index].serial) << 16) | u16(index + 1);
        int slot = result->m_Size;
        result->AddMultipleToTail(1);
        reinterpret_cast<u64*>(result->m_Memory.m_pMemory)[slot] = handle;
        index = registry->entries[index].next[Direction];
    }
}
}

// @decomp va=0x140471a00 symbol=CollectHandles_140471A00 status=cleaned name=CollectHandles_List0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CollectHandles_140471A00(Registry* registry, UtlVectorEC3<8>* result)
{
    Collect<0>(registry, result);
}

// @decomp va=0x140471ba0 symbol=CollectHandles_140471BA0 status=cleaned name=CollectHandles_List1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CollectHandles_140471BA0(Registry* registry, UtlVectorEC3<8>* result)
{
    Collect<1>(registry, result);
}
