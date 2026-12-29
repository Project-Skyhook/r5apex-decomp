// Invokes the Squirrel VM error handler closure or native callback unless already reporting.
#include <new>
#include <intrin.h>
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
