// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "game/server/entity_listener_list.h"

namespace EntityListenerList
{
static DECOMP_NOINLINE void AddEntityListener_140D36DE0(void*, Listener* listener)
{
    RegisterListener(listener);
}

namespace
{
struct System;
extern "C" Listener g_PendingListener_1423C9FD8;
extern "C" Listener g_ManagedListener_14239EB78;
extern "C" Listener g_DeferredListener_1423A8840;
extern "C" CUtlVector<void*> g_PendingList_14239EB80;
extern "C" int g_EntListCount_1423844A0;
extern "C" u64 g_EntListState_1423844A4;
}

// @decomp va=0x140d381a0 symbol=EntityListLevelShutdown_140D381A0 status=cleaned name=CEntityListSystem::LevelShutdown subsys=server_and_world
extern "C" DECOMP_NOINLINE void EntityListLevelShutdown_140D381A0(System* self)
{
    AddEntityListener_140D36DE0(self, &g_PendingListener_1423C9FD8);
    AddEntityListener_140D36DE0(self, &g_ManagedListener_14239EB78);
    auto& list = g_PendingList_14239EB80;
    list.m_nSize = 0;
    if (list.m_nGrowSize >= 0)
    {
        if (auto* data = list.m_pMemory)
        {
            auto* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                data = list.m_pMemory;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->FreeImpl(data);
            list.m_pMemory = nullptr;
        }
        list.m_nAllocCount = 0;
    }
    g_EntListState_1423844A4 = 0;
    g_EntListCount_1423844A0 = 0;
    return AddEntityListener_140D36DE0(self, &g_DeferredListener_1423A8840);
}
}
