#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace SQOpcode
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
    union { RefCounted* ref; int integer; float number; };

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

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
    }

    FORCEINLINE ObjectPtr(const ObjectPtr& other) : Object(other)
    {
        if (type & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& other)
    {
        return operator=(static_cast<const Object&>(other));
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
struct Instruction
{
    u64 opcode;
    int target;
    unsigned short object, receiver;
};
struct SharedState
{
    byte reserved[0x4340];
    void* delegate;
};

struct Closure;
struct CallInfo
{
    byte reserved[0x18];
    Closure* closure;
    byte state[0x24];
    short count;
    u16 base;
};

struct VM
{
    byte reserved[0x40];
    CallInfo* current;
    byte state[16];
    ObjectPtr* frame;
    SharedState* shared;
    byte stack[0x38];
    Object* varargs;
};

static_assert(sizeof(Object) == 16, "Squirrel value size");
static_assert(offsetof(CallInfo, count) == 0x44, "Variable argument count");
static_assert(offsetof(VM, frame) == 0x58, "Stack frame");
static_assert(offsetof(VM, varargs) == 0xa0, "Variable argument storage");

extern "C" void SQVM_RaiseError(VM*, const char*, ...);
extern "C" Object* SQValue_Assign(Object*, const Object*);
}
