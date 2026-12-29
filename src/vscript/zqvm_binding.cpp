// Squirrel VM: writes binding metadata using the key table.
#include <intrin.h>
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
extern "C" void UtlVec16_AddMultipleToTail_Net(Bucket*, int);

inline int Append(Bucket& bucket, const Entry& entry)
{
    int tail = bucket.count;
    UtlVec16_AddMultipleToTail_Net(&bucket, 1);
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

inline unsigned FindKey(unsigned __int64 key)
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

inline int Lookup(unsigned handle)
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

struct Record
{
    byte bytes[0xa0];
};

extern "C" void WriteClosure_14108FE90(Record*, char*, char**, int);


struct Binding
{
    Object name;
    Record* record;
    u64 address;
};
struct Native
{
    u64 id, address;
};
extern "C" Native g_NativeByPointer_169669A60[];
}

// @decomp va=0x141090150 symbol=WriteBinding_141090150 status=cleaned name=WriteBinding subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteBinding_141090150(Binding* src, char* image, char** output, int flags)
{
    WriteObject_1410925B0(&src->name, image, output, flags);
    if (src->record)
    {
        unsigned handle = FindKey(reinterpret_cast<u64>(src->record));
        if (handle != ~0u)
        {
            *reinterpret_cast<int*>(image + 0x10) = Lookup(handle);
        }
        else
        {
            *output += 8;
            char* dest = *output;
            *reinterpret_cast<int*>(image + 0x10) = int(*output - g_SaveBase_1660AB2F0) + 1;
            SetKey(reinterpret_cast<u64>(src->record), int(*output - g_SaveBase_1660AB2F0) + 1);
            memcpy(*output, src->record, sizeof(Record));
            *output += sizeof(Record);
            WriteClosure_14108FE90(src->record, dest, output, flags);
        }
    }
    u64 address = src->address;
    if ((address & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
    {
        u64 id;
        if (!address)
            id = 0;
        else
        {
            u64 key = address >> 4;
            unsigned step = 0;
            int slot = key & 8191;
            while (g_NativeByPointer_169669A60[slot].address != address)
                slot = (++step + _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(key)))) & 8191;
            id = g_NativeByPointer_169669A60[slot].id;
        }
        *reinterpret_cast<u64*>(image + 0x18) = id;
    }
}
