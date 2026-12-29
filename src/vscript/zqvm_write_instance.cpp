#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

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
    unsigned index;
    index = table->useMask ? hash & table->mask : hash % table->count;
    *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    int count = table->buckets[int(index)].count;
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

FORCEINLINE unsigned FindKey(const void* key)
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

struct Record
{
    byte prefix[0x60];
    int count;
    byte pad[0xa8 - 0x64];
    u64 tag;
    byte tail[0x20];
};

extern "C" void WriteClass_14108EAE0(Record*, char*, char**, int);


struct Instance
{
    byte prefix[0x48];
    Record* type;
    void* data;
    void* handle;
    byte pad[8];
    Object values[1];
};
extern "C" void WriteContainer_14108E380(Instance*, char*, char**, int);
extern "C" void WriteDataRef_14108F830(void**, int*, char**);
extern "C" int g_NextIndex_169925000;
extern "C" u64 SQVM_LookupPtrHandle(u64);
}

// @decomp va=0x14108fae0 symbol=WriteInstance_14108FAE0 status=cleaned name=WriteInstance subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteInstance_14108FAE0(Instance* src, char* image, char** output, int flags)
{
    WriteContainer_14108E380(src, image, output, flags);
    if (src->type)
    {
        unsigned handle = FindKey(src->type);
        if (handle != ~0u)
        {
            *reinterpret_cast<int*>(image + 0x48) = Lookup(handle);
        }
        else
        {
            *output += 8;
            char* dest = *output;
            *reinterpret_cast<int*>(image + 0x48) = int(*output - g_SaveBase_1660AB2F0) + 1;
            SetKey(src->type, int(*output - g_SaveBase_1660AB2F0) + 1);
            memcpy(*output, src->type, sizeof(Record));
            *output += sizeof(Record);
            WriteClass_14108EAE0(src->type, dest, output, flags);
        }
    }
    if (src->data)
    {
        if (src->type->tag == 0xfff7fff700000003ull)
            WriteDataRef_14108F830(&src->data, reinterpret_cast<int*>(image + 0x50), output);
        else
        {
            const int index = g_NextIndex_169925000;
            *reinterpret_cast<u64*>(image + 0x50) = 0xffffffff00000000ULL | index;
            _addcarry_u32(0, u32(index), 1, reinterpret_cast<u32*>(&g_NextIndex_169925000));
        }
    }
    *reinterpret_cast<u64*>(image + 0x58) = SQVM_LookupPtrHandle(reinterpret_cast<u64>(src->handle));
    int count = src->type->count;
    if (!count)
        count = 1;
    for (int i = 0; i < count; ++i)
        WriteObject_1410925B0(src->values + i, reinterpret_cast<char*>(reinterpret_cast<Instance*>(image)->values + i), output, flags);
}
