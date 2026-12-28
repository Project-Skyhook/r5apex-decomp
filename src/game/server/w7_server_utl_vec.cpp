// Server-side CUtlVector AddToTail / AddMultipleToTail helpers.

#include "tier0/platform.h"

struct IMemAllocW7SV
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAllocW7SV* g_pMemAlloc;
extern "C" IMemAllocW7SV* CreateGlobalMemAlloc();

static FORCEINLINE IMemAllocW7SV* GetMemAlloc_SV()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc_SV(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

template <typename T>
struct CUtlMem_SV
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc_SV(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc_SV()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc_SV()->Alloc(nBytes);
        }
    }

    FORCEINLINE void GrowByDelta(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc_SV(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc_SV()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc_SV()->Alloc(nBytes);
        }
    }
};

template <typename T>
struct CUtlVec_SV
{
    CUtlMem_SV<T> m_Memory; // +0x00
    s32 m_Size;             // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }

    FORCEINLINE s32 AddToTailDelta(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.GrowByDelta(need);
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + 1));
        m_Size++;
        return elem;
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE s32 Find(const T& src) const
    {
        for (s32 i = 0; i < m_Size; ++i)
            if (m_Memory.m_pMemory[i] == src)
                return i;
        return -1;
    }
};

struct Elem12_SV { u8 d[12]; };
struct Elem24_SV { u64 a, b, c; };
struct Elem288_SV { u8 pad00[0x10c]; u64 a; u32 pad114; u64 b; }; // 0x120 = 288B
struct EntHandleHolder_SV { u8 pad00[8]; u32 m_hEnt; };

extern "C" CUtlVec_SV<u8> g_Vec_e7d1f0;
extern "C" CUtlVec_SV<Elem288_SV> g_Vec_c7cdc0;
extern "C" CUtlVec_SV<u32> g_Vec_d69ab0;
extern "C" CUtlVec_SV<u32> g_Vec_dedd80;
extern "C" CUtlVec_SV<Elem24_SV> g_Vec_d85750;
extern "C" CUtlVec_SV<void*> g_Vec_d36de0;
extern "C" CUtlVec_SV<Elem24_SV> g_Vec_c7c420;

// @decomp va=0x140dedd80 symbol=VecHandle_AddToTail_dedd80 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void VecHandle_AddToTail_dedd80(EntHandleHolder_SV* ent)
{
    u32 h = ent ? ent->m_hEnt : 0xffffffffu;
    g_Vec_dedd80.AddToTail(h);
}

// @decomp va=0x140d85750 symbol=Vec24_AddToTail_d85750 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Vec24_AddToTail_d85750(void* unused, const Elem24_SV* src)
{
    return g_Vec_d85750.AddToTail(*src);
}
