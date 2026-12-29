// Particles: collects dirty physics bodies into a tracking vector.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ParticleQueue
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
extern "C" void* Resize_140461330(void*, size_t);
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
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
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

    FORCEINLINE void Grow(s64 num)
    {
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
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        size_t bytes = m_nAllocationCount * ElemSize;
        u8* memory = m_pMemory;
        if (memory)
            m_pMemory = (u8*)Resize_140461330(memory, bytes);
        else
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(bytes);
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
            m_Memory.Grow(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};

struct Body
{
    void* methods;
    void* object;
};
struct Entity
{
    byte pad[0x3b8];
    Body* body;
};
struct EntitySlot
{
    Entity* entity;
    byte pad[40];
};
extern "C" RecordVector<8> g_Objects_165DB2500;
extern "C" u64 g_Dirty_165DB1D00[256];
extern "C" EntitySlot g_Slots_14241F1A8[];
extern "C" void UpdateEntity_140B5DBE0(Entity*);

// @decomp va=0x140f61a30 symbol=CollectDirtyBodies_140F61A30 status=cleaned name=CollectDirtyBodies subsys=particles
extern "C" DECOMP_NOINLINE void CollectDirtyBodies_140F61A30()
{
    g_Objects_165DB2500.m_Size = 0;
    unsigned word = ~0u;
    u64 bits = 0;
    for (;;)
    {
        while (!bits)
        {
            if (++word == 256)
            {
                memset(g_Dirty_165DB1D00, 0, sizeof(g_Dirty_165DB1D00));
                return;
            }
            bits = g_Dirty_165DB1D00[word];
        }
        int bit = int(__popcnt64((bits - 1) & ~bits));
        bits &= ~_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(1) << bit));
        int id = word * 64 + bit;
        EntitySlot* slot = &g_Slots_14241F1A8[id];
        if (!slot || !slot->entity)
            continue;
        Entity* entity = slot->entity;
        Body* body = entity->body;
        if (body)
        {
            UpdateEntity_140B5DBE0(entity);
            void* object = body->object;
            *reinterpret_cast<void**>(g_Objects_165DB2500.AddToTail()) = object;
        }
    }
}
}
