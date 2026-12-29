// Inserts and initializes N records at an index in the client buffer vector, shifting the tail.
#include <cstring>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Record
{
    void* ptr;
    float value;
};
static_assert(sizeof(Record) == 16, "Record size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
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
    Record* m_pMemory;           // +0x00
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
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

extern "C" TailVector<sizeof(Record)> g_Records_164C68D70;
}

// @decomp va=0x1408ffd00 symbol=InsertRecords_1408FFD00 status=cleaned name=ClientBuffers_InsertRecords subsys=client_entities
extern "C" int InsertRecords_1408FFD00(void*, int index, int n)
{
    auto* list = &g_Records_164C68D70;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(list->m_Memory.m_pMemory + (index + n), list->m_Memory.m_pMemory + index, remain * sizeof(Record));
    }
    for (int i = 0; i < n; ++i)
    {
        Record& rec = list->m_Memory.m_pMemory[index + i];
        rec.ptr = nullptr;
        rec.value = -1.0f;
    }
    return index;
}

