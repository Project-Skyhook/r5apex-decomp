#include "tier0/platform.h"
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client CUtlVector<T> growth and insertion instantiations
// ---------------------------------------------------------------------------

struct IMemAlloc_UGA2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UGA2* g_pMemAlloc;
extern "C" IMemAlloc_UGA2* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_UGA2* GetMemAlloc_UGA2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_UGA2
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
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA2()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_UGA2()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_UGA2
{
    UtlMem64_UGA2<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

struct Elem24_UGA2 { u64 q[3]; };
struct Elem34_UGA2 { u32 d[13]; };
struct Elem40_UGA2 { u64 q[8]; };
struct Elem6C_UGA2 { u8 data[0x6c]; };
struct Elem188_UGA2 { u8 data[0x188]; };

struct Elem68_UGA2
{
    u64 q00;
    u64 q08;
    u64 q10;
    u64 q18;
    u64 q20;
    u16 w28;
    u16 pad_2a[3];
    u64 q30;
    u32 d38;
    u32 d3c;
    u64 q40;
    u64 q48;
    u64 q50;
    u32 d58;
    u32 pad_5c;
};

static_assert(sizeof(Elem24_UGA2) == 0x18, "Elem24");
static_assert(sizeof(Elem34_UGA2) == 0x34, "Elem34");
static_assert(sizeof(Elem40_UGA2) == 0x40, "Elem40");

extern "C" {

// @decomp va=0x1406988d0 symbol=UtlVec24_AddToTail_6988D0 status=cleaned name=sub_1406988d0 subsys=client_entities
s32 UtlVec24_AddToTail_6988D0(UtlVec64_UGA2<0x18>* pVec, const Elem24_UGA2* pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    Elem24_UGA2* pDst = reinterpret_cast<Elem24_UGA2*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x18);
    *pDst = *pSrc;
    return elem;
}

// @decomp va=0x14070a2a0 symbol=UtlVec34_AddToTail_70A2A0 status=cleaned name=sub_14070a2a0 subsys=client_entities
s32 UtlVec34_AddToTail_70A2A0(UtlVec64_UGA2<0x34>* pVec, const Elem34_UGA2* pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    *reinterpret_cast<Elem34_UGA2*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x34) = *pSrc;
    return elem;
}

// @decomp va=0x14070a130 symbol=UtlVec6C_AddToTail_70A130 status=cleaned name=sub_14070a130 subsys=client_entities
s32 UtlVec6C_AddToTail_70A130(UtlVec64_UGA2<0x6c>* pVec, const Elem6C_UGA2* pSrc)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
    *reinterpret_cast<Elem6C_UGA2*>(pVec->m_Memory.m_pMemory + static_cast<s64>(elem) * 0x6c) = *pSrc;
    return elem;
}

// @decomp va=0x1406b2f10 symbol=UtlVec188_AddToTail_6B2F10 status=cleaned name=sub_1406b2f10 subsys=client_entities
void UtlVec188_AddToTail_6B2F10(UtlVec64_UGA2<0x188>* pVec)
{
    s32 elem = pVec->m_Size;
    s64 nNewSize = static_cast<s64>(elem + 1);
    if (nNewSize - pVec->m_Memory.m_nAllocationCount > 0)
        pVec->m_Memory.EnsureCapacity(nNewSize);
    pVec->m_Size++;
}

} // extern "C"
