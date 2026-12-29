// Source Engine tier1: AppendStringPair implementation.
#include "tier0/platform.h"
#include <string.h>

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageEC3
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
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
            m_pMemory = (u8*)VecAllocEC3()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VecAllocEC3()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorEC3
{
    UtlStorageEC3<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

namespace
{
struct Text
{
    const char* data;
    ptrdiff_t capacity, grow, length;
};
struct Pair { Text first, second; };
extern "C" const char g_EmptyText_141324120[];
extern "C" void SetText_14047FA30(Text*, const char*, size_t);

static FORCEINLINE void CopyText(Text& dst, const Text& src)
{
    dst.data = nullptr;
    dst.capacity = 0;
    dst.grow = 0;
    dst.length = 0;
    const char* text = !src.length ? g_EmptyText_141324120 : src.data;
    SetText_14047FA30(&dst, text, text ? strlen(text) + 1 : 0);
}
}

// @decomp va=0x14044f5e0 symbol=AppendStringPair status=cleaned name=AppendStringPair subsys=engine_core
extern "C" DECOMP_NOINLINE int AppendStringPair(UtlVectorEC3<sizeof(Pair)>* vec, const Pair* src)
{
    int i = vec->m_Size;
    vec->AddMultipleToTail(1);
    Pair& dst = reinterpret_cast<Pair*>(vec->m_Memory.m_pMemory)[i];
    CopyText(dst.first, src->first);
    CopyText(dst.second, src->second);
    return i;
}
