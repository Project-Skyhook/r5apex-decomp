#include "tier0/memalloc.h"
#include <string.h>

namespace
{
static FORCEINLINE void* AllocateZeroed(IMemAlloc* allocator, int size)
{
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    void* result = allocator->AllocImpl(size);
    memset(result, 0, size);
    return result;
}
struct Entry
{
    int hash;
    void* key;
    void* value;
};
struct HashTable
{
    int size;
    int mask;
    int count;
    Entry* entries;
    Entry* external;
};
}

// @decomp va=0x14058a9e0 symbol=InsertHashed_14058A9E0 status=cleaned name=InsertHashed subsys=physics
extern "C" DECOMP_NOINLINE void InsertHashed_14058A9E0(HashTable* table, void* key, void* value, int hash)
{
    int size = table->size;
    if (table->count * 2 >= size)
    {
        Entry* old = table->entries;
        int capacity = size * 2;
        table->mask = capacity - 1;
        IMemAlloc* allocator = g_pMemAlloc_14D40B538;
        table->size = capacity;
        table->entries = static_cast<Entry*>(AllocateZeroed(allocator, capacity * sizeof(Entry)));
        int count = table->count;
        Entry* entry = old;
        for (int i = size - 1; i >= 0; --i, ++entry)
            if (entry->value)
                InsertHashed_14058A9E0(table, entry->key, entry->value, entry->hash);
        table->count = count;
        if (old != table->external && old)
        {
            MemAlloc_Get()->FreeImpl(old);
        }
    }
    int home = hash & table->mask;
    int i = home;
    ++table->count;
    Entry* entry;
    while ((entry = &table->entries[i])->key)
    {
        int other = entry->hash & table->mask;
        if (home < other)
        {
            auto oldkey = entry->key;
            auto oldvalue = entry->value;
            auto oldhash = entry->hash;
            entry->key = key;
            entry->value = value;
            value = oldvalue;
            key = oldkey;
            entry->hash = hash;
            hash = oldhash;
            home = other;
        }
        i = (i + 1) & table->mask;
    }
    table->entries[i].key = key;
    table->entries[i].value = value;
    table->entries[i].hash = hash;
}
