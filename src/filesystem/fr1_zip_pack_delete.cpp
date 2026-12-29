// Source Engine filesystem: CZipPackFile::vfunc_0 (ZipPack_Delete) implementation.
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
    const void* methods;
    byte reserved[0xd8];
    void* entries;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    byte reservedFC[0x24];
    void* header;
    byte reserved128[0x20];
    byte firstTree[0x50];
    byte secondTree[0x50];
    byte reserved1E8[8];
    void* mappedFile;
};

extern "C" const void* g_ZipPackVTable_141356038[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" void ClearTree_14047C140(void*);
extern "C" void DestroyTree_14047C010(void*);
extern "C" void DestroyPack_14037E130(ZipPack*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);

FORCEINLINE void Free(void*& ptr)
{
    void* allocation = ptr;
    if (allocation)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = InitAllocator_140462930();
            allocation = ptr;
            _ReadWriteBarrier();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, allocation);
    }
}
FORCEINLINE void Purge(ZipPack* pack)
{
    if (pack->growth >= 0)
    {
        if (pack->entries)
        {
            Free(pack->entries);
            pack->entries = nullptr;
        }
        pack->capacity = 0;
    }
}
}

// @decomp va=0x140381ae0 symbol=ZipPack_Delete_140381AE0 status=cleaned name=CZipPackFile::vfunc_0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ZipPack* ZipPack_Delete_140381AE0(ZipPack* pack, unsigned flags)
{
    pack->methods = g_ZipPackVTable_141356038;
    if (pack->header)
    {
        if (!pack->mappedFile)
            Free(pack->header);
        pack->header = nullptr;
    }
    ClearTree_14047C140(pack->firstTree);
    ClearTree_14047C140(pack->secondTree);
    DestroyTree_14047C010(pack->secondTree);
    DestroyTree_14047C010(pack->firstTree);
    pack->count = 0;
    Purge(pack);
    Purge(pack);
    DestroyPack_14037E130(pack);
    if (flags & 1)
        FreeStorage_14117FCF0(pack, sizeof(*pack));
    return pack;
}
