// CUtlMemory / CUtlVector growth and insertion helpers.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ParticleVector56
{
struct Record
{
    u64 value0;
    u64 value1;
    u64 value2;
    u64 value3;
    u64 value4;
    u64 value5;
    u64 value6;
};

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
struct RecordStorage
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
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

// @decomp va=0x140f41ad0 symbol=InsertRecords_140F41AD0 status=matched name=sub_140f41ad0 subsys=particles
extern "C" DECOMP_NOINLINE int InsertRecords_140F41AD0(RecordVector<56>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->AddMultipleToTail(n);
    s64 remaining = self->m_Size - index - n;
    s64 pos;
    if (remaining > 0)
    {
        if (n <= 0)
            return index;
        pos = index;
        u8* data = self->m_Memory.m_pMemory;
        memmove(data + (index + n) * sizeof(Record), data + pos * sizeof(Record), remaining * sizeof(Record));
    }
    else
        pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index));

    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        Record& item = reinterpret_cast<Record*>(self->m_Memory.m_pMemory)[pos + i];
        memset(&item, 0, sizeof(item));
    }
    return index;
}
}

