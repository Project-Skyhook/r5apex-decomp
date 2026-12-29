// CUtlMemory / CUtlVector growth and insertion helpers.

#include "tier0/platform.h"

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}


template <size_t ElemSize>
struct TailStorage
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};


extern "C" TailVector<8> g_Pointers_165DB18D0;

// @decomp va=0x140f35cb0 symbol=AppendPointer_140F35CB0 status=cleaned name=AppendPointer_140F35CB0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AppendPointer_140F35CB0(void*, void* const* __restrict value)
{
    auto& list = g_Pointers_165DB18D0;
    int index = list.m_Size;
    list.AddMultipleToTail(1);
    reinterpret_cast<void**>(list.m_Memory.m_pMemory)[index] = *value;
    return index;
}
extern "C" TailVector<8> g_Pointers_165DAD7F0;

// @decomp va=0x140f35ed0 symbol=AppendPointer_140F35ED0 status=cleaned name=AppendPointer_140F35ED0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AppendPointer_140F35ED0(void*, void* const* __restrict value)
{
    auto& list = g_Pointers_165DAD7F0;
    int index = list.m_Size;
    list.AddMultipleToTail(1);
    reinterpret_cast<void**>(list.m_Memory.m_pMemory)[index] = *value;
    return index;
}
