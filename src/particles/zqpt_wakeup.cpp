// Squirrel thread_wakeup binding resuming a suspended thread with optional yield return value.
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
    byte pad[0x50];
    int calls;
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x60];
    ObjectPtr lastError;
    byte pad100[0x34];
    int suspended;
    int reserved;
    int error;

    FORCEINLINE int Status()
    {
        return suspended ? 2 : calls ? 1 : error ? 3 : 0;
    }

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
extern "C" int Wakeup_1410653B0(VM*, int);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
extern "C" ObjectPtr g_Null_142348B20;
}

// @decomp va=0x140b239f0 symbol=ThreadWakeup_140B239F0 status=cleaned name=thread_wakeup subsys=particles
extern "C" DECOMP_NOINLINE int ThreadWakeup_140B239F0(VM* vm)
{
    struct WakeState
    {
        VM* thread;
        int hasValue;
        ObjectPtr object;
    } state{nullptr, 0, vm->base[0]};
    if (state.object.type == 0x08001000)
    {
        state.thread = reinterpret_cast<VM*>(state.object.ref);
        VM* thread = state.thread;
        if (!thread->suspended)
        {
            switch (thread->Status())
            {
            case 0: return Miles_RaiseError_1410651E0(vm, "cannot wakeup an idle thread");
            case 1: return Miles_RaiseError_1410651E0(vm, "cannot wakeup a running thread");
            case 3: return Miles_RaiseError_1410651E0(vm, "cannot wakeup a failed thread");
            }
        }
        state.hasValue = int(vm->top - vm->bottom) > 1;
        if (state.hasValue)
            thread->Push(vm->base[1]);
        if (Wakeup_1410653B0(thread, state.hasValue) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            for (int i = 1; i > 0; --i)
                thread->Pop();
            if (!thread->Status())
                Miles_SetStackSize_1410641B0(thread, 1);
        }
        else
        {
            thread->error = 1;
            Miles_SetStackSize_1410641B0(thread, 1);
            vm->Push(g_Null_142348B20);
        }
        return 1;
    }
    return Miles_RaiseError_1410651E0(vm, "wrong parameter");
}
