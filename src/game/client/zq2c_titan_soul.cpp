#include "tier0/platform.h"
#include <intrin.h>

namespace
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

    FORCEINLINE void EnsureCapacity(s64 num)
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
        u64 difference;
        _subborrow_u64(0, s64(elem + 1), m_Memory.m_nAllocationCount, &difference);
        s64 need = difference;
        if (need > 0)
            m_Memory.EnsureCapacity(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};

struct TimedStatusEffect
{
    void** methods;
    byte reserved[16];
};
struct EndlessStatusEffect
{
    void** methods;
    byte reserved[8];
};

struct TitanSoul
{
    void** methods;
    byte reserved08[8];
    void** renderMethods;
    void** networkMethods;
    void** thinkMethods;
    void** modelMethods;
    byte reserved30[0x518 - 0x30];
    const char* className;
    byte reserved520[0xa00 - 0x520];
    u32 handles[3];
    byte reservedA0C[4];
    TimedStatusEffect activeTimed[10];
    EndlessStatusEffect activeEndless[10];
    byte reservedBA0[0x28];
    TimedStatusEffect cachedTimed[10];
    EndlessStatusEffect cachedEndless[10];
    void* data;
    void* auxiliary;
    byte reservedD68[0x12];
    bool initialized;
};

struct PoolNode
{
    uint16 left, right, parent, color;
    const char* text;
};

struct Pool
{
    void* less;
    PoolNode* nodes;
    s64 capacity;
    s64 growth;
    uint16 root, count, free, last;
};

extern "C" void ConstructClientEntity_1406161B0(TitanSoul*);
extern "C" void* g_TitanSoulMethods_1413E8AC8[];
extern "C" void* g_RenderMethods_1413D74D0[];
extern "C" void* g_NetworkMethods_1413CA7F0[];
extern "C" void* g_ThinkMethods_1413D7140[];
extern "C" void* g_ModelMethods_1413CDFC0[];
extern "C" void* g_TimedMethods_1413EA298[];
extern "C" void* g_EndlessMethods_1413CC180[];
extern "C" RecordVector<sizeof(TitanSoul*)> g_TitanSouls_1647D8BA8;
extern "C" Pool g_EntityNameTree_1647CCF48;
struct EntityNamePool;
extern "C" EntityNamePool g_EntityNamePool_1647CCF48;
// The name tree is the first member of the entity string pool.
#pragma comment(linker, "/alternatename:g_EntityNameTree_1647CCF48=g_EntityNamePool_1647CCF48")
extern "C" uint16 Find_140480FF0(Pool*, const char* const&);
extern "C" PoolNode* TreeLinks_140481D30(Pool*, uint16);
extern "C" const char* Intern_14047BDA0(EntityNamePool*, const char*);

}

// @decomp va=0x1405e0510 symbol=ConstructTitanSoul status=cleaned name=C_TitanSoul::C_TitanSoul subsys=client_entities
extern "C" DECOMP_NOINLINE void* ConstructTitanSoul(void* memory)
{
    auto* soul = static_cast<TitanSoul*>(memory);
    ConstructClientEntity_1406161B0(soul);
    soul->methods = g_TitanSoulMethods_1413E8AC8;
    soul->renderMethods = g_RenderMethods_1413D74D0;
    soul->networkMethods = g_NetworkMethods_1413CA7F0;
    soul->thinkMethods = g_ThinkMethods_1413D7140;
    soul->modelMethods = g_ModelMethods_1413CDFC0;
    soul->handles[0] = 0xffffffffu;
    soul->handles[1] = 0xffffffffu;
    soul->handles[2] = 0xffffffffu;
    soul->activeTimed[0].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[1].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[2].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[3].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[4].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[5].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[6].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[7].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[8].methods = g_TimedMethods_1413EA298;
    soul->activeTimed[9].methods = g_TimedMethods_1413EA298;
    soul->activeEndless[0].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[1].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[2].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[3].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[4].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[5].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[6].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[7].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[8].methods = g_EndlessMethods_1413CC180;
    soul->activeEndless[9].methods = g_EndlessMethods_1413CC180;
    soul->cachedTimed[0].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[1].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[2].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[3].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[4].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[5].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[6].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[7].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[8].methods = g_TimedMethods_1413EA298;
    soul->cachedTimed[9].methods = g_TimedMethods_1413EA298;
    soul->cachedEndless[0].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[1].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[2].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[3].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[4].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[5].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[6].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[7].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[8].methods = g_EndlessMethods_1413CC180;
    soul->cachedEndless[9].methods = g_EndlessMethods_1413CC180;
    soul->initialized = true;

    *reinterpret_cast<TitanSoul**>(g_TitanSouls_1647D8BA8.AddToTail()) = soul;
    const char* const name = "titan_soul";
    Pool& pool = g_EntityNameTree_1647CCF48;
    uint16 index = Find_140480FF0(&pool, name);
    const char* interned = nullptr;
    if (index < uint16(pool.capacity) && index <= pool.last && TreeLinks_140481D30(&pool, index)->left != index)
    {
        interned = pool.nodes[index].text;
    }
    if (!interned)
    {
        interned = Intern_14047BDA0(&g_EntityNamePool_1647CCF48, "titan_soul");
    }

    soul->className = interned;
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    _ReadWriteBarrier();
    soul->data = (void*)zero;
    soul->auxiliary = (void*)zero;
    return soul;
}

