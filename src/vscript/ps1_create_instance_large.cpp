// Source Engine vscript: CreateInstance implementation.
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

struct Class;
extern "C" RefCounted* Create_141067840(void*, Class*);

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(void* shared, Class* type) : Object{0x0a008000, 0, nullptr}
    {
        ref = Create_141067840(shared, type);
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

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Class : RefCounted
{
    byte state[0x28];
    void* shared;
    void* members;
    Class* base;
    byte fields[0x78];
    bool locked;
};
struct SharedState
{
    byte state[0x4088];
    Object constructor;
};
struct VM
{
    byte state[0x60];
    SharedState* shared;
};
static DECOMP_NOINLINE void Lock_141067710(Class* type)
{
    if (!type->locked)
    {
        type->locked = true;
        if (type->base)
            Lock_141067710(type->base);
    }
}
extern "C" bool Lookup_141061380(Class*, const Object&, Object&);
}

// @decomp va=0x1410a0bd0 symbol=CreateInstance_1410A0BD0 status=cleaned name=CreateInstance subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CreateInstance_1410A0BD0(VM* vm, Class* type, ObjectPtr& result, Object& constructor)
{
    if (!type->locked)
    {
        type->locked = true;
        if (type->base)
            Lock_141067710(type->base);
    }
    result = static_cast<const Object&>(ObjectPtr(type->shared, type));
    if (!Lookup_141061380(type, vm->shared->constructor, constructor))
        constructor.Null();
    return true;
}
