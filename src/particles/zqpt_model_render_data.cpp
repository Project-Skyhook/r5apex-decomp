// Particles: allocates model render data for C_OP_RenderModels.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct RendererEntry
{
    byte reserved[8];
    struct InstanceData
    {
        void* particles;
        int handle;
    }* data;
    u16 renderer, flags;
};

struct ParticleCollection
{
    byte reserved[0x5c];
    u32 count;
};

struct RenderBackend
{
    struct Methods
    {
        void* reserved[44];
        u32 (*GetStride)(RenderBackend*);
    }* methods;
};

struct ParticleManager
{
    byte reserved[0x1a0];
    RenderBackend* backend;
};

extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" RendererEntry::InstanceData* (*g_AllocParticleData_14C1DF350)(u32, byte);
}

// @decomp va=0x140af9550 symbol=AllocateModelRenderData_140AF9550 status=cleaned name=C_OP_RenderModels::AllocateModelRenderData subsys=particles
extern "C" DECOMP_NOINLINE bool AllocateModelRenderData_140AF9550(const void*, RendererEntry* entry,
    const void*, const ParticleCollection* collection, u32 flags)
{
    if ((flags & 0x28000002) == 0)
        return false;

    ParticleManager* manager = g_ParticleManager_14D4E6D68;
    entry->flags |= 6;
    RenderBackend* backend = manager->backend;
    u32 stride = backend->methods->GetStride(backend);
    entry->data = g_AllocParticleData_14C1DF350(16 + collection->count * stride, 0xf3);
    entry->data->particles = entry->data + 1;
    entry->data->handle = -1;
    return true;
}
