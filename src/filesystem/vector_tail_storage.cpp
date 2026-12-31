// CUtlMemory / CUtlVector growth and insertion helpers.

#include "search_path_types.h"

#include "tier0/memalloc.h"

template <size_t ElemSize>
FORCEINLINE s64 TailStorage<ElemSize>::CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

template <size_t ElemSize>
FORCEINLINE void TailStorage<ElemSize>::EnsureCapacity(s64 num)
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
        m_pMemory = (u8*)MemAlloc_Get()->ReallocImpl(m_pMemory, m_nAllocationCount * ElemSize);
    }
    else
    {
        size_t nBytes = m_nAllocationCount * ElemSize;
        m_pMemory = (u8*)MemAlloc_Get()->AllocImpl(nBytes);
    }
}

template <size_t ElemSize>
FORCEINLINE void TailVector<ElemSize>::AddMultipleToTail(s32 num)
{
    s32 elem = m_Size;
    s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
    if (need > 0)
        m_Memory.EnsureCapacity((s64)(elem + num));
    m_Size += num;
}

// @decomp va=0x14038d620 symbol=AppendVector_14038D620 status=cleaned name=AppendVector subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AppendVector_14038D620(FilePathVec* __restrict self, s32 extra)
{
    self->AddMultipleToTail(extra);
}

// @decomp va=0x14038c240 symbol=AppendVector_14038C240 status=cleaned name=CBaseFileSystem::vfunc_55 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AppendVector_14038C240(u8* __restrict self, void* value)
{
    auto* vector = reinterpret_cast<TailVector<8>*>(self + 0x30);
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<void**>(vector->m_Memory.m_pMemory)[index] = value;
}

// @decomp va=0x14038c470 symbol=AppendVector_14038C470 status=cleaned name=CBaseFileSystem::vfunc_53 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AppendVector_14038C470(u8* __restrict self, void* value)
{
    auto* vector = reinterpret_cast<TailVector<8>*>(self + 0x10);
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<void**>(vector->m_Memory.m_pMemory)[index] = value;
}
