// Source Engine: CUtlMemory / CUtlVector growth and element insertion helpers (64-bit and 48-byte records).

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

struct EngineVectorRecord
{
    u64 fields[4];
    u32 type, flags, count;
};

static_assert(sizeof(EngineVectorRecord) == 48, "Record stride");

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
struct EngineStorage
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
struct EngineVector
{
    EngineStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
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

// @decomp va=0x140226a50 symbol=Vector_InsertZero64 status=cleaned name=Vector_InsertZero64 subsys=engine_core
extern "C" DECOMP_NOINLINE int Vector_InsertZero64(EngineVector<8>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        reinterpret_cast<u64*>(self->m_Memory.m_pMemory)[index + i] = 0;
    }
    return index;
}

// @decomp va=0x140226bf0 symbol=Vector_InsertRaw64 status=cleaned name=Vector_InsertRaw64 subsys=engine_core
extern "C" DECOMP_NOINLINE int Vector_InsertRaw64(EngineVector<8>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}

// @decomp va=0x140226d60 symbol=Vector_InsertRecords status=cleaned name=Vector_InsertRecords subsys=engine_core
extern "C" DECOMP_NOINLINE int Vector_InsertRecords(EngineVector<48>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        EngineVectorRecord& item = reinterpret_cast<EngineVectorRecord*>(self->m_Memory.m_pMemory)[index + i];
        item.fields[0] = 0;
        item.fields[1] = 0;
        item.fields[2] = 0;
        item.fields[3] = 0;
        item.flags = item.count = 0;
        item.type = 0;
    }
    return index;
}
