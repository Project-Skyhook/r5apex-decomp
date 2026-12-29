// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from zqvm_vm_call.cpp ---
namespace src_m0 {
namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte state[0x88];
    Object* stack;
};
extern "C" __declspec(noalias) bool CreateInstance_1410A0BD0(VM*, RefCounted*, ObjectPtr&, Object&);
extern "C" __declspec(noalias) Object* SQValue_Assign(Object*, const Object*);
extern "C" bool Execute_14109D460(VM*, Object&, u32, int, u32, ObjectPtr&, int, int);
extern "C" bool SQVM_CallNativeParamCountCheck(VM*, RefCounted*, int);
extern "C" bool CallNative_1410A11F0(VM*, RefCounted*, int, int, ObjectPtr&, bool& __restrict, bool, int);
}

// @decomp va=0x1410a2540 symbol=Call_1410A2540 status=cleaned name=SQVM::Call subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Call_1410A2540(VM* vm, Object& callable, int count, u32 base, ObjectPtr& result, int raise, int type)
{
    bool suspended;
    switch (type)
    {
    case 0x08000100:
        return Execute_14109D460(vm, callable, count, count, base, result, raise, 0);
    case 0x08000200:
    {
        const int nativeCount = _mm_cvtsi128_si32(_mm_cvtsi32_si128(count));
        if (!SQVM_CallNativeParamCountCheck(vm, callable.ref, nativeCount))
            return false;
        if (!CallNative_1410A11F0(vm, callable.ref, nativeCount, base, result, suspended, true, raise))
            return false;
        break;
    }
    case 0x08004000:
    {
        ObjectPtr constructor, ignored;
        CreateInstance_1410A0BD0(vm, callable.ref, result, constructor);
        if (constructor.type != 0x01000001)
        {
            SQValue_Assign(&vm->stack[base], &result);
            int ctorType = constructor.type;
            if (ctorType != 0x01000001)
                return Call_1410A2540(vm, constructor, count, base, ignored, raise, ctorType);
            return false;
        }
        return true;
    }
    default:
        return false;
    }
    return true;
}
} // namespace src_m0

// --- Merged from zqvm_write_container.cpp ---
namespace src_m1 {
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

template<bool Inserting>
inline bool FindEntry(Table* table, const Entry& entry, unsigned* outIndex, int* outItem)
{
    unsigned hash = HashKey(&entry.key, sizeof(entry.key), 0);
    unsigned index;
    index = table->useMask ? hash & table->mask : hash % table->count;
    *outIndex = index;
    Bucket& bucket = table->buckets[int(index)];
    int count = Inserting ? bucket.count : table->buckets[int(index)].count;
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
    if (FindEntry<true>(table, entry, &index, &item))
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
    if (FindEntry<false>(&g_KeyTable_1660AB280, entry, &index, &item))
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

struct TableRecord
{
    byte data[0x68];
};

struct Container
{
    byte pad[0x40];
    TableRecord* table;
};

extern "C" void WriteBase_14108E0B0(void*, char*, char**, int);
extern "C" void WriteTable_14108E650(TableRecord*, char*, char**, int);
}

// @decomp va=0x14108e380 symbol=WriteContainer_14108E380 status=cleaned name=WriteContainer subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteContainer_14108E380(Container* source, char* image, char** output, int flags)
{
    WriteBase_14108E0B0(source, image, output, flags);
    if (!source->table)
        return;
    unsigned handle = FindKey(reinterpret_cast<u64>(source->table));
    auto offset = reinterpret_cast<int*>(image + 0x40);
    if (handle != ~0u)
    {
        *offset = Lookup(handle);
        return;
    }

    *output += 8;
    char* dest = *output;
    *offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey(reinterpret_cast<u64>(source->table), int(*output - g_SaveBase_1660AB2F0) + 1);

    memcpy(*output, source->table, sizeof(TableRecord));
    *output += sizeof(TableRecord);
    WriteTable_14108E650(source->table, dest, output, flags);
}
} // namespace src_m1

// --- Merged from zqvm_write_instance.cpp ---
namespace src_m2 {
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
} // namespace src_m2

// --- Merged from zqvm_write_thread.cpp ---
namespace src_m3 {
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

// @decomp va=0x141091ef0 symbol=WriteThread_141091EF0 status=cleaned name=WriteThread subsys=squirrel_vm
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
} // namespace src_m3
