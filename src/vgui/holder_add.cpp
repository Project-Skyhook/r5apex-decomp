#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <cassert>
// @decomp-ltcg
// Append a 56-byte entry to a CUtlVector member at offset +0x298.
#include <new>
#include "tier0/platform.h"

namespace
{


static FORCEINLINE IMemAlloc* EnsureMem()
{
    IMemAlloc* p = g_pMemAlloc_14D40B538;
    if (!p)
    {
        p = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = p;
    }
    return p;
}

template <typename T, s64 InitCount>
struct UtlMem
{
    T* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocCount, m_nGrowSize, nAllocationRequested);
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
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<T*>(EnsureMem()->ReallocImpl(m_pMemory, m_nAllocCount * static_cast<s64>(sizeof(T))));
        }
        else
        {
            size_t nBytes = m_nAllocCount * static_cast<s64>(sizeof(T));
            m_pMemory = static_cast<T*>(EnsureMem()->AllocImpl(nBytes));
        }
    }
};

template <typename T, s64 InitCount>
struct UtlVec
{
    UtlMem<T, InitCount> m_Memory;
    s32 m_Size;
    u32 pad1C;

    FORCEINLINE s32 AddUninitialized()
    {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0)
            m_Memory.Grow(static_cast<s64>(idx + 1));
        assert(idx >= 0 && idx < m_Memory.m_nAllocCount && m_Memory.m_pMemory);
        m_Size++;
        return idx;
    }
};

struct Entry56
{
    u32 id;         // +0x00
    u8 flag;        // +0x04
    u8 pad05[3];    // +0x05
    void* p08;      // +0x08
    u64 vecMem;     // +0x10
    u64 vecAlloc;   // +0x18
    u64 vecGrow;    // +0x20
    u32 vecSize;    // +0x28
    u32 pad2C;      // +0x2C
    void* p30;      // +0x30

    Entry56() : vecMem(0), vecAlloc(0), vecGrow(0), vecSize(0) {}
};
static_assert(sizeof(Entry56) == 0x38, "Entry56 size");

struct Holder
{
    u8 pad00[0x298];
    UtlVec<Entry56, 1> m_vec;
};
}

// @decomp va=0x1404e99b0 symbol=Holder_4e99b0_Add_1404E99B0 status=cleaned name=sub_1404e99b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Holder_4e99b0_Add_1404E99B0(Holder* self, u32 id, void* p08, void* p30)
{
    s32 idx = self->m_vec.AddUninitialized();
    auto mem = reinterpret_cast<byte*>(self->m_vec.m_Memory.m_pMemory);
    s64 off = static_cast<s64>(idx) * static_cast<s64>(sizeof(Entry56));
    new (PointerOps::ThroughCarry(mem) + off) Entry56();
    reinterpret_cast<Entry56*>(off + reinterpret_cast<uintptr_t>(self->m_vec.m_Memory.m_pMemory))->id = id;
    reinterpret_cast<Entry56*>(off + reinterpret_cast<uintptr_t>(self->m_vec.m_Memory.m_pMemory))->p08 = p08;
    reinterpret_cast<Entry56*>(off + reinterpret_cast<uintptr_t>(self->m_vec.m_Memory.m_pMemory))->p30 = p30;
    reinterpret_cast<Entry56*>(off + reinterpret_cast<uintptr_t>(self->m_vec.m_Memory.m_pMemory))->flag = 0;
}
