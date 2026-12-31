#pragma once

#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

#include "tier0/platform.h"
#include <string.h>

// The image writer assigns one offset to each distinct source address.
namespace SavePointers
{
struct Entry
{
    u64 key;
    int value;
};

struct Bucket
{
    Entry* entries;
    char pad[16];
    int count;
};

struct Table
{
    Bucket* buckets;
    char pad[16];
    int count;
    char pad2[6];
    bool useMask;
    unsigned mask;
};

FORCEINLINE unsigned HashKey(const void* key, s64 len, unsigned seed)
{
    const unsigned m = 0x5bd1e995;
    unsigned h = seed ^ (unsigned)len;
    const unsigned char* data = (const unsigned char*)key;

    while (len >= 4)
    {
        unsigned k;
        memcpy(&k, data, sizeof(k));
        k *= m;
        k ^= k >> 24;
        k *= m;

        h *= m;
        h ^= k;

        data += 4;
        len -= 4;
    }

    switch (len)
    {
    case 3:
        h ^= (unsigned)data[2] << 16;
    case 2:
        h ^= (unsigned)data[1] << 8;
    case 1:
        h ^= data[0];
        h *= m;
    }

    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    return h;
}

static_assert(sizeof(Bucket) == 32, "Pointer table bucket stride");
static_assert(sizeof(Entry) == 16, "Pointer table entry stride");

extern "C" Table g_KeyTable_1660AB280;
extern "C" void GrowBucket_14033FAE0(Bucket*, int);

template<bool Simd>
FORCEINLINE int Append(Bucket& bucket, const Entry& entry)
{
    int tail = Simd ? IndexOps::ThroughSimd(bucket.count) : bucket.count;
    GrowBucket_14033FAE0(&bucket, 1);
    bucket.entries[tail] = entry;
    return tail;
}

// High and low halves select the bucket and entry respectively.
FORCEINLINE unsigned BuildHandle(unsigned index, int item)
{
    return (index << 16) | static_cast<unsigned>(item);
}

struct Index
{
    static FORCEINLINE unsigned Get(Table* table, const Entry& entry)
    {
        unsigned hash = HashKey(&entry.key, sizeof(entry.key), 0);
        unsigned index;
        index = table->useMask ? hash & table->mask : hash % table->count;
        return index;
    }
};

template<class TableArg, bool Simd = false>
struct PointerMap
{
    static FORCEINLINE bool FindEntry(TableArg table, const Entry& entry, unsigned* outIndex, int* outItem)
    {
        unsigned index = Index::Get(table, entry);
        *outIndex = index;
        Bucket& bucket = table->buckets[int(index)];
        int count = bucket.count;
        int i;
        for (i = 0; i < count; ++i)
        {
            if (bucket.entries[i].key == entry.key)
                break;
        }
        if (i == count)
            return false;
        *outItem = i;
        return true;
    }

    template<class Handle>
    static FORCEINLINE Handle Insert(Table* table, const Entry& entry)
    {
        unsigned index;
        int item = 0;
        if (FindEntry(table, entry, &index, &item))
            return BuildHandle(index, item);
        item = Append<Simd>(table->buckets[int(index)], entry);
        return BuildHandle(index, item);
    }

    template<class Handle>
    static FORCEINLINE void SetKey(u64 key, int value)
    {
        Entry entry;
        entry.key = key;
        entry.value = value;
        const unsigned handle = static_cast<unsigned>(Insert<Handle>(&g_KeyTable_1660AB280, entry));
        g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
    }

    static FORCEINLINE unsigned FindKey(u64 key)
    {
        Entry entry;
        entry.key = key;
        entry.value = 0;
        unsigned index;
        int item = 0;
        if (FindEntry(&g_KeyTable_1660AB280, entry, &index, &item))
            return BuildHandle(index, item);
        return ~0u;
    }
};

template<>
FORCEINLINE bool PointerMap<Table*, true>::FindEntry(Table* table, const Entry& entry, unsigned* outIndex, int* outItem)
{
    unsigned hash = HashKey(&entry.key, sizeof(entry.key), 0);
    unsigned index = table->useMask ? hash & table->mask : hash % table->count;
    *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    int count = bucket.count;
    int i;
    for (i = 0; i < count; ++i)
    {
        if (PointerOps::ThroughSimd(bucket.entries)[i].key == entry.key)
            break;
    }
    if (i == count)
        return false;
    *outItem = i;
    return true;
}

FORCEINLINE int Lookup(unsigned handle)
{
    return g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value;
}

extern "C" char* g_SaveBase_1660AB2F0;
} // namespace SavePointers
