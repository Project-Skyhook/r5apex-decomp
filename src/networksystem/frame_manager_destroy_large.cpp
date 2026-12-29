// Source Engine networksystem: FrameManager_Destroy implementation.
#include "tier0/platform.h"

namespace ClientSnapshots
{
struct Frame
{
    byte reserved[0x27];
    bool abandoned;
    byte pad[0x20];
    Frame* next;
};

struct Manager
{
    void* vtable;
    Frame* frames;
    byte pool[12];
    int blocks;
};

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" void* g_FrameManagerTable_141344220[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void (*g_Report_14D40E7E8)(const char*, ...);
extern "C" void ReleaseFrames_1402D0070(Manager*);
extern "C" void PurgePool_140479530(void*);
extern "C" void* g_Entities_14BFDBAA0[16384];
extern "C" void* g_Records_14BFFBAA0[16384];
}
using namespace ClientSnapshots;

// @decomp va=0x1402d1400 symbol=FrameManager_Destroy_1402D1400 status=cleaned name=FrameManager_Destroy subsys=network
extern "C" DECOMP_NOINLINE void FrameManager_Destroy_1402D1400(Manager* manager)
{
    manager->vtable = g_FrameManagerTable_141344220;
    if (manager->frames)
    {
        for (Frame* frame = manager->frames; frame; frame = frame->next)
            frame->abandoned = true;
        ReleaseFrames_1402D0070(manager);
    }

    for (int i = 0; i < 16384; ++i)
    {
        g_Records_14BFFBAA0[i] = nullptr;
        void* entity = g_Entities_14BFDBAA0[i];
        if (entity)
        {
            auto* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                entity = g_Entities_14BFDBAA0[i];
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, entity);
            g_Entities_14BFDBAA0[i] = nullptr;
        }
    }

    if (manager->blocks > 0 && g_Report_14D40E7E8)
        g_Report_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", manager->blocks);
    PurgePool_140479530(manager->pool);
}
