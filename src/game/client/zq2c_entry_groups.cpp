#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Storage
{
    void* items;
    s64 capacity;
    s64 growth;
    int count;
};

struct Entry
{
    byte reserved[0x40];
    Storage values;
    byte reserved60[8];
};

struct EntryList
{
    Entry* items;
    s64 capacity;
    s64 growth;
    int count;
};

struct EntryGroups
{
    byte reserved[0x20];
    EntryList primary;
    EntryList secondary;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

template <typename Store>
FORCEINLINE void PurgeStorage(Store& storage)
{
    auto* items = storage.items;
    if (items)
    {
        Allocator* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            items = storage.items;
            g_pMemAlloc = allocator;
        }
        allocator->methods->Free(allocator, items);
        storage.items = nullptr;
    }
    storage.capacity = 0;
}

template <typename Store>
FORCEINLINE void DestroyStorage(Store& storage)
{
    storage.count = 0;
    if (storage.growth >= 0)
    {
        PurgeStorage(storage);
        _ReadWriteBarrier();
        if (storage.growth >= 0)
            PurgeStorage(storage);
    }
}
}


// @decomp va=0x1405db820 symbol=PurgeEntryGroups_1405DB820 status=cleaned name=PurgeEntryGroups subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeEntryGroups_1405DB820(EntryGroups* groups)
{
    groups = reinterpret_cast<decltype(groups)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(groups))));
    for (s64 index = groups->secondary.count - 1; index >= 0; --index)
        DestroyStorage(groups->secondary.items[index].values);
    DestroyStorage(groups->secondary);

    for (s64 index = groups->primary.count - 1; index >= 0; --index)
        DestroyStorage(groups->primary.items[index].values);
    DestroyStorage(groups->primary);
}

