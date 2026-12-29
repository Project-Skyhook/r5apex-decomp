// VPhysics: inserts 16-byte blocks and nested vector entries with CUtlVector growth.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

struct VecMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VecMemAlloc* g_pMemAlloc;
extern "C" VecMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAlloc* GetVecMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlVecStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
            m_pMemory = (u8*)GetVecMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetVecMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVecBlock
{
    UtlVecStorage<ElemSize> m_Memory; // +0x00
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

// @decomp va=0x14059dd20 symbol=InsertBlock16_14059DD20 status=cleaned name=InsertBlock16 subsys=physics
extern "C" DECOMP_NOINLINE int InsertBlock16_14059DD20(UtlVecBlock<16>* __restrict self, int index)
{
    self->Shift(index, 0x7ff);
    return index;
}

struct NestedEntry
{
    u64 reserved[3];
    void* data;
    s64 capacity, grow, length;
};

static FORCEINLINE void InitEntry(volatile NestedEntry* entries, int index)
{
    entries[index].data = nullptr;
    entries[index].capacity = 0;
    entries[index].grow = 0;
    entries[index].length = 0;
}

// @decomp va=0x14059a680 symbol=AddNestedEntry_14059A680 status=cleaned name=AddNestedEntry subsys=physics
extern "C" DECOMP_NOINLINE int AddNestedEntry_14059A680(UtlVecBlock<56>* __restrict self)
{
    const int index = self->m_Size;
    self->AddMultipleToTail(1);
    _ReadWriteBarrier();
    InitEntry(reinterpret_cast<NestedEntry*>(self->m_Memory.m_pMemory), index);
    return index;
}
