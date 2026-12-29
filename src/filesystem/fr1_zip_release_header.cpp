// Source Engine filesystem: CZipPackFile::vfunc_8 (ZipPack_ReleaseHeader) implementation.
#include "tier0/platform.h"
#include <intrin.h>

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

struct ZipPack
{
    byte reserved[0x120];
    void* header;
    byte reserved128[0xc8];
    void* mappedFile;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
}

// @decomp va=0x140381080 symbol=ZipPack_ReleaseHeader_140381080 status=cleaned name=CZipPackFile::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ZipPack_ReleaseHeader_140381080(ZipPack* pack)
{
    void* allocation = pack->header;
    if (allocation)
    {
        if (!pack->mappedFile)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = InitAllocator_140462930();
                allocation = pack->header;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
        }
        pack->header = nullptr;
    }
}
