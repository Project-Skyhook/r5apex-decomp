#include "tier0/memalloc.h"

namespace
{
struct MeshBuffer
{
    void* points;
    void* edges;
    void* tags;
    s32 pointCount;
    s32 edgeCount;
    void* extra;
};

extern "C" void* MemSet_14119ffd0(void*, s32, size_t);
}

// @decomp va=0x140f4d5a0 symbol=MeshBuf_Init_140F4D5A0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE MeshBuffer* MeshBuf_Init_140F4D5A0(MeshBuffer* self, s32 countA, s32 countB)
{
    const s32 pointBytes = static_cast<s32>(static_cast<u32>(countA) * 0x1cu);
    self->points = nullptr;
    self->edges = nullptr;
    self->tags = nullptr;
    self->extra = nullptr;
    auto* allocator = g_pMemAlloc_14D40B538;
    self->pointCount = countA;
    self->edgeCount = countB;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }

    auto* points = allocator->AllocImpl(static_cast<s64>(pointBytes));
    const s32 tagBytes = static_cast<s32>(static_cast<u32>(self->pointCount) * 2u);
    self->points = points;

    allocator = MemAlloc_Get();
    self->tags = allocator->AllocImpl(static_cast<s64>(tagBytes));

    allocator = MemAlloc_Get();
    const s32 edgeBytes = static_cast<s32>(static_cast<u32>(countB) * 2u);
    auto* edges = allocator->AllocImpl(static_cast<s64>(edgeBytes));
    self->edges = edges;
    MemSet_14119ffd0(edges, 255, static_cast<s64>(self->edgeCount) * 2);
    MemSet_14119ffd0(self->tags, 255, static_cast<s64>(self->pointCount) * 2);
    return self;
}
