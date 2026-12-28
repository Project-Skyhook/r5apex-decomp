// Shared weapon/combat CUtlVector AddToTail / AddMultipleToTail helpers.

#include "tier0/platform.h"

struct IMemAllocW7WV
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocW7WV* g_pMemAlloc;
extern "C" IMemAllocW7WV* CreateGlobalMemAlloc();

static FORCEINLINE IMemAllocW7WV* GetMemAlloc_WV()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc_WV(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
struct CUtlMem_WV
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc_WV(m_nAllocationCount, m_nGrowSize, num, sizeof(T));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0) nNew = -1;
            else while (nNew < num) nNew = (nNew + num) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc_WV()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc_WV()->Alloc(nBytes);
        }
    }
};

template <typename T>
struct CUtlVec_WV
{
    CUtlMem_WV<T> m_Memory;
    s32 m_Size;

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

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + num));
        m_Size += num;
    }
};

struct Elem16_WV { f32 x, y, z, w; };
struct Elem1AC8_WV { u8 d[0x1ac8]; };
struct Elem1E10_WV { u8 d[0x1e10]; };

extern "C" CUtlVec_WV<Elem16_WV> g_Vec_1036730;

// @decomp va=0x141036730 symbol=Vec16_AddToTail_1036730 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Vec16_AddToTail_1036730(void* unused, const Elem16_WV* src)
{
    return g_Vec_1036730.AddToTail(*src);
}
