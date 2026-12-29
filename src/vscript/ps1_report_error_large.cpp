// Source Engine vscript: ReportError implementation.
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

struct VM;
struct Handler
{
    void* owner;
    void* user;
    void (*callback)(void*, VM*, const char*);
};
struct VM
{
    byte reserved[0x70];
    Handler* handler;
    u32 top;
    byte stackInfo[12];
    ObjectPtr* stack;
};
extern "C" void TypeOf_14109AED0(VM*, Object&, ObjectPtr&);
extern "C" void Raise_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* StringData(const Object& object)
{
    return reinterpret_cast<const char*>(object.ref) + 0x40;
}

static FORCEINLINE void GetString(VM* vm, const char*& message)
{
    Object& value = vm->stack[vm->top - 1];
    if (value.type != 0x08000010)
    {
        ObjectPtr type;
        TypeOf_14109AED0(vm, value, type);
        Raise_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", StringData(type));
        return;
    }
    message = StringData(value);
}
}

// @decomp va=0x1410a0cd0 symbol=ReportError_1410A0CD0 status=cleaned name=ReportError subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ReportError_1410A0CD0(VM* vm, const Object& error)
{
    const char* message = nullptr;
    const unsigned pos = vm->top++;
    vm->stack[pos] = error;
    GetString(vm, message);
    --vm->top;
    vm->stack[vm->top].Null();
    vm->handler->callback(vm->handler->user, vm, message);
}
