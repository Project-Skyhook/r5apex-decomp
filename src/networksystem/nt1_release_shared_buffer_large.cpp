// Source Engine networksystem: ReleaseSharedBuffer and ReleaseBufferStorage implementations.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Resource
{
    struct Methods
    {
        void* reserved[15];
        void (*Release)(Resource*);
    }* methods;
};

struct BufferPool
{
    struct Methods
    {
        void* reserved[11];
        void (*Release)(BufferPool*, u16);
    }* methods;
};

struct Buffer
{
    union
    {
        void* storage;
        u64 storageBits;
        u16 poolIndex;
    };
    Resource* resource;
    volatile int hasHeapStorage;
    long lock;
    u32 flags;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" BufferPool* g_BufferPool;

static FORCEINLINE void FreeHeapStorage(Buffer* buffer)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    allocator->methods->Free(allocator, buffer->storage);
}
}

// @decomp va=0x1403412b0 symbol=ReleaseSharedBuffer_1403412B0 status=cleaned name=ReleaseSharedBuffer subsys=network
extern "C" DECOMP_NOINLINE void ReleaseSharedBuffer_1403412B0(Buffer* buffer)
{
    while (_InterlockedCompareExchange(&buffer->lock, 1, 0) != 0)
    {
    }

    FreeHeapStorage(buffer);
    buffer->storage = nullptr;
    if (buffer->flags & 2)
    {
        buffer->resource->methods->Release(buffer->resource);
        buffer->flags &= ~2u;
        buffer->resource = nullptr;
    }

    _InterlockedExchange(&buffer->lock, 0);
}

// @decomp va=0x1403410e0 symbol=ReleaseBufferStorage_1403410E0 status=cleaned name=ReleaseBufferStorage subsys=network
extern "C" DECOMP_NOINLINE void ReleaseBufferStorage_1403410E0(Buffer* buffer)
{
    while (_InterlockedCompareExchange(&buffer->lock, 1, 0) != 0)
    {
    }

    if (buffer->storageBits)
    {
        if (buffer->hasHeapStorage)
            FreeHeapStorage(buffer);
        else
            g_BufferPool->methods->Release(g_BufferPool, buffer->poolIndex - 1);
        buffer->storage = nullptr;
    }

    _InterlockedExchange(&buffer->lock, 0);
}
