#include <string.h>
#include "tier0/platform.h"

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

// @decomp va=0x14109b490 symbol=Concat_14109B490 status=matched name=SQVM::StringCat subsys=squirrel_vm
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
