// Source Engine codecs/miles runtime: serializes/saves script scheduler state.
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
extern "C" Table g_KeyTable;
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
    const unsigned handle = Insert(&g_KeyTable, entry);
    g_KeyTable.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

struct Scheduler
{
    char data[0x3d8];
};

struct Context
{
    char pad[0x38];
    int flags;
};

struct State
{
    char pad[0x4428];
    Context* context;
    int index;
};

struct Thread
{
    char pad[0x60];
    State* state;
};

extern "C" Scheduler* g_Schedulers_14131FFD0[];
extern "C" bool g_Saving_1660AB300;
extern "C" char* g_SaveStart_1660AB308;
extern "C" char* g_SaveBase_1660AB2F0;
extern "C" void WriteScheduler_141050130(Scheduler*, char*, char**, int);
}

// @decomp va=0x141050840 symbol=Miles_SaveScheduler_141050840 status=cleaned name=Miles_SaveScheduler subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_SaveScheduler_141050840(char** output, Thread* vm)
{
    g_Saving_1660AB300 = true;
    Scheduler* scheduler = g_Schedulers_14131FFD0[vm->state->index];
    int flags = vm->state->context->flags;
    g_SaveStart_1660AB308 = *output;
    int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey(reinterpret_cast<unsigned __int64>(scheduler), offset);
    memcpy(*output, scheduler, sizeof(*scheduler));
    *output += sizeof(*scheduler);
    WriteScheduler_141050130(scheduler, g_SaveStart_1660AB308, output, flags);
    g_Saving_1660AB300 = false;
}
