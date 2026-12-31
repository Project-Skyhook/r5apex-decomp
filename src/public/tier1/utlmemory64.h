#pragma once

#include "tier0/platform.h"

namespace UtlStorage
{
template <size_t ElemSize>
struct UtlMem64
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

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

    FORCEINLINE void EnsureCapacity(s64 num);

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNewSize = m_nAllocationCount + num;
        EnsureCapacity(nNewSize);
    }
};

static_assert(sizeof(UtlMem64<8>) == 24, "Pointer storage layout");

extern "C" __declspec(noalias) void CUtlMemory8_Grow(UtlMem64<8>* __restrict memory, s64 num);
}
