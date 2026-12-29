// Source Engine vscript: WriteVM implementation.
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
    char tail[0x1c];
};

struct Thread
{
    char pad[0x60];
    State* state;
};

extern "C" Scheduler* g_Schedulers_14131FFD0[];
extern "C" char* g_SaveStart_1660AB308;
extern "C" char* g_SaveBase_1660AB2F0;
extern "C" void WriteScheduler_141050130(Scheduler*, char*, char**, int);
extern "C" char* g_SaveEnd_1660AB2F8;
extern "C" State* g_State_1660AB2E8;
extern "C" void SaveScheduler_141050840(char**, Thread*);
extern "C" void WriteSharedState_141090810(State*, char*, char**, int);
}

// @decomp va=0x141093cc0 symbol=WriteVM_141093CC0 status=cleaned name=WriteVM subsys=squirrel_vm
extern "C" __declspec(noinline) void WriteVM_141093CC0(Thread* vm, char** output, int size)
{
    int context = vm->state->index;
    g_SaveBase_1660AB2F0 = *output;
    g_SaveEnd_1660AB2F8 = *output + size;
    g_State_1660AB2E8 = vm->state;
    int count = g_KeyTable_1660AB280.count;
    for (int i = 0; i < count; ++i)
        g_KeyTable_1660AB280.buckets[i].count = 0;

    *reinterpret_cast<__int64*>(*output) = 0;
    *output += 8;
    char* dest = *output;
    int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey(reinterpret_cast<unsigned __int64>(g_State_1660AB2E8), offset);
    memcpy(*output, g_State_1660AB2E8, sizeof(State));
    *output += sizeof(State);
    SaveScheduler_141050840(output, vm);
    WriteSharedState_141090810(g_State_1660AB2E8, dest, output, context);
    WriteScheduler_141050130(g_Schedulers_14131FFD0[vm->state->index], g_SaveStart_1660AB308,
                             output, vm->state->context->flags);
}
