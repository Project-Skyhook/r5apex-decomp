// Shared weapon/combat CUtlVector<Vector4D> AddToTail helper.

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

static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, sizeof(T));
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

struct WeaponVec4 { f32 x, y, z, w; };

extern "C" CUtlVector<WeaponVec4> g_WeaponVec4List;

// Appends a 16-byte vector entry to the global weapon vector list.
// @decomp va=0x141036730 symbol=WeaponVec4List_AddToTail status=cleaned name=CUtlVector<Vector4D>::AddToTail_Weapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 WeaponVec4List_AddToTail(void* unused, const WeaponVec4* src)
{
    return g_WeaponVec4List.AddToTail(*src);
}
