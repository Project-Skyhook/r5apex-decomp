// Insert empty Bucket lists before the requested index.
#include <cstring>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Bucket
{
    void* ptr;
    s64 capacity, grow;
    int count;
};
static_assert(sizeof(Bucket) == 32, "Bucket size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" void* Reallocate_140461330(void*, size_t);
extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Bucket* m_pMemory;       // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            nAllocationCount = nNewSize - 1;
            nAllocationCount -= nAllocationCount % nGrowSize;
            _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
            nAllocationCount = result;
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
            m_pMemory = (Bucket*)Reallocate_140461330(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Bucket*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                    // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

extern "C" TailVector<sizeof(Bucket)> g_Buckets_1660AB280;
}

// @decomp va=0x141098af0 symbol=InsertBuckets_141098AF0 status=cleaned name=InsertBuckets subsys=squirrel_vm
extern "C" int InsertBuckets_141098AF0(void*, int index, int n)
{
    auto* list = &g_Buckets_1660AB280;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(list->m_Memory.m_pMemory + (index + n), list->m_Memory.m_pMemory + index, remain * sizeof(Bucket));
    }
    for (int i = 0; i < n; ++i)
    {
        Bucket& rec = list->m_Memory.m_pMemory[index + i];
        rec.ptr = nullptr;
        rec.capacity = 0;
        rec.grow = 0;
        rec.count = 0;
    }
    return index;
}
