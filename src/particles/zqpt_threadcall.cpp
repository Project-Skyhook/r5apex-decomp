// Squirrel thread_call binding invoking a thread root function with variadic arguments.
#include <intrin.h>
#include "tier0/platform.h"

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
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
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

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    byte padF0[0x4c];
    int error;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" ObjectPtr g_Null_142348B20;
}

// @decomp va=0x140b23200 symbol=ThreadCall_140B23200 status=cleaned name=thread_call subsys=particles
extern "C" DECOMP_NOINLINE int ThreadCall_140B23200(VM* vm)
{
    ObjectPtr obj(vm->base[0]);
    if (obj.type == 0x08001000)
    {
        VM* thread = reinterpret_cast<VM*>(obj.ref);
        int count = vm->top - vm->bottom;
        thread->Push(thread->root);
        for (int i = 2; i < count + 1; ++i)
            thread->Push(i >= 0 ? vm->base[i - 1] : vm->stack[vm->top + i]);

        if (Call_141065280(thread, count, 1, 1) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            thread->Pop();
        }
        else
        {
            thread->error = 1;
            const u64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(thread)));
            reinterpret_cast<VM*>(address)->Pop();
            vm->Push(g_Null_142348B20);
        }
        return 1;
    }
    return Miles_RaiseError_1410651E0(vm, "wrong parameter");
}
