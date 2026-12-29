// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <cstring>
#include <intrin.h>
#include <new>
#include "vscript/script_numeric.h"

// --- Merged from zq2e_write_node.cpp ---
namespace src_m0 {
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
        return (u64(index) << 16) | u64(item);

    item = Append(table->buckets[int(index)], entry);
    return (u64(index) << 16) | u64(item);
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

struct Node
{
    byte pad[0x10];
    Node* link;
    byte reserved[0x10];
    Object object;
};
}

// @decomp va=0x14108e0b0 symbol=WriteBase_14108E0B0 status=cleaned name=WriteBase subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteBase_14108E0B0(Node* node, char* image, char** output, int flags)
{
    *reinterpret_cast<int*>(image + 8) = 1;
    if (!node->link)
        return;
    unsigned handle = FindKey(reinterpret_cast<u64>(node->link));
    auto offset = reinterpret_cast<int*>(image + 0x10);
    if (handle != ~0u)
    {
        *offset = Lookup(handle);
        return;
    }

    *output += 8;
    char* dest = *output;
    *offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey(reinterpret_cast<u64>(node->link), int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, node->link, sizeof(Node));
    *output += sizeof(Node);
    Node* link = node->link;
    WriteBase_14108E0B0(link, dest, output, flags);
    WriteObject_1410925B0(&link->object, dest + 0x28, output, flags);
}
} // namespace src_m0

// --- Merged from zq2r_insert_buckets.cpp ---
namespace src_m1 {
// Insert empty Bucket lists before the requested index.

namespace
{
struct Bucket
{
    void* ptr;
    s64 capacity, grow;
    int count;
};
static_assert(sizeof(Bucket) == 32, "Bucket size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" void* Reallocate_140461330(void*, size_t);
extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Bucket* m_pMemory;       // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            nAllocationCount = nNewSize - 1;
            nAllocationCount -= nAllocationCount % nGrowSize;
            _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Bucket*)Reallocate_140461330(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Bucket*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                    // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

extern "C" TailVector<sizeof(Bucket)> g_Buckets_1660AB280;
}

// @decomp va=0x141098af0 symbol=InsertBuckets_141098AF0 status=cleaned name=InsertBuckets subsys=squirrel_vm
extern "C" int InsertBuckets_141098AF0(void*, int index, int n)
{
    auto* list = &g_Buckets_1660AB280;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(list->m_Memory.m_pMemory + (index + n), list->m_Memory.m_pMemory + index, remain * sizeof(Bucket));
    }
    for (int i = 0; i < n; ++i)
    {
        Bucket& rec = list->m_Memory.m_pMemory[index + i];
        rec.ptr = nullptr;
        rec.capacity = 0;
        rec.grow = 0;
        rec.count = 0;
    }
    return index;
}
} // namespace src_m1

// --- Merged from zqsp_shared.cpp ---
namespace src_m2 {
// Squirrel VM: constructs shared script VM state and initializes memory tracking.

namespace ScriptState
{
struct Allocator
{
    virtual void Unused() = 0;
    virtual byte* Alloc(size_t size) = 0;
};

extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" u64 BytesByContext_14D4F3900[];
extern "C" u64 TotalBytes_14D4F38F8;
extern "C" void* Clear_14119FFD0(void*, int, size_t);

struct Value
{
    u64 type;
    u64 data;
    FORCEINLINE void Reset()
    {
        type = 0x1000001;
        data = 0;
    }
};
template <int N>
struct ResetValues
{
    static FORCEINLINE void Run(Value* values)
    {
        ResetValues<N - 1>::Run(values);
        values[N - 1].Reset();
    }
};
template <>
struct ResetValues<0>
{
    static FORCEINLINE void Run(Value*) {}
};
template <int N>
FORCEINLINE void Reset(Value (&values)[N])
{
    ResetValues<N>::Run(values);
}
struct Storage
{
    int context;
    void* data;
    u64 size;
    FORCEINLINE void Init(int id)
    {
        context = id;
        data = nullptr;
        size = 0;
    }
};
struct Type
{
    int kind, reserved, tag;
};
extern "C" void InitMap_140B348F0(void*, int);
struct Map
{
    byte data[32];
    int context;
    FORCEINLINE void Init(int id)
    {
        context = id;
        InitMap_140B348F0(this, 4);
    }
};
struct Shared
{
    byte prefix[0x4008];
    byte* base;
    void* root;
    void* next;
    byte gap[8];
    Value initial;
    byte gap2[24];
    Map map;
    int pad;
    Value slots[2];
    bool flag;
    Value objects[2];
    Storage table;
    Value defaults[9];
    Storage entries;
    byte gap3[64];
    Value delegates[3];
    Storage list;
    byte* pool;
    u64 used;
    byte* arena;
    byte* cursor;
    byte* end;
    int count;
    void* owner;
    Value registry;
    void *head, *tail, *current;
    byte gap4[16];
    Value reference;
    byte gap5[16];
    Value cache[14];
    bool active;
    void *first, *last;
    void* links[4];
    bool busy;
    volatile bool enabled;
    byte gap6[38];
    Value handlers[5];
    void* parent;
    volatile int context;
    int reserved;
    int status;

    FORCEINLINE byte* Allocate(size_t bytes)
    {
        BytesByContext_14D4F3900[context] += bytes;
        if (!Memory_14D40B538)
            Memory_14D40B538 = GetAllocator_140462930();
        byte* data = Memory_14D40B538->Alloc(bytes);
        TotalBytes_14D4F38F8 += bytes;
        return data;
    }
};
static_assert(offsetof(Shared, context) == 0x4430, "Shared state layout");
extern "C" Type* Resolve_140B351F0(Shared*, Type*);
extern "C" void* InitRoot_140B354A0(Shared*, byte*, int, int, int, bool);
}
using namespace ScriptState;

// @decomp va=0x140b2eed0 symbol=ConstructSharedState status=cleaned name=ConstructSharedState subsys=particles
extern "C" DECOMP_NOINLINE Shared* ConstructSharedState(Shared* self, int context)
{
    self->initial.Reset();
    self->map.Init(context);
    Reset(self->slots);
    Reset(self->objects);
    self->table.Init(context);
    Reset(self->defaults);
    self->entries.Init(context);
    Reset(self->delegates);
    self->list.Init(context);
    self->registry.Reset();
    self->reference.Reset();
    Reset(self->cache);
    Reset(self->handlers);
    self->context = context;
    self->first = nullptr;
    self->last = nullptr;
    self->parent = nullptr;
    self->status = 0;
    self->flag = false;
    self->owner = nullptr;
    self->links[0] = nullptr;
    self->links[1] = nullptr;
    self->links[2] = nullptr;
    self->links[3] = nullptr;
    self->tail = nullptr;
    self->active = false;
    self->count = 0;
    self->head = nullptr;
    self->current = nullptr;
    self->enabled = false;

    self->pool = self->Allocate(0x40010);
    Clear_14119FFD0(self->pool, 0, 0x40010);
    self->used = 0;
    self->arena = self->Allocate(0x10000);
    self->cursor = self->arena;
    self->end = self->arena + 0x10000;

    Type type;
    auto registerType = [self, &type](int tag) {
        type.tag = tag;
        Resolve_140B351F0(self, &type);
    };
    type.kind = 0;
    registerType(0);
    registerType(0x4000000);
    registerType(0x1000001);
    registerType(0x5000002);
    registerType(0x5000004);
    registerType(0x1000008);
    registerType(0x40000);
    registerType(0x8000010);
    registerType(0x8000400);
    registerType(0xa000020);
    registerType(0x8000040);
    registerType(0xa000080);
    registerType(0x8000100);
    registerType(0x8000200);
    registerType(0x800);
    registerType(0x8001000);
    registerType(0x8002000);
    registerType(0x8080000);
    registerType(0x8004000);
    registerType(0xa008000);
    registerType(0xa400000);
    registerType(0x8010000);
    registerType(0x8100000);
    registerType(0x8200000);

    self->base = self->pool + 0x25970;
    self->root = InitRoot_140B354A0(self, self->base, 0, 0, 0, true);
    self->next = nullptr;
    return self;
}
} // namespace src_m2

// --- Merged from zqvm_append.cpp ---
namespace src_m3 {
// Squirrel VM: appends integer and entry items.

extern "C" void* SQ_Realloc(void*, u32, u32, s32);

namespace
{
template<class T>
struct SQVector
{
    s32 context;
    T* values;
    u32 count, capacity;

    FORCEINLINE T* append(const T& value)
    {
        if (capacity <= count)
        {
            u32 size = count * 2;
            size = size ? size : 4;
            values = static_cast<T*>(SQ_Realloc(values, capacity * sizeof(T), size * sizeof(T), context));
            capacity = size;
        }
        T* slot = &values[count++];
        *slot = value;
        return slot;
    }
};

struct Entry { void* fields[3]; };
}

// @decomp va=0x141083240 symbol=SQAppendInt status=cleaned name=SQAppendInt subsys=squirrel_vm
extern "C" int* SQAppendInt(SQVector<int>* list, const int& value)
{
    return list->append(value);
}

// @decomp va=0x1410a2990 symbol=SQAppendEntry status=cleaned name=SQAppendEntry subsys=squirrel_vm
extern "C" Entry* SQAppendEntry(SQVector<Entry>* list, const Entry& value)
{
    return list->append(value);
}
} // namespace src_m3

// --- Merged from zqvm_async.cpp ---
namespace src_m4 {
// Origin SDK: dispatches an asynchronous enumeration read request.

namespace
{
struct Handle
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual bool available() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual int error() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual bool ready() = 0;
    virtual int read(void*, size_t, size_t, size_t, size_t*) = 0;
};
extern "C" bool OriginValidate_1410AEE50(void*, Handle*);
extern "C" int g_EnumerationLine_1417100DC;
extern "C" int g_EnumerationLine_1417100E0;
constexpr const char* asyncMethod = "Origin::OriginSDK::ReadEnumeration";
extern "C" const char* OriginErrorText_1410E8530(int);
extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);
constexpr const char* source = R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originenumeration.cpp)";
constexpr const char* method = "Origin::OriginSDK::ReadEnumerationSync";
}

static FORCEINLINE int ReadSync(void* sdk, Handle* h, void* buffer, size_t size, size_t start, size_t count, size_t* result)
{
    if (!OriginValidate_1410AEE50(sdk, h))
        return OriginReport_1410E8560(0xa1000000, OriginErrorText_1410E8530(0xa1000000), source, g_EnumerationLine_1417100DC + 2, method);

    if (h->ready())
    {
        return OriginReport_1410E8560(h->read(buffer, size, start, count, result),
            OriginErrorText_1410E8530(h->read(buffer, size, start, count, result)),
            source, g_EnumerationLine_1417100DC + 10, method);
    }

    return OriginReport_1410E8560(h->error(), OriginErrorText_1410E8530(h->error()), source, g_EnumerationLine_1417100DC + 14, method);
}


// @decomp va=0x1410b2470 symbol=OriginReadEnumeration status=cleaned name=OriginReadEnumeration subsys=squirrel_vm
extern "C" int OriginReadEnumeration(void* sdk, Handle* h, void* buffer, size_t size, size_t start, size_t count, size_t* result)
{
    if (!OriginValidate_1410AEE50(sdk, h))
        return OriginReport_1410E8560(0xa1000000, OriginErrorText_1410E8530(0xa1000000), source, g_EnumerationLine_1417100E0 + 2, asyncMethod);

    if (h->available())
        return ReadSync(sdk, h, buffer, size, start, count, result);

    return OriginReport_1410E8560(1, OriginErrorText_1410E8530(1), source, g_EnumerationLine_1417100E0 + 12, asyncMethod);
}
} // namespace src_m4

// --- Merged from zqvm_binding.cpp ---
namespace src_m5 {
// Squirrel VM: writes binding metadata using the key table.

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
} // namespace src_m5

// --- Merged from zqvm_callback.cpp ---
namespace src_m6 {
// Invokes the Squirrel VM error handler closure or native callback unless already reporting.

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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x70];
    bool* reporting;
    u32 top;
    byte stackInfo[12];
    ObjectPtr* stack;
    byte gap[0x50];
    Object root, lastError, handler;

    FORCEINLINE void Push(const Object& object)
    {
        u32 slot = top++;
        stack[slot] = object;
    }
};

extern "C" __declspec(noalias) void ReportError_1410A0CD0(VM*, const Object&);
extern "C" bool CreateInstance_1410A0BD0(VM*, RefCounted*, ObjectPtr&, Object&);
extern "C" bool SQVM_CallNativeParamCountCheck(VM*, RefCounted*, int);
extern "C" bool CallNative_1410A11F0(VM*, RefCounted*, int, u32, ObjectPtr&, bool&, bool, int);
extern "C" bool Call_1410A2540(VM*, Object&, int, u32, ObjectPtr&, int, u32);
extern "C" bool Execute_14109D460(VM*, Object&, u32, int, u32, ObjectPtr&, int, int);
}

// @decomp va=0x1410a0e20 symbol=CallErrorHandler_1410A0E20 status=cleaned name=SQVM::CallErrorHandler subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void CallErrorHandler_1410A0E20(VM* vm, const Object& error)
{
    if (vm->reporting && *vm->reporting)
    {
        ReportError_1410A0CD0(vm, error);
        return;
    }
    Object& handler = vm->handler;
    if (handler.type == 0x01000001)
        return;

    struct Scratch
    {
        alignas(ObjectPtr) byte constructor[sizeof(ObjectPtr)];
        alignas(ObjectPtr) byte result[sizeof(ObjectPtr)];
        alignas(ObjectPtr) byte ignored[sizeof(ObjectPtr)];
    } scratch;

    ObjectPtr& result = *new (scratch.result) ObjectPtr;
    vm->Push(vm->root);
    vm->Push(error);
    u32 base;
    _addcarry_u32(0, vm->top, u32(-2), &base);
    if (handler.type != 0x01000001)
    {
        switch (handler.type)
        {
        case 0x08000100:
            Execute_14109D460(vm, handler, base, 2, base, result, 0, 0);
            break;
        case 0x08000200:
            if (SQVM_CallNativeParamCountCheck(vm, handler.ref, 2))
            {
                bool suspended;
                CallNative_1410A11F0(vm, handler.ref, 2, base, result, suspended, true, 0);
            }
            break;
        case 0x08004000:
        {
            ObjectPtr& constructor = *new (scratch.constructor) ObjectPtr;
            ObjectPtr& ignored = *new (scratch.ignored) ObjectPtr;
            CreateInstance_1410A0BD0(vm, handler.ref, result, constructor);
            if (constructor.type != 0x01000001)
            {
                vm->stack[base] = static_cast<const Object&>(result);
                if (constructor.type != 0x01000001)
                    Call_1410A2540(vm, constructor, 2, base, ignored, 0, constructor.type);
            }
            ignored.~ObjectPtr();
            constructor.~ObjectPtr();
            break;
        }
        }
    }

    for (size_t i = 0; i < 2; ++i)
    {
        u32 slot = vm->top - 1;
        vm->top = slot;
        vm->stack[slot].Null();
    }
    if (vm->reporting && *vm->reporting)
        ReportError_1410A0CD0(vm, error);
    result.~ObjectPtr();
}
} // namespace src_m6

// --- Merged from zqvm_clone.cpp ---
namespace src_m7 {
// Clones a Squirrel table, struct, array, or instance object into a new reference.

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

struct SharedState;
extern "C" RefCounted* CloneStruct_140B365A0(RefCounted*, SharedState*, int);
extern "C" RefCounted* CloneTable_140B36FF0(RefCounted*);

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(const Object& value) : Object(value)
    {
        if (type & 0x08000000)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ObjectPtr(RefCounted* src, SharedState* state, int flags) : Object{0x08200000, 0, nullptr}
    {
        ref = CloneStruct_140B365A0(src, state, flags);
        ++ref->refs;
    }

    FORCEINLINE explicit ObjectPtr(RefCounted* src) : Object{0x0a000020, 0, nullptr}
    {
        ref = CloneTable_140B36FF0(src);
        ++ref->refs;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Instance;
struct SharedState
{
    byte pad[0x4288];
    Instance* head;
    byte tail[0x4430 - 0x4290];
    int context;
};
struct VM { byte pad[0x60]; SharedState* shared; };
struct Class : RefCounted
{
    byte pad[0x30];
    RefCounted* members;
    byte more[24];
    u32 count;
    byte tail[0xcc - 0x64];
    int extra;
};
struct Instance
{
    void* methods;
    u32 refs;
    void* weak;
    int context;
    byte pad[12];
    Instance* next;
    Instance* previous;
    SharedState* shared;
    RefCounted* members;
    Class* type;
    void* data;
    void* hook;
    int bytes;
    Object values[1];
};
static_assert(sizeof(Instance) == 0x78, "instance size");

struct Array : RefCounted
{
    byte pad[0x28];
    SharedState* shared;
    byte storage[16];
    u32 count;
};

struct Heap;
struct Methods { void* unused; Instance* (*allocate)(Heap*, size_t); };
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* CreateGlobalMemAlloc();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* InstanceMethods_1415B6378[];
extern "C" void Miles_CopyValues_1410675E0(void*, const void*);
extern "C" Array* NewArray_140B1D460(SharedState*, int);

static FORCEINLINE RefCounted* CloneInstance(SharedState* state, Instance* source, Class*& type)
{
    int size = sizeof(Instance) + type->extra + (type->count ? type->count - 1 : 0) * sizeof(Object);
    size_t bytes = u32(size);
    Bytes_14D4F3900[state->context] += bytes;
    if (!Heap_14D40B538)
        Heap_14D40B538 = CreateGlobalMemAlloc();
    Instance* item = Heap_14D40B538->methods->allocate(Heap_14D40B538, bytes);
    Total_14D4F38F8 += bytes;

    item->context = state->context;
    item->methods = InstanceMethods_1415B6378;
    item->refs = 0;
    item->weak = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    new (item->values) ObjectPtr();
    item->bytes = size;
    item->type = type;
    u32 count = item->type->count;
    for (u32 i = 0; i < count; ++i)
        new (&item->values[i]) ObjectPtr(source->values[i]);
    item->data = nullptr;
    item->hook = nullptr;
    ++item->type->refs;
    item->members = item->type->members;
    ++item->type->members->refs;
    static_cast<volatile Instance*>(item)->next = nullptr;
    item->previous = nullptr;
    item->shared = state;
    item->next = state->head;
    if (state->head)
        state->head->previous = item;
    state->head = item;
    if (type->extra)
        item->data = reinterpret_cast<byte*>(item) + (size - type->extra);
    return reinterpret_cast<RefCounted*>(item);
}
}

// @decomp va=0x1410a1ec0 symbol=Clone_1410A1EC0 status=cleaned name=SQVM::Clone subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Clone_1410A1EC0(VM* vm, const Object& source, ObjectPtr& output)
{
    switch (int(source.type))
    {
    case 0x0a400000:
        if (!source.flags)
            return false;
        output = static_cast<const Object&>(ObjectPtr(source.ref, vm->shared, source.flags));
        break;
    case 0x0a008000:
    {
        Instance* instance = reinterpret_cast<Instance*>(source.ref);
        output = static_cast<const Object&>(ObjectPtr(CloneInstance(vm->shared, instance, instance->type), 0x0a008000));
        break;
    }
    case 0x0a000020:
        output = static_cast<const Object&>(ObjectPtr(source.ref));
        break;
    case 0x08200000:
        output = static_cast<const Object&>(ObjectPtr(source.ref, vm->shared, source.flags));
        break;
    case 0x08000040:
    {
        Array* old = static_cast<Array*>(source.ref);
        Array* copy = NewArray_140B1D460(old->shared, old->count);
        Miles_CopyValues_1410675E0(copy->storage, old->storage);
        output = static_cast<const Object&>(ObjectPtr(copy, 0x08000040));
        break;
    }
    default:
        return false;
    }
    return true;
}
} // namespace src_m7

// --- Merged from zqvm_concat.cpp ---
namespace src_m8 {
namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte state[0x1c];
    SharedState* owner;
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

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag, SharedState* owner) : Object{tag, 0, value}
    {
        value->owner = owner;
        ++ref->refs;
    }

    FORCEINLINE ObjectPtr& AssignString(const Object& obj)
    {
        ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct SharedState
{
    byte state[0x4048];
    void* strings;
    byte reserved[0x4430 - 0x4050];
    u32 context;
    byte pad[12];
    char* buffer;
    int capacity;
};
struct VM
{
    byte state[0x60];
    SharedState* shared;
};
struct String : RefCounted
{
    int length;
    byte metadata[12];
    char data[1];
};
extern "C" void ToString_14109AED0(VM*, const Object&, ObjectPtr&);
extern "C" char* SQ_Realloc(char*, int, int, u32);
extern "C" String* InternScriptString_140B34C60(void*, const char*, int);
}

// @decomp va=0x14109b490 symbol=Concat_14109B490 status=cleaned name=SQVM::StringCat subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Concat_14109B490(VM* vm, const Object& a, const Object& b, ObjectPtr& result)
{
    ObjectPtr left, right;
    ToString_14109AED0(vm, a, left);
    ToString_14109AED0(vm, b, right);
    int len1 = static_cast<String*>(left.ref)->length;
    int len2 = static_cast<String*>(right.ref)->length;
    int length = len1 + len2;
    int size = length + 1;
    SharedState* shared = vm->shared;
    if (size > 0 && shared->capacity < size)
    {
        int capacity = size + (size >> 1);
        shared->buffer = SQ_Realloc(shared->buffer, shared->capacity, capacity, shared->context);
        shared->capacity = capacity;
    }
    char* buffer = shared->buffer;
    memcpy(buffer, static_cast<String*>(left.ref)->data, len1);
    memcpy(buffer + len1, static_cast<String*>(right.ref)->data, len2);
    shared = vm->shared;
    String* text = InternScriptString_140B34C60(shared->strings, shared->buffer, length);
    result.AssignString(ObjectPtr(text, 0x08000010, shared));
    return true;
}
} // namespace src_m8

// --- Merged from zqvm_dispatch.cpp ---
namespace src_m9 {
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

    FORCEINLINE void Release()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(const Object& value) : Object(value)
    {
        if (type & 0x08000000)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr() { Release(); }
};

static DECOMP_NOINLINE const char* TypeName_140B2BD50(s32 nType)
{
    switch (nType)
    {
    case 0x00000000: return "var";
    case 0x00040000: return "vector";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x04000000: return "float or int";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "function";
    case 0x08000200: return "function";
    case 0x08000400: return "asset";
    case 0x08001000: return "thread";
    case 0x08002000: return "function";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x08080000: return "unimplemented function";
    case 0x08100000: return "structdef";
    case 0x08200000: return "struct instance";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x00000800: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return nullptr;
    }
}

struct CallInfo
{
    void* ip;
    byte reserved[8];
    ObjectPtr closure, generator;
    int traps, previousBase, previousTop, target, root;
    union { int varargs; s16 count; };
};

struct Instruction
{
    int op, source, target;
    u16 first, count;
};
struct VM
{
    byte pad[0x40];
    CallInfo* current;
    byte extra[12];
    u32 base;
    ObjectPtr* frame;
    byte reserved[0x28];
    ObjectPtr* stack;
    byte gap[0x20];
    ObjectPtr temporary;
    byte state[0x70];
    int nativeDepth;
    int suspended;
    int root;
    int unknown;
    int target;
    int traps;
    int varargs;
    int pending;
    ObjectPtr pendingResult;
};
extern "C" void SQVM_PopCallArgs(VM*, const s16*);
extern "C" __declspec(noalias) void SQValue_Assign(Object&, const Object&);
extern "C" __declspec(noalias) bool CreateInstance_1410A0BD0(VM*, RefCounted*, Object&, Object&);
extern "C" bool SQVM_CallNativeParamCountCheck(VM*, RefCounted*, int);
extern "C" __declspec(noalias) bool CallNative_1410A11F0(VM*, RefCounted*, int, int, ObjectPtr&, bool&, bool, int);
extern "C" byte StartCall_14109B8C0(VM*, RefCounted*, int, int, int, bool);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
}

// @decomp va=0x141099d10 symbol=CallOp_141099D10 status=cleaned name=SQVM::Call_Op subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CallOp_141099D10(VM* vm, Instruction* op, ObjectPtr& result, int* traps, bool tail)
{
    ObjectPtr& fn = vm->temporary;
    int target;
    int base;
    if (tail)
    {
        fn = static_cast<const Object&>(vm->frame[op->source]);
        if (fn.type == 0x08000100)
        {
            if (vm->current->count)
                SQVM_PopCallArgs(vm, &vm->current->count);
            for (int i = 0; i < op->count; ++i)
            {
                ObjectPtr* frame = vm->frame;
                const Object& arg = frame[op->first + i];
                ObjectPtr& output = frame[i];
                output = arg;
            }
            target = vm->current->target;
            base = vm->base;
        }
        else
        {
            tail = false;
            target = op->target;
            SQValue_Assign(fn, vm->frame[op->source]);
            base = vm->base + op->first;
        }
    }
    else
    {
        target = op->target;
        fn = static_cast<const Object&>(vm->frame[op->source]);
        base = vm->base + op->first;
    }

    for (;;)
    {
        ObjectPtr value(static_cast<const Object&>(fn));
        switch (value.type)
        {
        case 0x08000100:
            return StartCall_14109B8C0(vm, value.ref, target, op->count, base, tail);
        case 0x08000200:
        {
            if (!SQVM_CallNativeParamCountCheck(vm, value.ref, op->count))
                return false;
            bool suspended;
            if (!CallNative_1410A11F0(vm, value.ref, op->count, base, value, suspended, true, 1))
                return false;
            if (suspended || (vm->pending && vm->nativeDepth == 1))
            {
                vm->suspended = 1;
                vm->target = target;
                vm->root = vm->current->root;
                vm->traps = *traps;
                vm->varargs = vm->current->varargs;
                SQValue_Assign(result, vm->pending ? vm->pendingResult : value);
                vm->pending = 0;
                return true;
            }
            else if (target != -1)
                vm->frame[target] = static_cast<const Object&>(value);
            return true;
        }
        case 0x08004000:
        {
            Object instance{0x01000001, 0, nullptr};
            if (!CreateInstance_1410A0BD0(vm, value.ref, instance, fn))
            {
                instance.Release();
                goto failed;
            }
            vm->frame[target] = instance;
            target = -1;
            if (fn.type == 0x01000001)
            {
                instance.Release();
                return true;
            }
            // Re-enter dispatch with the constructor and the new receiver.
            vm->stack[base] = instance;
            instance.Release();
            break;
        }
        default:
            SQVM_RaiseError(vm, "attempt to call '%s'", TypeName_140B2BD50(value.type));
        failed:
            return false;
        }
    }
}
} // namespace src_m9

// --- Merged from zqvm_enum.cpp ---
namespace src_m10 {
// Origin SDK: synchronously reads an enumeration response.

namespace
{
struct Handle
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual int error() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual bool ready() = 0;
    virtual int read(void*, size_t, size_t, size_t, size_t*) = 0;
};
extern "C" bool OriginValidate_1410AEE50(void*, Handle*);
extern "C" int g_EnumerationLine_1417100DC;
extern "C" const char* OriginErrorText_1410E8530(int);
extern "C" int OriginReport_1410E8560(int, const char*, const char*, int, const char*);
constexpr const char* source = R"(c:\depot\r5dev\thirdparty\origin-10.6.2.7\src\impl\originenumeration.cpp)";
constexpr const char* method = "Origin::OriginSDK::ReadEnumerationSync";
}

// @decomp va=0x1410b2610 symbol=OriginReadEnumerationSync status=cleaned name=OriginReadEnumerationSync subsys=squirrel_vm
extern "C" int OriginReadEnumerationSync(void* sdk, Handle* h, void* buffer, size_t size, size_t start, size_t count, size_t* result)
{
    if (!OriginValidate_1410AEE50(sdk, h))
        return OriginReport_1410E8560(0xa1000000, OriginErrorText_1410E8530(0xa1000000), source, g_EnumerationLine_1417100DC + 2, method);

    if (h->ready())
    {
        return OriginReport_1410E8560(h->read(buffer, size, start, count, result),
            OriginErrorText_1410E8530(h->read(buffer, size, start, count, result)),
            source, g_EnumerationLine_1417100DC + 10, method);
    }

    return OriginReport_1410E8560(h->error(), OriginErrorText_1410E8530(h->error()), source, g_EnumerationLine_1417100DC + 14, method);
}
} // namespace src_m10

// --- Merged from zqvm_format.cpp ---
namespace src_m11 {
namespace
{
struct Value
{
    u32 type, flags;
    union { int integer; float number; const char* string; };
};
struct Shared
{
    byte pad[0x4430];
    int context;
    byte gap[12];
    char* scratch;
    int capacity;
};
struct VM
{
    byte pad[0x54];
    u32 base;
    Value* frame;
    Shared* shared;
    byte gap[16];
    u32 top;
    byte gap2[12];
    Value* stack;
};
extern "C" int Miles_GetStackValueSize_141063A80(VM*, int);
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" int Miles_ParseFormat_14105F7A0(VM*, char*, const char*, int, int*);
extern "C" int FormatText_1401DBD00(char*, const char*, ...);
extern "C" void* SQ_Realloc(void*, u32, u32, int);
extern "C" __declspec(noalias) bool GetTypedValue_141061510(VM*, int, u32, Value**);

static FORCEINLINE char* Scratch(Shared* s, int size)
{
    if (size > 0 && s->capacity < size)
    {
        int capacity = size + (size >> 1);
        s->scratch = static_cast<char*>(SQ_Realloc(s->scratch, s->capacity, capacity, s->context));
        s->capacity = capacity;
    }
    return s->scratch;
}
static FORCEINLINE const Value& Get(VM* vm, int index)
{
    return index >= 0 ? vm->frame[index - 1] : vm->stack[vm->top + index];
}
}

// @decomp va=0x14105f950 symbol=Format_14105F950 status=cleaned name=sqstd_format subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int Format_14105F950(VM* vm, int size, int newline, int* length, char** result)
{
    const char* text = vm->frame[1].string + 0x40;
    size = Miles_GetStackValueSize_141063A80(vm, 2) + 3;
    char* dest = Scratch(vm->shared, size);
    int i = 0;
    int out = 0;
    int width;
    _ReadWriteBarrier();
    width = 0;
    int arg = 3;

    // The string lookup finishes before the new scratch size is needed.
    union ScratchSlot { Value* value; int size; };
    int integer;
    float number;
    const char* string;

    while (text[i])
    {
        if (text[i] != '%')
        {
            dest[out++] = text[i++];
            continue;
        }
        if (text[i + 1] == '%')
        {
            dest[out++] = '%';
            i += 2;
            continue;
        }
        if (arg > int(vm->top - vm->base))
            return Miles_RaiseError_1410651E0(vm, "not enough parameters for the given format string");
        char fmt[24];
        i = Miles_ParseFormat_14105F7A0(vm, fmt, text, i + 1, &width);
        if (i < 0)
            return -1;
        ScratchSlot slot;
        int type, extra;
        switch (text[i])
        {
        case 's':
        {
            slot.value = nullptr;
            if (!GetTypedValue_141061510(vm, arg, 0x08000010, &slot.value))
                return Miles_RaiseError_1410651E0(vm, "string expected for the specified format");
            string = slot.value->string + 0x40;
            extra = Miles_GetStackValueSize_141063A80(vm, arg) + 1 + width;
            type = 's';
            break;
        }
        case 'c': case 'd': case 'i': case 'o': case 'u': case 'x': case 'X':
        {
            const Value& value = Get(vm, arg);
            if (!(value.type & 0x04000000))
                return Miles_RaiseError_1410651E0(vm, "integer expected for the specified format");
            integer = value.type == 0x05000004 ? int(value.number) : value.integer;
            type = 'i';
            extra = 101 + width;
            break;
        }
        case 'f': case 'g': case 'e': case 'G': case 'E':
        {
            const Value& value = Get(vm, arg);
            if (!(value.type & 0x04000000))
                return Miles_RaiseError_1410651E0(vm, "float expected for the specified format");
            number = value.type == 0x05000002 ? float(value.integer) : value.number;
            type = 'f';
            extra = 101 + width;
            break;
        }
        default:
            return Miles_RaiseError_1410651E0(vm, "invalid format");
        }
        ++i;
        size += extra + 1;
        slot.size = size;
        dest = Scratch(vm->shared, slot.size);
        switch (type)
        {
        case 's': out += FormatText_1401DBD00(dest + out, fmt, string); break;
        case 'i': out += FormatText_1401DBD00(dest + out, fmt, integer); break;
        case 'f': out += FormatText_1401DBD00(dest + out, fmt, number); break;
        }
        size = slot.size;
        ++arg;
    }
    if (newline && (!out || dest[out - 1] != '\n'))
        dest[out++] = '\n';
    *length = out;
    dest[out] = 0;
    *result = dest;
    return 0;
}
} // namespace src_m11

// --- Merged from zqvm_handle_error.cpp ---
namespace src_m12 {
// Preserves the active Squirrel VM error, unwinds call frames, and dispatches error handling.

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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct CallInfo
{
    void* ip;
    byte reserved[8];
    Object closure, generator;
    int traps, previousBase, previousTop, target, root;
    s16 varargs, first;
};
struct Trap
{
    unsigned base;
    int top;
    void* ip;
    int target;
};

struct VM
{
    byte reserved[0x40];
    CallInfo* current;
    CallInfo* calls;
    int depth;
    unsigned base;
    Object* frame;
    byte state[24];
    int top;
    byte stackInfo[12];
    Object* stack;
    byte storage[16];
    Object* vargs;
    unsigned count;
    byte gap[0x40];
    Object lastError;
    byte data[24];
    Trap* traps;
    unsigned trapCount;

    FORCEINLINE void Pop()
    {
        --depth;
        current->closure.Null();
        current->generator.Null();
        current = depth ? &calls[depth - 1] : nullptr;
    }
};

extern "C" void SQVM_PopCallArgs(VM*, const s16*);
extern "C" void SQVM_PopToTop(VM*, int);
extern "C" void CallErrorHandler_1410A0E20(VM*, const Object&);

struct Holder
{
    u32 type;
    RefCounted* ref;
    FORCEINLINE ~Holder()
    {
        if ((type & 0x08000000) && --ref->refs == 0)
            ref->Release();
    }
};

static FORCEINLINE void Assign(Object& dest, const Object& source, const Holder& holder)
{
    if (holder.type & 0x08000000)
        ++holder.ref->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.ref;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
}
}

// @decomp va=0x1410a0830 symbol=HandleError_1410A0830 status=cleaned name=SQVM::HandleError subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool HandleError_1410A0830(VM* vm, int* active, int raise)
{
    // Keep the original error alive while the VM unwinds frames.
    __m128 value = _mm_loadu_ps(reinterpret_cast<const float*>(&vm->lastError));
    Object saved;
    _mm_storeu_ps(reinterpret_cast<float*>(&saved), value);
    _WriteBarrier();
    Object error;
    _mm_storeu_ps(reinterpret_cast<float*>(&error), value);
    Holder holder{u32(_mm_cvtsi128_si32(_mm_castps_si128(value))), static_cast<volatile Object&>(error).ref};
    if (holder.type & 0x08000000)
        ++holder.ref->refs;
    u32 tag;
    _addcarry_u32(0, holder.type, 0, &tag);
    holder.type = tag;

    int top = vm->top;
    int popped = 0;
    if (vm->current)
    {
        if (*active)
        {
            do
            {
                _ReadBarrier();
                CallInfo* call = vm->current;
                if (call->traps > 0)
                {
                    Trap& trap = vm->traps[vm->trapCount - 1];
                    call->ip = trap.ip;
                    vm->top = trap.top;
                    vm->base = trap.base;
                    vm->frame = vm->stack + vm->base;
                    Assign(vm->frame[trap.target], saved, holder);
                    --vm->trapCount;
                    CallInfo* ci = vm->current;
                    --*active;
                    --ci->traps;
                    if (top >= vm->top)
                        SQVM_PopToTop(vm, top);
                    return true;
                }
                if (call->closure.type == 0x08000200 && popped)
                    break;
                for (int i = 0; i < call->varargs; ++i)
                {
                    Object& arg = vm->vargs[--vm->count];
                    if ((arg.type & 0x08000000) && --arg.ref->refs == 0)
                        arg.ref->Release();
                }
                --vm->depth;
                vm->current->closure.Null();
                vm->current->generator.Null();
                CallInfo* next = vm->depth ? &vm->calls[vm->depth - 1] : nullptr;
                ++popped;
                vm->current = next;
            } while ((_ReadBarrier(), vm->depth));
        }
        else if (raise)
            CallErrorHandler_1410A0E20(vm, error);

        CallInfo* current = vm->current;
        if (current)
        {
            do
            {
                int root = current->root;
                vm->base -= current->previousBase;
                vm->frame = vm->stack + vm->base;
                vm->top = vm->base + current->previousTop;
                SQVM_PopCallArgs(vm, &current->varargs);
                vm->Pop();
                current = vm->current;
                if (current && current->closure.type == 0x08000200)
                    break;
                if (root)
                    break;
            } while ((_ReadBarrier(), vm->depth));
        }
        if (top >= vm->top)
            SQVM_PopToTop(vm, top);
        value = _mm_loadu_ps(reinterpret_cast<const float*>(&saved));
    }
    Assign(vm->lastError, *reinterpret_cast<const Object*>(&value), holder);
    return false;
}
} // namespace src_m12

// --- Merged from zqvm_keywords.cpp ---
namespace src_m13 {
// Squirrel VM: SQLexer initialization and keyword table registration.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++obj->refs;
    }

    FORCEINLINE explicit ObjectPtr(int n)
    {
        raw = 0;
        integer = n;
        type = 0x5000002;
        flags = 0;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct SharedState
{
    byte reserved[0x4048];
    void* strings;
    byte storage[0x4240 - 0x4050];
    ObjectPtr keywords;
    byte compiler[0x4430 - 0x4250];
    int context;
};

struct Lexer
{
    void* reserved;
    RefCounted* keywords;
    byte state[0x28];
    void (*read)();
    void* stream;
    void (*next)();
    byte bufferInfo[0x18];
    SharedState* shared;
    byte callbacks[0x18];
    void (*error)();
    void* user;
    byte buffer[0x19c - 0x98];
    int offset;
};

extern "C" void Error_141068FA0();
extern "C" void Read_141065FC0();
extern "C" void ReadNext_141065FD0();
extern "C" RefCounted* SQTable_AllocB1d3(SharedState*, int, int);
extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
extern "C" void Insert_140B37490(RefCounted*, const Object&, const Object&);

static FORCEINLINE void InitKeywords(Lexer* lexer, SharedState* shared)
{
    auto table = SQTable_AllocB1d3(shared, 83, shared->context);
    lexer->keywords = table;
    const __m128i bits = _mm_cvtsi64_si128(reinterpret_cast<u64>(table));
    shared->keywords = ObjectPtr(reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(bits)), 0x0a000020);
}

static FORCEINLINE void Add(Lexer* __restrict lexer, SharedState* shared, const char* name, int token)
{
    RefCounted* string = Intern_140B34C60(shared->strings, name, -1);
    string->owner = shared;
    ObjectPtr key(string, 0x08000010);
    ObjectPtr value(token);
    Insert_140B37490(lexer->keywords, key, value);
}
}

// @decomp va=0x141088610 symbol=InitLexer_141088610 status=cleaned name=SQLexer::Init subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void InitLexer_141088610(Lexer* lexer, SharedState* shared, void*, void*, void*, void* user)
{
    lexer->shared = shared;
    lexer->error = Error_141068FA0;
    lexer->user = user;
    lexer->offset = 0;
    InitKeywords(lexer, shared);

    Add(lexer, shared, "while", 0x112);
    Add(lexer, shared, "do", 0x115);
    Add(lexer, shared, "if", 0x110);
    Add(lexer, shared, "else", 0x111);
    Add(lexer, shared, "break", 0x113);
    Add(lexer, shared, "continue", 0x123);
    Add(lexer, shared, "return", 0x11e);
    Add(lexer, shared, "null", 0x116);
    Add(lexer, shared, "function", 0x11d);
    Add(lexer, shared, "local", 0x11b);
    Add(lexer, shared, "for", 0x114);
    Add(lexer, shared, "foreach", 0x117);
    Add(lexer, shared, "in", 0x118);
    Add(lexer, shared, "typeof", 0x11f);
    Add(lexer, shared, "delegate", 0x106);
    Add(lexer, shared, "delete", 0x107);
    Add(lexer, shared, "try", 0x125);
    Add(lexer, shared, "catch", 0x126);
    Add(lexer, shared, "throw", 0x127);
    Add(lexer, shared, "clone", 0x11c);
    Add(lexer, shared, "switch", 0x10c);
    Add(lexer, shared, "case", 0x12c);
    Add(lexer, shared, "default", 0x12d);
    Add(lexer, shared, "this", 0x12e);
    Add(lexer, shared, "parent", 0x131);
    Add(lexer, shared, "class", 0x133);
    Add(lexer, shared, "extends", 0x134);
    Add(lexer, shared, "constructor", 0x136);
    Add(lexer, shared, "instanceof", 0x137);
    Add(lexer, shared, "vargc", 0x139);
    Add(lexer, shared, "vargv", 0x13a);
    Add(lexer, shared, "true", 0x13b);
    Add(lexer, shared, "false", 0x13c);
    Add(lexer, shared, "static", 0x142);
    Add(lexer, shared, "enum", 0x143);
    Add(lexer, shared, "const", 0x144);
    Add(lexer, shared, "thread", 0x145);
    Add(lexer, shared, "waitthread", 0x146);
    Add(lexer, shared, "waitthreadsolo", 0x147);
    Add(lexer, shared, "wait", 0x148);
    Add(lexer, shared, "delaythread", 0x149);
    Add(lexer, shared, "Assert", 0x14a);
    Add(lexer, shared, "Vector", 0x14b);
    Add(lexer, shared, "Normalize", 0x14c);
    Add(lexer, shared, "Norm", 0x14d);
    Add(lexer, shared, "Dot", 0x14e);
    Add(lexer, shared, "Cross", 0x151);
    Add(lexer, shared, "Length", 0x154);
    Add(lexer, shared, "LengthSqr", 0x155);
    Add(lexer, shared, "Length2D", 0x156);
    Add(lexer, shared, "Length2DSqr", 0x157);
    Add(lexer, shared, "DotProduct", 0x14f);
    Add(lexer, shared, "DotProduct2D", 0x150);
    Add(lexer, shared, "CrossProduct", 0x152);
    Add(lexer, shared, "CrossProduct2D", 0x153);
    Add(lexer, shared, "Distance", 0x158);
    Add(lexer, shared, "DistanceSqr", 0x159);
    Add(lexer, shared, "Distance2D", 0x15a);
    Add(lexer, shared, "Distance2DSqr", 0x15b);
    Add(lexer, shared, "kv", 0x15c);
    Add(lexer, shared, "nv", 0x15d);
    Add(lexer, shared, "ui", 0x15e);
    Add(lexer, shared, "global", 0x15f);
    Add(lexer, shared, "globalize_all_functions", 0x165);
    Add(lexer, shared, "struct", 0x166);
    Add(lexer, shared, "int", 0x167);
    Add(lexer, shared, "float", 0x168);
    Add(lexer, shared, "bool", 0x169);
    Add(lexer, shared, "string", 0x16a);
    Add(lexer, shared, "asset", 0x176);
    Add(lexer, shared, "vector", 0x16b);
    Add(lexer, shared, "var", 0x16c);
    Add(lexer, shared, "table", 0x16d);
    Add(lexer, shared, "array", 0x16e);
    Add(lexer, shared, "void", 0x16f);
    Add(lexer, shared, "entity", 0x170);
    Add(lexer, shared, "expect", 0x171);
    Add(lexer, shared, "unreachable", 0x172);
    Add(lexer, shared, "functionref", 0x173);
    Add(lexer, shared, "typedef", 0x174);
    Add(lexer, shared, "ornull", 0x175);
    Add(lexer, shared, "untyped", 0x178);
    Add(lexer, shared, "hashof", 0x179);

    lexer->read = Read_141065FC0;
    lexer->next = ReadNext_141065FD0;
}
} // namespace src_m13

// --- Merged from zqvm_line.cpp ---
namespace src_m14 {
// Squirrel VM: appends source line info records during compilation.

namespace
{
struct LineInfo
{
    int line;
    int instruction;
};
struct FuncState
{
    byte reserved[0x4408];
    int instruction;
    byte reserved2[0x8c];
    int context;
    LineInfo* lines;
    unsigned count, capacity;
    byte reserved3[0x50];
    int lastLine;
};
extern "C" void* SQ_Realloc(void*, unsigned, unsigned, int);
}

// @decomp va=0x141086570 symbol=AddLineInfo_141086570 status=cleaned name=AddLineInfo subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AddLineInfo_141086570(FuncState* state, int line, bool force)
{
    if (state->lastLine != line || force)
    {
        LineInfo info = {line, state->instruction};
        if (state->capacity <= state->count)
        {
            unsigned capacity = state->count * 2;
            capacity = capacity ? capacity : 4;
            state->lines = static_cast<LineInfo*>(SQ_Realloc(state->lines, state->capacity * 8, capacity * 8, state->context));
            state->capacity = capacity;
        }
        LineInfo* dest = reinterpret_cast<LineInfo*>(
            _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&state->lines[state->count++]))));
        *dest = info;
        state->lastLine = line;
    }
}
} // namespace src_m14

// --- Merged from zqvm_loadstring.cpp ---
namespace src_m15 {
// Squirrel VM: loads a string constant onto the VM stack.

using namespace ScriptNumeric;

struct StringRef : RefCounted
{
    byte pad[24];
    SharedState* state;
};
extern "C" const char* SQ_IdType2NameS1(int);
extern "C" StringRef* SQIntern_140B34C60(void*, const char*, int);

// @decomp va=0x14109b630 symbol=SQLoadString status=cleaned name=SQLoadString subsys=squirrel_vm
extern "C" void SQLoadString(VM* vm, int* index, Value* dst)
{
    SharedState* shared = vm->shared;
    const char* text = SQ_IdType2NameS1(*index);
    void* table;
    std::memcpy(&table, shared->pad + 0x4048, sizeof(table));
    StringRef* ref = SQIntern_140B34C60(table,
        reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(text)))), -1);
    Value result;
    result.tag = 0x08000010;
    result.object = ref;
    ref->state = shared;
    _addcarry_u32(0, ref->refs, 2, &ref->refs);
    ReplaceSlot(*dst, result);
    if (--ref->refs == 0)
        ref->Release();
}
} // namespace src_m15

// --- Merged from zqvm_native.cpp ---
namespace src_m16 {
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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

static DECOMP_NOINLINE const char* TypeName_140B2BD50(s32 nType)
{
    switch (nType)
    {
    case 0x00000000: return "var";
    case 0x00040000: return "vector";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x04000000: return "float or int";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "function";
    case 0x08000200: return "function";
    case 0x08000400: return "asset";
    case 0x08001000: return "thread";
    case 0x08002000: return "function";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x08080000: return "unimplemented function";
    case 0x08100000: return "structdef";
    case 0x08200000: return "struct instance";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x00000800: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return nullptr;
    }
}

struct CallInfo
{
    void* ip;
    byte reserved[8];
    ObjectPtr closure, generator;
    int traps, previousBase, previousTop, target, root;
    s16 varargs, first;
};

struct VM;
struct Type
{
    u64 tag;
    s16* args;
};
struct Native : RefCounted
{
    byte reserved[0x30];
    bool dynamic;
    byte field[0xf];
    u32* masks;
    int maskCount;
    byte gap[12];
    Object* captured;
    int captureCount;
    int (*invoke)(VM*);
    Object name;
    Type* signature;
};

struct VM
{
    byte reserved[0x40];
    CallInfo* current;
    CallInfo* calls;
    int depth;
    u32 base;
    ObjectPtr* frame;
    byte state[24];
    int top;
    int pad, context;
    ObjectPtr* stack;
    int size;
    byte storage[0x2c];
    int capacity;
    byte gap[0x2c];
    ObjectPtr lastError;
    byte data[0x30];
    int nativeDepth;

    FORCEINLINE void Leave(u32 oldBase, int oldTop)
    {
        base = oldBase;
        top = oldTop;
        frame = stack + oldBase;
        --depth;
        current->closure.Null();
        current->generator.Null();
        current = depth ? &calls[depth - 1] : nullptr;
    }
};
extern "C" void SQ_GrowNodeTable_S5(VM*);
extern "C" void SQVec_ResizeGS(void*, int, const Object&);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
extern "C" const char* TypeName_140B2D120(Type*);

static FORCEINLINE bool CheckArgs(VM* vm, Native* fn, int count, int base)
{
    if (!fn->dynamic)
    {
        const char* name = fn->name.ref ? reinterpret_cast<const char*>(fn->name.ref) + 0x40 : "unknown";
        SQVM_RaiseError(vm, "Cannot call \"%s\" without compile-time type checking; ensure the type of the function and the type of the object it is called on are known", name);
        return false;
    }
    if (fn->maskCount)
    {
        int n = count < fn->maskCount ? count : fn->maskCount;
        int i = 0;
        if (n <= 0)
            return true;
        const u32* mask = fn->masks;
        const ObjectPtr* value = vm->stack + base;
        for (; i < n; ++i, ++value, ++mask)
        {
            u32 type = value->type;
            if ((*mask & type) != type)
            {
                const char* expected = TypeName_140B2D120(fn->signature + fn->signature->args[i + 3]);
                SQVM_RaiseError(vm, "parameter %d has invalid type \"%s\"; expected \"%s\"", i, TypeName_140B2BD50(vm->stack[base + i].type), expected);
                return false;
            }
        }
    }
    return true;
}
}

// @decomp va=0x1410a11f0 symbol=CallNative_1410A11F0 status=cleaned name=SQVM::CallNative subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CallNative_1410A11F0(VM* vm, Native* fn, int count, int base,
    ObjectPtr& result, bool& __restrict suspended, bool check, int mode)
{
    if (check && !CheckArgs(vm, fn, count, base))
        return false;
    if (++vm->nativeDepth > 100 && (mode || vm->nativeDepth > 110))
    {
        --vm->nativeDepth;
        SQVM_RaiseError(vm, "Native stack overflow");
        return false;
    }
    if (vm->top + 10 > vm->size)
    {
        SQVec_ResizeGS(&vm->context, vm->size + 20, Object{0x01000001, 0, nullptr});
        vm->frame = vm->stack + vm->base;
    }

    u32 oldBase = vm->base;
    int oldTop = vm->top;
    vm->top = count + base;
    if (vm->depth == vm->capacity)
        SQ_GrowNodeTable_S5(vm);
    vm->current = &vm->calls[vm->depth++];
    {
        Object closure{0x08000200, 0, fn};
        ++fn->refs;
        vm->current->closure = closure;
        if (--fn->refs == 0)
            fn->Release();
    }
    vm->current->generator.Null();
    vm->current->traps = 0;
    vm->current->previousBase = base - vm->base;
    vm->current->previousTop = oldTop - oldBase;
    vm->frame = vm->stack + u32(base);
    vm->base = base;

    int captured = fn->captureCount;
    if (captured > 0)
    {
        size_t offset = 0;
        size_t remaining = u32(captured);
        do
        {
            const Object& arg = *reinterpret_cast<Object*>(reinterpret_cast<byte*>(fn->captured) + offset);
            u32 index = vm->top++;
            vm->stack[index] = arg;
            offset += sizeof(Object);
        } while (--remaining);
    }

    int status = fn->invoke(vm);
    bool* output = &suspended;
    --vm->nativeDepth;
    *output = false;
    if (!status)
        result.Null();
    else
    {
        if (status < 0)
        {
            if (status == -666)
                suspended = true;
            else
            {
                vm->Leave(oldBase, oldTop);
                vm->lastError = static_cast<const Object&>(vm->lastError);
                return false;
            }
        }
        result = static_cast<const Object&>((vm->stack + vm->top)[-1]);
        (vm->stack + vm->top)[-1].Null();
    }
    vm->Leave(oldBase, oldTop);
    return true;
}
} // namespace src_m16

// --- Merged from zqvm_pop.cpp ---
namespace src_m17 {
using namespace ScriptNumeric;

static FORCEINLINE void PopOne(VM* vm)
{
    // Clear the object pointer before releasing its previous owner.
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    u32 top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[top];
    u32 flags = slot.type & 0x08000000;
    slot.tag = 0x01000001;
    if (flags)
    {
        RefCounted* old = slot.object;
        slot.object = reinterpret_cast<RefCounted*>(zero);
        --old->refs;
        if (!old->refs)
            old->Release();
    }
    else
        slot.object = reinterpret_cast<RefCounted*>(zero);
}

// @decomp va=0x1410a2700 symbol=sq_endconsttable status=cleaned name=sq_endconsttable subsys=squirrel_vm
extern "C" void sq_endconsttable(VM* vm)
{
    PopOne(vm);
}
} // namespace src_m17

// --- Merged from zqvm_popmany.cpp ---
namespace src_m18 {
// Squirrel VM: pops multiple slots from the VM stack.

using namespace ScriptNumeric;

static FORCEINLINE void PopOne(VM* vm)
{
    u32 top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[top];
    u32 flags = slot.type & 0x08000000;
    slot.tag = 0x01000001;
    if (flags)
    {
        RefCounted* old = slot.object;
        slot.object = nullptr;
        --old->refs;
        if (!old->refs)
            old->Release();
    }
    else
        slot.object = nullptr;
}

// @decomp va=0x1410a2750 symbol=SQPopMany status=cleaned name=SQPopMany subsys=squirrel_vm
extern "C" void SQPopMany(VM* vm, int count)
{
    u32 n;
    _addcarry_u32(0, count, 0, &n);
    for (int i = 0; i < static_cast<int>(n); ++i)
        PopOne(vm);
}
} // namespace src_m18

// --- Merged from zqvm_proto.cpp ---
namespace src_m19 {
// Squirrel VM: restores serialized function prototype metadata and native bindings.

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


struct Type
{
    u64 key;
    void* data;
};
union TypeRef
{
    int index;
    Type* ptr;
};
struct Parameter
{
    Object name;
    TypeRef type;
    byte info[16];
};
struct Local
{
    u64 info;
    Object name;
    Object value;
    TypeRef type;
};
struct Proto;
struct State
{
    byte pad[0x4208];
    Type* types;
    byte reserved[0x78];
    Proto* first;
};
template<class T>
struct Array
{
    int count;
    T* data;
};
struct Proto
{
    void* methods;
    u32 refs;
    byte info[28];
    Proto* next;
    Proto* prev;
    State* owner;
    Proto* self;
    Object sourceName;
    Object name;
    TypeRef returnType;
    Object description;
    byte header[12];
    int parameterCount;
    Parameter* parameters;
    byte code[16];
    Array<Object> literals;
    Array<Object> outerValues;
    Array<Object> functions;
    Array<TypeRef> types;
    Array<Local> locals;
    Array<Object> defaults;
    Array<u64> nativeRefs;
};
struct Native
{
    u64 id;
    u64 value;
};
extern "C" State* g_State_1660AB2E8;
extern "C" void* g_ProtoMethods_14241D5F8;
extern "C" Native g_Natives_169689A60[];
extern "C" void RestoreBase_141094030(Proto*, Proto*, const Object**, int);
extern "C" void RestoreObject_141097690(Object*, const Object*, const Object**, int);
extern "C" void SQFunctionProto_LinkPointers(Proto*);

static FORCEINLINE Type* ResolveType(TypeRef value)
{
    return g_State_1660AB2E8->types + value.index;
}
static FORCEINLINE u64 ResolveNative(u64 id)
{
    if (!id)
        return 0;
    u32 slot = u32(id) & 8191;
    u32 idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot));
    if (g_Natives_169689A60[slot].id != id)
    {
        u32 key;
        _addcarry_u32(0, u32(id), 0, &key);
        do
        {
            slot = u32(++key) & 8191;
            _addcarry_u32(0, slot, 0, &idx);
        } while (g_Natives_169689A60[slot].id != id);
    }
    return g_Natives_169689A60[idx].value;
}
}

// @decomp va=0x141094a00 symbol=RestoreProto_141094A00 status=cleaned name=RestoreProto subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreProto_141094A00(Proto* proto, Proto* source, const Object** cursor, int context)
{
    RestoreBase_141094030(proto, source, cursor, context);
    proto->methods = g_ProtoMethods_14241D5F8;
    proto->next = nullptr;
    proto->prev = nullptr;
    proto->owner = g_State_1660AB2E8;
    State* state = g_State_1660AB2E8;
    proto->next = state->first;
    if (state->first)
        state->first->prev = proto;
    state->first = proto;
    RestoreObject_141097690(&proto->sourceName, &source->sourceName, cursor, context);
    RestoreObject_141097690(&proto->name, &source->name, cursor, context);
    proto->returnType.ptr = ResolveType(source->returnType);
    RestoreObject_141097690(&proto->description, &source->description, cursor, context);
    proto->self = proto;
    SQFunctionProto_LinkPointers(source);
    SQFunctionProto_LinkPointers(proto);

    for (int i = 0; i < source->parameterCount; ++i)
    {
        Parameter& src = source->parameters[i];
        Parameter& param = proto->parameters[i];
        RestoreObject_141097690(&param.name, &src.name, cursor, context);
        param.type.ptr = ResolveType(src.type);
    }
    for (int i = 0; i < source->literals.count; ++i)
        RestoreObject_141097690(proto->literals.data + i, source->literals.data + i, cursor, context);
    for (int i = 0; i < source->outerValues.count; ++i)
        RestoreObject_141097690(proto->outerValues.data + i, source->outerValues.data + i, cursor, context);
    for (int i = 0; i < source->functions.count; ++i)
        RestoreObject_141097690(proto->functions.data + i, source->functions.data + i, cursor, context);
    for (int i = 0; i < source->locals.count; ++i)
    {
        Local& src = source->locals.data[i];
        Local& local = proto->locals.data[i];
        RestoreObject_141097690(&local.name, &src.name, cursor, context);
        RestoreObject_141097690(&local.value, &src.value, cursor, context);
        local.type.ptr = ResolveType(src.type);
    }
    for (int i = 0; i < source->defaults.count; ++i)
        RestoreObject_141097690(proto->defaults.data + i, source->defaults.data + i, cursor, context);
    for (int i = 0; i < source->types.count; ++i)
        proto->types.data[i].ptr = ResolveType(source->types.data[i]);
    for (int i = 0; i < source->nativeRefs.count; ++i)
    {
        u64& value = proto->nativeRefs.data[i];
        u64 id = source->nativeRefs.data[i];
        if ((id & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
            value = ResolveNative(id);
    }
    --proto->refs;
}
} // namespace src_m19

// --- Merged from zqvm_register_class.cpp ---
namespace src_m20 {
// Registers a Squirrel class descriptor and its parent chain in the script VM registry.

namespace
{
struct RefCounted
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Value
{
    union { u64 tag; struct { u32 type, flags; }; };
    RefCounted* object;
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
    u8 reserved[0x10];
    u32 top;
    u8 gap[0xc];
    Value* stack;
};

static_assert(sizeof(Value) == 16, "Squirrel stack slot size");

static FORCEINLINE void ReplaceSlot(Value& slot, const Value& result)
{
    if (slot.type & 0x08000000)
    {
        RefCounted* old = slot.object;
        slot = result;
        // Add -1 modulo 2^32 to decrement the reference count.
        _addcarry_u32(0, old->refs, 0xffffffffu, &old->refs);
        if (!old->refs)
            old->Release();
    }
    else
    {
        slot = result;
    }
}

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty = nullptr;
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.type = 0x01000001;
    slot.flags = 0;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushKey(VM* vm, const Value& key, Value& source)
{
    source = key;
    Value original = source;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = original;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = original;
    if (ref && --object->refs == 0)
        object->Release();
}

struct Entry { byte data[0x68]; };
struct Description
{
    byte pad[0x18];
    Description* parent;
    Entry* methods;
    byte gap[0x10];
    int methodCount;
    Entry* extra;
    byte gap2[0x10];
    int extraCount;
};
struct Classes
{
    void* methods;
    VM* vm;
    byte gap[0x30];
    byte tree[1];
};

extern "C" u16 Miles_FindPair_14105ACC0(void*, Description* const&);
extern "C" __declspec(noalias) Value* CreateClass_141058CB0(Classes*, Value*, Description*);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
extern "C" u16 Miles_InsertTree_14105AD80(void*, Description* const&, RefCounted* const&);
extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
extern "C" void SQ_PushObject_141062480(VM*, void*);
extern "C" int SQ_HasValidInstanceUserData_M(VM*);
extern "C" void SetSlot_141064250(VM*, int);
extern "C" void Register_141058EA0(Classes*, Entry*, Description*, bool, bool);
extern "C" void Finish_1410592E0(Classes*, Description*);

static FORCEINLINE void PushName(VM* vm, Value& source)
{
    SharedState* shared = vm->shared;
    RefCounted* str = Intern_140B34C60(*reinterpret_cast<void**>(shared->pad + 0x4048), "IsValidInternal", -1);
    source.object = str;
    source.type = 0x08000010;
    source.flags = 0;
    *reinterpret_cast<SharedState**>(reinterpret_cast<byte*>(str) + 0x28) = shared;
    _addcarry_u32(0, str->refs, 1, &str->refs);
    u32 top = vm->top++;
    Value& slot = vm->stack[top];
    ++str->refs;
    ReplaceSlot(slot, source);
    if (!--str->refs)
        str->Release();
}
}

// @decomp va=0x141056060 symbol=RegisterClass_141056060 status=cleaned name=CSquirrelVM::RegisterClass subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool RegisterClass_141056060(Classes* script, Description* desc)
{
    Description* info = desc;
    if (Miles_FindPair_14105ACC0(script->tree, desc) == 0xffff)
    {
        if (info->parent)
            RegisterClass_141056060(script, info->parent);
        int top = script->vm->top - *reinterpret_cast<u32*>(script->vm->pad + 0x54);
        Value temp;
        Value* result = CreateClass_141058CB0(script, &temp, info);
        Value copy = *result;
        if (u64(copy.object) != ~0ull || copy.type != ~0u || u32(copy.tag >> 32) != ~0u)
        {
            PushKey(script->vm, *result, temp);
            PushName(script->vm, temp);
            SQ_PushObject_141062480(script->vm, reinterpret_cast<void*>(&SQ_HasValidInstanceUserData_M));
            SetSlot_141064250(script->vm, -3);
            for (int i = 0; i < info->methodCount; ++i)
                Register_141058EA0(script, &info->methods[i], info, false, false);
            for (int i = 0; i < info->extraCount; ++i)
                Register_141058EA0(script, &info->extra[i], info, true, false);
            Pop(script->vm);
        }
        Miles_SetStackSize_1410641B0(script->vm, top);
        Miles_InsertTree_14105AD80(script->tree, desc, copy.object);
        Finish_1410592E0(script, info);
    }
    return true;
}
} // namespace src_m20

// --- Merged from zqvm_release_proto.cpp ---
namespace src_m21 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;

extern "C" volatile long g_Started_16721507C;
extern "C" bool g_Timer_1696CC5B9;
extern "C" Allocator* g_Instance_16A27E000;
extern "C" byte g_Buffer_167F4D240[];
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" Allocator* ConstructAllocator(void*);

static FORCEINLINE Allocator* CreateAllocator()
{
    if (_InterlockedCompareExchange(&g_Started_16721507C, 1, 0) != 0)
    {
        while (!g_Instance_16A27E000)
        {
            if (!g_Timer_1696CC5B9)
            {
                g_Timer_1696CC5B9 = true;
                timeBeginPeriod(1);
            }
            Sleep(0);
        }
    }
    else
        g_Instance_16A27E000 = ConstructAllocator(g_Buffer_167F4D240);
    return g_Instance_16A27E000;
}

static FORCEINLINE int CopyCount(int value)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(value));
}

template<class T>
static FORCEINLINE T* CopyPointer(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(p))));
}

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
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Outer
{
    u64 kind;
    ObjectPtr source, name;
    u64 index;
};
struct Local
{
    ObjectPtr name;
    byte data[24];
};
struct SharedState
{
    byte data[0x4430];
    int context;
};
struct Proto
{
    virtual void Destroy(unsigned) = 0;
    byte data[0x30];
    SharedState* shared;
    void* allocation;
    byte header[0x44];
    int localCount;
    Local* locals;
    int instructionCount;
    void* instructions;
    int literalCount;
    ObjectPtr* literals;
    int parameterCount;
    ObjectPtr* parameters;
    int functionCount;
    ObjectPtr* functions;
    int lineCount;
    void* lines;
    int outerCount;
    Outer* outers;
    int defaultCount;
    ObjectPtr* defaults;
    int sourceCount;
    byte extra[0x10];
    int attributeCount;
};
extern "C" size_t g_ContextBytes_14D4F3900[];
extern "C" size_t g_TotalBytes_14D4F38F8;
}

// @decomp va=0x141083c70 symbol=ReleaseProto_141083C70 status=cleaned name=SQFunctionProto::Release subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReleaseProto_141083C70(Proto* __restrict p)
{
    for (int i = 0; i < p->literalCount; ++i)
        p->literals[i].~ObjectPtr();
    for (int i = 0; i < p->parameterCount; ++i)
        p->parameters[i].~ObjectPtr();
    for (int i = 0; i < p->functionCount; ++i)
        p->functions[i].~ObjectPtr();
    for (int i = 0; i < p->outerCount; ++i)
        p->outers[i].~Outer();
    for (int i = 0; i < p->localCount; ++i)
        p->locals[i].~Local();
    for (int i = 0; i < p->defaultCount; ++i)
        p->defaults[i].~ObjectPtr();

    int lineCount = p->lineCount;
    int outerCount = p->outerCount;
    int attributeCount = p->attributeCount;
    int functionCount = p->functionCount;
    int parameterCount = p->parameterCount;
    int literalCount = p->literalCount;
    int sourceCount = p->sourceCount;
    int instructionCount = p->instructionCount;
    int localCount = p->localCount;
    int defaultCount = p->defaultCount;
    p->Destroy(0);
    void* allocation = p->allocation;
    const int objects = CopyCount(literalCount + 3 * outerCount + functionCount + attributeCount);
    const int words = CopyCount(sourceCount + 5 * localCount +
                                2 * (objects + defaultCount + parameterCount));
    unsigned bytes = 0x12f + 8 * (words + instructionCount + lineCount);
    g_ContextBytes_14D4F3900[p->shared->context] -= bytes;
    g_TotalBytes_14D4F38F8 -= bytes;
    Allocator* mem = g_Allocator_14D40B538;
    if (!mem)
    {
        mem = CreateAllocator();
        g_Allocator_14D40B538 = mem;
    }
    mem->methods->Free(CopyPointer(mem), CopyPointer(allocation));
}
} // namespace src_m21

// --- Merged from zqvm_reverse.cpp ---
namespace src_m22 {
struct SQHashPair
{
    u64 key;
    u64 val;
};

extern "C" SQHashPair g_SQHandleToPtrTable_169689A60[0x2000];

// @decomp va=0x141098920 symbol=SQVM_LookupHandlePtr status=cleaned name=SQVM::LookupHandlePtr subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64 SQVM_LookupHandlePtr(u64 handle)
{
    u64 key = _mm_cvtsi128_si64(_mm_cvtsi64_si128(handle));
    if (!key)
        return 0;
    u64 base = handle;
    u32 step = 0;
    u32 probe = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(key))) & 0x1fff;
    u32 idx = static_cast<u64>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(probe)));
    while (g_SQHandleToPtrTable_169689A60[probe].key != key)
    {
        ++step;
        probe = static_cast<u32>(base + step) & 0x1fff;
        idx = probe;
    }
    return g_SQHandleToPtrTable_169689A60[idx].val;
}
} // namespace src_m22

// --- Merged from zqvm_structure.cpp ---
namespace src_m23 {
// Registers and pushes a Squirrel structure descriptor with optional alias and parent link.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, {nullptr}} {}
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000)
            ++ref->refs;
    }
    FORCEINLINE explicit ObjectPtr(void* ptr)
    {
        type = 0x800;
        flags = 0;
        raw = u64(ptr);
    }
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++obj->refs;
    }

    FORCEINLINE explicit ObjectPtr(int n)
    {
        raw = 0;
        integer = n;
        type = 0x5000002;
        flags = 0;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Node
{
    ObjectPtr value, key;
    int next;
    u32 chain;
};
struct Table
{
    byte pad[0x48];
    Node* nodes;
    int count;

    FORCEINLINE Node* Find(void* ptr)
    {
        int index = int(s64(ptr) >> 3) & (count - 1);
        do
        {
            Node* node = &nodes[index];
            if (node->key.raw == u64(ptr) && node->key.type == 0x800 && !node->key.flags)
                return &nodes[index];
            index = node->next;
        } while (index != -1);
        return nullptr;
    }
};

struct Structure
{
    ObjectPtr name;
    void* data;
    void* key;
    int kind;
    int parent;
};

extern "C" void* SQ_Realloc(void*, u32, u32, int);
extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
extern "C" void Insert_140B37490(Table*, const Object&, const Object&);

struct SharedState
{
    byte pad[0x4048];
    void* strings;
    byte pad2[0x41d8 - 0x4050];
    Table* names;
    void* reserved;
    Table* ids;
    int context;
    Structure* data;
    u32 count, capacity;

    FORCEINLINE RefCounted* Intern(const char* name)
    {
        RefCounted* text = Intern_140B34C60(strings, name, -1);
        text->owner = this;
        return text;
    }

    FORCEINLINE void Append(const Structure& value)
    {
        if (capacity <= count)
        {
            u32 size = count * 2;
            size = size ? size : 4;
            data = static_cast<Structure*>(SQ_Realloc(data, capacity * sizeof(Structure), size * sizeof(Structure), context));
            capacity = size;
        }
        Structure* buffer = reinterpret_cast<Structure*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(data))));
        new (&buffer[count++]) Structure(value);
    }
};
struct VM
{
    byte pad[0x60];
    SharedState* shared;
};
}

// @decomp va=0x141062cb0 symbol=PushStructure_141062CB0 status=cleaned name=sq_pushstructure subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int PushStructure_141062CB0(VM* vm, const char* name, const char* alias, void* key, void* parent)
{
    Structure item;
    item.name = ObjectPtr(vm->shared->Intern(name), 0x08000010);
    item.data = nullptr;
    item.key = key;
    ObjectPtr id(int(vm->shared->count));
    Insert_140B37490(vm->shared->ids, ObjectPtr(key), id);
    if (parent)
    {
        ObjectPtr result;
        Node* node = vm->shared->ids->Find(parent);
        if (node)
            result = node->value;
        item.parent = result.integer;
        item.kind = -1;
    }
    else
    {
        item.parent = -1;
        item.kind = 3;
    }

    ObjectPtr text(vm->shared->Intern(alias), 0x08000010);
    Insert_140B37490(vm->shared->names, text, id);
    vm->shared->Append(item);
    return 0;
}
} // namespace src_m23
