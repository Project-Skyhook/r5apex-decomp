#include "tier0/platform.h"
extern "C" void* CopyBytes_14119E100(void*, const void*, u64);

namespace
{
struct Entry
{
    const void* key;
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
    unsigned index = table->useMask ? hash & table->mask : hash % table->count;
    *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    const int count = bucket.count;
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
extern "C" Table g_KeyTable_1660AB280;
extern "C" void UtlVec16_AddMultipleToTail_Net(Bucket*, int);

FORCEINLINE int Append(Bucket& bucket, const Entry& entry)
{
    int tail = bucket.count;
    UtlVec16_AddMultipleToTail_Net(&bucket, 1);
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

FORCEINLINE void SetKey(const void* key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = Insert(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

extern "C" char* g_SaveBase_1660AB2F0;

struct IntList
{
    byte gap[8];
    int* data;
    int count;
};
}

// @decomp va=0x14108df30 symbol=WriteIntList_14108DF30 status=cleaned subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteIntList_14108DF30(IntList* src, char* image, char** output)
{
    if (src->data)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        *reinterpret_cast<int*>(image + 8) = offset;
        SetKey(src->data, offset);
        int size = src->count * 4;
        CopyBytes_14119E100(*output, src->data, size);
        *output += size;
    }
}
