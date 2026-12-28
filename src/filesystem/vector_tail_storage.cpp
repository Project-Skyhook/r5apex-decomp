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


// @decomp va=0x14038d620 symbol=AppendVector_14038D620 status=matched name=sub_14038d620 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AppendVector_14038D620(TailVector<48>* __restrict self, int extra)
{
    self->AddMultipleToTail(extra);
}

// @decomp va=0x14038c240 symbol=AppendVector_14038C240 status=matched name=CBaseFileSystem::vfunc_55 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AppendVector_14038C240(u8* __restrict self, void* value)
{
    auto* vector = reinterpret_cast<TailVector<8>*>(self + 0x30);
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<void**>(vector->m_Memory.m_pMemory)[index] = value;
}

// @decomp va=0x14038c470 symbol=AppendVector_14038C470 status=matched name=CBaseFileSystem::vfunc_53 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AppendVector_14038C470(u8* __restrict self, void* value)
{
    auto* vector = reinterpret_cast<TailVector<8>*>(self + 0x10);
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<void**>(vector->m_Memory.m_pMemory)[index] = value;
}
