// Source Engine filesystem: DestroyZipStorage implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t growth;
    size_t count;
};

struct ZipStorage
{
    byte reserved[0x10];
    void* compare;
    void* entries;
    size_t entryCapacity;
    ptrdiff_t entryGrowth;
    byte pad30[8];
    int freeHead;
    int lastEntry;
    byte pad40[8];
    bool active;
    byte pad49[0xf];
    Storage offsets;
    Storage sizes;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void CZipTemp_Reset(ZipStorage*);
extern "C" void Zip_RemoveAll_1403928F0(void*);

FORCEINLINE void Purge(void*& data, size_t& capacity, ptrdiff_t growth)
{
    if (growth >= 0)
    {
        void* allocation = data;
        if (allocation)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                allocation = data;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
            data = nullptr;
        }
        capacity = 0;
    }
}
}

// @decomp va=0x14038f530 symbol=DestroyZipStorage_14038F530 status=cleaned name=DestroyZipStorage subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyZipStorage_14038F530(void* opaque)
{
    auto* storage = static_cast<ZipStorage*>(opaque);
    storage->active = false;
    CZipTemp_Reset(storage);
    storage->sizes.count = 0;
    Purge(storage->sizes.data, storage->sizes.capacity, storage->sizes.growth);
    storage->offsets.count = 0;
    Purge(storage->offsets.data, storage->offsets.capacity, storage->offsets.growth);
    Zip_RemoveAll_1403928F0(&storage->compare);
    storage->freeHead = -1;
    Purge(storage->entries, storage->entryCapacity, storage->entryGrowth);
    storage->lastEntry = -1;
    Purge(storage->entries, storage->entryCapacity, storage->entryGrowth);
}
