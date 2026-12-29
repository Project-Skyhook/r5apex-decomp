// Clones a Squirrel table, struct, array, or instance object into a new reference.
#include <intrin.h>
#include <new>
#include "tier0/platform.h"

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
