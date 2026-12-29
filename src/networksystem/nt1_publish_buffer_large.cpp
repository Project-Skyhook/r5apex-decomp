// Source Engine networksystem: PublishBinaryBuffer and PublishTextBuffer implementations.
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

struct Buffer
{
    char* storage;
    byte reserved[8];
    volatile u32 size;
    long lock;
};

struct FileData
{
    byte reserved[0x20];
    size_t size;
};

struct Request
{
    void* owner;
    Buffer* buffer;
    FileData* file;
    char* contents;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

template<bool Text>
FORCEINLINE void PublishBuffer(Request* request)
{
    Buffer* initial = request->buffer;
    while (_InterlockedCompareExchange(&initial->lock, 1, 0) != 0)
    {
    }

    if (request->buffer->storage)
    {
        auto* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        allocator->methods->Free(allocator, request->contents);
    }
    else
    {
        request->buffer->storage = request->contents;
        if (Text)
            request->buffer->storage[request->file->size] = '\0';
        request->buffer->size = static_cast<u32>(request->file->size);
    }

    _InterlockedExchange(&request->buffer->lock, 0);
}
}

// @decomp va=0x140340c90 symbol=PublishBinaryBuffer_140340C90 status=cleaned name=PublishBinaryBuffer subsys=network
extern "C" DECOMP_NOINLINE void PublishBinaryBuffer_140340C90(Request* request)
{
    PublishBuffer<false>(request);
}

// @decomp va=0x1403411c0 symbol=PublishTextBuffer_1403411C0 status=cleaned name=PublishTextBuffer subsys=network
extern "C" DECOMP_NOINLINE void PublishTextBuffer_1403411C0(Request* request)
{
    PublishBuffer<true>(request);
}


