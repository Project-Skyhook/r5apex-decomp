// Source Engine: Allocates variable-sized blocks from the JSON memory chunk pool.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void* alloc(size_t) = 0;
    virtual void slot2() = 0;
    virtual void* resize(void*, size_t) = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    return g_allocator_14D40B538;
}

struct Pool
{
    struct Chunk
    {
        size_t capacity;
        size_t used;
        Chunk* previous;
    }* head;

    size_t chunkSize;
    void* buffer;
    void* allocator;
    void* owned;
};
}

// @decomp va=0x1401f3200 symbol=JsonPoolAllocate_1401F3200 status=cleaned name=JsonPoolAllocate subsys=engine_core
extern "C" DECOMP_NOINLINE void* JsonPoolAllocate_1401F3200(Pool* pool, size_t size)
{
    if (!size)
        return nullptr;
    size = (size + 7) & ~size_t(7);
    auto addChunk = [pool](size_t capacity) -> bool
    {
        if (!pool->allocator)
            pool->owned = pool->allocator = GetAllocator()->alloc(1);
        size_t total = sizeof(Pool::Chunk) + capacity;
        if (!total)
            return false;
        auto* chunk = static_cast<Pool::Chunk*>(GetAllocator()->alloc(total));
        if (!chunk)
            return false;
        chunk->capacity = capacity;
        chunk->used = 0;
        chunk->previous = pool->head;
        pool->head = chunk;
        return true;
    };
    if (!pool->head || pool->head->used + size > pool->head->capacity)
    {
        if (!addChunk(pool->chunkSize > size ? pool->chunkSize : size))
            return nullptr;
    }
    byte* data = reinterpret_cast<byte*>(pool->head + 1) + pool->head->used;
    pool->head->used += size;
    return data;
}
