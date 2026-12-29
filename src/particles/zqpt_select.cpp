// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// CUtlMemory / CUtlVector growth and insertion helpers.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ParticleSelection
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};


struct Globals
{
    byte pad[16];
    float time;
    byte reserved[44];
    int tick;
};
extern "C" Globals* g_Globals_14D4EC368;

struct Entity
{
    byte pad[0x59d0];
    int tick;
    byte pad59d4[0xbc];
    float nextUpdate;
};

struct Selection
{
    byte reserved[0x28];
    RecordVector<8> active;
    RecordVector<8> candidates;
};

// @decomp va=0x140b3d4d0 symbol=SelectForUpdate_140B3D4D0 status=cleaned name=SelectForUpdate subsys=particles
extern "C" DECOMP_NOINLINE void SelectForUpdate_140B3D4D0(Selection* __restrict self)
{
    self->active.m_Size = 0;
    _ReadWriteBarrier();
    int n = self->candidates.m_Size;
    for (int i = 0; i < n; ++i)
    {
        _ReadWriteBarrier();
        Entity* entity = reinterpret_cast<Entity**>(self->candidates.m_Memory.m_pMemory)[i];
        if (entity->tick == g_Globals_14D4EC368->tick || entity->nextUpdate > g_Globals_14D4EC368->time + 0.001f)
            continue;
        *reinterpret_cast<Entity**>(self->active.AddToTail()) = entity;
    }
}
}
