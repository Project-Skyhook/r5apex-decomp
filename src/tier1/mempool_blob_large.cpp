// Source Engine tier1: AddBlob implementation.
#include "tier0/index_bits.h"

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Blob
{
    Blob* next;
    int bytes;
    byte data[1];
};
struct Pool
{
    int blockSize, blocksPerBlob, growth;
    int allocated, peak;
    u16 alignment, count;
    const char* owner;
    void** freeList;
    Blob* blobs;
};
}

// @decomp va=0x1404795b0 symbol=AddBlob_1404795B0 status=cleaned name=AddBlob subsys=engine_core
extern "C" DECOMP_NOINLINE void AddBlob_1404795B0(Pool* pool)
{
    int multiplier;
    if (pool->growth == 2)
        multiplier = 1;
    else
    {
        if (!pool->growth && pool->count)
            return;
        multiplier = pool->count + 1;
    }
    int blocks = pool->blocksPerBlob * multiplier;
    int bytes = pool->blockSize * blocks;
    size_t size = sizeof(Blob*) + (bytes + pool->alignment);
    Blob* blob = static_cast<Blob*>(MemAlloc()->Alloc(size));
    blob->bytes = bytes;
    blob->next = pool->blobs;
    pool->blobs = blob;
    size_t alignment = pool->alignment;
    uintptr_t start = (uintptr_t(blob->data) + alignment - 1) & -alignment;
    void** link = pool->freeList = reinterpret_cast<void**>(start);
    for (int i = 0; i < blocks - 1; ++i)
    {
        *link = reinterpret_cast<byte*>(link) + pool->blockSize;
        link = static_cast<void**>(*link);
    }
    *link = nullptr;
    ++pool->count;
}

// @decomp va=0x140479690 symbol=BlockPool_Alloc status=cleaned name=BlockPool_Alloc subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall BlockPool_Alloc(Pool* self)
{
    void** node = self->freeList;
    if (!node)
    {
        if (self->growth == 0 && self->count > 0)
            return nullptr;
        AddBlob_1404795B0(self);
        node = self->freeList;
        if (!node)
            return nullptr;
    }
    ++self->allocated;
    self->peak = (self->peak <= IndexOps::ThroughCarry(self->allocated)) ? self->allocated : self->peak;
    _ReadBarrier();
    self->freeList = static_cast<void**>(*node);
    return node;
}
