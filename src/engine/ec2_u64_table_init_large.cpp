// Source Engine engine: InitU64Table implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[1];
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

struct Table
{
    void* methods;
    int id;
    char* name;
    int capacity, count, reserved, bits, tick;
    void* entries;
    unsigned used, size;
    u64* keys;
    unsigned* buckets;
    unsigned first, last, prev, next;
    unsigned mask;
    u64* keyStorage;
    unsigned* indexStorage;
};
extern "C" char g_Methods_14132B660[];
extern "C" char* Duplicate_1401B3310(const char*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}

static FORCEINLINE unsigned LeadingZeros(unsigned value)
{
    unsigned long index;
    return _BitScanReverse(&index, value) ? 31 - index : 32;
}
}

// @decomp va=0x14025b090 symbol=InitU64Table_14025B090 status=cleaned name=InitU64Table subsys=engine_core
extern "C" DECOMP_NOINLINE Table* InitU64Table_14025B090(Table* table, bool indexed, int id, const char* name, int capacity)
{
    table->methods = g_Methods_14132B660;
    table->capacity = capacity;
    table->id = id;
    int bits = 0;
    for (unsigned value = capacity - 1; value >>= 1;)
        ++bits;
    table->bits = bits + 1;
    table->tick = 0;
    table->name = Duplicate_1401B3310(name);
    unsigned bytes = capacity * 16u;
    table->entries = Allocate(bytes);
    memset(table->entries, 0, bytes);
    if (indexed)
    {
        table->keyStorage = static_cast<u64*>(Allocate(capacity * sizeof(u64)));
        memset(table->keyStorage, 0, capacity * sizeof(u64));
        unsigned target = capacity + 1 + (unsigned(capacity - 1) >> 2);
        unsigned leading = LeadingZeros(target);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        size_t size = size_t(0x80000000u) >> (leading - 1);
        table->indexStorage = static_cast<unsigned*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size * sizeof(unsigned)));
        table->used = 0;
        table->size = capacity;
        table->keys = table->keyStorage;
        table->buckets = table->indexStorage;
        unsigned count = 0x80000000u >> (LeadingZeros(target) - 1);
        table->mask = count - 1;
        memset(table->buckets, -1, count * sizeof(unsigned));
        table->first = table->last = 0;
        table->prev = table->next = 0;
    }
    else
    {
        table->keyStorage = nullptr;
        table->indexStorage = nullptr;
        table->used = 0;
    }
    table->count = 0;
    return table;
}
