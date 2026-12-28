// CUtlMemory / CUtlVector growth and insertion helpers.

#include "tier0/platform.h"
#include <string.h>

struct IMemAllocUG
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAllocUG* g_pMemAlloc;
extern "C" IMemAllocUG* CreateGlobalMemAlloc();
extern "C" void* UtlRealloc_140461330(void* p, size_t sz);

static FORCEINLINE IMemAllocUG* GetMemAllocUG()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct alignas(ElemSize <= 4 ? 4 : (ElemSize <= 8 ? 8 : 1)) ElemBytesUG
{
    u8 data[ElemSize];
};

template <size_t ElemSize, bool UseDirectRealloc = false>
struct UtlMem64UG
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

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
            if (UseDirectRealloc)
                m_pMemory = (u8*)UtlRealloc_140461330(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAllocUG()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAllocUG()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, bool UseDirectRealloc = false>
struct UtlVec64UG
{
    UtlMem64UG<ElemSize, UseDirectRealloc> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void AddToTailEmpty()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE s32 AddToTailScalar(u64 val)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        *reinterpret_cast<u64*>(m_Memory.m_pMemory + (s64)elem * ElemSize) = val;
        return elem;
    }

    FORCEINLINE s32 AddToTailU32(u32 val)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        *reinterpret_cast<u32*>(m_Memory.m_pMemory + (s64)elem * ElemSize) = val;
        return elem;
    }

    FORCEINLINE s32 AddToTailRefCopy(const void* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        u8* dst = m_Memory.m_pMemory + (s64)elem * ElemSize;
        for (size_t k = 0; k < ElemSize / 4; ++k)
            reinterpret_cast<u32*>(dst)[k] = reinterpret_cast<const u32*>(src)[k];
        return elem;
    }

    FORCEINLINE s32 AddToTailPairU32(const u32* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        u32* dst = reinterpret_cast<u32*>(m_Memory.m_pMemory + (s64)elem * 8);
        dst[0] = src[0];
        dst[1] = src[1];
        return elem;
    }

    FORCEINLINE s32 AddToTailPtrRef(void* const* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        reinterpret_cast<void**>(m_Memory.m_pMemory)[elem] = *src;
        return elem;
    }
};

extern "C" UtlVec64UG<8, false> g_vec_140fdfe70;
extern "C" UtlVec64UG<8, false> g_vec_141020da0;

// @decomp va=0x1409c4b40 symbol=UtlGrow_1409c4b40 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UtlGrow_1409c4b40(UtlVec64UG<8, true>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x140aa6a90 symbol=UtlGrow_140aa6a90 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 UtlGrow_140aa6a90(UtlVec64UG<8, true>* self, void* const* src) { return self->AddToTailPtrRef(src); }

// @decomp va=0x140aa6cb0 symbol=UtlGrow_140aa6cb0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 UtlGrow_140aa6cb0(UtlVec64UG<8, true>* self, const u32* src) { return self->AddToTailPairU32(src); }

// @decomp va=0x140fdfe70 symbol=UtlGrow_140fdfe70 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 UtlGrow_140fdfe70(void* unused, void* const* src) { return g_vec_140fdfe70.AddToTailPtrRef(src); }

// @decomp va=0x141020da0 symbol=UtlGrow_141020da0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 UtlGrow_141020da0(void* unused, void* const* src) { return g_vec_141020da0.AddToTailPtrRef(src); }
