// Client CUtlVector block insertion helper (80-byte elements).
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct IMemAlloc_vb
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_vb* g_pMemAlloc_vb;
    IMemAlloc_vb* CreateGlobalMemAlloc_vb();
}

static __forceinline IMemAlloc_vb* MemAlloc_vb()
{
    if (!g_pMemAlloc_vb)
        g_pMemAlloc_vb = CreateGlobalMemAlloc_vb();
    return g_pMemAlloc_vb;
}

template <size_t ElemSize>
struct UtlStorage_vb
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

    __forceinline void EnsureCapacity(s64 num)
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
            m_pMemory = (u8*)MemAlloc_vb()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)MemAlloc_vb()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVector_vb
{
    UtlStorage_vb<ElemSize> m_Memory;
    s32 m_Size;

    __forceinline void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    __forceinline void Shift(s32 index, s32 n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};
} // namespace

// @decomp va=0x1406ba050 size=378 status=cleaned symbol=Vector_InsertBlock80_6ba050
extern "C" DECOMP_NOINLINE s32 Vector_InsertBlock80_6ba050(UtlVector_vb<80>* __restrict self, s32 index, s32 n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}
