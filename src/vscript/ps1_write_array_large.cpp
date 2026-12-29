// Source Engine vscript: WriteArray implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Object
{
    u32 type, flags;
    void* value;
};
struct Array
{
    void* methods;
    Object* data;
    int count;
};
struct ArrayImage
{
    void* methods;
    int offset;
};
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

inline unsigned HashKey(const void* key, __int64 len, unsigned seed)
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

inline bool FindEntry(Table* table, const Entry& entry, unsigned* outIndex, int* outItem)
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

inline int Append(Bucket& bucket, const Entry& entry)
{
    int tail = bucket.count;
    GrowBucket_14033FAE0(&bucket, 1);
    bucket.entries[tail] = entry;
    return tail;
}

inline unsigned BuildHandle(unsigned index, int item)
{
    return (index << 16) | item;
}

inline unsigned Insert(Table* table, const Entry& entry)
{
    unsigned index;
    int item = 0;
    if (FindEntry(table, entry, &index, &item))
        return BuildHandle(index, item);

    item = Append(table->buckets[int(index)], entry);
    return BuildHandle(index, item);
}

inline void SetKey(unsigned __int64 key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = Insert(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

extern "C" byte* g_Base_1660AB2F0;

extern "C" void WriteObject_1410925B0(Object*, Object*, byte**, int);

}

// @decomp va=0x14108dd80 symbol=WriteArray_14108DD80 status=cleaned name=WriteArray subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteArray_14108DD80(Array* source, ArrayImage* image, byte** cursor, int context)
{
    auto data = reinterpret_cast<Object*>(*cursor);
    if (source->data)
    {
        int offset = int(*cursor - g_Base_1660AB2F0) + 1;
        image->offset = offset;
        SetKey(reinterpret_cast<u64>(source->data), offset);
        int size = source->count * int(sizeof(Object));
        memcpy(*cursor, source->data, size);
        *cursor += size;
    }
    for (int i = 0; i < source->count; ++i)
        WriteObject_1410925B0(source->data + i, data + i, cursor, context);
}
