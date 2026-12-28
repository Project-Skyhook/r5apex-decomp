// Server-side CUtlVector growth and insertion helpers.

#include "tier0/platform.h"
#include <string.h>

struct IMemAlloc_SUG2
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_SUG2* g_pMemAlloc;
extern "C" IMemAlloc_SUG2* CreateGlobalMemAlloc();
extern "C" void ConstructPair_140c95fa0(void* p);
extern "C" void SyncEntity_140d00790(void* ent);

static FORCEINLINE IMemAlloc_SUG2* GetMemAlloc_SUG2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_SUG2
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
            m_pMemory = (u8*)GetMemAlloc_SUG2()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc_SUG2()->Alloc(nBytes);
        }
    }
};

struct UtlVec16_SUG2
{
    UtlMem64_SUG2<16> m_Memory;
    s32 m_Size;
};

extern "C" UtlVec16_SUG2 g_GlobalVec_d855a0;

// @decomp va=0x140d855a0 symbol=GlobalVec16_AddToTail_d855a0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 GlobalVec16_AddToTail_d855a0()
{
    s32 elem = g_GlobalVec_d855a0.m_Size;
    s64 need = (s64)(elem + 1) - g_GlobalVec_d855a0.m_Memory.m_nAllocationCount;
    if (need > 0)
        g_GlobalVec_d855a0.m_Memory.EnsureCapacity((s64)(elem + 1));
    g_GlobalVec_d855a0.m_Size++;
    ConstructPair_140c95fa0(g_GlobalVec_d855a0.m_Memory.m_pMemory + (s64)elem * 16 + 8);
    return elem;
}

struct UtlVec40_SUG2
{
    UtlMem64_SUG2<0x28> m_Memory;
    s32 m_Size;
};

struct Owner_d7dd30
{
    u8 pad00[0x28];
    UtlMem64_SUG2<0x1b0> m_Memory; // +0x28
    s32 m_Size;                    // +0x40
};
