// Source Engine particles: ShutdownParticleManager implementation.
#include "tier0/platform.h"

namespace
{
struct ParticleDefinition;
struct ParticleDict
{
    byte reserved00[0x88];
    ParticleDefinition** pending;
    s64 capacity;
    s64 growSize;
    int count;
};
struct ParticleManager
{
    byte reserved00[0x100];
    ParticleDict* definitions;
    byte reserved108[0x190];
    bool releaseRenderBuffers;
};

struct Allocator;
struct AllocatorMethods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator
{
    AllocatorMethods* methods;
};

struct MaterialSystem;
struct MaterialMethods
{
    void* reserved[0x590 / sizeof(void*)];
    void (*releaseBuffer)(MaterialSystem*, int);
};
struct MaterialSystem
{
    MaterialMethods* methods;
};

struct CommandBuffer
{
    byte reserved[8];
    byte* memory;
    u32 used;
};
struct DeferredRelease
{
    void (*release)(void*);
    void* resource;
};
extern "C" ParticleManager g_StaticParticleManager_165788C30;
extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" void* g_ParticleManager_14D4E6D50;
extern "C" int g_ParticleIndexBuffers_1694B4510[10];
extern "C" int g_ParticleIndexBuffersEnd_1694B4538[];
extern "C" int g_ParticleVertexBuffers_1694B4540[12];
extern "C" void (*g_TaskSubmit_14C1DF328)(u32);
extern "C" void (*g_TaskFlush_14C1DF330)();
extern "C" CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
extern "C" void IssueQueuedCall_1402A0370(CommandBuffer*);
extern "C" void ReleaseResource_140AA8370(void*);
extern "C" void ResetParticleManager_140B1B520(ParticleManager*);
extern "C" void DestroyParticleDefinition_140B0C730(ParticleDefinition*);
extern "C" void DestroyParticleDict_1402B00D0(ParticleDict*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" Allocator* CreateGlobalMemAlloc();

FORCEINLINE void PurgePending(ParticleDict* definitions)
{
    if (definitions->growSize >= 0)
    {
        auto items = definitions->pending;
        if (items)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                items = definitions->pending;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->free(allocator, items);
            definitions->pending = nullptr;
        }
        definitions->capacity = 0;
    }
}

FORCEINLINE void ReleaseBuffer(int handle)
{
    MaterialSystem* materials = g_Materials_14D40B320;
    materials->methods->releaseBuffer(materials, handle);
}
}

// @decomp va=0x140b1a260 symbol=ShutdownParticleManager_140B1A260 status=cleaned name=ShutdownParticleManager subsys=particles
extern "C" DECOMP_NOINLINE void ShutdownParticleManager_140B1A260()
{
    g_ParticleManager_14D4E6D68 = nullptr;
    ResetParticleManager_140B1B520(&g_StaticParticleManager_165788C30);
    ParticleDict* definitions = g_StaticParticleManager_165788C30.definitions;
    if (definitions)
    {
        const s64 count = definitions->count;
        if (count > 0)
        {
            s64 index = 0;
            do
            {
                ParticleDefinition* entry = definitions->pending[index];
                if (entry)
                {
                    DestroyParticleDefinition_140B0C730(entry);
                    Delete_14117FCF0(entry, 0x3e0);
                }
            } while (++index < count);
        }
        definitions->count = 0;
        PurgePending(definitions);
        PurgePending(definitions);
        DestroyParticleDict_1402B00D0(definitions);
        Delete_14117FCF0(definitions, 0xa8);
        g_StaticParticleManager_165788C30.definitions = nullptr;
    }

    if (!g_StaticParticleManager_165788C30.releaseRenderBuffers)
        return;

    void* resource = g_ParticleManager_14D4E6D50;
    if (resource)
    {
        CommandBuffer* buffer = g_TaskAlloc_14C1DF318(IssueQueuedCall_1402A0370, sizeof(DeferredRelease), 7);
        auto* command = reinterpret_cast<DeferredRelease*>(buffer->memory + buffer->used);
        command->release = ReleaseResource_140AA8370;
        command->resource = resource;
        g_TaskSubmit_14C1DF328(sizeof(DeferredRelease));
        g_TaskFlush_14C1DF330();
        g_ParticleManager_14D4E6D50 = nullptr;
    }

    int* indices = g_ParticleIndexBuffers_1694B4510;
    const size_t indexCount = indices > g_ParticleIndexBuffersEnd_1694B4538 ? 0 : 10;
    size_t index = 0;
    do
    {
        ReleaseBuffer(*indices);
        *indices++ = -1;
    } while (++index != indexCount);

    int* buffers = g_ParticleVertexBuffers_1694B4540 + 1;
    size_t pairs = 6;
    do
    {
        ReleaseBuffer(buffers[-1]);
        buffers[-1] = -1;
        ReleaseBuffer(buffers[0]);
        buffers[0] = -1;
        buffers += 2;
    } while (--pairs);
}
