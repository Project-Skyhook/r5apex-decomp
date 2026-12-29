#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Record { unsigned values[5]; };
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

struct RecordStorage
{
    Record* m_pMemory;       // +0x00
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(Record));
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

        VectorAllocator* allocator = g_pMemAlloc_14D40B538;
        m_nAllocationCount = nNew;
        auto* existing = m_pMemory;
        if (existing)
        {
            auto memory = existing;
            s64 size = nNew;
            allocator = reinterpret_cast<VectorAllocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                size = m_nAllocationCount;
                memory = m_pMemory;
                g_pMemAlloc_14D40B538 = allocator;
            }
            m_pMemory = (Record*)allocator->Realloc(memory, size * sizeof(Record));
        }
        else
        {
            size_t nBytes = nNew * sizeof(Record);
            allocator = reinterpret_cast<VectorAllocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
            m_pMemory = (Record*)allocator->Alloc(nBytes);
        }
    }
};

struct RecordVector
{
    RecordStorage m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    byte reserved[12];
    bool enabled;

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n), m_Memory.m_pMemory + index, remaining * sizeof(Record));
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

}

// @decomp va=0x14038d2a0 symbol=AppendSearchEntry_14038D2A0 status=cleaned name=AppendSearchEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int AppendSearchEntry_14038D2A0(RecordVector* self, const Record* record)
{
    self->enabled = true;
    int index = self->m_Size;
    self->Shift(index, 1);

    auto* out = &self->m_Memory.m_pMemory[index];
    __m128 head = _mm_loadu_ps(reinterpret_cast<const float*>(record));
    unsigned tail = record->values[4];
    _mm_storeu_ps(reinterpret_cast<float*>(out), head);
    out->values[4] = tail;
    return index;
}
