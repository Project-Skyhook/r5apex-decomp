#include "tier0/platform.h"

namespace
{
struct Allocator
{
    void* (*allocate)(Allocator*, size_t, size_t);
    void (*release)(Allocator*, void*);
};

struct FreeBlock
{
    FreeBlock* next;
};

struct BucketPool
{
    byte pad[16];
    FreeBlock** freeLists;
    u32 key;
    u32 reserved;
    u32 count;
    u32 high;
    byte pad28[0x20];
    Allocator* fallback;
};

struct Block
{
    u32 offset;
    Block* prev;
    Block* next;
};

struct RenderPool
{
    byte pad[16];
    Allocator allocator;
};
}

extern "C" void* BucketAllocate_1402EDED0(BucketPool*, size_t, size_t);
extern "C" Allocator g_Allocator_14171C180;

// @decomp va=0x1402ede70 size=74 symbol=BucketPool_Free status=cleaned
extern "C" DECOMP_NOINLINE void BucketPool_Free(BucketPool* pool, void* data)
{
    if (!data)
        return;
    auto* header = static_cast<u32*>(data) - 1;
    u32 index = pool->key ^ *header;
    if (index >= pool->count)
    {
        pool->fallback->release(pool->fallback, data);
        return;
    }
    auto* block = reinterpret_cast<FreeBlock*>(header);
    block->next = pool->freeLists[index];
    pool->freeLists[index] = block;
    if (pool->high < index)
        pool->high = index;
}

// @decomp va=0x1402edec0 size=5 symbol=BucketPool_Allocate status=cleaned
extern "C" DECOMP_NOINLINE void* BucketPool_Allocate(BucketPool* pool, size_t size, size_t alignment)
{
    return BucketAllocate_1402EDED0(pool, size, alignment);
}

// @decomp va=0x1403f5810 size=10 symbol=RenderPool_Allocate status=cleaned
extern "C" DECOMP_NOINLINE void* RenderPool_Allocate(RenderPool* pool, size_t size, size_t alignment)
{
    return pool->allocator.allocate(&pool->allocator, size, alignment);
}

// @decomp va=0x1403f5820 size=76 symbol=RenderPool_Free status=cleaned
extern "C" DECOMP_NOINLINE void RenderPool_Free(RenderPool* pool, void* data)
{
    if (reinterpret_cast<size_t>(data) - reinterpret_cast<size_t>(pool) - 0x80 < 0x7ff78)
    {
        Allocator* allocator = &pool->allocator;
        if (data)
            allocator->release(allocator, data);
        return;
    }
    auto* block = static_cast<Block*>(data) - 1;
    Block* prev = block->prev;
    Block* next = block->next;
    prev->next = next;
    next->prev = prev;
    byte* allocation = reinterpret_cast<byte*>(block) - block->offset;
    if (allocation)
        g_Allocator_14171C180.release(&g_Allocator_14171C180, allocation);
}
