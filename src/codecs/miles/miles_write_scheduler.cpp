#include "tier0/wide_bits.h"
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

__forceinline unsigned HashKey(const void* key, __int64 len, unsigned seed)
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

__forceinline bool FindEntry(Table* table, const Entry& entry, unsigned* outIndex, int* outItem)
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
        if (bucket.entries[i].key == WideOps::ThroughSimd(entry.key))
            break;
    }
    if (i == count)
        return false;
    *outItem = i;
    return true;
}
extern "C" Table g_KeyTable_1660AB280;
extern "C" void GrowBucket_14033FAE0(Bucket*, int);

__forceinline int Append(Bucket& bucket, const Entry& entry)
{
    int tail = bucket.count;
    GrowBucket_14033FAE0(&bucket, 1);
    bucket.entries[tail] = entry;
    return tail;
}

__forceinline unsigned BuildHandle(unsigned index, int item)
{
    unsigned r = index << 16;
    r |= item;
    return r;
}

__forceinline unsigned Insert(Table* table, const Entry& entry)
{
    unsigned index;
    int item = 0;
    if (FindEntry(table, entry, &index, &item))
        return BuildHandle(index, item);

    item = Append(table->buckets[int(index)], entry);
    return BuildHandle(index, item);
}

__forceinline void SetKey(unsigned __int64 key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = Insert(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

__forceinline unsigned FindKey(unsigned __int64 key)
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

__forceinline int Lookup(unsigned handle)
{
    return g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value;
}

extern "C" char* g_SaveBase_1660AB2F0;
extern "C" bool g_Saving_1660AB300;

struct Job { char data[0x88]; };
struct Link { char data[0xa0]; };
struct Payload { char data[0x90]; };
struct Value { char data[0x10]; };

struct Scheduler
{
    Job* current;
    void* transient;
    char gap[0x10];
    Payload lists[4];
    char* locations[4];
    Payload extra[2];
    Link* chain;
    Value values[3];
};

extern "C" void WriteJob_14104DBE0(Job*, Job*, char**, int);
extern "C" void SerializeLinks_14104F0E0(Link*, Link*, char**, int);
extern "C" void WritePayload_14104EF40(Payload*, Payload*, char**, int);
extern "C" void WriteValue_1410925B0(Value*, Value*, char**, int);

template<typename T, void (*Write)(T*, T*, char**, int)>
__forceinline void SavePointer(T** source, T** copy, char** output, int flags)
{
    if (!*source)
        return;
    unsigned handle = FindKey(reinterpret_cast<unsigned __int64>(*source));
    int* offset = reinterpret_cast<int*>(copy);
    if (handle != ~0u)
    {
        *offset = Lookup(handle);
        return;
    }
    *output += 8;
    T* dest = reinterpret_cast<T*>(*output);
    *offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey(reinterpret_cast<unsigned __int64>(*source), int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, *source, sizeof(T));
    *output += sizeof(T);
    Write(*source, dest, output, flags);
}
}

// @decomp va=0x141050130 symbol=Miles_WriteScheduler_141050130 status=cleaned name=sub_141050130 subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_WriteScheduler_141050130(Scheduler* source, Scheduler* copy, char** output, int flags)
{
    SavePointer<Job, WriteJob_14104DBE0>(&source->current, &copy->current, output, flags);
    copy->transient = nullptr;
    WritePayload_14104EF40(&source->lists[0], &copy->lists[0], output, flags);
    WritePayload_14104EF40(&source->lists[1], &copy->lists[1], output, flags);
    WritePayload_14104EF40(&source->lists[2], &copy->lists[2], output, flags);
    WritePayload_14104EF40(&source->lists[3], &copy->lists[3], output, flags);
    WritePayload_14104EF40(&source->extra[0], &copy->extra[0], output, flags);
    WritePayload_14104EF40(&source->extra[1], &copy->extra[1], output, flags);

    if (g_Saving_1660AB300)
    {
        SavePointer<Link, SerializeLinks_14104F0E0>(&source->chain, &copy->chain, output, flags);
        return;
    }
    if (source->chain)
    {
        int offset = *reinterpret_cast<int*>(&copy->chain);
        Link* dest = reinterpret_cast<Link*>(g_SaveBase_1660AB2F0 + offset - 1);
        SerializeLinks_14104F0E0(source->chain, dest, output, flags);
    }
    if (source->locations[0])
        *reinterpret_cast<int*>(&copy->locations[0]) = int(source->locations[0] - reinterpret_cast<char*>(source));
    if (source->locations[1])
        *reinterpret_cast<int*>(&copy->locations[1]) = int(source->locations[1] - reinterpret_cast<char*>(source));
    if (source->locations[2])
        *reinterpret_cast<int*>(&copy->locations[2]) = int(source->locations[2] - reinterpret_cast<char*>(source));
    if (source->locations[3])
        *reinterpret_cast<int*>(&copy->locations[3]) = int(source->locations[3] - reinterpret_cast<char*>(source));
    WriteValue_1410925B0(&source->values[0], &copy->values[0], output, flags);
    WriteValue_1410925B0(&source->values[1], &copy->values[1], output, flags);
    WriteValue_1410925B0(&source->values[2], &copy->values[2], output, flags);
}
