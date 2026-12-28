// AI/Nav CUtlVector AddToTail helpers.

#include "tier0/platform.h"

struct IMemAllocW7AV
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocW7AV* g_pMemAlloc;
extern "C" IMemAllocW7AV* CreateGlobalMemAlloc();

static FORCEINLINE IMemAllocW7AV* GetMemAlloc_AV()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc_AV(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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
struct CUtlMem_AV
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc_AV(m_nAllocationCount, m_nGrowSize, num, sizeof(T));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0) nNew = -1;
            else while (nNew < num) nNew = (nNew + num) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc_AV()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc_AV()->Alloc(nBytes);
        }
    }
};

template <typename T>
struct CUtlVec_AV
{
    CUtlMem_AV<T> m_Memory;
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

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + 1));
        m_Size++;
        return elem;
    }
};

struct Elem72_AV { u8 d[72]; };
struct Elem16_AV { f32 x, y, z, w; };

extern "C" CUtlVec_AV<Elem16_AV> g_Vec_f36260;
extern "C" CUtlVec_AV<Elem16_AV> g_Vec_f36e20;

// @decomp va=0x140f36260 symbol=Vec16_AddToTail_f36260 status=matched subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 Vec16_AddToTail_f36260(void* unused, const Elem16_AV* src)
{
    return g_Vec_f36260.AddToTail(*src);
}

// @decomp va=0x140f36e20 symbol=Vec16_AddToTail_f36e20 status=matched subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 Vec16_AddToTail_f36e20(void* unused, const Elem16_AV* src)
{
    return g_Vec_f36e20.AddToTail(*src);
}
