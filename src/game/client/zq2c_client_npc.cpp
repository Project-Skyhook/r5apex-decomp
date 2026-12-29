#include "tier0/platform.h"

namespace
{
using Method = void (*)();
struct StatusEffectTimed
{
    Method* methods;
    byte reserved[0x10];
};
struct StatusEffectEndless
{
    Method* methods;
    byte reserved[8];
};
struct ClientNPC
{
    Method* methods;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x968 - 0x30];
    bool updateReady;
    byte reserved969[0xa27 - 0x969];
    bool enabled;
    byte reservedA28[0x1880 - 0xa28];
    int state;
    byte reserved1884[4];
    StatusEffectTimed timed[3];
    StatusEffectEndless endless[6];
    void* effectCache[2];
    StatusEffectTimed localTimed[3];
    StatusEffectEndless localEndless[6];
    bool pending;
};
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

extern "C" void* InitCombatCharacter_140602440(void*);
extern "C" RecordVector<sizeof(ClientNPC*)> g_ClientNPCs_14231EB30;
extern "C" Method g_NPCMethods_1413E6C98[];
extern "C" Method g_NPCMethods_1413DF138[];
extern "C" Method g_NPCMethods_1413E2A80[];
extern "C" Method g_NPCMethods_1413D73D0[];
extern "C" Method g_NPCMethods_1413DD4A8[];
extern "C" Method g_TimedEffectMethods_1413EA298[];
extern "C" Method g_EndlessEffectMethods_1413CC180[];
}

// @decomp va=0x1405dd250 symbol=ConstructClientNPC_1405DD250 status=cleaned name=ConstructClientNPC subsys=client_entities
extern "C" DECOMP_NOINLINE void* ConstructClientNPC_1405DD250(void* storage)
{
    auto* npc = static_cast<ClientNPC*>(storage);
    InitCombatCharacter_140602440(npc);
    npc->methods = g_NPCMethods_1413E6C98;
    npc->interfaces[0] = g_NPCMethods_1413DF138;
    npc->interfaces[1] = g_NPCMethods_1413E2A80;
    npc->interfaces[2] = g_NPCMethods_1413D73D0;
    npc->interfaces[3] = g_NPCMethods_1413DD4A8;
    npc->timed[0].methods = g_TimedEffectMethods_1413EA298;
    npc->timed[1].methods = g_TimedEffectMethods_1413EA298;
    npc->timed[2].methods = g_TimedEffectMethods_1413EA298;
    npc->endless[0].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[1].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[2].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[3].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[4].methods = g_EndlessEffectMethods_1413CC180;
    npc->endless[5].methods = g_EndlessEffectMethods_1413CC180;
    npc->localTimed[0].methods = g_TimedEffectMethods_1413EA298;
    npc->localTimed[1].methods = g_TimedEffectMethods_1413EA298;
    npc->localTimed[2].methods = g_TimedEffectMethods_1413EA298;
    npc->localEndless[0].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[1].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[2].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[3].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[4].methods = g_EndlessEffectMethods_1413CC180;
    npc->localEndless[5].methods = g_EndlessEffectMethods_1413CC180;

    *reinterpret_cast<ClientNPC**>(g_ClientNPCs_14231EB30.AddToTail()) = npc;
    npc->state = 4;
    npc->updateReady = true;
    npc->enabled = true;
    npc->pending = true;
    npc->effectCache[0] = nullptr;
    npc->effectCache[1] = nullptr;
    return npc;
}

