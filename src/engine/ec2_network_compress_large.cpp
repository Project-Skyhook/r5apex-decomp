// Source Engine engine: NET_BufferToBufferCompress implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
        void* reserved2[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
struct CompressionState
{
    byte reserved[0x10];
    int bufferSize;
};
extern "C" void* CompressLZSS_140479180(CompressionState*, const void*, size_t, void*, size_t*);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140268220 symbol=CompressNetworkBuffer_140268220 status=cleaned name=NET_BufferToBufferCompress subsys=engine_core
extern "C" DECOMP_NOINLINE bool CompressNetworkBuffer_140268220(void* out, size_t* outSize, const void* in, size_t inSize)
{
    CompressionState state;
    state.bufferSize = 4096;
    auto* allocator = GetAllocator();
    void* buffer = allocator->methods->Allocate(allocator, inSize);
    size_t size = inSize;
    if (CompressLZSS_140479180(&state, in, inSize, buffer, &size))
    {
        if (!buffer)
            goto copy;
        if (size && size <= *outSize)
        {
            memcpy(out, buffer, size);
            *outSize = size;
            allocator = GetAllocator();
            allocator->methods->Free(allocator, buffer);
            return true;
        }
    }
    allocator = GetAllocator();
    allocator->methods->Free(allocator, buffer);
copy:
    memcpy(out, in, inSize);
    *outSize = inSize;
    return false;
}
