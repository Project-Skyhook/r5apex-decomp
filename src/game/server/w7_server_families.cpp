// Server entity CUtlVector<void*> insertion helper.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
static FORCEINLINE s64 UtlMemory_CalcNewAllocationCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = ((1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize);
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
struct CUtlMemory64
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;

        s64 nAllocationRequested = num;
        s64 nNewAllocationCount = UtlMemory_CalcNewAllocationCount<T>(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));

        if (nNewAllocationCount < nAllocationRequested)
        {
            if (nNewAllocationCount == 0 && nAllocationRequested < 0)
                nNewAllocationCount = -1;
            else
            {
                while (nNewAllocationCount < nAllocationRequested)
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }

        m_nAllocationCount = nNewAllocationCount;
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
struct CUtlVector64
{
    CUtlMemory64<T> m_Memory; // +0x00
    s32 m_Size;               // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

extern "C" CUtlVector64<void*> g_ServerEntityPtrVec;

// Appends a pointer entry to the global server entity pointer vector and returns its index.
// @decomp va=0x140e5bd80 symbol=ServerEntityPtrVec_AddToTail status=cleaned name=CUtlVector<void*>::AddToTail_Server subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ServerEntityPtrVec_AddToTail(void* unused, void* const* src)
{
    return g_ServerEntityPtrVec.AddToTail(*src);
}
