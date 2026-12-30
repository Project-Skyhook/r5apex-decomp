#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Setting { byte pad[0x6c]; int value; };
struct Globals { byte pad[0x10]; float time; byte gap[8]; float step; };
struct Entity
{
    struct Methods
    {
        void* pad[0x360 / 8];
        int (*Update)(Entity*, float, void*, float);
    }* methods;
    byte pad[0x10];
    struct Networkable
    {
        struct Methods
        {
            void* pad[15];
            bool (*Check)(Networkable*);
        }* methods;
    } network;
    byte gap[0x38 - 0x20];
    int index;
    byte gap2[0xe8 - 0x3c];
    void* data;
    byte gap3[0x8d8 - 0xf0];
    u16 updateSlot;
    u16 reserved;
    u16 networkSlot;
};
extern "C" Entity* g_Entities_168180A80[];
extern "C" int g_Count_168160A50;
extern "C" Globals* g_Globals_14171F448;
extern "C" Setting* g_UpdateLimit_141F2B048;
extern "C" Setting* g_NetworkLimit_141F2FF08;
extern "C" Entity* g_Updates_167F60948[];
extern "C" Entity* g_Network_167FE0958[];
extern "C" volatile long g_UpdateFree_167F60944;
extern "C" volatile long g_NetworkFree_167FE0954;
extern "C" byte g_Visited_14B38B750[];
}

// @decomp va=0x14061d000 symbol=CheckNetworkBatch_14061D000 status=cleaned name=CheckNetworkBatch subsys=client_entities
extern "C" DECOMP_NOINLINE void CheckNetworkBatch_14061D000(int first)
{
    int end = first + g_NetworkLimit_141F2FF08->value;
    if (g_Count_168160A50 < end)
        end = g_Count_168160A50;
    for (int i = first; i < end; ++i)
    {
        auto ent = g_Entities_168180A80[i];
        auto& visited = g_Visited_14B38B750[ent->index];
        auto done = visited;
        _ReadWriteBarrier();
        if (!done)
        {
            if (!ent->network.methods->Check(&ent->network) && ent->networkSlot != 0xffff)
            {
                g_Network_167FE0958[ent->networkSlot] = nullptr;
                _InterlockedIncrement(&g_NetworkFree_167FE0954);
                ent->networkSlot = 0xffff;
            }
            visited = 1;
        }
    }
}

// @decomp va=0x14061d240 symbol=UpdateClientBatch_14061D240 status=cleaned name=UpdateClientBatch subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientBatch_14061D240(int first)
{
    float time = g_Globals_14171F448->time;
    int end = first + g_UpdateLimit_141F2B048->value;
    if (g_Count_168160A50 < end)
        end = g_Count_168160A50;
    for (int i = first; i < end; ++i)
    {
        auto ent = g_Entities_168180A80[i];
        int result = ent->methods->Update(ent, time, ent->data, g_Globals_14171F448->step);
        if ((result == 0 || result == 2) && ent->updateSlot != 0xffff)
        {
            g_Updates_167F60948[ent->updateSlot] = nullptr;
            _InterlockedIncrement(&g_UpdateFree_167F60944);
            ent->updateSlot = 0xffff;
        }
        g_Entities_168180A80[i] = nullptr;
    }
}
