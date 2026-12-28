#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlRBTree Grow and AddToTail templates
// ---------------------------------------------------------------------------

struct IMemAlloc_UGA1
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UGA1* g_pMemAlloc;
extern "C" IMemAlloc_UGA1* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UGA1* GetMemAlloc_UGA1()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_UGA1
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
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA1()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA1()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_UGA1
{
    UtlMem64_UGA1<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem24_UGA1 { u64 q0, q1, q2; };

extern "C"
{
    extern UtlVec64_UGA1<8> g_VecPtr_698AE0;
}

extern "C" {

// @decomp va=0x1406987a0 symbol=UtlVec12_AddToTail_6987A0 status=cleaned name=sub_1406987a0 subsys=client_entities
s32 UtlVec12_AddToTail_6987A0(UtlVec64_UGA1<12>* pVec)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    *reinterpret_cast<s32*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 12) = -1;
    return elem;
}

// @decomp va=0x14070d0c0 symbol=UtlVec410_Grow_70D0C0 status=cleaned name=sub_14070d0c0 subsys=client_entities
void UtlVec410_Grow_70D0C0(UtlVec64_UGA1<0x410>* pVec, s32 num)
{
    s32 elem = pVec->m_Size;
    s64 need = static_cast<s64>(elem + num) - pVec->m_Memory.m_nAllocationCount;
    if (need > 0)
        pVec->m_Memory.EnsureCapacity(static_cast<s64>(elem + num));
    pVec->m_Size += num;
}

} // extern "C"
