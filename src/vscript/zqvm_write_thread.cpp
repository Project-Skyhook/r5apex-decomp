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

enum KeyKind { FrameKey, TrapKey, StateKey };

template<KeyKind Kind>
FORCEINLINE bool FindEntry(Table* table, const Entry& entry, unsigned* outIndex, int* outItem)
{
    unsigned hash = HashKey(&entry.key, sizeof(entry.key), 0);
    unsigned index;
    index = hash;
    if (table->useMask)
        index &= table->mask;
    else
        index %= table->count;
    if (Kind != TrapKey)
        *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    int count = Kind == FrameKey ? table->buckets[int(index)].count : bucket.count;
    int i = 0;
    for (i = 0; i < count; ++i)
    {
        if (bucket.entries[i].key == entry.key)
            break;
    }
    if (Kind == TrapKey)
        *outIndex = index;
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

template<KeyKind Kind>
FORCEINLINE unsigned Insert(Table* table, const Entry& entry)
{
    unsigned index;
    int item = 0;
    if (FindEntry<Kind>(table, entry, &index, &item))
        return BuildHandle(index, item);

    item = Append(table->buckets[int(index)], entry);
    return BuildHandle(index, item);
}

template<KeyKind Kind>
FORCEINLINE void SetKey(const void* key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = Insert<Kind>(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

FORCEINLINE unsigned FindKey(const void* key)
{
    Entry entry;
    entry.key = key;
    entry.value = 0;
    unsigned index;
    int item = 0;
    if (FindEntry<StateKey>(&g_KeyTable_1660AB280, entry, &index, &item))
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

struct State { byte data[0x4450]; };
struct Frame
{
    Object* instruction;
    void* reserved;
    Object closure, proto;
    byte tail[24];
};
struct Trap { byte data[24]; };
template<typename T>
struct Vector
{
    T* data;
    int count;
    int capacity;
};
struct Thread
{
    byte prefix[0x60];
    State* state;
    void* hooks[2];
    byte pad[8];
    byte stack[24];
    byte args[24];
    Object root;
    byte scratch[16];
    Vector<Frame> frames;
    Object error, errorHandler, debugHook;
    byte reserved[8];
    Vector<Trap> traps;
    byte tail[0x28];
    Object environment;
};

extern "C" void WriteBase_14108E0B0(void*, char*, char**, int);
extern "C" void WriteArray_14108DD80(void*, char*, char**, int);
extern "C" void WriteSharedState_141090810(State*, char*, char**, int);

template<KeyKind Kind, class T>
static FORCEINLINE void WriteVector(Vector<T>& list, char* image, char** output)
{
    if (!list.data)
        return;
    int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    *reinterpret_cast<int*>(image) = offset;
    SetKey<Kind>(list.data, offset);
    int size = int(list.count * sizeof(T));
    memcpy(*output, list.data, size);
    *output += size;
}

template<class T, void (*Write)(T*, char*, char**, int)>
static FORCEINLINE void WriteRef(T*& data, char* image, char** output, int flags)
{
    if (!data)
        return;
    unsigned handle = FindKey(data);
    auto offset = reinterpret_cast<int*>(image);
    if (handle != ~0u)
    {
        *offset = Lookup(handle);
        return;
    }

    *output += 8;
    char* dest = *output;
    *offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey<StateKey>(data, int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, data, sizeof(T));
    *output += sizeof(T);
    Write(data, dest, output, flags);
}
}

// @decomp va=0x141091ef0 symbol=WriteThread_141091EF0 status=matched name=WriteThread subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteThread_141091EF0(Thread* src, char* image, char** output, int flags)
{
    WriteBase_14108E0B0(src, image, output, flags);
    WriteArray_14108DD80(src->stack, image + 0x80, output, flags);
    WriteArray_14108DD80(src->args, image + 0x98, output, flags);
    WriteObject_1410925B0(&src->error, image + 0xe0, output, flags);
    WriteObject_1410925B0(&src->errorHandler, image + 0xf0, output, flags);
    WriteObject_1410925B0(&src->debugHook, image + 0x100, output, flags);
    *reinterpret_cast<void**>(image + 0x68) = nullptr;
    *reinterpret_cast<void**>(image + 0x70) = nullptr;
    WriteObject_1410925B0(&src->root, image + 0xb0, output, flags);

    auto dest = reinterpret_cast<Frame*>(*output);
    WriteVector<FrameKey>(src->frames, image + 0xd0, output);
    for (int i = 0; i < src->frames.count; ++i)
    {
        auto frame = src->frames.data + i;
        auto record = reinterpret_cast<char*>(dest + i);
        WriteObject_1410925B0(&frame->closure, record + 16, output, flags);
        WriteObject_1410925B0(&frame->proto, record + 32, output, flags);
        if (frame->proto.type != 0x01000001)
        {
            auto base = reinterpret_cast<Object*>(frame->proto.value) + 18;
            *reinterpret_cast<int*>(record) = int(frame->instruction - base) + 1;
        }
    }
    WriteVector<TrapKey>(src->traps, image + 0x118, output);
    WriteRef<State, WriteSharedState_141090810>(src->state, image + 0x60, output, flags);
    WriteObject_1410925B0(&src->environment, image + 0x150, output, flags);
}
