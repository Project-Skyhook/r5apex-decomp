// @decomp-ltcg
// CUtlVector<Elem160>::AddToTail keeping a cached base pointer at +0x20.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
};

extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" IMemAlloc* sub_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_Global_14D40B538)
        g_Global_14D40B538 = sub_140462930();
    return g_Global_14D40B538;
}

template <typename T, s64 InitCount>
struct CUtlMemory
{
    T* m_pMemory;
    s64 m_nAllocationCount;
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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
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
            m_pMemory = static_cast<T*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T)));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = static_cast<T*>(GetMemAlloc()->Alloc(nBytes));
        }
    }
};

struct alignas(16) Elem160 { u8 d[0xA0]; };

struct CUtlVectorCached
{
    CUtlMemory<Elem160, 1> m_Memory;
    s32 m_Size;
    u32 pad1C;
    Elem160* m_pElements;
};
}

// @decomp va=0x1403d4c30 symbol=UtlVec160_AddToTail_1403D4C30 status=cleaned name=sub_1403d4c30 subsys=rendering
extern "C" DECOMP_NOINLINE s32 UtlVec160_AddToTail_1403D4C30(CUtlVectorCached* self, const Elem160* src)
{
    if (self->m_Size >= self->m_Memory.m_nAllocationCount)
        self->m_Memory.EnsureCapacity(self->m_Memory.m_nAllocationCount + 1);
    self->m_pElements = self->m_Memory.m_pMemory;
    s32 elem = self->m_Size++;
    self->m_Memory.m_pMemory[elem] = *src;
    return self->m_Size - 1;
}
