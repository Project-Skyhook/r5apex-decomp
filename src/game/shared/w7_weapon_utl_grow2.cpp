// Shared weapon CUtlMemory::Grow helpers with external-to-growable buffer conversion.

#include "tier0/platform.h"
#include <string.h>

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void* UtlRealloc(void* p, size_t sz);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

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

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlMemoryExternal
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s64 m_nSavedGrowSize;   // +0x18

    FORCEINLINE void ConvertToGrowableMemory(s64 nGrowSize)
    {
        if (m_nGrowSize >= 0)
            return;
        m_nGrowSize = nGrowSize;
        if (m_nAllocationCount)
        {
            size_t nNumBytes = m_nAllocationCount * ElemSize;
            u8* pMemory = (u8*)GetMemAlloc()->Alloc(nNumBytes);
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nAllocationRequested + nNew) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            if (UseDirectRealloc)
                m_pMemory = (u8*)UtlRealloc(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
            return;
        }
        size_t nBytes = m_nAllocationCount * ElemSize;
        m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
    }
};

template <size_t ElemSize, size_t SizeOffset>
struct CUtlVectorExternal
{
    CUtlMemoryExternal<ElemSize, true> m_Memory;
    u8 pad20[SizeOffset - 0x20];
    s64 m_Size;

    FORCEINLINE void EnsureAndInc()
    {
        s64 need = m_Size - m_Memory.m_nAllocationCount + 1;
        if (need > 0)
            m_Memory.Grow(need);
        m_Size++;
    }
};

// Ensures capacity for one more 48-byte element (converting external storage if needed) and increments m_Size.
// @decomp va=0x1409c47c0 symbol=UtlVecExt48_EnsureAndInc status=cleaned name=CUtlVectorExt<Elem48>::EnsureAndInc subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UtlVecExt48_EnsureAndInc(CUtlVectorExternal<48, 0x320>* self)
{
    self->EnsureAndInc();
}

// Ensures capacity for one more 24-byte element (converting external storage if needed) and increments m_Size.
// @decomp va=0x1409c4950 symbol=UtlVecExt24_EnsureAndInc status=cleaned name=CUtlVectorExt<Elem24>::EnsureAndInc subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UtlVecExt24_EnsureAndInc(CUtlVectorExternal<24, 0x170>* self)
{
    self->EnsureAndInc();
}
