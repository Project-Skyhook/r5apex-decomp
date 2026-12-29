// Source Engine networksystem: InitializeNetworkEntryStorage implementation.
#include "tier0/platform.h"

namespace
{
struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

struct EntryStorage
{
    void* data;
    int size;
    EntryList blocks;
    byte reserved[2];
    bool initialized;
    int indexMask;
    void* volatile first;
    void* last;
};

extern "C" void OuterVec_ClearPurge_1401D1990(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);
}

// @decomp va=0x14033d720 symbol=InitializeNetworkEntryStorage_14033D720 status=cleaned name=InitializeNetworkEntryStorage subsys=network
extern "C" DECOMP_NOINLINE EntryStorage* InitializeNetworkEntryStorage_14033D720(EntryStorage* storage)
{
    storage->data = nullptr;
    storage->size = 0;
    storage->blocks.entries = nullptr;
    storage->blocks.capacity = 0;
    storage->blocks.growth = 0;
    storage->blocks.count = 0;

    OuterVec_ClearPurge_1401D1990(&storage->blocks);
    OuterVec_AddMultiple_1401D1BE0(&storage->blocks, storage->blocks.count, 32);
    storage->initialized = true;
    storage->indexMask = 31;

    storage->first = nullptr;
    storage->last = nullptr;
    return storage;
}
