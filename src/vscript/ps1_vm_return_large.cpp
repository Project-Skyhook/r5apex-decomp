// Source Engine vscript: Return implementation.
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

struct CallInfo
{
    byte reserved[16];
    Object closure, generator;
    int traps, previousBase, previousTop, target, root;
    unsigned short varargs, first;
};
struct VM
{
    byte reserved[0x40];
    CallInfo* current;
    CallInfo* calls;
    int depth;
    unsigned base;
    Object* frame;
    byte state[24];
    int top;
    byte stackInfo[12];
    Object* stack;
};
extern "C" void FreeVarArgs_14109C7F0(VM*, unsigned short*);
extern "C" void Assign_140B1D2D0(Object&, const Object&);
extern "C" void ClearStack_141098D60(VM*, int);
}

// @decomp va=0x14109bfc0 symbol=Return_14109BFC0 status=cleaned name=Return subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int Return_14109BFC0(VM* vm, int arg, int index, Object& result)
{
    Object* frame = vm->frame;
    int top = vm->top;
    int root = vm->current->root;
    int target = vm->current->target;
    vm->base -= vm->current->previousBase;
    vm->frame = vm->stack + vm->base;
    vm->top = vm->base + vm->current->previousTop;
    if (vm->current->varargs)
        FreeVarArgs_14109C7F0(vm, &vm->current->varargs);
    --vm->depth;
    vm->current->closure.Null();
    vm->current->generator.Null();
    vm->current = vm->depth ? &vm->calls[vm->depth - 1] : nullptr;

    if (root)
    {
        if (arg != 0xff)
            Assign_140B1D2D0(result, frame[index]);
        else
            result.Null();
    }
    else if (target != -1)
    {
        Object& dest = vm->frame[target];
        if (arg != 0xff)
            Assign_140B1D2D0(dest, frame[index]);
        else
            dest.Null();
    }
    if (top >= vm->top)
        ClearStack_141098D60(vm, top);
    return root;
}
