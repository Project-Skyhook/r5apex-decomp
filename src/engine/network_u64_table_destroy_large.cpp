// Source Engine: Destroys a CNetworkU64Table and optionally frees its storage.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);

FORCEINLINE void FreeData(void* data)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    g_allocator_14D40B538->free(data);
}

struct NetworkU64Table
{
    void* methods;
    byte reserved[0x14];
    int tick, lastChanged, limit, size;
    void* entries;
    unsigned count;
    void* keys;
    int* buckets;
    size_t freeList, next;
    unsigned mask;
    void* keyMemory;
    void* bucketMemory;
};

extern "C" void* g_U64Methods_14132B660[];
extern "C" void* g_BaseMethods_14132BEF8[];
}

// @decomp va=0x14025b250 symbol=DestroyNetworkU64Table_14025B250 status=cleaned name=CNetworkU64Table::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyNetworkU64Table_14025B250(NetworkU64Table* table, unsigned flags)
{
    table->methods = g_U64Methods_14132B660;
    table->lastChanged = table->tick;
    table->size = 0;
    if (table->count)
    {
        table->count = 0;
        memset(table->buckets, -1, (table->mask + 1) * sizeof(int));
        table->freeList = 0;
        table->next = 0;
    }
    FreeData(table->entries);
    FreeData(table->keyMemory);
    FreeData(table->bucketMemory);
    table->keyMemory = nullptr;
    table->bucketMemory = nullptr;
    table->entries = nullptr;
    table->methods = g_BaseMethods_14132BEF8;
    if (flags & 1)
        SizedDelete_14117FCF0(table, sizeof(NetworkU64Table));
    return table;
}
