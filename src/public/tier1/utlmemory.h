#pragma once

#include "tier0/memalloc.h"

// Source Engine CUtlMemory<T> (x86-64, 64-bit allocation count & grow size)
static FORCEINLINE s64 UtlMemory_CalcNewAllocationCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
        {
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        }
        while (nAllocationCount < nNewSize)
        {
            nAllocationCount *= 2;
        }
    }
    return nAllocationCount;
}

template <typename T>
class CUtlMemory
{
public:
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE T* Base() { return m_pMemory; }
    FORCEINLINE const T* Base() const { return m_pMemory; }
    FORCEINLINE s64 NumAllocated() const { return m_nAllocationCount; }
    FORCEINLINE bool IsExternallyAllocated() const { return m_nGrowSize < 0; }

    FORCEINLINE T& operator[](s64 i) { return m_pMemory[i]; }
    FORCEINLINE const T& operator[](s64 i) const { return m_pMemory[i]; }

    FORCEINLINE void Grow(s64 num = 1)
    {
        if (m_nGrowSize < 0)
            return;

        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));

        if (nNewAllocationCount < nAllocationRequested)
        {
            if (nNewAllocationCount == 0 && nAllocationRequested < 0)
            {
                nNewAllocationCount = -1;
            }
            else
            {
                while (nNewAllocationCount < nAllocationRequested)
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }

        m_nAllocationCount = nNewAllocationCount;
        if (m_pMemory)
        {
            m_pMemory = static_cast<T*>(MemAlloc_Get()->ReallocImpl(m_pMemory, m_nAllocationCount * sizeof(T)));
        }
        else
        {
            m_pMemory = static_cast<T*>(MemAlloc_Get()->AllocImpl(m_nAllocationCount * sizeof(T)));
        }
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nAllocationCount >= num)
            return;
        if (m_nGrowSize < 0)
            return;
        m_nAllocationCount = num;
        if (m_pMemory)
            m_pMemory = static_cast<T*>(MemAlloc_Get()->ReallocImpl(m_pMemory, m_nAllocationCount * sizeof(T)));
        else
            m_pMemory = static_cast<T*>(MemAlloc_Get()->AllocImpl(m_nAllocationCount * sizeof(T)));
    }

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
                T* ptr = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = CreateGlobalMemAlloc_140462930();
                    ptr = m_pMemory;
                    g_pMemAlloc_14D40B538 = pAlloc;
                }
                pAlloc->FreeImpl(ptr);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

static_assert(sizeof(CUtlMemory<int>) == 0x18, "Unexpected sizeof(CUtlMemory<int>)");
static_assert(offsetof(CUtlMemory<int>, m_nAllocationCount) == 0x08, "Unexpected offsetof(CUtlMemory<int>, m_nAllocationCount)");
static_assert(offsetof(CUtlMemory<int>, m_nGrowSize) == 0x10, "Unexpected offsetof(CUtlMemory<int>, m_nGrowSize)");
