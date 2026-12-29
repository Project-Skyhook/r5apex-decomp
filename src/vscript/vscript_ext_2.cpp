// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>

// --- Merged from ps1_vm_deref_large.cpp ---
namespace src_u0 {
// Source Engine vscript: DerefInc implementation.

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

struct VM;
extern "C" bool Get_1410A1780(VM*, Object&, Object&, ObjectPtr&, bool, bool);
extern "C" void IndexError_1410834B0(VM*, Object&, Object&);
extern "C" bool ArithOp_141098F20(VM*, int, ObjectPtr&, const Object&, const Object&);
extern "C" void Set_1410A1C90(VM*, Object&, Object&, const Object&, bool);
}

// @decomp va=0x14109c1a0 symbol=DerefInc_14109C1A0 status=cleaned name=DerefInc subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool DerefInc_14109C1A0(VM* vm, int op, Object& self, Object& key, const Object& rhs)
{
    ObjectPtr value;
    if (!Get_1410A1780(vm, self, key, value, false, true))
    {
        IndexError_1410834B0(vm, self, key);
        return false;
    }

    ObjectPtr result;
    if (!ArithOp_141098F20(vm, op, result, value, rhs))
        return false;
    Set_1410A1C90(vm, self, key, result, true);
    return true;
}
} // namespace src_u0

// --- Merged from ps1_vm_return_large.cpp ---
namespace src_u1 {
// Source Engine vscript: Return implementation.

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
    byte reserved[16];
    Object closure, generator;
    int traps, previousBase, previousTop, target, root;
    unsigned short varargs, first;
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
};
extern "C" void FreeVarArgs_14109C7F0(VM*, unsigned short*);
extern "C" void Assign_140B1D2D0(Object&, const Object&);
extern "C" void ClearStack_141098D60(VM*, int);
}

// @decomp va=0x14109bfc0 symbol=Return_14109BFC0 status=cleaned name=Return subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int Return_14109BFC0(VM* vm, int arg, int index, Object& result)
{
    Object* frame = vm->frame;
    int top = vm->top;
    int root = vm->current->root;
    int target = vm->current->target;
    vm->base -= vm->current->previousBase;
    vm->frame = vm->stack + vm->base;
    vm->top = vm->base + vm->current->previousTop;
    if (vm->current->varargs)
        FreeVarArgs_14109C7F0(vm, &vm->current->varargs);
    --vm->depth;
    vm->current->closure.Null();
    vm->current->generator.Null();
    vm->current = vm->depth ? &vm->calls[vm->depth - 1] : nullptr;

    if (root)
    {
        if (arg != 0xff)
            Assign_140B1D2D0(result, frame[index]);
        else
            result.Null();
    }
    else if (target != -1)
    {
        Object& dest = vm->frame[target];
        if (arg != 0xff)
            Assign_140B1D2D0(dest, frame[index]);
        else
            dest.Null();
    }
    if (top >= vm->top)
        ClearStack_141098D60(vm, top);
    return root;
}
} // namespace src_u1

// --- Merged from ps1_write_array_large.cpp ---
namespace src_u2 {
// Source Engine vscript: WriteArray implementation.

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
} // namespace src_u2

// --- Merged from ps1_write_data_large.cpp ---
namespace src_u3 {
// Source Engine vscript: WriteData implementation.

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

FORCEINLINE int Append(Bucket& bucket, const Entry& entry)
{
    int tail = bucket.count;
    GrowBucket_14033FAE0(&bucket, 1);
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

FORCEINLINE void SetKey(unsigned __int64 key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = Insert(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

FORCEINLINE unsigned FindKey(unsigned __int64 key)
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

struct Data
{
    void* refs[3];
    void* reserved;
    void* values;
    int capacity;
    int count;
    int extraCount;
    int pad;
    void* extra;
    void* owner;
    void* links[2];
};

}

// @decomp va=0x14108f520 symbol=WriteData_14108F520 status=cleaned name=WriteData subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteData_14108F520(Data* src, Data* image, char** output)
{
    image->refs[0] = nullptr;
    image->refs[1] = nullptr;
    image->refs[2] = nullptr;
    image->links[0] = nullptr;
    image->links[1] = nullptr;
    image->capacity = src->count;
    if (src->values)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        *reinterpret_cast<int*>(&image->values) = offset;
        SetKey(reinterpret_cast<u64>(src->values), offset);
        int size = src->count * 16;
        memcpy(*output, src->values, size);
        *output += size;
    }
    if (src->extra)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        *reinterpret_cast<int*>(&image->extra) = offset;
        SetKey(reinterpret_cast<u64>(src->extra), offset);
        int size = src->extraCount * 16;
        memcpy(*output, src->extra, size);
        *output += size;
    }
    int extraOffset = *reinterpret_cast<int*>(&image->extra);
    memset(g_SaveBase_1660AB2F0 + extraOffset - 1, 0, size_t(src->extraCount) * 16);
}
} // namespace src_u3

// --- Merged from ps1_write_data_ref_large.cpp ---
namespace src_u4 {
// Source Engine vscript: WriteDataRef implementation.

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

struct Data
{
    void* refs[3];
    void* reserved;
    void* values;
    int capacity;
    int count;
    int extraCount;
    int pad;
    void* extra;
    void* owner;
    void* links[2];
};

extern "C" void WriteData_14108F520(Data*, char*, char**);
}

// @decomp va=0x14108f830 symbol=WriteDataRef_14108F830 status=cleaned name=WriteDataRef subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteDataRef_14108F830(Data** src, int* offset, char** output)
{
    if (!*src)
        return;
    unsigned handle = FindKey(reinterpret_cast<u64>(*src));
    if (handle != ~0u)
    {
        *offset = Lookup(handle);
        return;
    }

    *output += 8;
    char* dest = *output;
    *offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    SetKey(reinterpret_cast<u64>(*src), int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, *src, sizeof(Data));
    *output += sizeof(Data);
    WriteData_14108F520(*src, dest, output);
}
} // namespace src_u4

// --- Merged from ps1_write_proto_large.cpp ---
namespace src_u5 {
// Source Engine vscript: WriteProto implementation.

namespace
{
struct Object
{
    u64 type, value;
};

union Type
{
    Object* pointer;
    int index;
};

struct Local
{
    Object name;
    Type type;
    int start, end, slot, flags;
};
struct Outer
{
    u64 kind;
    Object source, name;
    Type type;
};

template<class T>
struct List
{
    int count;
    T* data;
};

struct Proto
{
    byte pad[0x48];
    Object source, name;
    Type result;
    Object signature;
    byte reserved[12];
    int localCount;
    Local* locals;
    byte pad2[16];
    List<Object> literals, functions, parameters;
    List<Type> types;
    List<Outer> outers;
    List<Object> defaults;
    List<u64> native;
};

struct State
{
    byte pad[0x4208];
    Object* types;
};

struct Binding
{
    u64 id;
    u64 address;
};

extern "C" State* g_State_1660AB2E8;
extern "C" Binding g_NativeByPointer_169669A60[];
extern "C" void WriteBase_14108E0B0(Proto*, Proto*, byte**, int);
extern "C" void WriteObject_1410925B0(Object*, Object*, byte**, int);
extern "C" void Layout_141083860(Proto*);

template<class T>
static FORCEINLINE T* Image(Proto* src, Proto* dst, T* field)
{
    ptrdiff_t offset = reinterpret_cast<byte*>(field) - reinterpret_cast<byte*>(src);
    return reinterpret_cast<T*>(reinterpret_cast<byte*>(dst) + offset);
}

static FORCEINLINE void WriteType(Type& src, Type& dst)
{
    dst.index = int(src.pointer - g_State_1660AB2E8->types);
}

static FORCEINLINE void WriteList(Proto* src, Proto* dst, List<Object>& list, byte** output, int flags)
{
    for (int i = 0; i < list.count; ++i)
    {
        auto value = &list.data[i];
        WriteObject_1410925B0(value, Image(src, dst, value), output, flags);
    }
}
}

// @decomp va=0x14108e740 symbol=WriteProto_14108E740 status=cleaned name=WriteProto subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteProto_14108E740(Proto* src, Proto* dst, byte** output, int flags)
{
    WriteBase_14108E0B0(src, dst, output, flags);
    WriteObject_1410925B0(&src->source, &dst->source, output, flags);
    WriteObject_1410925B0(&src->name, &dst->name, output, flags);
    WriteType(src->result, dst->result);
    WriteObject_1410925B0(&src->signature, &dst->signature, output, flags);
    Layout_141083860(dst);
    for (int i = 0; i < src->localCount; ++i)
    {
        auto local = &src->locals[i];
        auto image = Image(src, dst, local);
        WriteObject_1410925B0(&local->name, &image->name, output, flags);
        WriteType(local->type, image->type);
    }
    WriteList(src, dst, src->literals, output, flags);
    WriteList(src, dst, src->functions, output, flags);
    WriteList(src, dst, src->parameters, output, flags);
    for (int i = 0; i < src->outers.count; ++i)
    {
        auto outer = &src->outers.data[i];
        auto image = Image(src, dst, outer);
        WriteObject_1410925B0(&outer->source, &image->source, output, flags);
        WriteObject_1410925B0(&outer->name, &image->name, output, flags);
        WriteType(outer->type, image->type);
    }
    WriteList(src, dst, src->defaults, output, flags);
    for (int i = 0; i < src->types.count; ++i)
        WriteType(src->types.data[i], dst->types.data[i]);
    for (int i = 0; i < src->native.count; ++i)
    {
        auto entry = &src->native.data[i];
        auto image = Image(src, dst, entry);
        u64 address = *entry;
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
                    slot = (++step + key) & 8191;
                id = g_NativeByPointer_169669A60[slot].id;
            }
            *image = id;
        }
    }
}
} // namespace src_u5

// --- Merged from ps1_write_vm_large.cpp ---
namespace src_u6 {
// Source Engine vscript: WriteVM implementation.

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
} // namespace src_u6
