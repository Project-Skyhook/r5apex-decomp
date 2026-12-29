// Source Engine materialsystem: DestroyRenderScratch implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                Allocator* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc_140462930();
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->Free(memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};

struct ScratchVector
{
    Storage storage;
    int count;
    int reserved;
};

struct RenderScratch
{
    Storage storage;
    u64 size;
    ScratchVector nested;
    ScratchVector entries;
    ScratchVector vertices;
    void* vertexBase;
};

extern "C" void ClearNestedStorage_1401E2E60(ScratchVector*);
}

// @decomp va=0x1404298b0 symbol=DestroyRenderScratch_1404298B0 status=cleaned name=DestroyRenderScratch subsys=rendering
extern "C" DECOMP_NOINLINE void DestroyRenderScratch_1404298B0(RenderScratch* __restrict self)
{
    self->vertices.count = 0;
    self->vertices.storage.Purge();
    self->vertexBase = self->vertices.storage.memory;
    self->vertices.storage.Purge();
    self->entries.count = 0;
    self->entries.storage.Purge();
    self->entries.storage.Purge();
    ClearNestedStorage_1401E2E60(&self->nested);
    self->nested.storage.Purge();
    self->nested.storage.Purge();
    self->size = 0;
    self->storage.Purge();
}
