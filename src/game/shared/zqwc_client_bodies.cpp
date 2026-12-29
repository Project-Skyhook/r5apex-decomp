// Weapons and combat: collects dirty physics bodies into a global tracking vector.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace ClientDirtyQueue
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

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" void* Resize_140461330(void*, size_t);
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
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
    byte pad[0x778];
    Body* body;
};
struct Instance
{
    struct Methods { void* pad[6]; Entity* (*GetEntity)(Instance*); }* methods;
};
struct EntitySlot
{
    Instance* instance;
    byte pad[24];
};
struct EntityList
{
    void* methods;
    EntitySlot slots[32768];
};
extern "C" RecordVector<8> g_Objects_165710C80;
extern "C" u64 g_Dirty_165710480[256];
extern "C" EntityList g_List_141F33F50;
extern "C" void UpdateEntity_1407D7A90(Entity*);

// @decomp va=0x140a86df0 symbol=CollectDirtyBodies_140A86DF0 status=cleaned name=CollectDirtyBodies subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CollectDirtyBodies_140A86DF0()
{
    g_Objects_165710C80.m_Size = 0;
    unsigned word = ~0u;
    u64 bits = 0;
    for (;;)
    {
        while (!bits)
        {
            if (++word == 256)
            {
                memset(g_Dirty_165710480, 0, sizeof(g_Dirty_165710480));
                return;
            }
            bits = g_Dirty_165710480[word];
        }
        int bit = int(__popcnt64((bits - 1) & ~bits));
        bits &= ~_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(1) << bit));
        int id = word * 64 + bit;
        Instance* instance;
        if (id <= -2)
            instance = g_List_141F33F50.slots[0x3ffe - id].instance;
        else if (id >= 0)
            instance = g_List_141F33F50.slots[id].instance;
        else
            continue;
        if (!instance)
            continue;
        Entity* entity = instance->methods->GetEntity(instance);
        if (!entity)
            continue;
        Body* body = entity->body;
        if (body)
        {
            UpdateEntity_1407D7A90(entity);
            void* object = body->object;
            *reinterpret_cast<void**>(g_Objects_165710C80.AddToTail()) = object;
        }
    }
}
}

