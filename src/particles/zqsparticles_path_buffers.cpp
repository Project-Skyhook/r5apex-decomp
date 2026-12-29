// Clears reusable path buffers or allocates storage for the requested capacity.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BucketCache
{
    void* reserved;
    u16* indices;
    void* aux;
    int capacity, indexCount, used;
};
struct Buffer
{
    void* entries;
    int capacity, used;
};
struct Context
{
    byte pad[0x48];
    BucketCache* regular;
    BucketCache* large;
    Buffer* buffer;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* reserved2[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearCache_140F451F0(BucketCache*);
extern "C" BucketCache* InitCache_140F4D5A0(void*, int, unsigned);
extern "C" void ClearBuffer_140F452A0(Buffer*);
extern "C" void* SetMemory_14119FFD0(void*, int, size_t);

template<class T>
static FORCEINLINE T* CopyPointer(T* pointer)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pointer))));
}

static FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator;
}

static FORCEINLINE void Free(void* pointer)
{
    auto* allocator = GetAllocator();
    allocator->methods->Free(allocator, pointer);
}

static FORCEINLINE void* Alloc(size_t size)
{
    auto* allocator = GetAllocator();
    return allocator->methods->Alloc(allocator, size);
}

static FORCEINLINE void ResetCache(BucketCache* cache)
{
    SetMemory_14119FFD0(cache->indices, 0xff, static_cast<size_t>(cache->indexCount) * sizeof(u16));
    cache->used = 0;
}

static FORCEINLINE unsigned CacheIndexCount(int capacity)
{
    unsigned count = capacity / 4 - 1;
    count |= count >> 1;
    count |= count >> 2;
    count |= count >> 4;
    count |= count >> 8;
    count |= count >> 16;
    return count + 1;
}
}

// @decomp va=0x140f452f0 symbol=PreparePathBuffers_140F452F0 status=matched name=PreparePathBuffers subsys=particles
extern "C" DECOMP_NOINLINE unsigned PreparePathBuffers_140F452F0(Context* self, int capacity)
{
    auto* large = self->large;
    if (large && large->capacity >= capacity)
        ResetCache(large);
    else
    {
        if (CopyPointer(large))
        {
            ClearCache_140F451F0(large);
            if (self->large)
                Free(self->large);
            self->large = nullptr;
        }
        void* memory = Alloc(sizeof(BucketCache));
        auto* created = InitCache_140F4D5A0(memory, capacity, CacheIndexCount(capacity));
        self->large = created;
        if (!created)
            return 0x80000004;
    }

    auto* regular = self->regular;
    if (!regular)
    {
        regular = InitCache_140F4D5A0(Alloc(sizeof(BucketCache)), 64, 32);
        self->regular = regular;
        if (!regular)
            return 0x80000004;
    }
    else
        ResetCache(regular);

    auto* buffer = self->buffer;
    if (buffer && buffer->capacity >= capacity)
        buffer->used = 0;
    else
    {
        if (CopyPointer(buffer))
        {
            ClearBuffer_140F452A0(buffer);
            if (self->buffer)
                Free(self->buffer);
            self->buffer = nullptr;
        }
        buffer = static_cast<Buffer*>(Alloc(sizeof(Buffer)));
        buffer->capacity = capacity;
        const auto bytes = static_cast<s32>(static_cast<u32>(capacity) * 8u + 8u);
        buffer->entries = nullptr;
        buffer->used = 0;
        buffer->entries = Alloc(static_cast<size_t>(bytes));
        self->buffer = buffer;
    }
    return 0x40000000;
}
