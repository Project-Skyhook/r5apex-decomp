// Source Engine filesystem: CFileSystem_Stdio::vfunc_71 (FileSystemStdio_FreeOptimalBuffer) implementation.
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

extern "C" bool SupportsAlignedIo_14038DC60();
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" void FreeAligned_1401D1D80(void*);
}

// @decomp va=0x14038df60 symbol=FileSystemStdio_FreeOptimalBuffer_14038DF60 status=cleaned name=CFileSystem_Stdio::vfunc_71 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileSystemStdio_FreeOptimalBuffer_14038DF60(void*, void* memory)
{
    if (!SupportsAlignedIo_14038DC60())
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = InitAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
    }
    else if (memory)
        FreeAligned_1401D1D80(memory);
}
