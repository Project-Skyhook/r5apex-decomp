// Server-side CUtlVector<Pair16> append-and-construct helper.

#include "tier0/platform.h"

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
extern "C" void ConstructPairItem(void* p);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct CUtlMemorySized
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, (s64)ElemSize);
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
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

struct CUtlVectorPair16
{
    CUtlMemorySized<16> m_Memory;
    s32 m_Size;
};

extern "C" CUtlVectorPair16 g_GlobalPair16Vec;

// Appends a 16-byte entry to g_GlobalPair16Vec, initializes the member at +0x8, and returns its index.
// @decomp va=0x140d855a0 symbol=GlobalPair16Vec_AddToTail status=cleaned name=CUtlVector<Pair16>::AddToTail_Global subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 GlobalPair16Vec_AddToTail()
{
    s32 elem = g_GlobalPair16Vec.m_Size;
    s64 need = (s64)(elem + 1) - g_GlobalPair16Vec.m_Memory.m_nAllocationCount;
    if (need > 0)
        g_GlobalPair16Vec.m_Memory.EnsureCapacity((s64)(elem + 1));
    g_GlobalPair16Vec.m_Size++;
    ConstructPairItem(g_GlobalPair16Vec.m_Memory.m_pMemory + (s64)elem * 16 + 8);
    return elem;
}
