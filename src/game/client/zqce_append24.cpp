#include "tier0/platform.h"
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client CUtlVector<T> growth and insertion instantiations
// ---------------------------------------------------------------------------

struct IMemAlloc_Client24
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_Client24* g_pMemAlloc;
extern "C" IMemAlloc_Client24* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_Client24* GetMemAlloc_Client24()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_Client24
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
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client24()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client24()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_Client24
{
    UtlMem64_Client24<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem24_Client24 { u64 data[3]; };

// @decomp va=0x140698060 symbol=UtlVec24_AddToTail_698060 status=cleaned name=UtlVec24_AddToTail subsys=client_entities
extern "C" DECOMP_NOINLINE s32 UtlVec24_AddToTail_698060(UtlVec64_Client24<0x18>* pVec, const Elem24_Client24* __restrict pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    Elem24_Client24* pDst = reinterpret_cast<Elem24_Client24*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x18);
    *pDst = *pSrc;
    return elem;
}


