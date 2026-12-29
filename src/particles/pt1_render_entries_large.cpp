// Source Engine particles: RenderParticleEntries implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct RenderEntry;
struct Renderer
{
    struct Methods
    {
        void* slots[51];
        void (*Render)(Renderer*, RenderEntry*, void*);
    }* methods;
};
struct Definition
{
    byte reserved[0x228];
    Renderer** renderers;
};
struct Collection
{
    byte reserved[0x98];
    Definition* definition;
};
struct RenderEntry
{
    Collection* collection;
    void* data;
    u16 renderer;
    u16 group;
    u32 flags;
};
struct Batch
{
    u16 id, stride, count;
    byte type;
    int index;
    u32 reserved;
};
struct PendingBatch
{
    u32 count, id;
    Batch* batch;
};
extern "C" PendingBatch g_Pending_1694B44C0;
extern "C" const u32 g_Limits_14131ADB0[];
extern "C" Batch* (*g_Allocate_14C1DF350)(u32, byte);
extern "C" void FinishBatch_140B14B20(RenderEntry*, RenderEntry*, void*);
}

// @decomp va=0x140b1c4a0 symbol=RenderParticleEntries_140B1C4A0 status=cleaned name=RenderParticleEntries subsys=particles
extern "C" DECOMP_NOINLINE void RenderParticleEntries_140B1C4A0(void*, void* context, int pass,
    RenderEntry* begin, RenderEntry* end)
{
    byte type = byte(pass + 2);
    u32 count = g_Pending_1694B44C0.count;
    if (count)
    {
        u32 limit = g_Limits_14131ADB0[type];
        count = limit < count ? limit : count;
        Batch* batch = g_Allocate_14C1DF350(16 + 48 * count, 0x78);
        batch->id = u16(g_Pending_1694B44C0.id);
        batch->stride = 48;
        batch->count = u16(count);
        batch->index = -1;
        batch->type = type;
        g_Pending_1694B44C0.batch = batch;
        g_Pending_1694B44C0.count = 0;
        g_Pending_1694B44C0.id = 0;
    }
    else
        g_Pending_1694B44C0.batch = nullptr;

    for (RenderEntry* entry = begin; entry != end; ++entry)
    {
        Renderer* renderer = entry->collection->definition->renderers[entry->renderer];
        renderer->methods->Render(renderer, entry, context);
    }
    FinishBatch_140B14B20(begin, end, context);
}
