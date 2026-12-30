#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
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

struct Pack
{
    struct Methods
    {
        void* slots[9];
        u64 (*GetBaseOffset)(Pack*);
    }* methods;
};

struct PackHandle
{
    u64 offset;
    byte pad[8];
    Pack* pack;
    size_t size;
};

struct File
{
    byte reserved[0x10];
    PackHandle* packHandle;
    int streamIndex;
    byte pad1C[0xC];
    size_t streamSize;
    byte pad30[0x38];
    size_t archiveSize;
    byte pad70[8];
    void* archive;
};

extern "C" bool SupportsAlignedIo_14038DC60();
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" size_t FileHandle_GetSectorSize_14038CEB0(File*);
extern "C" void* AllocateAligned_1401CB0B0(size_t, size_t);
}

// @decomp va=0x14038de50 symbol=FileSystemStdio_AllocateOptimalBuffer_14038DE50 status=cleaned name=CFileSystem_Stdio::vfunc_70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* FileSystemStdio_AllocateOptimalBuffer_14038DE50(void*, File* file, size_t size, u64 offset)
{
    if (!SupportsAlignedIo_14038DC60())
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = InitAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        return allocator->methods->Allocate(allocator, size);
    }

    size_t alignment = 4;
    size_t sector;
    if (file)
    {
        sector = FileHandle_GetSectorSize_14038CEB0(file);
        if (size == 0)
        {
            size = static_cast<size_t>(-1);
            if (file->streamIndex != static_cast<int>(size))
                size = file->streamSize;
            else if (file->archive)
                size = file->archiveSize;
            else if (file->packHandle)
                size = file->packHandle->size;
        }

        PackHandle* handle = file->packHandle;
        if (handle)
            offset += handle->pack->methods->GetBaseOffset(handle->pack) + handle->offset;
    }
    else
        sector = alignment;

    const size_t remainder = offset % sector;
    if (remainder == 0)
        size = (size - 1 + sector) & ~(sector - 1);
    size_t check;
    _addcarry_u64(0, 0, remainder, &check);
    if (!check)
        alignment = sector;
    return AllocateAligned_1401CB0B0(size, alignment);
}
