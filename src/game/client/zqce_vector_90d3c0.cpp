// @decomp-flags /fp:precise
// Grow a vector of 76-byte client records.

#include "tier0/platform.h"
#include <string.h>

struct VectorAllocatorClient76
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocatorClient76* g_pMemAlloc;
extern "C" VectorAllocatorClient76* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);
extern "C" const char g_OomMsg_59ad90[];

static FORCEINLINE VectorAllocatorClient76* MemAllocClient76()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageClient76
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
            m_pMemory = (u8*)MemAllocClient76()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)MemAllocClient76()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorClient76
{
    UtlStorageClient76<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

// @decomp va=0x14090D3C0 symbol=Vector_AddTail76_90d3c0 status=cleaned name=sub_14090d3c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Vector_AddTail76_90d3c0(UtlVectorClient76<76>* __restrict self, s32 num)
{
    self->AddMultipleToTail(num);
}
