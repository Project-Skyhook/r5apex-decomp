// AI/Nav CUtlVector<Vector4D> AddToTail helpers.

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

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAllocationCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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
struct CUtlMemory
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocationCount(m_nAllocationCount, m_nGrowSize, num, sizeof(T));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0) nNew = -1;
            else while (nNew < num) nNew = (nNew + num) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <typename T>
struct CUtlVector
{
    CUtlMemory<T> m_Memory;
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
};

struct NavVec4 { f32 x, y, z, w; };

extern "C" CUtlVector<NavVec4> g_NavVecListA;
extern "C" CUtlVector<NavVec4> g_NavVecListB;

// Appends a 16-byte vector entry to global AI navigation vector list A.
// @decomp va=0x140f36260 symbol=NavVecListA_AddToTail status=cleaned name=CUtlVector<Vector4D>::AddToTail_A subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 NavVecListA_AddToTail(void* unused, const NavVec4* src)
{
    return g_NavVecListA.AddToTail(*src);
}

// Appends a 16-byte vector entry to global AI navigation vector list B.
// @decomp va=0x140f36e20 symbol=NavVecListB_AddToTail status=cleaned name=CUtlVector<Vector4D>::AddToTail_B subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 NavVecListB_AddToTail(void* unused, const NavVec4* src)
{
    return g_NavVecListB.AddToTail(*src);
}
