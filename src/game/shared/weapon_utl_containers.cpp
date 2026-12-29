// Shared weapon CUtlMemory / CUtlVector growth, external buffer conversion, and append helpers.

#include "tier0/platform.h"
#include <string.h>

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
extern "C" void* UtlRealloc(void* p, size_t sz);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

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
                m_pMemory = (u8*)UtlRealloc(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, UseDirectRealloc> m_Memory; // +0x00
    s32 m_Size;                                           // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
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

extern "C" CUtlVectorSized<8, false> g_GlobalWeaponPtrVecA;
extern "C" CUtlVectorSized<8, false> g_GlobalWeaponPtrVecB;

// @decomp va=0x1409c4b40 symbol=WeaponVec8_AddMultipleToTail status=cleaned name=CUtlVector<Elem8>::AddMultipleToTail subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponVec8_AddMultipleToTail(CUtlVectorSized<8, true>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x140aa6a90 symbol=WeaponVecPtr_AddToTail status=cleaned name=CUtlVector<void*>::AddToTail subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 WeaponVecPtr_AddToTail(CUtlVectorSized<8, true>* self, void* const* src) { return self->AddToTailPtrRef(src); }

// @decomp va=0x140aa6cb0 symbol=WeaponVecPairU32_AddToTail status=cleaned name=CUtlVector<PairU32>::AddToTail subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 WeaponVecPairU32_AddToTail(CUtlVectorSized<8, true>* self, const u32* src) { return self->AddToTailPairU32(src); }

// @decomp va=0x140fdfe70 symbol=GlobalWeaponPtrVecA_AddToTail status=cleaned name=CUtlVector<void*>::AddToTail_GlobalA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 GlobalWeaponPtrVecA_AddToTail(void* unused, void* const* src) { return g_GlobalWeaponPtrVecA.AddToTailPtrRef(src); }

// @decomp va=0x141020da0 symbol=GlobalWeaponPtrVecB_AddToTail status=cleaned name=CUtlVector<void*>::AddToTail_GlobalB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 GlobalWeaponPtrVecB_AddToTail(void* unused, void* const* src) { return g_GlobalWeaponPtrVecB.AddToTailPtrRef(src); }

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

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlMemoryExternal
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s64 m_nSavedGrowSize;   // +0x18

    FORCEINLINE void ConvertToGrowableMemory(s64 nGrowSize)
    {
        if (m_nGrowSize >= 0)
            return;
        m_nGrowSize = nGrowSize;
        if (m_nAllocationCount)
        {
            size_t nNumBytes = m_nAllocationCount * ElemSize;
            u8* pMemory = (u8*)GetMemAlloc()->Alloc(nNumBytes);
            memcpy(pMemory, m_pMemory, nNumBytes);
            m_pMemory = pMemory;
        }
        else
        {
            m_pMemory = nullptr;
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            ConvertToGrowableMemory(m_nSavedGrowSize);
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nAllocationRequested + nNew) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            if (UseDirectRealloc)
                m_pMemory = (u8*)UtlRealloc(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
            return;
        }
        size_t nBytes = m_nAllocationCount * ElemSize;
        m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
    }
};

template <size_t ElemSize, size_t SizeOffset>
struct CUtlVectorExternal
{
    CUtlMemoryExternal<ElemSize, true> m_Memory;
    u8 pad20[SizeOffset - 0x20];
    s64 m_Size;

    FORCEINLINE void EnsureAndInc()
    {
        s64 need = m_Size - m_Memory.m_nAllocationCount + 1;
        if (need > 0)
            m_Memory.Grow(need);
        m_Size++;
    }
};

// Ensures capacity for one more 48-byte element (converting external storage if needed) and increments m_Size.
// @decomp va=0x1409c47c0 symbol=UtlVecExt48_EnsureAndInc status=cleaned name=CUtlVectorExt<Elem48>::EnsureAndInc subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UtlVecExt48_EnsureAndInc(CUtlVectorExternal<48, 0x320>* self)
{
    self->EnsureAndInc();
}

// Ensures capacity for one more 24-byte element (converting external storage if needed) and increments m_Size.
// @decomp va=0x1409c4950 symbol=UtlVecExt24_EnsureAndInc status=cleaned name=CUtlVectorExt<Elem24>::EnsureAndInc subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UtlVecExt24_EnsureAndInc(CUtlVectorExternal<24, 0x170>* self)
{
    self->EnsureAndInc();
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
