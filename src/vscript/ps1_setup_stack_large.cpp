// Source Engine vscript: SetupStack implementation.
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

    FORCEINLINE Object() : type(0x01000001), flags(0), ref(nullptr) {}
    FORCEINLINE Object(u32 tag, u32 info, RefCounted* value) : type(tag), flags(info), ref(value) {}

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

struct SharedState;
extern "C" RefCounted* CreateTable_140B1D370(SharedState*, int, int);

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{} {}

    FORCEINLINE ObjectPtr(SharedState* shared, int context) : Object{0x0a000020, 0, nullptr}
    {
        ref = CreateTable_140B1D370(shared, 0, context);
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

struct CallInfo
{
    void* ip;
    void* literals;
    Object closure;
    Object generator;
    u64 stack;
    u64 base;
    unsigned state;
    unsigned flags;
};
struct SharedState
{
    byte reserved[0x4430];
    int context;
};
struct VM
{
    byte reserved[0x48];
    CallInfo* calls;
    int depth;
    unsigned base;
    Object* frame;
    SharedState* shared;
    void* debugHook;
    void* errorHook;
    unsigned top;
    int extra;
    u64 context;
    Object* stack;
    byte state[0x30];
    int callCapacity;
    int pad;
    u64 callContext;
    CallInfo* callData;
    u64 callSize;
    ObjectPtr root;
    ObjectPtr error;
    ObjectPtr handler;
};
extern "C" void ResizeStack_140B241F0(void*, unsigned, const Object&);
extern "C" void ResizeCalls_1410A2820(void*, unsigned, const CallInfo&);
extern "C" void Register_140B1EE40(VM*);
}

// @decomp va=0x14109b6c0 symbol=SetupStack_14109B6C0 status=cleaned name=SetupStack subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SetupStack_14109B6C0(VM* vm, VM* parent, unsigned count)
{
    ResizeStack_140B241F0(&vm->context, count, Object{});
    vm->frame = vm->stack + vm->base;
    vm->callCapacity = 16;
    CallInfo info = CallInfo();
    info.flags = 0;
    ResizeCalls_1410A2820(&vm->callContext, vm->callCapacity, info);
    vm->calls = vm->callData;
    vm->frame = vm->stack;
    vm->top = vm->base = vm->depth = 0;
    if (!parent)
    {
        vm->root = static_cast<const Object&>(ObjectPtr(vm->shared, vm->shared->context));
        Register_140B1EE40(vm);
    }
    else
    {
        vm->root = static_cast<const Object&>(parent->root);
        vm->handler = static_cast<const Object&>(parent->handler);
        vm->debugHook = parent->debugHook;
        vm->errorHook = parent->errorHook;
    }
    return true;
}
