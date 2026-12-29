// CUtlMemory external-to-growable buffer conversion and growth helpers.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

struct IMemAlloc_External
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_External* g_pMemAlloc;
extern "C" IMemAlloc_External* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_External* GetMemAlloc_External()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc_External(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

template <size_t ElemSize>
struct UtlMemExt_External
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10
    s64 m_nSavedGrowSize;    // +0x18

    FORCEINLINE void ConvertToGrowableMemory(s64 nGrowSize)
    {
        if (m_nGrowSize >= 0)
            return;
        m_nGrowSize = nGrowSize;
        if (m_nAllocationCount)
        {
            size_t nNumBytes = m_nAllocationCount * ElemSize;
            u8* pMemory = (u8*)GetMemAlloc_External()->Alloc(nNumBytes);
            memcpy(pMemory, m_pMemory, nNumBytes);
            m_pMemory = pMemory;
        }
        else
        {
            m_pMemory = nullptr;
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            ConvertToGrowableMemory(m_nSavedGrowSize);
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc_External(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(nNew)) + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc_External()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
            return;
        }
        size_t nBytes = m_nAllocationCount * ElemSize;
        m_pMemory = (u8*)GetMemAlloc_External()->Alloc(nBytes);
    }
};


// @decomp va=0x140a1e0b0 symbol=GrowExternalStorage_140A1E0B0 status=cleaned name=GrowExternalStorage_140A1E0B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrowExternalStorage_140A1E0B0(UtlMemExt_External<24>* __restrict self, s64 extra)
{
    self->Grow(extra);
}

// @decomp va=0x140fe44e0 symbol=GrowExternalStorage_140FE44E0 status=cleaned name=GrowExternalStorage_140FE44E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrowExternalStorage_140FE44E0(UtlMemExt_External<48>* __restrict self, s64 extra)
{
    self->Grow(extra);
}

// @decomp va=0x140fe4660 symbol=GrowExternalStorage_140FE4660 status=cleaned name=GrowExternalStorage_140FE4660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrowExternalStorage_140FE4660(UtlMemExt_External<12>* __restrict self, s64 extra)
{
    self->Grow(extra);
}
