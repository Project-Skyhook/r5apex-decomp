// Source Engine filesystem: AllocateArchiveReadBuffers implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* destructor;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct Worker
{
    byte reserved[0x30];
    byte* data;
    byte pad[0x18];
};

struct ArchiveReader
{
    byte reserved[0x3c];
    u32 blockSize;
    u32 count;
    byte pad[0x233c];
    Worker* workers;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140398950 symbol=AllocateArchiveReadBuffers_140398950 status=cleaned name=AllocateArchiveReadBuffers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AllocateArchiveReadBuffers_140398950(ArchiveReader* reader, u32 count)
{
    Allocator* allocator = g_Allocator_14D40B538;
    reader->count = count;
    const u32 blockSize = 0x100000;
    size_t bytes = count * blockSize;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* chunk = static_cast<byte*>(allocator->methods->Allocate(allocator, bytes));
    Clear_14119FFD0(chunk, 0, reader->count * blockSize);
    for (u32 i = 0; i < reader->count; ++i)
    {
        reader->workers[i].data = chunk;
        chunk += blockSize;
    }
    reader->blockSize = blockSize;
}
