// Source Engine vscript: WriteData implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entry
{
    unsigned __int64 key;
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

FORCEINLINE unsigned HashKey(const void* key, __int64 len, unsigned seed)
{
    const unsigned m = 0x5bd1e995;
    unsigned h = seed ^ (unsigned)len;
    const unsigned char* data = (const unsigned char*)key;

    while (len >= 4)
    {
        unsigned k = *(const unsigned*)data;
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

FORCEINLINE bool FindEntry(Table* table, const Entry& entry, unsigned* outIndex, int* outItem)
{
    unsigned hash = HashKey(&entry.key, sizeof(entry.key), 0);
    unsigned index;
    index = table->useMask ? hash & table->mask : hash % table->count;
    *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    int count = bucket.count;
    int i = 0;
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
extern "C" Table g_KeyTable_1660AB280;
extern "C" void GrowBucket_14033FAE0(Bucket*, int);

FORCEINLINE int Append(Bucket& bucket, const Entry& entry)
{
    int tail = bucket.count;
    GrowBucket_14033FAE0(&bucket, 1);
    bucket.entries[tail] = entry;
    return tail;
}

FORCEINLINE unsigned BuildHandle(unsigned index, int item)
{
    return (index << 16) | item;
}

FORCEINLINE unsigned Insert(Table* table, const Entry& entry)
{
    unsigned index;
    int item = 0;
    if (FindEntry(table, entry, &index, &item))
        return BuildHandle(index, item);

    item = Append(table->buckets[int(index)], entry);
    return BuildHandle(index, item);
}

FORCEINLINE void SetKey(unsigned __int64 key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = Insert(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

FORCEINLINE unsigned FindKey(unsigned __int64 key)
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

FORCEINLINE int Lookup(unsigned handle)
{
    return g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value;
}

extern "C" char* g_SaveBase_1660AB2F0;

struct Object
{
    u32 type, flags;
    void* value;
};

extern "C" void WriteObject_1410925B0(Object*, char*, char**, int);

struct Data
{
    void* refs[3];
    void* reserved;
    void* values;
    int capacity;
    int count;
    int extraCount;
    int pad;
    void* extra;
    void* owner;
    void* links[2];
};

}

// @decomp va=0x14108f520 symbol=WriteData_14108F520 status=cleaned name=WriteData subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteData_14108F520(Data* src, Data* image, char** output)
{
    image->refs[0] = nullptr;
    image->refs[1] = nullptr;
    image->refs[2] = nullptr;
    image->links[0] = nullptr;
    image->links[1] = nullptr;
    image->capacity = src->count;
    if (src->values)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        *reinterpret_cast<int*>(&image->values) = offset;
        SetKey(reinterpret_cast<u64>(src->values), offset);
        int size = src->count * 16;
        memcpy(*output, src->values, size);
        *output += size;
    }
    if (src->extra)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        *reinterpret_cast<int*>(&image->extra) = offset;
        SetKey(reinterpret_cast<u64>(src->extra), offset);
        int size = src->extraCount * 16;
        memcpy(*output, src->extra, size);
        *output += size;
    }
    int extraOffset = *reinterpret_cast<int*>(&image->extra);
    memset(g_SaveBase_1660AB2F0 + extraOffset - 1, 0, size_t(src->extraCount) * 16);
}
