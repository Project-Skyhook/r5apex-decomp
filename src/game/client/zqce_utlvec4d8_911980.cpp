#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlRBTree Grow and AddToTail templates
// ---------------------------------------------------------------------------

struct IMemAlloc_Client4D8
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_Client4D8* g_pMemAlloc;
extern "C" IMemAlloc_Client4D8* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_Client4D8* GetMemAlloc_Client4D8()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_Client4D8
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client4D8()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client4D8()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_Client4D8
{
    UtlMem64_Client4D8<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

extern "C" {

// @decomp va=0x140911980 symbol=UtlVec4D8_Grow_911980 status=cleaned name=sub_140911980 subsys=client_entities
void UtlVec4D8_Grow_911980(UtlVec64_Client4D8<0x4d8>* pVec, s32 num)
{
    s32 elem = pVec->m_Size;
    s64 need = static_cast<s64>(elem + num) - pVec->m_Memory.m_nAllocationCount;
    if (need > 0)
        pVec->m_Memory.EnsureCapacity(static_cast<s64>(elem + num));
    pVec->m_Size += num;
}
}
