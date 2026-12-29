// Particle vector block helpers and render/settings copy routines.

#include "tier0/platform.h"
#include <string.h>

struct VecMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAlloc* g_pMemAlloc;
extern "C" VecMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAlloc* GetVecMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlVecStorage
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
            m_pMemory = (u8*)GetVecMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetVecMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVecBlock
{
    UtlVecStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

// Inserts n uninitialized 32-byte elements at index by growing the vector and shifting the tail.
// @decomp va=0x140b1ce60 symbol=Vector_InsertBlock32_b1ce60 status=cleaned name=CUtlVector32::InsertMultipleBefore subsys=particles
extern "C" DECOMP_NOINLINE int Vector_InsertBlock32_b1ce60(UtlVecBlock<32>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}

struct UtlStringData
{
    char* m_pStr;     // +0x00
    s64 m_nCap;       // +0x08
    s64 m_nGrow;      // +0x10
    s64 m_nLen;       // +0x18
};

extern "C" void sub_14047fa30(UtlStringData* pDst, const char* pSrc, s64 nLen);

struct ParticleSystemSettings
{
    s32 f00;
    s32 f04;
    UtlStringData s08;      // +0x08..+0x28
    s32 f28[8];         // +0x28..+0x48
    UtlStringData s48;      // +0x48..+0x68
    s32 f68[21];        // +0x68..+0xbc
    u8 bBC;             // +0xbc
    u8 _padBD[3];
    s32 fC0;            // +0xc0
    u8 bC4[7];          // +0xc4..+0xcb
    u8 _padCB;
    s32 fCC[8];         // +0xcc..+0xec
    u8 bEC[7];          // +0xec..+0xf3
    u8 _padF3;
    s32 fF4;            // +0xf4
    u8 bF8[5];          // +0xf8..+0xfd
    u8 _padFD[3];
    s32 f100;           // +0x100
    u8 b104;            // +0x104
    u8 _pad105[3];

    DECOMP_NOINLINE ParticleSystemSettings(const ParticleSystemSettings& o)
        : f00(o.f00), f04(o.f04)
    {
        sub_14047fa30(&s08, o.s08.m_pStr, o.s08.m_nLen);
        for (s32 i = 0; i < 8; ++i) f28[i] = o.f28[i];
        sub_14047fa30(&s48, o.s48.m_pStr, o.s48.m_nLen);
        for (s32 i = 0; i < 21; ++i) f68[i] = o.f68[i];
        bBC = o.bBC;
        fC0 = o.fC0;
        for (s32 i = 0; i < 7; ++i) bC4[i] = o.bC4[i];
        for (s32 i = 0; i < 8; ++i) fCC[i] = o.fCC[i];
        for (s32 i = 0; i < 7; ++i) bEC[i] = o.bEC[i];
        fF4 = o.fF4;
        for (s32 i = 0; i < 5; ++i) bF8[i] = o.bF8[i];
        f100 = o.f100;
        b104 = o.b104;
    }
};

// Copies all particle system settings fields and both CUtlString members from pSrc to pDst.
// @decomp va=0x140b11c80 symbol=ParticleSysSettings_Copy_140b11c80 status=cleaned name=ParticleSystemSettings::Copy subsys=particles
extern "C" DECOMP_NOINLINE ParticleSystemSettings* ParticleSysSettings_Copy_140b11c80(ParticleSystemSettings* pDst, const ParticleSystemSettings* pSrc)
{
    pDst->f00 = pSrc->f00;
    pDst->f04 = pSrc->f04;
    sub_14047fa30(&pDst->s08, pSrc->s08.m_pStr, pSrc->s08.m_nLen);
    for (s32 i = 0; i < 8; ++i) pDst->f28[i] = pSrc->f28[i];
    sub_14047fa30(&pDst->s48, pSrc->s48.m_pStr, pSrc->s48.m_nLen);
    for (s32 i = 0; i < 21; ++i) pDst->f68[i] = pSrc->f68[i];
    pDst->bBC = pSrc->bBC;
    pDst->fC0 = pSrc->fC0;
    for (s32 i = 0; i < 7; ++i) pDst->bC4[i] = pSrc->bC4[i];
    for (s32 i = 0; i < 8; ++i) pDst->fCC[i] = pSrc->fCC[i];
    for (s32 i = 0; i < 7; ++i) pDst->bEC[i] = pSrc->bEC[i];
    pDst->fF4 = pSrc->fF4;
    for (s32 i = 0; i < 5; ++i) pDst->bF8[i] = pSrc->bF8[i];
    pDst->f100 = pSrc->f100;
    pDst->b104 = pSrc->b104;
    return pDst;
}
