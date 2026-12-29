// Source Engine vscript: ResizeFrames implementation.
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


};
struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const Object& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Frame
{
    void* function;
    void* instruction;
    ObjectPtr closure;
    ObjectPtr generator;
    int base;
    int top;
    int target;
    int calls;
    int traps;
    int flags;
};
struct Stack
{
    int context;
    Frame* data;
    u32 size;
    u32 capacity;
};
extern "C" Frame* Resize_14108D990(Frame*, u32, u32, int);
}

// @decomp va=0x1410a2820 symbol=ResizeFrames_1410A2820 status=cleaned name=ResizeFrames subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ResizeFrames_1410A2820(Stack* stack, u32 size, const Frame& value)
{
    if (size > stack->capacity)
    {
        u32 capacity = size ? size : 4;
        stack->data = Resize_14108D990(stack->data, stack->capacity * sizeof(Frame),
                                        capacity * sizeof(Frame), stack->context);
        stack->capacity = capacity;
    }
    if (size > stack->size)
    {
        while (stack->size < size)
        {
            new (&stack->data[stack->size]) Frame(value);
            ++stack->size;
        }
    }
    else
    {
        for (u32 i = size; i < stack->size; ++i)
            stack->data[i].~Frame();
        stack->size = size;
    }
}
