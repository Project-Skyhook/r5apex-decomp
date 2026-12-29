// Source Engine vscript: AppendOuter implementation.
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

struct Outer
{
    u32 type;
    ObjectPtr source, name;
    u64 index;
};
struct OuterList
{
    u32 context;
    Outer* entries;
    u32 count, capacity;
};
extern "C" Outer* Reallocate_14108D990(Outer*, u32, u32, u32);
}

// @decomp va=0x141088500 symbol=AppendOuter_141088500 status=cleaned name=AppendOuter subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Outer* AppendOuter_141088500(OuterList* list, const Outer& value)
{
    if (list->capacity <= list->count)
    {
        u32 n = list->count * 2;
        u32 size = n ? n : 4;
        list->entries = Reallocate_14108D990(list->entries, list->capacity * sizeof(Outer), size * sizeof(Outer), list->context);
        list->capacity = size;
    }

    Outer* item = new (&list->entries[list->count++]) Outer;
    item->type = value.type;
    item->name = static_cast<const Object&>(value.name);
    item->source = static_cast<const Object&>(value.source);
    item->index = value.index;
    return item;
}
