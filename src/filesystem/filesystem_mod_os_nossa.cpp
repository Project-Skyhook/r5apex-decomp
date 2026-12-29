// Filesystem: resets a stream object and frees its allocated buffers.
// @decomp-flags /d2SSAOptimizer- /Os
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE void ReleaseAligned(void* memory)
{
    if (memory && !(reinterpret_cast<uintptr_t>(memory) & 15))
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
    }
}

struct Block
{
    void* data;
    size_t size;
};
struct Decoder
{
    byte reserved[0xa8];
    Block tables[2];
};
struct Stream
{
    Block buffers[4];
    Decoder* decoder;
    size_t consumed, produced;
    unsigned state;
    bool active;
    u16 status;
};

extern "C" void ReleaseTable_14037BC50(void*);
}

static FORCEINLINE void Clear(Block& block)
{
    void* data = block.data;
    if (data)
    {
        if (!(reinterpret_cast<uintptr_t>(data) & 15))
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
        }
        block.data = nullptr;
        block.size = 0;
    }
}

// @decomp va=0x14037c2d0 symbol=ResetStream_14037C2D0 status=cleaned name=ResetStream subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ResetStream_14037C2D0(Stream* stream)
{
    Clear(stream->buffers[1]);
    Clear(stream->buffers[0]);
    Clear(stream->buffers[2]);
    Clear(stream->buffers[3]);
    stream->consumed = 0;
    stream->produced = 0;
    stream->active = false;
    stream->state = 0;
    Decoder* decoder = stream->decoder;
    if (decoder)
    {
        if (decoder->tables[0].data)
            ReleaseTable_14037BC50(decoder->tables[0].data);
        if (decoder->tables[1].data)
            ReleaseTable_14037BC50(decoder->tables[1].data);
        ReleaseAligned(decoder);
        stream->decoder = nullptr;
    }
    stream->status = 0;
}
