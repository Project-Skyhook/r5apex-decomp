// Source Engine filesystem: Reader_ReleaseBuffers implementation.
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

struct Buffer
{
    void* data;
    size_t sizeAndCapacity;
};

struct Reader
{
    byte reserved[0x48];
    Buffer buffers[3];
};

extern "C" void UtlResetObj_Clear(Reader*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();

FORCEINLINE void ReleaseBuffer(Buffer& buffer)
{
    void* data = buffer.data;
    if (data)
    {
        if (!(reinterpret_cast<uintptr_t>(data) & 15))
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = InitAllocator_140462930();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
        }
        buffer.data = nullptr;
        buffer.sizeAndCapacity = 0;
    }
}
}

// @decomp va=0x14037c990 symbol=Reader_ReleaseBuffers_14037C990 status=cleaned name=Reader_ReleaseBuffers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Reader_ReleaseBuffers_14037C990(Reader* reader)
{
    UtlResetObj_Clear(reader);
    ReleaseBuffer(reader->buffers[0]);
    ReleaseBuffer(reader->buffers[1]);
    ReleaseBuffer(reader->buffers[2]);
}
